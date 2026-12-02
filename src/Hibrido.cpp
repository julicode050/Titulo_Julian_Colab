#include "Hibrido.h"
#include <random>

std::string Hibrido::kindTitle(Kind k) {
	switch (k) {
	case ENSAMBLAJE: return "Ensamblaje Progresivo";
	case RESONANCIA: return "Resonancia Dividida";
	default: return "Marea de Presión";
	}
}

std::string Hibrido::kindHint(Kind k) {
	switch (k) {
	case ENSAMBLAJE: return "Lleven cada pieza a su lugar y únanse para fijarla";
	case RESONANCIA: return "Activen los nodos; el nodo doble, solo unidos";
	default: return "Disuelvan los puntos antes de que revienten";
	}
}

Minigame * Hibrido::game(Kind k) {
	switch (k) {
	case ENSAMBLAJE: return &ensamblaje;
	case RESONANCIA: return &resonancia;
	default: return &marea;
	}
}

// Orden de las etapas. Con `order` en settings se usa tal cual; si no, se mezclan las cantidades
// pedidas de cada mecánica sin repetir la misma dos veces seguidas (si se puede).
void Hibrido::buildPlan() {
	auto & h = settings().hibrido;
	plan.clear();
	if (!h.order.empty()) {
		for (auto & id : h.order) {
			if (id == "ensamblaje") plan.push_back(ENSAMBLAJE);
			else if (id == "resonancia") plan.push_back(RESONANCIA);
			else if (id == "marea") plan.push_back(MAREA);
			else ofLogWarning("Hibrido") << "Etapa desconocida en hibrido.order: " << id;
		}
		return;
	}
	for (int i = 0; i < h.ensamblajeStages; ++i) plan.push_back(ENSAMBLAJE);
	for (int i = 0; i < h.resonanciaStages; ++i) plan.push_back(RESONANCIA);
	for (int i = 0; i < h.mareaStages; ++i) plan.push_back(MAREA);

	std::mt19937 rng(h.seed >= 0 ? (unsigned)h.seed : std::random_device {}());
	auto repeats = [this] {
		for (size_t i = 1; i < plan.size(); ++i)
			if (plan[i] == plan[i - 1]) return true;
		return false;
	};
	for (int attempt = 0; attempt < 1000; ++attempt) {
		std::shuffle(plan.begin(), plan.end(), rng);
		if (!repeats()) break;
	}
}

void Hibrido::start() {
	buildPlan();
	stage = 0;
	finished = false;
	inTransition = true;
	transitionTime = 0;
	showLast = false;
	played[0] = played[1] = played[2] = 0;
	points = 0;
	resonanciaPoints = mareaPoints = 0;
	figureTimes.clear();
	singlesDone = singlesTotal = doublesDone = doublesTotal = 0;
	dissolved = dissolvedJoined = burst = 0;
	resetScoreDisplay();

	std::string order;
	for (auto k : plan)
		order += std::string(order.empty() ? "" : ",") + (k == ENSAMBLAJE ? "E" : k == RESONANCIA ? "R" : "M");
	event("game_start", "etapas=" + order);
	if (plan.empty()) {
		finished = true;
		event("game_end", "sin etapas");
	}
}

void Hibrido::startStage() {
	auto & h = settings().hibrido;
	Kind k = plan[stage];
	int n = played[k]++;
	game(k)->setScoreOffset(points);
	if (k == ENSAMBLAJE) {
		int cycle = h.ensamblajeCycles.empty() ? n : h.ensamblajeCycles[n % h.ensamblajeCycles.size()];
		ensamblaje.startStage(cycle);
	} else if (k == RESONANCIA) {
		resonancia.startStage(n);
	} else {
		marea.startStage(h.mareaStageSec, n);
	}
	inTransition = false;
}

