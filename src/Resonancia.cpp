#include "Anchors.h"
#include "Resonancia.h"

void Resonancia::start() {
	auto & s = settings().resonancia;
	// Semilla fija: todas las sesiones ven la misma secuencia de nodos (cantidad y posiciones),
	// lo que permite comparar parejas de forma cualitativa.
	rng.seed(s.seed);

	countSequence.clear();
	for (int c = 0; c < s.cycles; ++c) {
		std::uniform_int_distribution<int> count(s.minIndividualNodes, s.maxIndividualNodes);
		countSequence.push_back(count(rng));
	}

	cycle = 0;
	endCycle = s.cycles;
	finished = false;
	individualDone = individualTotal = doubleDone = doubleTotal = 0;
	resetScoreDisplay();
	event("game_start");
	startCycle();
}

void Resonancia::startStage(int cycleIndex) {
	auto & s = settings().resonancia;
	// Semilla fija por etapa: la etapa N del modo híbrido es igual en todas las sesiones.
	rng.seed(s.seed + 1000 * (cycleIndex + 1));
	countSequence.assign(cycleIndex + 1, 0);
	std::uniform_int_distribution<int> count(s.minIndividualNodes, s.maxIndividualNodes);
	countSequence[cycleIndex] = count(rng);

	cycle = cycleIndex;
	endCycle = cycleIndex + 1;
	finished = false;
	individualDone = individualTotal = doubleDone = doubleTotal = 0;
	resetScoreDisplay();
	event("game_start", "etapa ronda=" + ofToString(cycleIndex + 1));
	startCycle();
}

// Un lugar sirve si queda dentro de los márgenes, lejos de las anclas y separado de los demás
// nodos: los simples entre sí por minNodeDistanceCm, y del nodo doble por centerClearCm.
bool Resonancia::freeSpot(const glm::vec2 & p, bool forDouble, const Node * ignore) const {
	auto & s = settings().resonancia;
	float margin = cm(s.edgeMarginCm);
	// Arriba se deja además libre la franja del reloj y del puntaje.
	if (p.x < margin || p.x > ofGetWidth() - margin || p.y < margin + cm(2.0f) || p.y > ofGetHeight() - margin) return false;
	if (Anchors::inKeepOut(p)) return false; // modo ancla: lejos de las anclas
	for (auto & n : nodes) {
		if (&n == ignore || n.completed) continue;
		float minDist = forDouble || n.isDouble ? cm(s.centerClearCm) : cm(s.minNodeDistanceCm);
		if (glm::distance(p, n.pos) < minDist) return false;
	}
	return true;
}

bool Resonancia::randomSpot(glm::vec2 & out, bool forDouble, const Node * ignore) {
	auto & s = settings().resonancia;
	float margin = cm(s.edgeMarginCm);
	std::uniform_real_distribution<float> ux(margin, ofGetWidth() - margin);
	std::uniform_real_distribution<float> uy(margin, ofGetHeight() - margin);
	for (int attempt = 0; attempt < 2000; ++attempt) {
		glm::vec2 p(ux(rng), uy(rng));
		if (ignore && glm::distance(p, ignore->pos) < cm(s.doubleMoveMinCm)) continue; // el doble se muda
		if (freeSpot(p, forDouble, ignore)) {
			out = p;
			return true;
		}
	}
	return false;
}

void Resonancia::startCycle() {
	cycleTime = 0;
	nodes.clear();

	// Nodo doble opcional: el primero de cada ciclo al centro
	Node d;
	d.pos = glm::vec2(ofGetWidth() * 0.5f, ofGetHeight() * 0.5f);
	d.isDouble = true;
	nodes.push_back(d);
	doubleTotal += 1;

	// Nodos simples repartidos al azar por la pantalla
	int count = countSequence[cycle];
	for (int i = 0; i < count; ++i) {
		Node n;
		if (!randomSpot(n.pos, false)) {
			ofLogWarning("Resonancia") << "Solo caben " << i << " nodos simples";
			break;
		}
		nodes.push_back(n);
		individualTotal += 1;
	}

	// "phase_start": el registro lo anota como "Cambio de fase" (salvo el primero, que coincide
	// con el inicio del juego).
	event("phase_start", "ciclo=" + ofToString(cycle + 1) + " nodos=" + ofToString((int)nodes.size() - 1));
}

float Resonancia::points() const {
	auto & s = settings().resonancia;
	return individualDone * s.individualValue + doubleDone * s.doubleValue;
}

