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

protected:
	void event(const std::string & name, const std::string & detail = "", const std::string & token = "No aplica") {
		Events::notifyGame(id(), name, detail, token);
	}
	static float cm(float v) { return settings().cm(v); }
	// Número para texto en español: sin decimales si es entero, si no con coma ("2,5").
	static std::string num(float v) {
		std::string s = ofToString(v, v == std::floor(v) ? 0 : 1);
		std::replace(s.begin(), s.end(), '.', ',');
		return s;
	}
};
