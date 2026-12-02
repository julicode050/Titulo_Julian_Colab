#include "Tutorial.h"
#include "Anchors.h"
#include "TutorialDemo.h"

void Tutorial::start() {
	finished = false;
	skipRequested = false;
	elapsed = 0;
	completedAt = -10;
	durations.clear();
	trails.clear();
	readyHold = 0;
	readyCovered[0] = readyCovered[1] = false;
	resetScoreDisplay();
	event("game_start");
	enterStep(PLACE);
}

std::string Tutorial::stepName(Step s) {
	switch (s) {
	case PLACE: return "Tokens en pantalla";
	case MOVE: return "Mover a los círculos";
	case JOIN: return "Unirse";
	case MOVE_JOINED: return "Moverse unidos";
	case SEPARATE: return "Separarse";
	case EXPLORE: return "Exploración libre";
	case DEMO_ANCLA: return "Ejemplo Modo ancla";
	case PRACTICE_ANCLA: return "Práctica Modo ancla";
	case DEMO_ENSAMBLAJE: return "Ejemplo Ensamblaje";
	case PRACTICE_ENSAMBLAJE: return "Práctica Ensamblaje";
	case DEMO_RESONANCIA: return "Ejemplo Resonancia";
	case PRACTICE_RESONANCIA: return "Práctica Resonancia";
	case DEMO_MAREA: return "Ejemplo Marea";
	case PRACTICE_MAREA: return "Práctica Marea";
	default: return "";
	}
}

void Tutorial::enterStep(Step s) {
	auto & t = settings().tutorial;
	step = s;
	stepTime = 0;
	hold = 0;
	targets.clear();
	float cx = ofGetWidth() * 0.5f, cy = ofGetHeight() * 0.5f;
	if (s == MOVE) {
		targets.push_back({ { cx - cm(t.targetSpreadCm), cy } });
		targets.push_back({ { cx + cm(t.targetSpreadCm), cy } });
	} else if (s == MOVE_JOINED) {
		// El círculo aparece en el lado contrario a donde se unieron, para que tengan que moverse.
		glm::vec2 left(cx - cm(t.targetSpreadCm), cy), right(cx + cm(t.targetSpreadCm), cy);
		targets.push_back({ glm::distance(lastPairPos, left) > glm::distance(lastPairPos, right) ? left : right });
	} else if (s == EXPLORE) {
		// Dos botones "Listo" abajo al centro, uno por persona, lejos de las anclas.
		float w = cm(8.0f), h = cm(3.5f), gap = cm(t.readyGapCm);
		float y = ofGetHeight() - cm(4.0f) - h * 0.5f;
		readyRects[0].set(cx - gap * 0.5f - w, y, w, h);
		readyRects[1].set(cx + gap * 0.5f, y, w, h);
	} else if (isPractice(s)) {
		practiceRound = 0;
		practiceDone = false;
		startPractice();
	} else if (s == PRACTICE_ANCLA) {
		anchorTask = 0;
		anchorHold = 0;
	}
	// Botón "Siguiente" abajo al centro, entre las anclas
	float bw, bh = cm(2.2f);
	{
		Ui::LargeText big; // ancho según el rótulo (texto grande + flecha)
		bw = std::max(cm(7.0f), Ui::textWidth(nextLabel(), 1) + cm(3.0f));
	}
	nextRect.set(cx - bw * 0.5f, ofGetHeight() - cm(0.5f) - bh, bw, bh);
	fingerAwaySec = 0; // un dedo que estaba encima (o acaba de soltar "Practicar") no cuenta
	nextShownSec = 0;
	nextRequested = false;
}

