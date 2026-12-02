#pragma once
#include "Events.h"
#include "Settings.h"
#include "TokenTracker.h"
#include "Ui.h"
#include "ofMain.h"

// Base de los tres minijuegos. Cada juego solo lee el TokenTracker
// (tokens con posición y grupos unidos); nunca toca los puntos crudos.
class Minigame {
public:
	virtual ~Minigame() { }
	virtual std::string id() const = 0; // para eventos: "ensamblaje", ...
	virtual std::string title() const = 0; // texto visible
	virtual void start() = 0;
	virtual void update(float dt, const TokenTracker & tracker) = 0;
	virtual void draw(const TokenTracker & tracker) = 0;
	virtual bool isFinished() const = 0;
	virtual void drawResults() = 0;
	// Instrucciones y condición de victoria (panel "I"). Si cambian las reglas del juego,
	// actualizar este texto también.
	virtual std::vector<std::string> instructions() const = 0;
	// true mientras el juego muestra una pantalla intermedia (p. ej. entre etapas del modo híbrido):
	// ahí no suenan los clips de feedback.
	virtual bool isInterlude() const { return false; }

	// Dibuja cada token (o grupo unido) con un marcador simple.
	static void drawTokens(const TokenTracker & tracker) {
		ofPushStyle();
		for (auto & g : tracker.getGroups()) {
			if (g.isJoined()) {
				ofNoFill();
				ofSetLineWidth(3);
				ofSetColor(Ui::accentJoined);
				ofDrawCircle(g.center, cm(2.6f));
				ofFill();
			}
			for (int uid : g.uids) {
				auto * t = tracker.findToken(uid);
				if (!tracker.isActive(*t)) {
					// Modo ancla: token sin su ancla tocada. Atenuado, con anillo punteado.
					ofSetColor(Ui::neutral, 90);
					ofDrawCircle(t->pos, cm(0.4f));
					ofSetLineWidth(2);
					for (int k = 0; k < 12; k += 2) {
						float a0 = k * TWO_PI / 12, a1 = (k + 1) * TWO_PI / 12;
						ofDrawLine(t->pos + glm::vec2(cos(a0), sin(a0)) * cm(1.2f), t->pos + glm::vec2(cos(a1), sin(a1)) * cm(1.2f));
					}
					continue;
				}
				ofSetColor(g.isJoined() ? Ui::accentJoined : Ui::accent, t->visible ? 200 : 80);
				ofDrawCircle(t->pos, cm(0.5f));
			}
		}
		ofPopStyle();
	}

	// Práctica dentro de otro juego (el tutorial): los eventos se registran con el nombre del juego
	// anfitrión y sin inicio ni fin propios, para no mezclarse con los juegos medidos. "" = normal.
	void setEventHost(const std::string & host) { eventHost = host; }

	// Modo híbrido: el puntaje en pantalla suma este valor (lo ganado en etapas anteriores).
	void setScoreOffset(float v) { scoreOffset = v; }

protected:
	// Puntaje grande arriba al centro; destella en verde al sumar y en rojo al restar.
	void drawScore(float score) {
		score += scoreOffset; // modo híbrido: puntaje acumulado de las etapas anteriores
		float now = ofGetElapsedTimef();
		if (score != shownScore) {
			flashColor = score > shownScore ? ofColor(120, 230, 140) : ofColor(235, 80, 80);
			flashAt = now;
			shownScore = score;
		}
		float k = ofClamp((now - flashAt) / 0.8f, 0, 1);
		ofPushStyle();
		ofColor c = flashColor;
		c.lerp(ofColor(255), k);
		ofSetColor(c, 235);
		Ui::text(num(score), ofGetWidth() * 0.5f, cm(1.6f), 2);
		ofPopStyle();
	}
	// "+N" / "-N" que sube y se desvanece donde ocurrió.
	void popup(const glm::vec2 & pos, float value) {
		popups.push_back({ pos, value, ofGetElapsedTimef() });
	}
	void drawPopups() {
		float now = ofGetElapsedTimef();
		ofPushStyle();
		for (auto & p : popups) {
			float k = (now - p.at) / 1.6f;
			if (k > 1) continue;
			ofSetColor(p.value >= 0 ? ofColor(120, 230, 140) : ofColor(235, 80, 80), 255 * (1 - k * k));
			Ui::text((p.value >= 0 ? "+" : "") + num(p.value), p.pos.x, p.pos.y - cm(2.0f) * k, 2);
		}
		ofPopStyle();
		popups.erase(std::remove_if(popups.begin(), popups.end(), [now](auto & p) { return now - p.at > 1.6f; }), popups.end());
	}
	void resetScoreDisplay() {
		popups.clear();
		shownScore = scoreOffset;
		flashAt = -10;
	}

	void event(const std::string & name, const std::string & detail = "", const std::string & token = "No aplica") {
		if (!eventHost.empty()) {
			if (name == "game_start" || name == "game_end" || name == "phase_start") return;
			Events::notifyGame(eventHost, name, detail, token);
			return;
		}
		Events::notifyGame(id(), name, detail, token);
	}
	static float cm(float v) { return settings().cm(v); }
	// Número para texto en español: sin decimales si es entero, si no con coma ("2,5").
	static std::string num(float v) {
		std::string s = ofToString(v, v == std::floor(v) ? 0 : 1);
		std::replace(s.begin(), s.end(), '.', ',');
		return s;
	}

private:
	struct Popup {
		glm::vec2 pos;
		float value;
		float at;
	};
	std::vector<Popup> popups;
	float shownScore = 0, flashAt = -10;
	float scoreOffset = 0;
	std::string eventHost;
	ofColor flashColor = ofColor(255);
};
