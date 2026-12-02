#pragma once
#include "Events.h"
#include "ofMain.h"
#include <map>

// Feedback auditivo: toca un clip corto ante cada evento del sistema (unión, pieza fijada, nodo
// completado, punto disuelto, ...). Escucha el mismo punto central de eventos que el registro
// (Events.h), así que los juegos no saben nada del sonido.
//
// Los clips están en bin/data/sonidos/ y se generan por código con tools/generar_sonidos.py.
// Volumen y encendido en settings.json (sonido); la tecla V lo silencia durante la sesión.
class Sounds {
public:
	void setup();
	void exit();
	void toggleMute() { muted = !muted; }
	// Solo suena mientras se juega: no en el menú, los resultados, las pantallas entre etapas
	// ni el diagnóstico. ofApp lo actualiza cada frame.
	void setActive(bool a) { active = a; }
	bool isMuted() const { return muted; }

private:
	void onGame(GameEventArgs & e);
	void onToken(TokenEventArgs & e);
	void play(const std::string & name);

	std::map<std::string, ofSoundPlayer> players;
	std::map<std::string, float> lastPlayed; // para no repetir el mismo clip demasiado seguido
	bool muted = false;
	bool active = false;
};
