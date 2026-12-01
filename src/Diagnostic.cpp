#include "Diagnostic.h"
#include "Settings.h"
#include "Ui.h"

static const float kHistorySec = 5.0f; // ventana para el mínimo y máximo de contactos
static const float kBriefSec = 0.5f; // un contacto que dura menos que esto cuenta como breve (parpadeo)
static const size_t kMaxEvents = 16;

// Número con un decimal y coma decimal (la fuente bitmap no tiene tildes, pero sí coma).
static std::string dec(float v) {
	std::string s = ofToString(v, 1);
	std::replace(s.begin(), s.end(), '.', ',');
	return s;
}
static float toMm(float px) {
	return px / (settings().pxPerCm / 10.0f);
}

// Calibración: lados de un trío en mm (ordenados) y su error contra cada token de tokenSidesMm.
using Sides = std::array<float, 3>;
static Sides sidesMm(const glm::vec2 & a, const glm::vec2 & b, const glm::vec2 & c) {
	Sides s { toMm(glm::distance(a, b)), toMm(glm::distance(b, c)), toMm(glm::distance(c, a)) };
	std::sort(s.begin(), s.end());
	return s;
}
static float sqErr(const Sides & s, std::vector<float> t) {
	std::sort(t.begin(), t.end());
	float e = 0;
	for (int i = 0; i < 3; ++i)
		e += (s[i] - t[i]) * (s[i] - t[i]);
	return e;
}
static std::string sidesText(const Sides & s) {
	return dec(s[0]) + " / " + dec(s[1]) + " / " + dec(s[2]) + " mm";
}
// "A 0,4 mm | B 6,1 mm": error medio por lado contra cada token (el menor es al que más se parece).
static std::string matchText(const Sides & s) {
	std::string out;
	std::string best;
	float bestErr = FLT_MAX;
	for (auto & [label, t] : settings().tokenSidesMm) {
		if (t.size() != 3) continue;
		float e = std::sqrt(sqErr(s, t) / 3.0f);
		out += (out.empty() ? "" : " | ") + label + " " + dec(e) + " mm";
		if (e < bestErr) bestErr = e, best = label;
	}
	return best.empty() ? "" : "se parece a " + best + "  (" + out + ")";
}

void Diagnostic::setup() {
	ofAddListener(Events::token(), this, &Diagnostic::onToken);
	resetCounters();
}

void Diagnostic::exit() {
	ofRemoveListener(Events::token(), this, &Diagnostic::onToken);
}

void Diagnostic::resetCounters() {
	t0 = ofGetElapsedTimef();
	appearances = disappearances = briefContacts = 0;
	countHistory.clear();
	events.clear();
	for (auto & c : contacts)
		c.since = 0;
	log("contadores reiniciados");
}

void Diagnostic::log(const std::string & line) {
	events.push_front("[" + dec(now()) + " s] " + line);
	while (events.size() > kMaxEvents)
		events.pop_back();
}

void Diagnostic::onToken(TokenEventArgs & e) {
	if (!active) return;
	std::string a = e.labelA + " #" + ofToString(e.uidA);
	std::string b = e.labelB + " #" + ofToString(e.uidB);
	switch (e.type) {
	case TokenEventArgs::ADDED: log("TOKEN " + a + " aparece"); break;
	case TokenEventArgs::REMOVED: log("TOKEN " + a + " desaparece"); break;
	case TokenEventArgs::JOINED: log("UNION " + a + " + " + b); break;
	case TokenEventArgs::SEPARATED: log("SEPARACION " + a + " / " + b); break;
	case TokenEventArgs::ANCHOR_TOUCHED: log("ANCLA " + e.labelA + " tocada"); break;
	case TokenEventArgs::ANCHOR_RELEASED: log("ANCLA " + e.labelA + " soltada"); break;
	case TokenEventArgs::ANCHOR_MODE_ON: log("MODO ANCLA encendido"); break;
	case TokenEventArgs::ANCHOR_MODE_OFF: log("MODO ANCLA apagado"); break;
	}
}

