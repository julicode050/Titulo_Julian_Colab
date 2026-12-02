#include "TutorialDemo.h"
#include "Settings.h"
#include "Ui.h"

namespace TutorialDemo {

namespace {
	const ofColor kRed(235, 80, 80);
	const ofColor kGreen(120, 230, 140);

	float cm(float v) { return settings().cm(v); }
	float ease(float x) {
		x = ofClamp(x, 0, 1);
		return x * x * (3 - 2 * x);
	}
	std::string num(float v) {
		v = std::round(v * 10) / 10;
		std::string s = ofToString(v, v == std::floor(v) ? 0 : 1);
		std::replace(s.begin(), s.end(), '.', ',');
		return s;
	}

	// Recorrido por puntos clave (tiempo, posición en cm desde el centro del panel), con suavizado.
	struct Key {
		float t;
		glm::vec2 p;
	};
	glm::vec2 along(const std::vector<Key> & keys, float t) {
		if (t <= keys.front().t) return keys.front().p;
		for (size_t i = 1; i < keys.size(); ++i)
			if (t < keys[i].t) return glm::mix(keys[i - 1].p, keys[i].p, ease((t - keys[i - 1].t) / (keys[i].t - keys[i - 1].t)));
		return keys.back().p;
	}

	// Contexto de dibujo de un panel: convierte cm locales a px y aplica la opacidad del bucle.
	struct Panel {
		glm::vec2 c;
		float alpha = 1; // se desvanece al final de cada vuelta
		glm::vec2 at(glm::vec2 cmPos) const { return c + glm::vec2(cm(cmPos.x), cm(cmPos.y)); }
		void color(const ofColor & col, float a = 255) const { ofSetColor(col, a * alpha); }
	};

	// Token solo: disco amarillo con su letra.
	void token(const Panel & P, glm::vec2 p, const std::string & label) {
		glm::vec2 q = P.at(p);
		ofFill();
		P.color(Ui::accent);
		ofDrawCircle(q, cm(1.0f));
		P.color(Ui::background);
		Ui::text(label, q.x, q.y, 0);
	}
	// Par unido: los dos tokens juntos, en verde, con el anillo de unión.
	void pairTokens(const Panel & P, glm::vec2 p) {
		glm::vec2 q = P.at(p);
		ofFill();
		P.color(Ui::accentJoined);
		ofDrawCircle(q + glm::vec2(-cm(0.95f), 0), cm(0.9f));
		ofDrawCircle(q + glm::vec2(cm(0.95f), 0), cm(0.9f));
		P.color(Ui::background);
		Ui::text("A", q.x - cm(0.95f), q.y, 0);
		Ui::text("B", q.x + cm(0.95f), q.y, 0);
		ofNoFill();
		ofSetLineWidth(3);
		P.color(Ui::accentJoined);
		ofDrawCircle(q, cm(2.4f));
		ofFill();
	}
	// "+N" que sube y se desvanece desde el instante `at`.
	void popup(const Panel & P, glm::vec2 p, const std::string & s, float t, float at, const ofColor & col) {
		float k = (t - at) / 1.4f;
		if (k < 0 || k > 1) return;
		glm::vec2 q = P.at(p) - glm::vec2(0, cm(2.2f) * k);
		P.color(col, 255 * (1 - k * k));
		Ui::text(s, q.x, q.y, 1);
	}
	void caption(const Panel & P, const ofRectangle & r, const std::string & a, const std::string & b, const ofColor & col) {
		ofSetColor(col);
		Ui::text(a, r.getCenter().x, r.getBottom() - cm(2.2f), 1);
		ofSetColor(255);
		Ui::text(b, r.getCenter().x, r.getBottom() - cm(1.0f), 0);
	}

