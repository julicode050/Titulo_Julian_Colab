#pragma once
#include "Events.h"
#include "TokenTracker.h"
#include "ofMain.h"
#include <map>
#include <set>
#include <vector>

// Modo ancla: cada token solo está activo mientras alguien toca su ancla, una zona fija de la
// pantalla (settings().ancla). Las anclas quedan lejos entre sí, así que una persona sola
// necesitaría cuatro manos: cada token exige una persona distinta.
//
// Cada frame:
//   1. filter() saca de la lista los toques que caen dentro de un ancla, ANTES de agrupar
//      contactos, para que nunca entren al reconocimiento de A, de B ni del par.
//   2. update() decide qué anclas están tocadas (con tolerancia para reacomodar la mano)
//      y emite los eventos por Events::token().
// Con el modo apagado, filter() devuelve los toques sin cambios y todos los tokens cuentan.
class Anchors {
public:
	struct State {
		std::string label; // token asociado ("A", "B")
		glm::vec2 center; // px
		float radius = 0; // px
		int touches = 0; // toques dentro del ancla este frame
		bool active = false; // ancla tocada (o soltada hace menos que la tolerancia)
		float lastTouch = -1; // última vez que se vio tocada (inicio de un suelte)
	};

	bool enabled() const;
	void toggle(); // tecla K: enciende o apaga el modo y lo registra

	std::vector<ofVec2f> filter(const std::vector<ofVec2f> & pts);
	void update();
	void gameStarted(); // registra las anclas que ya estaban tocadas al empezar un juego

	void draw(const TokenTracker & tracker) const;

	const std::vector<State> & states() const { return zones; }
	int excludedCount() const { return excluded; }
	std::set<std::string> activeLabels() const;
	std::map<std::string, float> releaseTimes() const; // inicio del suelte de cada ancla inactiva
	// Problemas de configuración (anclas fuera de pantalla o demasiado cerca del juego).
	std::vector<std::string> warnings() const;

	// Para los juegos: true si `p` cae a menos de (radio + distancia libre + extra) de un ancla.
	// Siempre false con el modo apagado.
	static bool inKeepOut(const glm::vec2 & p, float extraPx = 0);
	// Posición y tamaño actuales de las anclas según settings (sin estado).
	static std::vector<State> layout();

private:
	void syncLayout();
	void emit(TokenEventArgs::Type type, const std::string & label, float time);

	std::vector<State> zones;
	int excluded = 0;
};