void Diagnostic::update(const std::vector<ofVec2f> & pts) {
	if (!active) return;
	float t = now();

	// Numeración estable: cada contacto conserva su número mientras exista (vecino más cercano).
	float maxJump = settings().cm(1.5f);
	std::vector<bool> used(pts.size(), false);
	std::vector<Contact> next;
	for (auto & c : contacts) {
		int best = -1;
		float bestDist = maxJump;
		for (int i = 0; i < (int)pts.size(); ++i) {
			float d = glm::distance(c.pos, glm::vec2(pts[i].x, pts[i].y));
			if (!used[i] && d < bestDist) bestDist = d, best = i;
		}
		if (best >= 0) {
			used[best] = true;
			next.push_back({ c.id, glm::vec2(pts[best].x, pts[best].y), c.since });
		} else {
			float lasted = t - c.since;
			disappearances++;
			if (lasted < kBriefSec) briefContacts++;
			log("contacto #" + ofToString(c.id) + " desaparece (duro " + dec(lasted) + " s)");
		}
	}
	for (int i = 0; i < (int)pts.size(); ++i) {
		if (used[i]) continue;
		next.push_back({ nextId, glm::vec2(pts[i].x, pts[i].y), t });
		appearances++;
		log("contacto #" + ofToString(nextId) + " aparece");
		nextId++;
	}
	contacts = next;

	countHistory.push_back({ t, (int)contacts.size() });
	while (!countHistory.empty() && countHistory.front().first < t - kHistorySec)
		countHistory.pop_front();
}

