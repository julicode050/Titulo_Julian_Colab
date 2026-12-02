#pragma once
#include "Minigame.h"
#include <deque>
#include <map>

// Tutorial "Conoce tu token": primer paso del modo testeo, antes de los tres juegos.
// Pasos guiados que avanzan solos cuando la pareja cumple cada uno (poner los tokens, moverlos,
// unirse, moverse unidos, separarse) y después una exploración libre. La exploración termina
// cuando cada persona deja su token sobre un botón "Listo" al mismo tiempo. Al final, tres
// ejemplos animados (uno por juego) comparan lado a lado qué pasa separados y unidos.
// Se registra en el CSV como el juego "Tutorial" (inicio, cada paso, fin).
class Tutorial : public Minigame {
public:
	std::string id() const override { return "tutorial"; }
	std::string title() const override { return "Conoce tu token"; }
	void start() override;
	void update(float dt, const TokenTracker & tracker) override;
	void draw(const TokenTracker & tracker) override;
	bool isFinished() const override { return finished; }
	void drawResults() override;
	std::vector<std::string> instructions() const override;

	// El investigador salta el paso actual (tecla flecha derecha). Queda en el registro.
	void skipStep();

private:
	enum Step { PLACE, MOVE, JOIN, MOVE_JOINED, SEPARATE, EXPLORE, DEMO_ENSAMBLAJE, DEMO_RESONANCIA, DEMO_MAREA, DONE };
	static constexpr int guidedSteps = 5; // pasos antes de la exploración libre
	static constexpr int demoSteps = 3; // ejemplos animados al final
	static bool isDemo(Step s) { return s >= DEMO_ENSAMBLAJE && s <= DEMO_MAREA; }

	struct Target {
		glm::vec2 pos;
		float hold = 0; // segundos ocupado (baja si se deja)
	};
	struct TrailPoint {
		glm::vec2 pos;
		float at;
		bool joined;
	};

	void enterStep(Step s);
	void completeStep(bool skipped = false);
	static std::string stepName(Step s);
	std::string stepText(const TokenTracker & tracker) const;
	void drawTarget(const Target & t, const ofColor & color, float holdSec) const;
	void updateTrails(const TokenTracker & tracker);
	void drawTrails() const;

	Step step = PLACE;
	float stepTime = 0; // segundos en el paso actual
	float hold = 0; // segundos seguidos cumpliendo la condición del paso
	float elapsed = 0;
	float completedAt = -10; // para el destello "¡Bien!" al completar un paso (no en los ejemplos)
	bool finished = false;
	bool skipRequested = false;
	std::vector<std::pair<std::string, float>> durations; // paso -> segundos (negativo = saltado)

	std::vector<Target> targets; // MOVE: dos círculos; MOVE_JOINED: uno
	glm::vec2 lastPairPos { 0, 0 }; // dónde se vio unido el par por última vez
	std::map<int, std::deque<TrailPoint>> trails; // EXPLORE: estela de cada token
	ofRectangle readyRects[2];
	bool readyCovered[2] = { false, false };
	float readyHold = 0;
};
