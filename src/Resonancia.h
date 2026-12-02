#pragma once
#include "Minigame.h"
#include <random>

// Resonancia Dividida
// Ciclos cortos, cada uno con 4-5 nodos simples (anillo simple, se activan con 1 token; unidos,
// más rápido) repartidos al azar por la pantalla, y 1 nodo doble opcional (anillo doble, requiere
// los 2 tokens unidos) que vale más y reaparece en otro lugar al azar cada vez que se completa.
// La pareja decide cuándo repartirse y cuándo unirse.
class Resonancia : public Minigame {
public:
	std::string id() const override { return "resonancia"; }
	std::string title() const override { return "Resonancia Dividida"; }
	void start() override;
	void update(float dt, const TokenTracker & tracker) override;
	void draw(const TokenTracker & tracker) override;
	bool isFinished() const override { return finished; }
	void drawResults() override;
	std::vector<std::string> instructions() const override;

	// Modo híbrido: juega solo el ciclo `cycleIndex` (una ronda).
	void startStage(int cycleIndex);
	float score() const { return points(); }
	int singlesDone() const { return individualDone; }
	int singlesTotal() const { return individualTotal; }
	int doublesDone() const { return doubleDone; }
	int doublesTotal() const { return doubleTotal; }

private:
	struct Node {
		glm::vec2 pos;
		bool isDouble = false;
		float fill = 0;
		bool completed = false;
		float completedAt = -1;
		std::string actor = "No aplica"; // quién lo estaba activando: "A", "B" o "Par"
	};

	void startCycle();
	bool freeSpot(const glm::vec2 & p, bool forDouble, const Node * ignore = nullptr) const;
	bool randomSpot(glm::vec2 & out, bool forDouble, const Node * ignore = nullptr);
	float points() const;

	bool finished = false;
	int cycle = 0;
	int endCycle = 0; // el juego termina al llegar a este ciclo
	float cycleTime = 0;
	std::vector<Node> nodes;
	std::vector<int> countSequence;
	std::mt19937 rng;

	int individualDone = 0, individualTotal = 0;
	int doubleDone = 0, doubleTotal = 0;
};
