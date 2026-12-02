#pragma once
#include "Ensamblaje.h"
#include "Marea.h"
#include "Minigame.h"
#include "Resonancia.h"
#include "TutorialDemo.h"
#include <deque>
#include <map>
#include <set>

// Tutorial "Conoce tu token": primer paso del modo testeo, antes de los tres juegos.
// Pasos guiados que avanzan solos cuando la pareja cumple cada uno (poner los tokens, moverlos,
// unirse, moverse unidos, separarse) y después una exploración libre. La exploración termina
// cuando cada persona deja su token sobre un botón "Listo" al mismo tiempo. Al final, por cada
// juego, un ejemplo animado (separados y unidos, lado a lado) y una práctica corta con el juego
// real. Lo que pasa en la práctica se registra como parte del «Tutorial».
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
	// Clic del investigador sobre el botón "Siguiente" de un ejemplo o práctica. true si lo tocó.
	bool click(float x, float y);

	// Modo ancla: ofApp informa cada frame qué anclas están tocadas. En el paso del modo ancla el
	// tutorial pide encenderlo (needsAnchorMode) si estaba apagado.
	void setAnchors(bool enabled, const std::set<std::string> & active) {
		anchorsOn = enabled;
		anchorsActive = active;
	}
	bool needsAnchorMode() const { return !finished && (step == DEMO_ANCLA || step == PRACTICE_ANCLA); }

private:
	enum Step { PLACE, MOVE, JOIN, MOVE_JOINED, SEPARATE, EXPLORE,
		DEMO_ANCLA, PRACTICE_ANCLA, // modo ancla: ejemplo y práctica guiada (antes de los juegos)
		DEMO_ENSAMBLAJE, PRACTICE_ENSAMBLAJE, DEMO_RESONANCIA, PRACTICE_RESONANCIA, DEMO_MAREA, PRACTICE_MAREA, DONE };
	static constexpr int guidedSteps = 5; // pasos antes de la exploración libre
	static constexpr int demoSteps = 3; // juegos con ejemplo animado y práctica
	static bool isDemo(Step s) { return s == DEMO_ANCLA || s == DEMO_ENSAMBLAJE || s == DEMO_RESONANCIA || s == DEMO_MAREA; }
	// Prácticas con un juego real (la del modo ancla es una lista de tareas, aparte)
	static bool isPractice(Step s) { return s == PRACTICE_ENSAMBLAJE || s == PRACTICE_RESONANCIA || s == PRACTICE_MAREA; }
	static TutorialDemo::Game gameOf(Step s) {
		switch (s) {
		case DEMO_ANCLA:
		case PRACTICE_ANCLA: return TutorialDemo::ANCLA;
		case DEMO_ENSAMBLAJE:
		case PRACTICE_ENSAMBLAJE: return TutorialDemo::ENSAMBLAJE;
		case DEMO_RESONANCIA:
		case PRACTICE_RESONANCIA: return TutorialDemo::RESONANCIA;
		default: return TutorialDemo::MAREA;
		}
	}
	bool hasNextButton() const { return isDemo(step) || isPractice(step) || (step == PRACTICE_ANCLA && anchorTask >= anchorTaskCount); }
	Minigame * practiceGame();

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

	// Ejemplos y prácticas no avanzan con tiempo: un toque con el dedo en el botón "Siguiente".
	ofRectangle nextRect;
	// Un toque cuenta solo si el dedo estuvo fuera del botón un rato antes: un contacto que
	// parpadea (se pierde un frame y vuelve) no es un toque nuevo.
	float fingerAwaySec = 0;
	float nextShownSec = 0; // desde cuándo se ve el botón (para la espera inicial)
	bool nextRequested = false;
	int practiceRound = 0; // variante de la práctica (una ronda por paso)
	bool practiceDone = false; // la ronda de práctica terminó: se muestra su resultado y se espera el botón
	std::string nextLabel() const;
	void startPractice();
	void drawNextButton() const;

	// Práctica del modo ancla: lista de tareas que se cumplen en orden
	static constexpr int anchorTaskCount = 4;
	static std::string anchorTaskText(int i);
	void drawAnchorPractice(const TokenTracker & tracker) const;
	int anchorTask = 0;
	float anchorHold = 0;
	bool anchorsOn = false;
	std::set<std::string> anchorsActive;

	// Juegos reales para las prácticas
	Ensamblaje ensamblaje;
	Resonancia resonancia;
	Marea marea;
};
