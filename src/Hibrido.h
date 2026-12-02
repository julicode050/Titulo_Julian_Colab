#pragma once
#include "Ensamblaje.h"
#include "Marea.h"
#include "Minigame.h"
#include "Resonancia.h"

// Modo híbrido: un solo juego que pasa por etapas cortas de los tres minijuegos, en orden
// al azar (con semilla fija): una figura de Ensamblaje, una ronda de Resonancia, una ronda de
// Marea, otra figura... Entre etapas, una pantalla breve anuncia la siguiente.
//
// Cada etapa la juega una instancia propia del juego original, así que las reglas son las
// mismas y sus eventos llegan al registro con el nombre de su juego («Ensamblaje»,
// «Resonancia», «Marea»), con su propio inicio y fin. El modo completo queda entre un
// «Inicio de juego» y un «Fin de juego» del juego «Híbrido».
// El puntaje de Resonancia y Marea se acumula entre etapas; Ensamblaje se mide en tiempo.
class Hibrido : public Minigame {
public:
	std::string id() const override { return "hibrido"; }
	std::string title() const override { return "Modo híbrido"; }
	void start() override;
	void update(float dt, const TokenTracker & tracker) override;
	void draw(const TokenTracker & tracker) override;
	bool isFinished() const override { return finished; }
	bool isInterlude() const override { return inTransition; }
	void drawResults() override;
	std::vector<std::string> instructions() const override;

private:
	enum Kind { ENSAMBLAJE, RESONANCIA, MAREA };

	void buildPlan();
	void startStage();
	void finishStage();
	Minigame * game(Kind k);
	static std::string kindTitle(Kind k);
	static std::string kindHint(Kind k);

	Ensamblaje ensamblaje;
	Resonancia resonancia;
	Marea marea;

	std::vector<Kind> plan;
	int stage = 0; // índice en `plan`
	bool inTransition = true; // pantalla "Siguiente: ..." antes de cada etapa
	float transitionTime = 0;
	bool finished = false;
	int played[3] = { 0, 0, 0 }; // etapas ya iniciadas de cada mecánica
	float lastStagePoints = 0; // para mostrar "+N" en la transición
	bool showLast = false;

	// Totales del modo
	float points = 0; // Resonancia + Marea
	float resonanciaPoints = 0, mareaPoints = 0;
	std::vector<float> figureTimes;
	int singlesDone = 0, singlesTotal = 0, doublesDone = 0, doublesTotal = 0;
	int dissolved = 0, dissolvedJoined = 0, burst = 0;
};
