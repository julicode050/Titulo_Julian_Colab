#include "Sounds.h"
#include "Settings.h"

void Sounds::setup() {
	const std::vector<std::string> names = {
		"union", "separacion",
		"pieza_recogida", "pieza_fijada", "pieza_rechazada", "figura_completa",
		"nodo_completado", "nodo_doble",
		"punto_nuevo", "punto_disuelto", "punto_reventado",
		"inicio_juego", "fin_juego", "paso_tutorial", "listo",
	};
	for (auto & n : names) {
		std::string path = "sonidos/" + n + ".wav";
		if (!ofFile::doesFileExist(path)) {
			ofLogWarning("Sounds") << "Falta " << path << " (correr tools/generar_sonidos.py)";
			continue;
		}
		auto & p = players[n];
		if (!p.load(path)) {
			ofLogWarning("Sounds") << "No se pudo cargar " << path;
			players.erase(n);
			continue;
		}
		p.setMultiPlay(true); // el mismo clip puede sonar encima de sí mismo
	}
	ofAddListener(Events::game(), this, &Sounds::onGame);
	ofAddListener(Events::token(), this, &Sounds::onToken);
}

void Sounds::exit() {
	ofRemoveListener(Events::game(), this, &Sounds::onGame);
	ofRemoveListener(Events::token(), this, &Sounds::onToken);
}

void Sounds::play(const std::string & name) {
	auto & s = settings().sonido;
	if (!s.enabled || muted || !active) return;
	auto it = players.find(name);
	if (it == players.end()) return;
	float now = ofGetElapsedTimef();
	auto last = lastPlayed.find(name);
	if (last != lastPlayed.end() && now - last->second < s.minGapSec) return;
	lastPlayed[name] = now;
	it->second.setVolume(ofClamp(s.volume, 0, 1));
	it->second.play();
}

void Sounds::onGame(GameEventArgs & e) {
	const std::string & n = e.name;
	if (n == "game_start") {
		play("inicio_juego");
	} else if (n == "game_end") {
		// Las etapas del modo híbrido también terminan con "game_end": solo el final completo
		// (o un juego suelto) suena como fin; una etapa de Ensamblaje ya sonó con la figura.
		if (e.game == "ensamblaje") return; // ya sonó "figura_completa"
		play("fin_juego");
	} else if (n == "fragment_picked") {
		play("pieza_recogida");
	} else if (n == "fragment_fixed") {
		play("pieza_fijada");
	} else if (n == "fragment_rejected") {
		play("pieza_rechazada");
	} else if (n == "figure_completed") {
		play("figura_completa");
	} else if (n == "node_completed") {
		play(e.detail.find("tipo=doble") != std::string::npos ? "nodo_doble" : "nodo_completado");
	} else if (n == "point_spawned") {
		play("punto_nuevo");
	} else if (n == "point_dissolved") {
		play("punto_disuelto");
	} else if (n == "point_burst") {
		play("punto_reventado");
	} else if (n == "step_completed") {
		play(e.detail == "Exploración libre" ? "listo" : "paso_tutorial");
	}
}

void Sounds::onToken(TokenEventArgs & e) {
	if (e.type == TokenEventArgs::JOINED)
		play("union");
	else if (e.type == TokenEventArgs::SEPARATED)
		play("separacion");
}