// Práctica con el juego real. Semillas distintas a las del juego, para no adelantar una figura
// o ronda que después se mide. Al terminar, se repite con otra variante hasta tocar "Siguiente".
void Tutorial::startPractice() {
	auto & t = settings().tutorial;
	Minigame * g = practiceGame();
	g->setEventHost(id());
	g->setScoreOffset(0);
	int v = practiceRound++;
	if (step == PRACTICE_ENSAMBLAJE) ensamblaje.startStage(0, 100 + v);
	else if (step == PRACTICE_RESONANCIA) resonancia.startStage(50 + v);
	else marea.startStage(t.practiceMareaSec, 50 + v);
}

std::string Tutorial::nextLabel() const {
	if (isDemo(step)) return "Practicar";
	if (step == PRACTICE_ANCLA) return "Siguiente";
	return step == PRACTICE_MAREA ? "Terminar" : "Siguiente juego";
}

bool Tutorial::click(float x, float y) {
	if (finished || !hasNextButton() || !nextRect.inside(x, y)) return false;
	nextRequested = true;
	return true;
}

Minigame * Tutorial::practiceGame() {
	switch (step) {
	case PRACTICE_ENSAMBLAJE: return &ensamblaje;
	case PRACTICE_RESONANCIA: return &resonancia;
	case PRACTICE_MAREA: return &marea;
	default: return nullptr;
	}
}

void Tutorial::completeStep(bool skipped) {
	durations.push_back({ stepName(step), skipped ? -1.0f : stepTime });
	event(skipped ? "step_skipped" : "step_completed", stepName(step));
	if (step < EXPLORE) completedAt = ofGetElapsedTimef(); // sin "¡Bien!" sobre los ejemplos
	if (step == PRACTICE_MAREA) {
		finished = true;
		event("game_end", "segundos=" + ofToString(elapsed, 1));
		return;
	}
	enterStep(Step(step + 1));
}

void Tutorial::skipStep() {
	if (!finished) skipRequested = true;
}