	// ---------------- Ensamblaje ----------------
	void drawEnsamblaje(const Panel & P, const ofRectangle & r, bool joined, float t) {
		// Figura: un cuadrado de 6 cm cortado en dos triángulos, cada uno con su lugar.
		std::vector<glm::vec2> tri1 = { { -3, -3.5f }, { 3, -3.5f }, { -3, 2.5f } };
		std::vector<glm::vec2> tri2 = { { 3, -3.5f }, { 3, 2.5f }, { -3, 2.5f } };
		auto centroid = [](const std::vector<glm::vec2> & v) { return (v[0] + v[1] + v[2]) / 3.0f; };
		glm::vec2 slot1 = centroid(tri1), slot2 = centroid(tri2);
		glm::vec2 start1(-8, -3), start2(8, 0.5f);
		auto poly = [&](const std::vector<glm::vec2> & tri, glm::vec2 slot, glm::vec2 pos, bool filled) {
			ofBeginShape();
			for (auto & v : tri)
				ofVertex(P.at(v - slot + pos));
			ofEndShape(true);
			(void)filled;
		};

		// Silueta y contornos de los lugares
		ofFill();
		P.color(Ui::neutral, 35);
		poly({ { -3, -3.5f }, { 3, -3.5f }, { 3, 2.5f } }, { 0, 0 }, { 0, 0 }, true);
		poly({ { -3, -3.5f }, { 3, 2.5f }, { -3, 2.5f } }, { 0, 0 }, { 0, 0 }, true);
		ofNoFill();
		ofSetLineWidth(1.5f);
		P.color(Ui::neutral, 160);
		poly(tri1, slot1, slot1, false);
		poly(tri2, slot2, slot2, false);

		if (!joined) {
			// Cada uno recoge una pieza y la lleva a su lugar. Separados no se fija; entonces se
			// unen ahí mismo y se fija, y después, todavía unidos, fijan la otra.
			const float tPick = 1.2f, tSlot = 3.2f, tWait = 4.4f, tJoin = 5.2f, tFix1 = 5.8f, tFix2 = 7.2f;
			std::vector<Key> a = { { 0, { -9, 4 } }, { tPick, start1 }, { tSlot, slot1 } };
			std::vector<Key> b = { { 0, { 9, -4 } }, { tPick, start2 }, { tSlot, slot2 }, { tWait, slot2 }, { tJoin, slot1 + glm::vec2(1.9f, 0) } };
			// Ya unidos, el par se desplaza del lugar 1 al lugar 2 (A sigue siendo quien lleva la pieza 1).
			std::vector<Key> pairPath = { { tFix1, slot1 + glm::vec2(0.95f, 0) }, { tFix2, slot2 + glm::vec2(-0.95f, 0) } };
			glm::vec2 pa = along(a, t), pb = along(b, t);
			bool joinedNow = t >= tJoin;
			glm::vec2 pc = joinedNow ? along(pairPath, t) : (pa + pb) * 0.5f;
			if (joinedNow) {
				pa = pc - glm::vec2(0.95f, 0);
				pb = pc + glm::vec2(0.95f, 0);
			}
			glm::vec2 p1 = t < tPick ? start1 : t < tFix1 ? pa : slot1;
			glm::vec2 p2 = t < tPick ? start2 : t < tFix2 ? pb : slot2;
			bool waiting = t > tSlot && t < tWait;
			float pulse = 0.5f + 0.5f * sin(t * 8.0f);
			auto pieceColor = [&](float fixedAt) {
				if (t >= fixedAt) {
					float f = ofClamp((t - fixedAt) / 0.6f, 0, 1);
					return Ui::accentJoined.getLerped(ofColor::white, (1 - f) * 0.7f);
				}
				if (t < tPick) return Ui::neutral;
				return waiting ? Ui::accent.getLerped(kRed, 0.4f * pulse) : Ui::accent;
			};
			ofFill();
			P.color(pieceColor(tFix1), 225);
			poly(tri1, slot1, p1, true);
			P.color(pieceColor(tFix2), 225);
			poly(tri2, slot2, p2, true);
			if (joinedNow) {
				pairTokens(P, pc);
			} else {
				token(P, pa, "A");
				token(P, pb, "B");
			}
			glm::vec2 q = P.at({ 0, 4.2f });
			if (waiting) {
				P.color(kRed, 200 + 55 * pulse);
				Ui::text("separados, no se fija", q.x, q.y, 0);
			} else if (t >= tWait && t < tFix2 + 1.0f) {
				P.color(Ui::accentJoined);
				Ui::text("se unen sobre su lugar: se fija", q.x, q.y, 0);
			}
			popup(P, slot1, "¡fijada!", t, tFix1, kGreen);
			popup(P, slot2, "¡fijada!", t, tFix2, kGreen);
			caption(P, r, "Separados: cada uno lleva una pieza", "para fijarla, se unen sobre su lugar", Ui::accent);
		} else {
			// Unidos llevan una pieza a la vez, y al llegar a su lugar se fija.
			std::vector<Key> k = { { 0, { -7, 4 } }, { 1.2f, start1 }, { 2.8f, slot1 }, { 4.4f, start2 }, { 6.0f, slot2 } };
			glm::vec2 pp = along(k, t);
			glm::vec2 p1 = t < 1.2f ? start1 : t < 2.8f ? pp : slot1;
			glm::vec2 p2 = t < 4.4f ? start2 : t < 6.0f ? pp : slot2;
			ofFill();
			auto pieceColor = [&](float fixedAt, float pickAt) {
				if (t >= fixedAt) {
					float f = ofClamp((t - fixedAt) / 0.6f, 0, 1);
					return Ui::accentJoined.getLerped(ofColor::white, (1 - f) * 0.7f);
				}
				return t >= pickAt ? Ui::accent : Ui::neutral;
			};
			P.color(pieceColor(2.8f, 1.2f), 230);
			poly(tri1, slot1, p1, true);
			P.color(pieceColor(6.0f, 4.4f), 230);
			poly(tri2, slot2, p2, true);
			// Figura completa: destello
			if (t > 6.0f) {
				float f = ofClamp((t - 6.0f) / 1.0f, 0, 1);
				ofNoFill();
				ofSetLineWidth(4);
				P.color(Ui::accentJoined, 255 * (1 - f));
				ofDrawCircle(P.at({ 0, -0.5f }), cm(4.5f) * (1 + f));
				ofFill();
			}
			pairTokens(P, pp);
			popup(P, slot1, "¡fijada!", t, 2.8f, kGreen);
			popup(P, slot2, "¡fijada!", t, 6.0f, kGreen);
			caption(P, r, "Unidos: llevan una pieza a la vez", "y se fija al llegar a su lugar", Ui::accentJoined);
		}
	}