void Resonancia::update(float dt, const TokenTracker & tracker) {
	if (finished) return;
	auto & s = settings().resonancia;
	cycleTime += dt;
	float radius = cm(s.activationRadiusCm);

	for (auto & n : nodes) {
		// El nodo doble reaparece en otro lugar al azar poco después de completarse.
		if (n.completed && n.isDouble && s.doubleRespawnSec >= 0 && ofGetElapsedTimef() - n.completedAt > s.doubleRespawnSec) {
			glm::vec2 p;
			if (randomSpot(p, true, &n)) {
				n.pos = p;
				n.completed = false;
				n.fill = 0;
				n.actor = "No aplica";
				doubleTotal += 1;
			}
		}
		if (n.completed) continue;

		bool active = false, byPair = false;
		if (n.isDouble) {
			// Requiere un grupo de tokens unidos sobre el nodo
			for (auto & g : tracker.getGroups())
				if (g.isJoined() && glm::distance(g.center, n.pos) < radius) active = true, n.actor = "Par";
		} else {
			// Cualquier token sirve, solo o unido
			for (auto & t : tracker.getTokens()) {
				// Un token que desapareció hace poco (tolerancia) sigue contando en su última posición.
				if (glm::distance(t.pos, n.pos) >= radius) continue;
				int g = tracker.groupIndexOf(t.uid);
				bool joined = g >= 0 && tracker.getGroups()[g].isJoined();
				if (!active || joined) n.actor = joined ? "Par" : t.label;
				active = true;
				if (joined) byPair = true;
			}
		}

		// Unidos llenan un nodo simple más del doble de rápido que un token solo.
		float fillSec = n.isDouble ? s.doubleFillSec : byPair ? s.joinedFillSec : s.fillSec;
		n.fill += active ? dt / fillSec : -dt * s.drainPerSec;
		n.fill = ofClamp(n.fill, 0, 1);

		if (n.fill >= 1) {
			n.completed = true;
			n.completedAt = ofGetElapsedTimef();
			if (n.isDouble)
				doubleDone++;
			else
				individualDone++;
			popup(n.pos, n.isDouble ? s.doubleValue : s.individualValue);
			event("node_completed", std::string("tipo=") + (n.isDouble ? "doble" : "individual") + " ciclo=" + ofToString(cycle + 1), n.actor);
		}
	}

	if (cycleTime >= s.cycleSec) {
		if (++cycle >= endCycle) {
			finished = true;
			nodes.clear();
			event("game_end", "individuales=" + ofToString(individualDone) + "/" + ofToString(individualTotal)
					+ " dobles=" + ofToString(doubleDone) + "/" + ofToString(doubleTotal) + " puntos=" + ofToString(points()));
		} else {
			startCycle();
		}
	}
}

void Resonancia::draw(const TokenTracker & tracker) {
	if (finished) return;
	auto & s = settings().resonancia;
	float r = cm(s.nodeRadiusCm);
	float now = ofGetElapsedTimef();

	Ui::timerBar(1.0f - cycleTime / s.cycleSec, Ui::accent);
	drawScore(points());

	ofPushStyle();
	for (auto & n : nodes) {
		ofColor c = n.isDouble ? Ui::accentJoined : Ui::accent;

		// Relleno progresivo
		ofFill();
		ofSetColor(c, n.completed ? 230 : 60 + 140 * n.fill);
		ofDrawCircle(n.pos, r * (n.completed ? 1.0f : n.fill));

		// Anillo(s)
		ofNoFill();
		ofSetLineWidth(3);
		ofSetColor(n.fill > 0 || n.completed ? c : Ui::neutral);
		ofDrawCircle(n.pos, r);
		if (n.isDouble) ofDrawCircle(n.pos, r * 1.35f);

		// Mientras se llena, el progreso se repite en un anillo exterior que el token no tapa.
		if (!n.completed && n.fill > 0) {
			auto & v = settings().visual;
			float R = r * (n.isDouble ? 1.35f : 1.0f) + cm(v.outerRingGapCm);
			ofFill();
			ofSetColor(Ui::neutral, 70);
			Ui::ring(n.pos, R, 1.0f, cm(v.outerRingWidthCm) * 0.5f);
			ofSetColor(c);
			Ui::ring(n.pos, R, n.fill, cm(v.outerRingWidthCm));
			ofNoFill();
		}

		// Destello breve al completarse
		if (n.completed) {
			float k = (now - n.completedAt) / 0.6f;
			if (k < 1) {
				ofSetLineWidth(5);
				ofSetColor(255, 255 * (1 - k));
				ofDrawCircle(n.pos, r * (1.0f + k * 1.2f));
			}
		}
	}
	ofPopStyle();
	drawTokens(tracker);
	drawPopups();
}

void Resonancia::drawResults() {
	float cx = ofGetWidth() * 0.5f;
	float y = ofGetHeight() * 0.35f;
	ofSetColor(255);
	Ui::text("Puntaje   " + num(points()), cx, y, 2);
	Ui::text("Nodos individuales   " + ofToString(individualDone) + " de " + ofToString(individualTotal), cx, y + cm(3), 1);
	Ui::text("Nodos dobles   " + ofToString(doubleDone) + " de " + ofToString(doubleTotal), cx, y + cm(4.5f), 1);
}

std::vector<std::string> Resonancia::instructions() const {
	auto & s = settings().resonancia;
	float minutes = s.cycles * s.cycleSec / 60.0f;
	return {
		"OBJETIVO: sumar puntos activando nodos.",
		"",
		"- Cada ciclo dura " + num(s.cycleSec) + " s (barra de arriba) y trae nodos nuevos.",
		"- Nodos de anillo simple: 1 token encima los activa en " + num(s.fillSec) + " s;",
		"  los 2 tokens UNIDOS, en " + num(s.joinedFillSec) + " s. Valen " + num(s.individualValue) + " pt.",
		"- Nodo de anillo doble (centro, opcional): se activa con los 2 tokens UNIDOS",
		"  encima durante " + num(s.doubleFillSec) + " s. Vale " + num(s.doubleValue) + " pts.",
		s.doubleRespawnSec >= 0 ? "  Al completarlo, aparece otro en un lugar al azar." : "",
		"- No alcanza el tiempo para hacerlo todo juntos: decidan cuándo repartirse.",
		"- Los nodos aparecen en lugares al azar en cada ciclo.",
		"",
		"GANAR: puntaje al terminar (" + ofToString(s.cycles) + " ciclos, " + num(std::round(minutes * 10) / 10) + " min).",
	};
}