void Tutorial::update(float dt, const TokenTracker & tracker) {
	if (finished) return;
	auto & t = settings().tutorial;
	elapsed += dt;
	stepTime += dt;

	if (skipRequested) {
		skipRequested = false;
		completeStep(true);
		return;
	}

	auto & tokens = tracker.getTokens();
	const TokenTracker::Group * pair = nullptr;
	for (auto & g : tracker.getGroups())
		if (g.isJoined()) pair = &g;
	if (pair) lastPairPos = pair->center;

	bool ok = false; // condición del paso cumplida este frame
	switch (step) {
	case PLACE:
		ok = tokens.size() >= 2;
		break;
	case MOVE:
	case MOVE_JOINED: {
		float r = cm(t.targetRadiusCm);
		bool all = true;
		for (auto & tg : targets) {
			bool on = false;
			if (step == MOVE) {
				for (auto & tk : tokens)
					if (glm::distance(tk.pos, tg.pos) < r) on = true;
			} else {
				on = pair && glm::distance(pair->center, tg.pos) < r;
			}
			// Se llena mientras está ocupado y se vacía (más rápido) al dejarlo.
			tg.hold = on ? std::min(t.holdSec, tg.hold + dt) : std::max(0.0f, tg.hold - dt * 2);
			if (tg.hold < t.holdSec) all = false;
		}
		if (all) {
			completeStep();
			return;
		}
		break;
	}
	case JOIN:
		ok = pair != nullptr;
		break;
	case SEPARATE:
		ok = pair == nullptr && tokens.size() >= 2;
		break;
	case EXPLORE: {
		updateTrails(tracker);
		for (int i = 0; i < 2; ++i) {
			readyCovered[i] = false;
			for (auto & tk : tokens)
				if (tk.visible && readyRects[i].inside(tk.pos.x, tk.pos.y)) readyCovered[i] = true;
		}
		readyHold = readyCovered[0] && readyCovered[1] ? readyHold + dt : 0;
		if (readyHold >= t.readySec) completeStep();
		return;
	}
	case DEMO_ANCLA:
	case PRACTICE_ANCLA:
	case DEMO_ENSAMBLAJE:
	case DEMO_RESONANCIA:
	case DEMO_MAREA:
	case PRACTICE_ENSAMBLAJE:
	case PRACTICE_RESONANCIA:
	case PRACTICE_MAREA: {
		// Sin tiempo: avanzan al tocar "Siguiente" con un dedo (o clic, o flecha derecha).
		if (isPractice(step)) {
			// Una sola ronda: al terminar (figura armada, ronda de Resonancia o de Marea acabada)
			// queda su resultado en pantalla y se espera el toque en el botón; no se repite.
			Minigame * g = practiceGame();
			if (!practiceDone) {
				g->update(dt, tracker);
				if (g->isFinished()) practiceDone = true;
			}
		}
		if (step == PRACTICE_ANCLA && anchorTask < anchorTaskCount) {
			// Tareas en orden; cada una se cumple al sostenerla un momento. `tracker` ya excluye
			// los tokens sin ancla, así que un token "apagado" no aparece en él.
			int touched = (int)anchorsActive.size();
			bool pair = false;
			for (auto & g : tracker.getGroups())
				if (g.isJoined()) pair = true;
			bool ok = anchorTask == 0 ? touched >= 2 && tokens.size() >= 2 // ambas anclas y ambos tokens
				: anchorTask == 1     ? touched == 1 // una persona suelta su ancla
				: anchorTask == 2     ? touched >= 2 && tokens.size() >= 2 // la vuelve a tocar
									  : pair; // unidos (solo cuenta con las dos anclas)
			anchorHold = ok ? anchorHold + dt : 0;
			if (anchorHold >= (anchorTask == 1 ? 0.5f : t.holdSec)) {
				static const char * names[] = { "Tocar ambas anclas", "Soltar un ancla", "Volver a tocarla", "Unirse con ambas anclas" };
				event("anchor_task", names[anchorTask]);
				anchorTask++;
				anchorHold = 0;
				fingerAwaySec = 0;
				nextShownSec = 0;
			}
			nextRequested = false;
			return; // el botón aparece al terminar la lista
		}
		nextShownSec += dt;
		// El botón recién aparecido no responde durante nextCooldownSec (está en el mismo lugar
		// que el anterior), y un toque solo cuenta si el dedo estuvo fuera al menos tapGapSec.
		bool fingerIn = false;
		for (auto & f : tracker.getFingers())
			if (nextRect.inside(f.x, f.y)) fingerIn = true;
		bool armed = nextShownSec >= t.nextCooldownSec;
		bool tapped = fingerIn && armed && fingerAwaySec >= t.tapGapSec;
		fingerAwaySec = fingerIn ? 0 : fingerAwaySec + dt;
		if (!armed) nextRequested = false; // un clic durante la espera tampoco cuenta
		if (tapped || nextRequested) completeStep();
		return;
	}
	default:
		break;
	}

	hold = ok ? hold + dt : 0;
	if (hold >= t.holdSec) completeStep();
}

void Tutorial::updateTrails(const TokenTracker & tracker) {
	float now = ofGetElapsedTimef();
	float keep = settings().tutorial.trailSec;
	for (auto & tk : tracker.getTokens()) {
		int g = tracker.groupIndexOf(tk.uid);
		bool joined = g >= 0 && tracker.getGroups()[g].isJoined();
		trails[tk.uid].push_back({ tk.pos, now, joined });
	}
	for (auto it = trails.begin(); it != trails.end();) {
		auto & d = it->second;
		while (!d.empty() && now - d.front().at > keep)
			d.pop_front();
		it = d.empty() ? trails.erase(it) : std::next(it);
	}
}