	// ---------------- Resonancia ----------------
	void node(const Panel & P, glm::vec2 p, float fill, bool isDouble, bool done) {
		float r = cm(settings().resonancia.nodeRadiusCm);
		ofColor c = isDouble ? Ui::accentJoined : Ui::accent;
		glm::vec2 q = P.at(p);
		ofFill();
		P.color(c, done ? 230 : 60 + 140 * fill);
		ofDrawCircle(q, r * (done ? 1.0f : fill));
		ofNoFill();
		ofSetLineWidth(3);
		P.color(fill > 0 || done ? c : Ui::neutral);
		ofDrawCircle(q, r);
		if (isDouble) ofDrawCircle(q, r * 1.35f);
		ofFill();
		if (!done && fill > 0) {
			P.color(ofColor(255));
			Ui::ring(q, r * 1.6f, fill, 4);
		}
	}
	void drawResonancia(const Panel & P, const ofRectangle & r, bool joined, float t) {
		auto & s = settings().resonancia;
		glm::vec2 n1(-6, -1.5f), n2(6, -1.5f), dbl(0, 1.8f);
		if (!joined) {
			float f = (t - 0.8f) / s.fillSec;
			std::vector<Key> a = { { 0, { -9, 3.8f } }, { 0.8f, n1 } };
			std::vector<Key> b = { { 0, { 9, 3.8f } }, { 0.8f, n2 } };
			node(P, dbl, 0, true, false);
			node(P, n1, ofClamp(f, 0, 1), false, f >= 1);
			node(P, n2, ofClamp(f, 0, 1), false, f >= 1);
			token(P, along(a, t), "A");
			token(P, along(b, t), "B");
			float done = 0.8f + s.fillSec;
			popup(P, n1, "+" + num(s.individualValue), t, done, kGreen);
			popup(P, n2, "+" + num(s.individualValue), t, done, kGreen);
			caption(P, r, "Separados: cada uno llena un nodo en " + num(s.fillSec) + " s",
				"dos nodos a la vez; el nodo doble necesita unirse", Ui::accent);
		} else {
			float t1 = 0.8f + s.joinedFillSec; // nodo 1 lleno
			float t2 = t1 + 0.8f + s.doubleFillSec; // nodo doble lleno
			float t3 = t2 + 0.8f + s.joinedFillSec; // nodo 2 lleno
			std::vector<Key> k = { { 0, { 0, 4.5f } }, { 0.8f, n1 }, { t1, n1 }, { t1 + 0.8f, dbl }, { t2, dbl }, { t2 + 0.8f, n2 } };
			node(P, n1, ofClamp((t - 0.8f) / s.joinedFillSec, 0, 1), false, t >= t1);
			node(P, dbl, ofClamp((t - t1 - 0.8f) / s.doubleFillSec, 0, 1), true, t >= t2);
			node(P, n2, ofClamp((t - t2 - 0.8f) / s.joinedFillSec, 0, 1), false, t >= t3);
			pairTokens(P, along(k, t));
			popup(P, n1, "+" + num(s.individualValue), t, t1, kGreen);
			popup(P, dbl, "+" + num(s.doubleValue), t, t2, kGreen);
			popup(P, n2, "+" + num(s.individualValue), t, t3, kGreen);
			caption(P, r, "Unidos: un nodo en " + num(s.joinedFillSec) + " s",
				"uno a la vez; también el nodo doble (+" + num(s.doubleValue) + ")", Ui::accentJoined);
		}
	}

