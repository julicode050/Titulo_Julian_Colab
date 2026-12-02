#include "Anchors.h"
#include "Marea.h"

float Marea::randomRange(float a, float b) {
	return std::uniform_real_distribution<float>(a, b)(rng);
}

void Marea::startStage(float seconds, int index) {
	begin(settings().marea.seed + 1000 * (index + 1), seconds);
}

void Marea::start() {
	begin(settings().marea.seed, settings().marea.sessionSec);
}

// Partida completa o ronda del modo híbrido: cada una con su semilla desde el primer punto.
void Marea::begin(unsigned seed, float seconds) {
	duration = seconds;
	rng.seed(seed);
	points.clear();
	elapsed = 0;
	nextSpawn = settings().marea.spawnMinSec;
	nextId = 1;
	finished = false;
	dissolvedSolo = dissolvedPair = burstCount = 0;
	score = 0;
	spawned = 0;
	allDoneSec = 0;
	auto & s = settings().marea;
	totalPoints = s.pointsPerMinute > 0 ? std::max(1, (int)std::round(seconds / 60.0f * s.pointsPerMinute)) : 0;
	resetScoreDisplay();
	event("game_start", "puntos=" + ofToString(totalPoints));
	// Varios puntos de entrada, para que haya trabajo desde el comienzo.
	int first = std::min(s.startPoints, s.maxActivePoints);
	if (totalPoints > 0) first = std::min(first, totalPoints);
	for (int i = 0; i < first; ++i)
		spawnPoint();
}

int Marea::remaining() const {
	if (totalPoints <= 0) return -1;
	int alive = (int)std::count_if(points.begin(), points.end(), [](auto & p) { return p.alive; });
	return alive + (totalPoints - spawned);
}

void Marea::spawnPoint() {
	auto & s = settings().marea;
	float margin = cm(s.edgeMarginCm);
	glm::vec2 best(ofGetWidth() * 0.5f, ofGetHeight() * 0.5f);
	float bestDist = -1;
	// Busca una posición lejos de los puntos activos (o la más lejana encontrada).
	for (int attempt = 0; attempt < 50; ++attempt) {
		// Arriba se deja además libre la franja del reloj y del puntaje (como en Resonancia).
		glm::vec2 p(randomRange(margin, ofGetWidth() - margin), randomRange(margin + cm(2.0f), ofGetHeight() - margin));
		if (Anchors::inKeepOut(p)) continue; // modo ancla: lejos de las anclas
		float d = FLT_MAX;
		for (auto & o : points)
			if (o.alive) d = std::min(d, glm::distance(p, o.pos));
		if (d > bestDist) {
			bestDist = d;
			best = p;
		}
		if (d > cm(s.minSpawnDistanceCm)) break;
	}
	Point pt;
	pt.id = nextId++;
	pt.pos = best;
	pt.pressure = s.startPressure;
	points.push_back(pt);
	spawned++;
	event("point_spawned", "punto=" + ofToString(pt.id));
}

void Marea::tryFusion(const TokenTracker & tracker) {
	auto & s = settings().marea;
	float hold = cm(s.holdRadiusCm);
	for (size_t i = 0; i < points.size(); ++i) {
		for (size_t j = i + 1; j < points.size(); ++j) {
			auto & a = points[i];
			auto & b = points[j];
			if (!a.alive || !b.alive || glm::distance(a.pos, b.pos) > cm(s.fusionDistanceCm)) continue;

			for (auto & g : tracker.getGroups()) {
				if (g.size() < s.fusionMinTokens) continue;
				bool onA = false, onB = false;
				for (int uid : g.uids) {
					auto * t = tracker.findToken(uid);
					if (glm::distance(t->pos, a.pos) < hold) onA = true;
					if (glm::distance(t->pos, b.pos) < hold) onB = true;
				}
				if (onA && onB) {
					event("points_fused", "puntos=" + ofToString(a.id) + "+" + ofToString(b.id));
					a.pos = (a.pos + b.pos) * 0.5f;
					a.pressure = std::max(a.pressure, b.pressure);
					a.value += b.value;
					b.alive = false;
					b.fade = 0;
					break;
				}
			}
		}
	}
}