void Tutorial::drawTrails() const {
	float now = ofGetElapsedTimef();
	float keep = std::max(0.1f, settings().tutorial.trailSec);
	ofPushStyle();
	ofSetLineWidth(6);
	for (auto & [uid, d] : trails) {
		for (size_t i = 1; i < d.size(); ++i) {
			float k = 1.0f - (now - d[i].at) / keep;
			ofSetColor(d[i].joined ? Ui::accentJoined : Ui::accent, 180 * k * k);
			ofDrawLine(d[i - 1].pos, d[i].pos);
		}
	}
	ofPopStyle();
}

std::string Tutorial::stepText(const TokenTracker & tracker) const {
	switch (step) {
	case PLACE:
		return tracker.gateEnabled() ? "Cada uno toque su ancla y ponga su token sobre la pantalla"
									 : "Cada uno ponga su token sobre la pantalla";
	case MOVE: return "Lleven cada uno su token a un círculo";
	case JOIN: return "Encajen los dos tokens para unirse";
	case MOVE_JOINED: return "Sin separarse, lleven los tokens unidos al círculo";
	case SEPARATE: return "Ahora sepárense";
	case EXPLORE: return "Exploren libremente: muévanse, únanse y sepárense";
	case DEMO_ANCLA: return "Modo ancla: cada token necesita que alguien toque su ancla";
	case PRACTICE_ANCLA: return anchorTask < anchorTaskCount ? anchorTaskText(anchorTask) : "¡Listo! Toquen «Siguiente» con un dedo";
	case DEMO_ENSAMBLAJE:
	case DEMO_RESONANCIA:
	case DEMO_MAREA: return TutorialDemo::title(gameOf(step));
	default: return "";
	}
}

void Tutorial::drawTarget(const Target & tg, const ofColor & color, float holdSec) const {
	float r = cm(settings().tutorial.targetRadiusCm);
	float k = holdSec > 0 ? tg.hold / holdSec : 0;
	ofPushStyle();
	ofFill();
	ofSetColor(color, 40 + 80 * k);
	ofDrawCircle(tg.pos, r);
	ofSetColor(Ui::neutral, 120);
	Ui::ring(tg.pos, r, 1.0f, 3);
	ofSetColor(color);
	Ui::ring(tg.pos, r, k, 8);
	ofPopStyle();
}