	// ---------------- Marea ----------------
	// Presión de un punto: sube sola y baja mientras lo atienden (desde `from`).
	float pressureAt(float p0, float t, float from, float relief) {
		auto & s = settings().marea;
		float attended = from >= 0 ? std::max(0.0f, t - from) : 0.0f;
		return p0 + s.risePerSec * t - relief * attended;
	}
	// Momento en que la presión llega a cero (o -1 si no se atiende).
	float dissolveAt(float p0, float from, float relief) {
		auto & s = settings().marea;
		if (from < 0 || relief <= s.risePerSec) return -1;
		float atFrom = p0 + s.risePerSec * from;
		return from + atFrom / (relief - s.risePerSec);
	}
	void point(const Panel & P, glm::vec2 p, float pressure, float t, float goneAt, bool joinedOn) {
		float r = cm(settings().marea.pointRadiusCm);
		glm::vec2 q = P.at(p);
		if (goneAt >= 0 && t >= goneAt) {
			float k = (t - goneAt) / 0.7f;
			if (k > 1) return;
			ofNoFill();
			ofSetLineWidth(4);
			P.color(kGreen, 255 * (1 - k));
			ofDrawCircle(q, r * (1 + 0.8f * k));
			ofFill();
			return;
		}
		pressure = ofClamp(pressure, 0, 1);
		ofColor c = Ui::accent;
		c.lerp(kRed, ofClamp((pressure - 0.5f) * 2.0f, 0, 1));
		if (joinedOn) c = Ui::accentJoined;
		if (pressure > 0.8f) q += glm::vec2(sin(t * 40), cos(t * 33)) * cm(0.15f) * (pressure - 0.8f) * 5;
		ofFill();
		P.color(c, 90);
		ofDrawCircle(q, r * pressure);
		P.color(Ui::neutral, 80);
		Ui::ring(q, r, 1.0f, 4);
		P.color(c);
		Ui::ring(q, r, pressure, joinedOn ? 10 : 6);
	}
	// Rótulo neutro junto al punto que nadie atiende (igual en ambos paneles).
	void risingLabel(const Panel & P, glm::vec2 q3, float t) {
		if (t < 1.0f) return;
		P.color(Ui::neutral);
		glm::vec2 q = P.at(q3 + glm::vec2(6.5f, 0.4f));
		Ui::text("sin atender: sube", q.x, q.y, 0);
	}
	void drawMarea(const Panel & P, const ofRectangle & r, bool joined, float t) {
		auto & s = settings().marea;
		glm::vec2 q1(-6, -2), q2(6, -2), q3(0, 2.2f);
		float p0 = s.startPressure, p3 = std::min(0.95f, s.startPressure + 0.2f);
		if (!joined) {
			float g1 = dissolveAt(p0, 0.8f, s.lowReliefPerSec);
			std::vector<Key> a = { { 0, { -9, 3.8f } }, { 0.8f, q1 } };
			std::vector<Key> b = { { 0, { 9, 3.8f } }, { 0.8f, q2 } };
			point(P, q1, pressureAt(p0, t, 0.8f, s.lowReliefPerSec), t, g1, false);
			point(P, q2, pressureAt(p0, t, 0.8f, s.lowReliefPerSec), t, g1, false);
			point(P, q3, pressureAt(p3, t, -1, 0), t, -1, false);
			token(P, along(a, t), "A");
			token(P, along(b, t), "B");
			popup(P, q1, "+" + num(s.dissolveScore), t, g1, kGreen);
			popup(P, q2, "+" + num(s.dissolveScore), t, g1, kGreen);
			risingLabel(P, q3, t);
			caption(P, r, "Separados: cada uno disuelve un punto en ~" + num(std::round(g1 - 0.8f)) + " s",
				"dos puntos a la vez", Ui::accent);
		} else {
			float g1 = dissolveAt(p0, 0.8f, s.highReliefPerSec);
			float from2 = g1 + 0.8f;
			float g2 = dissolveAt(p0, from2, s.highReliefPerSec);
			std::vector<Key> k = { { 0, { -9, 3.8f } }, { 0.8f, q1 }, { g1, q1 }, { from2, q2 } };
			point(P, q1, pressureAt(p0, t, 0.8f, s.highReliefPerSec), t, g1, t >= 0.8f);
			point(P, q2, pressureAt(p0, t, from2, s.highReliefPerSec), t, g2, t >= from2);
			point(P, q3, pressureAt(p3, t, -1, 0), t, -1, false);
			pairTokens(P, along(k, t));
			popup(P, q1, "+" + num(s.dissolveScore), t, g1, kGreen);
			popup(P, q2, "+" + num(s.dissolveScore), t, g2, kGreen);
			risingLabel(P, q3, t);
			caption(P, r, "Unidos: un punto en ~" + num(std::round(g1 - 0.8f)) + " s",
				"uno a la vez", Ui::accentJoined);
		}
	}

