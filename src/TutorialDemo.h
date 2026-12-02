#pragma once
#include "ofMain.h"

// Animaciones de ejemplo del tutorial: cómo se juega cada minijuego, separados y unidos,
// lado a lado. Son dibujos animados en bucle (no leen los tokens reales) y usan los valores
// de settings.json, así que los tiempos que muestran son los del juego.
namespace TutorialDemo {
enum Game { ENSAMBLAJE, RESONANCIA, MAREA, ANCLA }; // ANCLA: modo ancla (tocada / suelta)

// Dibuja un panel con la animación de `game`, separados (joined = false) o unidos (en ANCLA:
// ancla tocada = false, ancla suelta = true), en el
// instante `t` (segundos desde que empezó el ejemplo; la animación se repite sola).
void drawPanel(Game game, bool joined, const ofRectangle & panel, float t);

std::string title(Game game); // "Ensamblaje Progresivo", ...
}