void Tutorial::draw(const TokenTracker & tracker) {
	if (finished) return;
	auto & t = settings().tutorial;
	float cx = ofGetWidth() * 0.5f;
	float now = ofGetElapsedTimef();

	if (step == EXPLORE) drawTrails();

	// Práctica: se ve el juego real, con un rótulo abajo
	if (isPractice(step)) {
		ofPushStyle();
		if (practiceDone) {
			// Terminada: su resultado y la invitación a seguir
			ofSetColor(Ui::accentJoined);
			{
				Ui::LargeText big;
				Ui::text("Práctica terminada", cx, cm(4.0f), 1);
			}
			practiceGame()->drawResults();
			drawTokens(tracker);
		} else {
			practiceGame()->draw(tracker);
		}
		Ui::LargeText big; // los rótulos del tutorial; el juego de práctica usa su propio tamaño
		ofSetColor(Ui::neutral);
		Ui::text(practiceDone ? "Cuando estén listos, toquen «" + nextLabel() + "» con un dedo"
							  : "Práctica · " + TutorialDemo::title(gameOf(step)) + " · no cuenta para el juego",
			cx, nextRect.y - cm(0.8f), 0);
		for (auto & tk : tracker.getTokens()) {
			if (tracker.isActive(tk)) continue;
			ofSetColor(Ui::accent);
			Ui::text("Toca tu ancla", tk.pos.x, tk.pos.y - cm(2.0f), 0);
		}
		ofPopStyle();
		drawNextButton();
		return;
	}

	// Encabezado: avance (puntos) y la instrucción del paso
	Ui::LargeText big;
	ofPushStyle();
	int total = DONE; // un punto por paso: guiados, exploración, y ejemplo + práctica de cada juego
	float dotGap = cm(1.0f);
	for (int i = 0; i < total; ++i) {
		glm::vec2 p(cx + (i - (total - 1) * 0.5f) * dotGap, cm(1.2f));
		ofSetColor(i < step ? Ui::accentJoined : i == step ? ofColor(255) : Ui::neutral);
		ofDrawCircle(p, i == step ? cm(0.22f) : cm(0.15f));
	}
	ofSetColor(Ui::neutral);
	std::string counter = step == EXPLORE ? "Exploración libre"
		: step == DEMO_ANCLA || step == PRACTICE_ANCLA ? std::string("Antes de jugar · modo ancla")
		: isDemo(step)                     ? "Así se juega · juego " + ofToString((int)gameOf(step) + 1) + " de " + ofToString(demoSteps)
										   : "Paso " + ofToString(step + 1) + " de " + ofToString(guidedSteps);
	Ui::text(counter, cx, cm(2.1f), 0);
	ofSetColor(255);
	Ui::text(stepText(tracker), cx, cm(3.3f), 1);

	// Ayudas según lo que falte
	std::string hint;
	auto & tokens = tracker.forGames().getTokens();
	bool joined = false;
	for (auto & g : tracker.forGames().getGroups())
		if (g.isJoined()) joined = true;
	if (step == PLACE && tokens.size() == 1) hint = "Falta un token";
	if (step == MOVE_JOINED && !joined) hint = "Primero vuelvan a unirse";
	if (isDemo(step)) hint = "Así se juega separados y unidos. Cuando terminen de mirar, toquen «Practicar» con un dedo";
	if (step == DEMO_ANCLA) hint = "Miren qué pasa con el ancla tocada y suelta. Luego toquen «Practicar» con un dedo";
	if (step == PRACTICE_ANCLA && anchorTask < anchorTaskCount) hint = "A: ancla abajo a la izquierda · B: ancla abajo a la derecha";
	if (step == EXPLORE) {
		if (readyCovered[0] != readyCovered[1])
			hint = "Esperando a la otra persona";
		else
			hint = "Cuando estén listos, cada uno deje su token sobre «Listo»";
	}
	if (!hint.empty()) {
		ofSetColor(Ui::neutral);
		Ui::text(hint, cx, cm(4.5f), 0);
	}

	// Token puesto pero sin su ancla tocada (modo ancla): aviso junto al token.
	for (auto & tk : tracker.getTokens()) {
		if (tracker.isActive(tk)) continue;
		ofSetColor(Ui::accent);
		Ui::text("Toca tu ancla", tk.pos.x, tk.pos.y - cm(2.0f), 0);
	}

	// Elementos del paso
	if (step == MOVE)
		for (auto & tg : targets)
			drawTarget(tg, Ui::accent, t.holdSec);
	if (step == MOVE_JOINED)
		for (auto & tg : targets)
			drawTarget(tg, Ui::accentJoined, t.holdSec);
	if ((step == PLACE || step == JOIN || step == SEPARATE) && hold > 0) {
		// La condición se cumple: anillo que se completa al centro
		ofSetColor(Ui::accentJoined);
		Ui::ring(glm::vec2(cx, ofGetHeight() * 0.5f), cm(1.2f), hold / t.holdSec, 8);
	}
	if (step == EXPLORE) {
		for (int i = 0; i < 2; ++i) {
			auto & r = readyRects[i];
			ofNoFill();
			ofSetLineWidth(readyCovered[i] ? 4 : 2);
			ofSetColor(readyCovered[i] ? Ui::accentJoined : Ui::neutral);
			ofDrawRectRounded(r, 12);
			ofSetColor(255);
			Ui::text("Listo", r.getCenter().x, r.getCenter().y, 1);
			if (readyHold > 0) {
				ofSetColor(Ui::accentJoined);
				Ui::ring(glm::vec2(r.getCenter().x, r.getTop() - cm(0.9f)), cm(0.5f), readyHold / t.readySec, 4);
			}
		}
	}

	// Ejemplos animados: dos paneles lado a lado, separados (izquierda) y unidos (derecha)
	if (isDemo(step)) {
		float w = ofGetWidth() * 0.42f, gap = ofGetWidth() * 0.04f;
		float top = cm(5.5f), h = cm(15.5f);
		auto game = gameOf(step);
		TutorialDemo::drawPanel(game, false, ofRectangle(cx - gap * 0.5f - w, top, w, h), stepTime);
		TutorialDemo::drawPanel(game, true, ofRectangle(cx + gap * 0.5f, top, w, h), stepTime);
	}

	if (step == PRACTICE_ANCLA) drawAnchorPractice(tracker);
	if (hasNextButton()) drawNextButton();

	// Destello al completar un paso
	float k = (now - completedAt) / 1.0f;
	if (k >= 0 && k < 1) {
		ofSetColor(120, 230, 140, 255 * (1 - k * k));
		Ui::text("¡Bien!", cx, ofGetHeight() * 0.5f - cm(1.5f) * k, 2);
	}
	ofPopStyle();

	drawTokens(tracker);
}