void Marea::update(float dt, const TokenTracker & tracker) {
	if (finished) return;
	auto & s = settings().marea;
	elapsed += dt;
	float hold = cm(s.holdRadiusCm);

	// Aparición escalonada
	nextSpawn -= dt;
	int alive = (int)std::count_if(points.begin(), points.end(), [](auto & p) { return p.alive; });
	bool more = totalPoints <= 0 || spawned < totalPoints; // quedan puntos por aparecer
	if (more && nextSpawn <= 0 && alive < s.maxActivePoints) {
		spawnPoint();
		nextSpawn = randomRange(s.spawnMinSec, s.spawnMaxSec);
	}

	tryFusion(tracker);

	for (auto & p : points) {
		if (!p.alive) {
			p.fade = std::max(0.0f, p.fade - dt * 2.0f);
			continue;
		}

		// Modo: alto si un grupo unido está sobre el punto, bajo si hay al menos un token.
		Mode mode = NONE;
		std::string actor;
		for (auto & g : tracker.getGroups()) {
			if (g.isJoined() && glm::distance(g.center, p.pos) < hold) mode = HIGH, actor = "Par";
		}
		if (mode == NONE) {
			for (auto & t : tracker.getTokens())
				// Un token que desapareció hace poco (tolerancia) sigue contando en su última posición.
				if (glm::distance(t.pos, p.pos) < hold) mode = LOW, actor = t.label;
		}
		if (mode != p.mode) {
			const char * names[] = { "ninguno", "bajo", "alto" };
			event("point_mode", "punto=" + ofToString(p.id) + " modo=" + names[mode]);
			p.mode = mode;
		}
		if (mode != NONE) p.actor = actor;

		// La presión sube sola; un token la baja (unidos, más rápido).
		float relief = mode == HIGH ? s.highReliefPerSec : mode == LOW ? s.lowReliefPerSec : 0.0f;
		p.pressure = ofClamp(p.pressure + (s.risePerSec - relief) * dt, 0, 1);

		if (p.pressure <= 0) {
			// Disuelto: suma
			p.alive = false;
			float pts = s.dissolveScore * p.value;
			score += pts;
			(p.actor == "Par" ? dissolvedPair : dissolvedSolo)++;
			popup(p.pos, pts);
			// Disolver trae un punto nuevo enseguida: el ritmo lo marca la pareja.
			if (s.spawnAfterDissolveSec >= 0) nextSpawn = std::min(nextSpawn, s.spawnAfterDissolveSec);
			event("point_dissolved", "punto=" + ofToString(p.id) + " puntaje=" + ofToString(pts), p.actor);
		} else if (p.pressure >= 1) {
			// Reventado: resta. Así dejar puntos sin atender (por ir unidos a otro) tiene un precio.
			p.alive = false;
			p.burst = true;
			float pts = s.burstPenalty * p.value;
			score -= pts;
			burstCount++;
			popup(p.pos, -pts);
			event("point_burst", "punto=" + ofToString(p.id) + " penalizacion=" + ofToString(pts));
		}
	}
	points.erase(std::remove_if(points.begin(), points.end(), [](auto & p) { return !p.alive && p.fade <= 0; }), points.end());

	// Termina al acabar el tiempo o, si hay un total, cuando ya se resolvieron todos los puntos.
	// (Con todos resueltos se espera un instante, para que se vea la última animación.)
	allDoneSec = remaining() == 0 ? allDoneSec + dt : 0;
	if (elapsed >= duration || allDoneSec >= 0.8f) {
		finished = true;
		event("game_end", "disueltosSolo=" + ofToString(dissolvedSolo) + " disueltosUnidos=" + ofToString(dissolvedPair)
				+ " reventados=" + ofToString(burstCount) + " total=" + ofToString(score));
	}
}