void Diagnostic::draw(const TokenTracker & tracker, const Anchors & anchors) const {
	if (!active) return;
	float pxPerCm = settings().pxPerCm;
	ofPushStyle();

	// Grilla de 1 cm como referencia
	ofSetLineWidth(1);
	ofSetColor(255, 255, 255, 18);
	for (float x = 0; x < ofGetWidth(); x += pxPerCm)
		ofDrawLine(x, 0, x, ofGetHeight());
	for (float y = 0; y < ofGetHeight(); y += pxPerCm)
		ofDrawLine(0, y, ofGetWidth(), y);

	anchors.draw(tracker);

	// Distancias entre contactos cercanos (los que podrían ser del mismo token)
	std::vector<std::tuple<float, int, int>> pairs;
	for (size_t i = 0; i < contacts.size(); ++i) {
		for (size_t j = i + 1; j < contacts.size(); ++j) {
			float d = glm::distance(contacts[i].pos, contacts[j].pos);
			pairs.push_back({ d, contacts[i].id, contacts[j].id });
			if (d > settings().clusterThresholdPx) continue;
			ofSetColor(120, 200, 255, 90);
			ofDrawLine(contacts[i].pos, contacts[j].pos);
		}
	}
	std::sort(pairs.begin(), pairs.end());

	// Contactos: círculo del tamaño de una almohadilla (Ø5 mm), número y posición en mm
	for (auto & c : contacts) {
		ofNoFill();
		ofSetLineWidth(2);
		ofSetColor(255, 220, 80);
		ofDrawCircle(c.pos, settings().cm(0.25f));
		ofFill();
		ofDrawCircle(c.pos, 3);
		ofSetColor(255);
		ofDrawBitmapString("#" + ofToString(c.id), c.pos.x + 10, c.pos.y - 8);
	}

	// Qué reconoce el sistema, junto a cada token / par
	for (auto & g : tracker.getGroups()) {
		if (g.isJoined()) {
			ofNoFill();
			ofSetLineWidth(3);
			ofSetColor(90, 230, 200);
			ofDrawCircle(g.center, settings().cm(3.0f));
			ofDrawBitmapStringHighlight("PAR ENCAJADO", g.center.x - 48, g.center.y - settings().cm(3.3f), ofColor(0, 90, 70), ofColor(255));
		}
	}
	for (auto & t : tracker.getTokens()) {
		std::string label = t.label + (t.label == "B" && t.rawLetter != 'B' ? " (leido como " + std::string(1, t.rawLetter) + ")" : "");
		ofColor bg = t.visible ? ofColor(150, 90, 0) : ofColor(80);
		// A la izquierda (A) o a la derecha (B) del token, para no tapar sus contactos
		float dx = t.label == "A" ? -settings().cm(4.5f) : settings().cm(3.2f);
		ofDrawBitmapStringHighlight(label, t.pos.x + dx, t.pos.y + 4, bg, ofColor(255));
	}

	// Panel izquierdo
	int minC = INT_MAX, maxC = 0;
	for (auto & h : countHistory)
		minC = std::min(minC, h.second), maxC = std::max(maxC, h.second);
	if (countHistory.empty()) minC = 0;

	std::vector<std::string> left = {
		"MODO DIAGNOSTICO (P para salir, C reinicia contadores)",
		"",
		"Contactos ahora: " + ofToString(contacts.size()) + "   (min " + ofToString(minC) + " / max " + ofToString(maxC)
			+ " en los ultimos " + ofToString((int)kHistorySec) + " s)",
		"Apariciones: " + ofToString(appearances) + "   Desapariciones: " + ofToString(disappearances)
			+ "   Breves (<" + dec(kBriefSec) + " s): " + ofToString(briefContacts),
		"",
	};
	// Modo ancla: estado de cada ancla y toques excluidos (no entran a la lista de contactos)
	if (anchors.enabled()) {
		std::string st;
		for (auto & z : anchors.states())
			st += "   " + z.label + ": " + (z.active ? "TOCADA" : "libre") + " (" + ofToString(z.touches) + ")";
		left.push_back("Modo ancla ON (K apaga)" + st);
		left.push_back("Toques excluidos en anclas: " + ofToString(anchors.excludedCount()) + "   Contactos totales en pantalla: "
			+ ofToString(contacts.size() + anchors.excludedCount()));
		for (auto & w : anchors.warnings())
			left.push_back("  AVISO: " + w);
	} else {
		left.push_back("Modo ancla OFF (K enciende)");
	}
	left.push_back("");
	left.push_back("Reconocido:");
	if (tracker.getTokens().empty()) left.push_back("  (ningun token)");
	bool pair = false;
	for (auto & g : tracker.getGroups())
		if (g.isJoined()) pair = true;
	for (auto & t : tracker.getTokens()) {
		left.push_back("  " + t.label + " #" + ofToString(t.uid) + "  forma '" + std::string(1, t.rawLetter) + "'  "
			+ ofToString(t.points.size()) + " pts  (" + dec(toMm(t.pos.x)) + "; " + dec(toMm(t.pos.y)) + ") mm"
			+ (t.visible ? "" : "  [perdido " + ofToString(t.missingFrames) + " cuadros]")
			// Distinguir una falla de lectura de un ancla sin tocar
			+ (t.label != "A" && t.label != "B" ? "  NO RECONOCIDO"
					: !anchors.enabled()        ? ""
					: tracker.isActive(t)       ? "  activo"
												: "  SIN ANCLA"));
		if (t.points.size() == 3) {
			auto s = sidesMm(t.points[0], t.points[1], t.points[2]);
			left.push_back("      lados " + sidesText(s) + "   " + matchText(s));
		}
	}
	left.push_back("  Par encajado: " + std::string(pair ? "SI" : "no"));

	// Calibración del par: con 6 contactos, el mejor reparto en dos tríos (como decodePair) y
	// la distancia entre sus centros. Se muestra aunque el sistema no lo haya aceptado como par.
	auto & tmpl = settings().tokenSidesMm;
	if (contacts.size() == 6 && tmpl.size() == 2) {
		auto first = tmpl.begin(), second = std::next(tmpl.begin());
		float bestErr = FLT_MAX;
		std::vector<int> bestT0, bestT1; // tríos asignados al primer y segundo token
		for (int i = 1; i < 6; ++i) {
			for (int j = i + 1; j < 6; ++j) {
				std::vector<int> trio { 0, i, j }, rest;
				for (int k = 1; k < 6; ++k)
					if (k != i && k != j) rest.push_back(k);
				auto s1 = sidesMm(contacts[trio[0]].pos, contacts[trio[1]].pos, contacts[trio[2]].pos);
				auto s2 = sidesMm(contacts[rest[0]].pos, contacts[rest[1]].pos, contacts[rest[2]].pos);
				float e1 = sqErr(s1, first->second) + sqErr(s2, second->second);
				float e2 = sqErr(s2, first->second) + sqErr(s1, second->second);
				if (e1 < bestErr) bestErr = e1, bestT0 = trio, bestT1 = rest;
				if (e2 < bestErr) bestErr = e2, bestT0 = rest, bestT1 = trio;
			}
		}
		auto center = [&](const std::vector<int> & idx) {
			glm::vec2 c(0);
			for (int k : idx)
				c += contacts[k].pos;
			return c / 3.0f;
		};
		auto trioSides = [&](const std::vector<int> & idx) {
			return sidesMm(contacts[idx[0]].pos, contacts[idx[1]].pos, contacts[idx[2]].pos);
		};
		float rms = std::sqrt(bestErr / 6.0f);
		float dist = toMm(glm::distance(center(bestT0), center(bestT1)));
		auto & s = settings();
		left.push_back("");
		left.push_back("Calibracion del par (6 contactos):");
		left.push_back("  " + first->first + ": lados " + sidesText(trioSides(bestT0)) + "   " + second->first + ": lados "
			+ sidesText(trioSides(bestT1)));
		left.push_back("  Error del reparto: " + dec(rms) + " mm  (limite pairFitTolMm " + dec(s.pairFitTolMm) + ") -> "
			+ (rms <= s.pairFitTolMm ? "OK" : "NO reconoce los tokens"));
		left.push_back("  Distancia entre centros: " + dec(dist) + " mm  (esperada interlockedCentroidDistMm "
			+ dec(s.interlockedCentroidDistMm) + " +/- " + dec(s.interlockedTolMm) + ") -> "
			+ (std::fabs(dist - s.interlockedCentroidDistMm) < s.interlockedTolMm ? "encajados" : "NO encajados"));
		if (s.interlockedPadDistMm.size() == 3) {
			// Distancias del centro del primer token a las almohadillas del segundo (geometría del encaje)
			glm::vec2 c0 = center(bestT0);
			std::vector<float> d, expected = s.interlockedPadDistMm;
			for (int k : bestT1)
				d.push_back(toMm(glm::distance(c0, contacts[k].pos)));
			std::sort(d.begin(), d.end());
			std::sort(expected.begin(), expected.end());
			bool ok = true;
			for (int k = 0; k < 3; ++k)
				if (std::fabs(d[k] - expected[k]) > s.interlockedPadTolMm) ok = false;
			left.push_back("  Centro de " + first->first + " a almohadillas de " + second->first + ": " + dec(d[0]) + " / " + dec(d[1])
				+ " / " + dec(d[2]) + " mm  (esperadas " + dec(expected[0]) + " / " + dec(expected[1]) + " / " + dec(expected[2])
				+ " +/- " + dec(s.interlockedPadTolMm) + ") -> " + (ok ? "OK" : "NO coincide"));
		}
	}
	left.push_back("");
	left.push_back("Contactos (posicion desde la esquina superior izquierda):");
	if (contacts.empty()) left.push_back("  (ninguno)");
	for (auto & c : contacts)
		left.push_back("  #" + ofToString(c.id) + "  (" + dec(toMm(c.pos.x)) + "; " + dec(toMm(c.pos.y)) + ") mm   visible hace "
			+ dec(now() - c.since) + " s");
	left.push_back("");
	left.push_back("Distancias entre contactos (centro a centro):");
	if (pairs.empty()) left.push_back("  (menos de 2 contactos)");
	for (size_t i = 0; i < pairs.size() && i < 15; ++i) {
		auto & [d, a, b] = pairs[i];
		left.push_back("  #" + ofToString(a) + " - #" + ofToString(b) + "   " + dec(toMm(d)) + " mm   (borde a borde "
			+ dec(toMm(d) - 5.0f) + " mm)");
	}
	int y = 24;
	for (auto & l : left) {
		if (!l.empty()) ofDrawBitmapStringHighlight(l, 16, y, ofColor(0, 0, 0, 190), ofColor(255));
		y += 18;
	}

	// Panel derecho: eventos recientes
	size_t maxChars = 7;
	for (auto & e : events)
		maxChars = std::max(maxChars, e.size());
	float x = ofGetWidth() - 16 - maxChars * 8;
	y = 24;
	ofDrawBitmapStringHighlight("EVENTOS", x, y, ofColor(0, 0, 0, 190), Ui::accent);
	y += 22;
	for (auto & e : events) {
		ofDrawBitmapStringHighlight(e, x, y, ofColor(0, 0, 0, 190), ofColor(235));
		y += 18;
	}
	ofPopStyle();
}