std::string Tutorial::anchorTaskText(int i) {
	switch (i) {
	case 0: return "Cada uno toque su ancla y ponga su token sobre la pantalla";
	case 1: return "Ahora una persona suelte su ancla: su token se apaga";
	case 2: return "Vuelva a tocarla: el token se enciende";
	default: return "Con las dos anclas tocadas, encajen los tokens";
	}
}

// Práctica del modo ancla: lista de tareas al centro y las anclas resaltadas.
void Tutorial::drawAnchorPractice(const TokenTracker & tracker) const {
	float cx = ofGetWidth() * 0.5f;
	float t = ofGetElapsedTimef();
	ofPushStyle();
	// Lista de tareas: hecha (verde), actual (blanca, con su avance), pendiente (gris)
	float y0 = ofGetHeight() * 0.36f, dy = cm(1.6f), x = cx - cm(11.0f);
	for (int i = 0; i < anchorTaskCount; ++i) {
		glm::vec2 dot(x, y0 + i * dy);
		bool done = i < anchorTask, current = i == anchorTask;
		ofColor c = done ? Ui::accentJoined : current ? ofColor(255) : Ui::neutral;
		ofSetColor(c);
		if (done) {
			ofFill();
			ofDrawCircle(dot, cm(0.35f));
		} else {
			ofNoFill();
			ofSetLineWidth(2);
			ofDrawCircle(dot, cm(0.35f));
			ofFill();
			if (current && anchorHold > 0) {
				float need = i == 1 ? 0.5f : settings().tutorial.holdSec;
				Ui::ring(dot, cm(0.35f), anchorHold / need, 4);
			}
		}
		std::string s = anchorTaskText(i);
		float w = Ui::textWidth(s, 0);
		Ui::text(s, x + cm(0.9f) + w * 0.5f, dot.y, 0);
	}
	// Anclas resaltadas, con su nombre
	if (anchorsOn) {
		for (auto & z : Anchors::layout()) {
			float pulse = 0.5f + 0.5f * sin(t * 3.0f);
			bool on = anchorsActive.count(z.label) > 0;
			ofNoFill();
			ofSetLineWidth(3);
			ofSetColor(on ? Ui::accentJoined : Ui::accent, 120 + 120 * pulse);
			ofDrawCircle(z.center, z.radius + cm(0.8f) + cm(0.4f) * pulse);
			ofFill();
			ofSetColor(on ? Ui::accentJoined : Ui::accent);
			Ui::text(std::string("Ancla ") + z.label + (on ? " · tocada" : " · suelta"), z.center.x,
				z.center.y - z.radius - cm(2.0f), 0);
		}
	}
	ofPopStyle();
}