// Suma los resultados de la etapa que terminó a los totales del modo.
void Hibrido::finishStage() {
	Kind k = plan[stage];
	float before = points;
	if (k == ENSAMBLAJE) {
		for (float t : ensamblaje.figureTimes())
			figureTimes.push_back(t);
	} else if (k == RESONANCIA) {
		points += resonancia.score();
		resonanciaPoints += resonancia.score();
		singlesDone += resonancia.singlesDone();
		singlesTotal += resonancia.singlesTotal();
		doublesDone += resonancia.doublesDone();
		doublesTotal += resonancia.doublesTotal();
	} else {
		points += marea.currentScore();
		mareaPoints += marea.currentScore();
		dissolved += marea.dissolvedCount();
		dissolvedJoined += marea.dissolvedJoined();
		burst += marea.burstTotal();
	}
	lastStagePoints = points - before;
	showLast = k != ENSAMBLAJE;

	if (++stage >= (int)plan.size()) {
		finished = true;
		event("game_end", "puntos=" + ofToString(points) + " figuras=" + ofToString(figureTimes.size()));
		return;
	}
	inTransition = true;
	transitionTime = 0;
}

void Hibrido::update(float dt, const TokenTracker & tracker) {
	if (finished) return;
	if (inTransition) {
		transitionTime += dt;
		if (transitionTime >= settings().hibrido.transitionSec) startStage();
		return;
	}
	Minigame * g = game(plan[stage]);
	g->update(dt, tracker);
	if (g->isFinished()) finishStage();
}

void Hibrido::draw(const TokenTracker & tracker) {
	if (finished) return;
	float cx = ofGetWidth() * 0.5f, cy = ofGetHeight() * 0.5f;
	std::string counter = "Etapa " + ofToString(stage + 1) + " de " + ofToString(plan.size());

	if (!inTransition) {
		game(plan[stage])->draw(tracker);
		ofPushStyle();
		ofSetColor(Ui::neutral);
		Ui::text(counter, cx, ofGetHeight() - cm(1.0f), 0);
		ofPopStyle();
		return;
	}

	// Pantalla entre etapas: qué viene, una línea de ayuda y una cuenta regresiva.
	float total = std::max(0.1f, settings().hibrido.transitionSec);
	Kind next = plan[stage];
	ofPushStyle();
	// Avance: un punto por etapa, del color de su mecánica
	float gap = cm(1.0f);
	for (int i = 0; i < (int)plan.size(); ++i) {
		glm::vec2 p(cx + (i - (plan.size() - 1) * 0.5f) * gap, cy - cm(6.0f));
		ofColor c = plan[i] == ENSAMBLAJE ? ofColor(255) : plan[i] == RESONANCIA ? Ui::accent : Ui::accentJoined;
		ofSetColor(c, i < stage ? 90 : 255);
		if (i == stage) {
			ofNoFill();
			ofSetLineWidth(2);
			ofDrawCircle(p, cm(0.35f));
			ofFill();
		}
		ofDrawCircle(p, cm(0.18f));
	}
	ofSetColor(Ui::neutral);
	Ui::text(counter, cx, cy - cm(4.5f), 0);
	ofSetColor(255);
	Ui::text(kindTitle(next), cx, cy - cm(1.5f), 2);
	ofSetColor(Ui::neutral);
	Ui::text(kindHint(next), cx, cy + cm(0.8f), 1);
	ofSetColor(Ui::accent);
	Ui::ring(glm::vec2(cx, cy + cm(3.6f)), cm(0.8f), 1.0f - transitionTime / total, 6);
	if (showLast) {
		ofSetColor(lastStagePoints >= 0 ? ofColor(120, 230, 140) : ofColor(235, 80, 80));
		Ui::text("Etapa anterior " + std::string(lastStagePoints >= 0 ? "+" : "") + num(lastStagePoints), cx, cy + cm(6.0f), 1);
	}
	ofPopStyle();
	if (points != 0 || stage > 0) drawScore(points);
	drawTokens(tracker);
}