	// ---------------- Modo ancla ----------------
	// Un token recorre el panel y pasa sobre un nodo. Con el ancla tocada (una mano encima), el
	// token funciona y llena el nodo; con el ancla suelta, el token se apaga y no cuenta.
	void drawAncla(const Panel & P, const ofRectangle & r, bool released, float t) {
		glm::vec2 anchor(-7, 3), nodePos(5.5f, -0.5f);
		std::vector<Key> path = { { 0, { 0.5f, -3 } }, { 1.5f, nodePos }, { 3.5f, nodePos }, { 5.0f, { 0.5f, 2.5f } }, { 6.5f, { 0.5f, -3 } } };
		glm::vec2 tp = along(path, t);
		float ar = cm(1.8f);
		glm::vec2 aq = P.at(anchor);

		// Ancla
		if (!released) {
			ofFill();
			P.color(Ui::accent, 170);
			ofDrawCircle(aq, ar);
			P.color(Ui::background);
			Ui::text("A", aq.x, aq.y, 1);
			// Mano (dedo) apoyada sobre el ancla
			P.color(ofColor(255), 230);
			ofDrawCircle(aq + glm::vec2(cm(0.9f), cm(0.9f)), cm(0.6f));
		} else {
			float pulse = 0.5f + 0.5f * sin(t * 2.4f);
			ofFill();
			P.color(Ui::accent, 25 + 35 * pulse);
			ofDrawCircle(aq, ar);
			ofNoFill();
			ofSetLineWidth(2 + 2 * pulse);
			P.color(Ui::accent, 120 + 100 * pulse);
			ofDrawCircle(aq, ar * (0.92f + 0.08f * pulse));
			ofFill();
			P.color(Ui::accent);
			Ui::text("A", aq.x, aq.y, 1);
		}
		glm::vec2 lq = P.at(anchor + glm::vec2(0, -2.8f));
		P.color(Ui::neutral);
		Ui::text("ancla", lq.x, lq.y, 0);

		// Nodo: se llena solo si el token funciona y está encima (2 s)
		float fill = 0;
		if (!released)
			for (float s = 0; s < t; s += 1.0f / 30)
				if (glm::distance(along(path, s), nodePos) < 1.5f) fill += 1.0f / 30 / 2.0f;
		fill = ofClamp(fill, 0, 1);
		node(P, nodePos, fill, false, fill >= 1);

		// Token
		glm::vec2 q = P.at(tp);
		if (!released) {
			token(P, tp, "A");
		} else {
			ofFill();
			P.color(Ui::neutral, 90);
			ofDrawCircle(q, cm(0.5f));
			ofSetLineWidth(2);
			for (int k = 0; k < 12; k += 2) {
				float a0 = k * TWO_PI / 12, a1 = (k + 1) * TWO_PI / 12;
				ofDrawLine(q + glm::vec2(cos(a0), sin(a0)) * cm(1.2f), q + glm::vec2(cos(a1), sin(a1)) * cm(1.2f));
			}
			P.color(Ui::neutral);
			Ui::text("no cuenta", q.x, q.y + cm(1.9f), 0);
		}
		if (!released) {
			popup(P, nodePos, "+1", t, 3.5f, kGreen);
			caption(P, r, "Con la mano en su ancla", "el token funciona", Ui::accent);
		} else {
			caption(P, r, "Si se suelta el ancla", "el token se apaga y no cuenta", Ui::neutral);
		}
	}