void Tutorial::drawNextButton() const {
	Ui::LargeText big;
	ofPushStyle();
	// Mientras no responde (recién aparecido), se ve atenuado y sin pulso.
	float cool = std::max(0.01f, settings().tutorial.nextCooldownSec);
	float on = ofClamp(nextShownSec / cool, 0, 1);
	float a = 0.3f + 0.7f * on * on;
	float pulse = on >= 1 ? 0.5f + 0.5f * sin(ofGetElapsedTimef() * 3.0f) : 0.0f;
	ofFill();
	ofSetColor(Ui::accent, (30 + 30 * pulse) * a);
	ofDrawRectRounded(nextRect, 12);
	ofNoFill();
	ofSetLineWidth(3);
	ofSetColor(Ui::accent, 255 * a);
	ofDrawRectRounded(nextRect, 12);
	// Texto y una flecha dibujada a la derecha
	float tw = Ui::textWidth(nextLabel(), 1);
	glm::vec2 c = nextRect.getCenter();
	ofSetColor(255, 255 * a);
	Ui::text(nextLabel(), c.x - cm(0.4f), c.y, 1);
	ofFill();
	float ax = c.x - cm(0.4f) + tw * 0.5f + cm(0.5f);
	ofDrawTriangle(ax, c.y - cm(0.35f), ax, c.y + cm(0.35f), ax + cm(0.45f), c.y);
	ofPopStyle();
}

void Tutorial::drawResults() {
	Ui::LargeText big;
	float cx = ofGetWidth() * 0.5f;
	float y = ofGetHeight() * 0.25f;
	ofSetColor(255);
	Ui::text("¡Listos para jugar!", cx, y, 2);
	// Tiempos de cada paso en dos columnas (son 12)
	size_t half = (durations.size() + 1) / 2;
	for (size_t i = 0; i < durations.size(); ++i) {
		auto & [name, sec] = durations[i];
		std::string value = sec < 0 ? "saltado" : num(std::round(sec * 10) / 10) + " s";
		float x = cx + (i < half ? -1.0f : 1.0f) * cm(9.0f);
		ofSetColor(Ui::neutral);
		Ui::text(name + "   " + value, x, y + cm(2.5f) + (i % half) * cm(1.3f), 0);
	}
}

std::vector<std::string> Tutorial::instructions() const {
	auto & t = settings().tutorial;
	return {
		"OBJETIVO: conocer el token antes de los juegos. No hay puntaje.",
		"",
		"Pasos guiados (cada uno se cumple " + num(t.holdSec) + " s seguidos y avanza solo):",
		"  1. Poner los dos tokens (con su ancla tocada si el modo ancla esta encendido).",
		"  2. Llevar cada token a un circulo.",
		"  3. Encajar los tokens (unirse).",
		"  4. Llevar los tokens unidos a un circulo.",
		"  5. Separarse.",
		"Exploracion libre: estela de cada token (amarilla sola, verde unidos).",
		"La exploracion termina cuando cada uno deja su token sobre \"Listo\" a la vez (" + num(t.readySec) + " s).",
		"Modo ancla (lo enciende si estaba apagado): ejemplo ancla tocada / suelta y practica",
		"  guiada: tocar ambas anclas, soltar una, volver a tocarla, unirse con ambas tocadas.",
		"Por cada juego: ejemplo animado en bucle, separados (izquierda, amarillo) y unidos",
		"  (derecha, verde); luego una practica con el juego real que no cuenta (figuras de",
		"  una figura de Ensamblaje, una ronda de Resonancia, una ronda de " + num(t.practiceMareaSec) + " s de Marea).",
		"Todo avanza al tocar el boton de abajo con un dedo (o un clic): los ejemplos con \"Practicar\";",
		"  cada practica dura una ronda, muestra su resultado y espera \"Siguiente juego\" / \"Terminar\".",
		"",
		"Investigador: flecha derecha salta el paso actual (queda en el registro).",
	};
}
