#pragma once
#include "Minigame.h"
#include <random>

// Marea de Presión
// Puntos de presión aparecen escalonados y su presión sube sola. Si llega al máximo, el punto
// revienta (resta). Un token encima baja la presión; tokens unidos, 2,5 veces más rápido.
// Cuando la presión llega a cero, el punto se disuelve (suma).
// Dos puntos cercanos se fusionan si un grupo de >= fusionMinTokens tokens unidos
// cubre ambos (con 2 personas no ocurre: esperado, queda listo para 4).
class Marea : public Minigame {
public:
	std::string id() const override { return "marea"; }
	std::string title() const override { return "Marea de Presión"; }
	void start() override;
	void update(float dt, const TokenTracker & tracker) override;
	void draw(const TokenTracker & tracker) override;
	bool isFinished() const override { return finished; }
	void drawResults() override;
	std::vector<std::string> instructions() const override;

	// Modo híbrido: una ronda de `seconds` segundos (semilla propia por etapa).
	void startStage(float seconds, int index);
	float currentScore() const { return score; }
	int dissolvedCount() const { return dissolvedSolo + dissolvedPair; }
	int dissolvedJoined() const { return dissolvedPair; }
	int burstTotal() const { return burstCount; }

private:
	enum Mode { NONE, LOW, HIGH };
	struct Point {
		int id;
		glm::vec2 pos;
		float pressure; // 0 = se disuelve, 1 = revienta
		float value = 1; // multiplicador de puntaje (los puntos fusionados valen más)
		std::string actor = "No aplica"; // quién lo estaba bajando: "A", "B" o "Par"
		bool burst = false; // terminó reventado (si no, disuelto)
		Mode mode = NONE;
		bool alive = true;
		float fade = 1; // 1 -> 0 al desaparecer
	};

	void begin(unsigned seed, float seconds);
	void spawnPoint();
	void tryFusion(const TokenTracker & tracker);
	float randomRange(float a, float b);

	std::vector<Point> points;
	float elapsed = 0;
	float duration = 60; // segundos de la partida (sessionSec, o la ronda del modo híbrido)
	float nextSpawn = 0;
	int nextId = 1;
	int totalPoints = 0; // puntos de esta partida o ronda (0 = sin límite)
	int spawned = 0;
	float allDoneSec = 0; // segundos con todos los puntos resueltos
	int remaining() const; // puntos que faltan resolver (en pantalla o por aparecer)
	bool finished = false;
	int dissolvedSolo = 0, dissolvedPair = 0, burstCount = 0;
	float score = 0;
	std::mt19937 rng;
};