void Marea::draw(const TokenTracker & tracker) {
	if (finished) return;
	auto & s = settings().marea;
	float r = cm(s.pointRadiusCm);
	float t = ofGetElapsedTimef();

	Ui::timerBar(1.0f - elapsed / duration, Ui::neutral);
	drawScore(score);
	if (remaining() >= 0) {
		ofSetColor(Ui::neutral);
		Ui::text("Quedan " + ofToString(remaining()) + " de " + ofToString(totalPoints), ofGetWidth() * 0.5f, cm(3.3f), 0);
	}

	ofPushStyle();
	for (auto & p : points) {
		float alpha = p.alive ? 1.0f : p.fade;
		float size = r * (1.0f + 0.25f * (p.value - 1));
		// Color según la presión: del color base al rojo cerca de reventar
		ofColor c = Ui::accent;
		c.lerp(ofColor(235, 80, 80), ofClamp((p.pressure - 0.5f) * 2.0f, 0, 1));
		if (p.mode == HIGH) c = Ui::accentJoined;

		// Cerca de reventar: tiembla
		glm::vec2 pos = p.pos;
		if (p.alive && p.pressure > 0.8f) pos += glm::vec2(sin(t * 40), cos(t * 33)) * cm(0.15f) * (p.pressure - 0.8f) * 5;

		// Al disolverse se expande y se desvanece; al reventar, estalla en rojo
		if (!p.alive) {
			ofNoFill();
			ofSetLineWidth(4);
			ofSetColor(p.burst ? ofColor(235, 80, 80) : ofColor(120, 230, 140), 255 * p.fade);
			ofDrawCircle(pos, size * (1.0f + (1.0f - p.fade) * (p.burst ? 1.5f : 0.8f)));
			continue;
		}

		// Un token encima: anillo que gira hacia adentro (la presión baja)
		if (p.mode != NONE) {
			float speed = p.mode == HIGH ? 6.0f : 2.5f;
			float k = fmod(t * speed * 0.3f, 1.0f);
			ofNoFill();
			ofSetLineWidth(p.mode == HIGH ? 4 : 2);
			ofSetColor(c, 200 * (1 - k));
			ofDrawCircle(pos, size * (1.6f - 0.6f * k));
		}

		// Presión: disco interior y arco
		ofFill();
		ofSetColor(c, 90 * alpha);
		ofDrawCircle(pos, size * p.pressure);
		ofSetColor(Ui::neutral, 80 * alpha);
		Ui::ring(pos, size, 1.0f, 4);
		ofSetColor(c, 255 * alpha);
		Ui::ring(pos, size, p.pressure, p.mode == HIGH ? 10 : 6);
		// Con un token encima, la presión se repite en un anillo exterior que el token no tapa.
		if (p.mode != NONE) {
			auto & v = settings().visual;
			float R = size + cm(v.outerRingGapCm);
			ofSetColor(Ui::neutral, 70);
			Ui::ring(pos, R, 1.0f, cm(v.outerRingWidthCm) * 0.5f);
			ofSetColor(c, 255);
			Ui::ring(pos, R, p.pressure, cm(v.outerRingWidthCm));
		}
	}
	ofPopStyle();

	drawTokens(tracker);
	drawPopups();
}

void Marea::drawResults() {
	auto & s = settings().marea;
	float cx = ofGetWidth() * 0.5f;
	float y = ofGetHeight() * 0.35f;
	ofSetColor(255);
	int dissolved = dissolvedSolo + dissolvedPair;
	Ui::text("Puntaje   " + num(score), cx, y, 2);
	Ui::text("Disueltos   " + ofToString(dissolved) + (totalPoints > 0 ? " de " + ofToString(totalPoints) : "") + "  (+"
			+ num(dissolved * s.dissolveScore) + ")", cx, y + cm(3), 1);
	Ui::text("con 1 token   " + ofToString(dissolvedSolo) + "     unidos   " + ofToString(dissolvedPair), cx, y + cm(4.5f), 1);
	Ui::text("Reventados   " + ofToString(burstCount) + "  (-" + num(burstCount * s.burstPenalty) + ")", cx, y + cm(6.0f), 1);
}

std::vector<std::string> Marea::instructions() const {
	auto & s = settings().marea;
	float soloSec = s.startPressure / std::max(0.01f, s.lowReliefPerSec - s.risePerSec);
	float pairSec = s.startPressure / std::max(0.01f, s.highReliefPerSec - s.risePerSec);
	float burstSec = (1.0f - s.startPressure) / std::max(0.001f, s.risePerSec);
	return {
		"OBJETIVO: disolver los puntos de presión antes de que revienten.",
		"",
		"- Los puntos aparecen de a poco (máx. " + ofToString(s.maxActivePoints) + " a la vez) y su presión sube sola.",
		s.spawnAfterDissolveSec >= 0 ? "  Al disolver uno, aparece otro enseguida." : "",
		"- Un token encima baja la presión: lo disuelve en ~" + num(std::round(soloSec)) + " s.",
		"- Los 2 tokens UNIDOS la bajan más rápido: ~" + num(std::round(pairSec)) + " s.",
		"- Punto disuelto: +" + num(s.dissolveScore) + ".  Punto que revienta (~" + num(std::round(burstSec)) + " s sin atender): -" + num(s.burstPenalty) + ".",
		"- Unirse disuelve más rápido, pero deja los otros puntos subiendo.",
		"",
		"GANAR: puntaje al terminar (" + num(s.sessionSec / 60.0f) + " min).",
	};
}