	// Duración de una vuelta de cada animación (s)
	float loopSec(Game g, bool joined) {
		if (g == ANCLA) return 7.0f;
		if (g == ENSAMBLAJE) return joined ? 8.0f : 9.2f;
		if (g == RESONANCIA) {
			auto & s = settings().resonancia;
			return joined ? 0.8f + s.joinedFillSec + 0.8f + s.doubleFillSec + 0.8f + s.joinedFillSec + 1.6f : 0.8f + s.fillSec + 2.0f;
		}
		auto & s = settings().marea;
		float g1 = dissolveAt(s.startPressure, 0.8f, joined ? s.highReliefPerSec : s.lowReliefPerSec);
		if (!joined) return std::max(4.0f, g1 + 2.0f);
		float g2 = dissolveAt(s.startPressure, g1 + 0.8f, s.highReliefPerSec);
		return std::max(4.0f, g2 + 1.5f);
	}
}

std::string title(Game g) {
	switch (g) {
	case ENSAMBLAJE: return "Ensamblaje Progresivo";
	case RESONANCIA: return "Resonancia Dividida";
	case ANCLA: return "Modo ancla";
	default: return "Marea de Presión";
	}
}

void drawPanel(Game game, bool joined, const ofRectangle & r, float time) {
	const ofColor & col = game == ANCLA ? (joined ? Ui::neutral : Ui::accent) : joined ? Ui::accentJoined : Ui::accent;
	std::string header = game == ANCLA ? (joined ? "ANCLA SUELTA" : "ANCLA TOCADA") : joined ? "UNIDOS" : "SEPARADOS";
	ofPushStyle();
	// Marco y encabezado
	ofFill();
	ofSetColor(col, 18);
	ofDrawRectRounded(r, 18);
	ofNoFill();
	ofSetLineWidth(2);
	ofSetColor(col, 160);
	ofDrawRectRounded(r, 18);
	ofSetColor(col);
	Ui::text(header, r.getCenter().x, r.y + cm(1.1f), 1);

	float L = std::max(1.0f, loopSec(game, joined));
	float t = fmod(std::max(0.0f, time), L);
	Panel P;
	P.c = glm::vec2(r.getCenter().x, r.getCenter().y - cm(0.3f));
	P.alpha = t > L - 0.5f ? (L - t) / 0.5f : t < 0.3f ? t / 0.3f : 1.0f;

	if (game == ENSAMBLAJE) drawEnsamblaje(P, r, joined, t);
	else if (game == RESONANCIA) drawResonancia(P, r, joined, t);
	else if (game == ANCLA) drawAncla(P, r, joined, t);
	else drawMarea(P, r, joined, t);
	ofPopStyle();
}

}