// Resumen final: una columna por juego, con lo que hizo la pareja en sus etapas.
void Hibrido::drawResults() {
	float cx = ofGetWidth() * 0.5f;
	float top = ofGetHeight() * 0.12f;
	auto mmss = [](float sec) {
		int t = (int)sec;
		return ofToString(t / 60) + ":" + ofToString(t % 60, 2, '0');
	};
	ofPushStyle();
	ofSetColor(255);
	Ui::text("Resumen del modo híbrido", cx, top, 2);
	ofSetColor(Ui::neutral);
	Ui::text("Puntaje total (Resonancia + Marea)   " + num(points), cx, top + cm(2.2f), 1);

	struct Column {
		std::string title;
		ofColor color;
		std::string big; // dato principal
		std::vector<std::string> lines;
	};
	float figTotal = 0;
	for (float t : figureTimes)
		figTotal += t;
	Column ens { "Ensamblaje Progresivo", ofColor(255), ofToString(figureTimes.size()) + " figuras", {} };
	for (size_t i = 0; i < figureTimes.size(); ++i)
		ens.lines.push_back("Figura " + ofToString(i + 1) + "   " + mmss(figureTimes[i]));
	ens.lines.push_back("Total   " + mmss(figTotal));
	Column res { "Resonancia Dividida", Ui::accent, num(resonanciaPoints) + " pts",
		{ "Nodos simples   " + ofToString(singlesDone) + " de " + ofToString(singlesTotal),
			"Nodos dobles   " + ofToString(doublesDone) + " de " + ofToString(doublesTotal) } };
	Column mar { "Marea de Presión", Ui::accentJoined, num(mareaPoints) + " pts",
		{ "Disueltos   " + ofToString(dissolved), "  unidos   " + ofToString(dissolvedJoined),
			"  con un token   " + ofToString(dissolved - dissolvedJoined), "Reventados   " + ofToString(burst) } };
	Column cols[3] = { ens, res, mar };

	float w = ofGetWidth() * 0.28f, gap = ofGetWidth() * 0.03f;
	float x0 = cx - 1.5f * w - gap, y = top + cm(4.0f), h = ofGetHeight() * 0.42f; // por encima de las anclas
	for (int k = 0; k < 3; ++k) {
		ofRectangle r(x0 + k * (w + gap), y, w, h);
		auto & col = cols[k];
		ofNoFill();
		ofSetLineWidth(2);
		ofSetColor(col.color, 140);
		ofDrawRectRounded(r, 16);
		ofFill();
		ofSetColor(col.color);
		Ui::text(col.title, r.getCenter().x, r.y + cm(1.3f), 1);
		ofSetColor(255);
		Ui::text(col.big, r.getCenter().x, r.y + cm(3.6f), 2);
		ofSetColor(Ui::neutral);
		for (size_t i = 0; i < col.lines.size(); ++i)
			Ui::text(col.lines[i], r.getCenter().x, r.y + cm(6.0f) + i * cm(1.1f), 0);
	}
	ofPopStyle();
}

std::vector<std::string> Hibrido::instructions() const {
	auto & h = settings().hibrido;
	std::vector<std::string> lines = {
		"OBJETIVO: un solo juego por etapas que mezcla los tres minijuegos.",
		"",
		"- Etapas en orden al azar (semilla " + ofToString(h.seed) + "), sin repetir la misma mecanica seguida:",
		"  " + ofToString(h.ensamblajeStages) + " figuras de Ensamblaje, " + ofToString(h.resonanciaStages)
			+ " rondas de Resonancia (" + num(settings().resonancia.cycleSec) + " s) y " + ofToString(h.mareaStages)
			+ " rondas de Marea (" + num(h.mareaStageSec) + " s).",
		"- Entre etapas, " + num(h.transitionSec) + " s anunciando la siguiente.",
		"- El puntaje de Resonancia y Marea se acumula; Ensamblaje se mide en tiempo.",
	};
	if (!finished && !inTransition && stage < (int)plan.size()) {
		Kind k = plan[stage];
		const Minigame * g = k == ENSAMBLAJE ? (const Minigame *)&ensamblaje : k == RESONANCIA ? (const Minigame *)&resonancia : (const Minigame *)&marea;
		lines.push_back("");
		lines.push_back("ETAPA ACTUAL: " + ofToUpper(kindTitle(k)));
		for (auto & l : g->instructions())
			lines.push_back(l);
	}
	return lines;
}
