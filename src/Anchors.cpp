#include "Anchors.h"
#include "Settings.h"
#include "Ui.h"

// Posición de cada ancla en px. Un valor negativo se mide desde el borde derecho / inferior.
std::vector<Anchors::State> Anchors::layout() {
	auto & s = settings();
	std::vector<State> out;
	for (auto & [label, z] : s.ancla.zones) {
		State st;
		st.label = label;
		float x = z.xCm >= 0 ? s.cm(z.xCm) : ofGetWidth() + s.cm(z.xCm);
		float y = z.yCm >= 0 ? s.cm(z.yCm) : ofGetHeight() + s.cm(z.yCm);
		st.center = glm::vec2(x, y);
		st.radius = s.cm(z.radiusCm);
		out.push_back(st);
	}
	return out;
}

// La ventana puede cambiar de tamaño (pantalla completa): se recalcula la posición,
// conservando el estado de cada ancla.
void Anchors::syncLayout() {
	auto fresh = layout();
	for (auto & f : fresh)
		for (auto & old : zones)
			if (old.label == f.label) {
				f.active = old.active;
				f.lastTouch = old.lastTouch;
			}
	zones = fresh;
}

bool Anchors::enabled() const {
	return settings().ancla.modoAncla;
}

void Anchors::toggle() {
	auto & on = settings().ancla.modoAncla;
	on = !on;
	for (auto & z : zones) {
		z.active = false;
		z.lastTouch = -1;
	}
	emit(on ? TokenEventArgs::ANCHOR_MODE_ON : TokenEventArgs::ANCHOR_MODE_OFF, "", ofGetElapsedTimef());
}

std::vector<ofVec2f> Anchors::filter(const std::vector<ofVec2f> & pts) {
	syncLayout();
	excluded = 0;
	for (auto & z : zones)
		z.touches = 0;
	if (!enabled()) return pts;

	std::vector<ofVec2f> rest;
	rest.reserve(pts.size());
	for (auto & p : pts) {
		bool inside = false;
		for (auto & z : zones) {
			if (glm::distance(glm::vec2(p.x, p.y), z.center) <= z.radius) {
				z.touches++;
				inside = true;
				break;
			}
		}
		if (inside)
			excluded++;
		else
			rest.push_back(p);
	}
	return rest;
}

void Anchors::update() {
	if (!enabled()) return;
	float now = ofGetElapsedTimef();
	float tol = settings().ancla.releaseToleranceSec;
	for (auto & z : zones) {
		if (z.touches > 0) {
			z.lastTouch = now;
			if (!z.active) {
				z.active = true;
				emit(TokenEventArgs::ANCHOR_TOUCHED, z.label, now);
			}
		} else if (z.active && now - z.lastTouch > tol) {
			// Soltada más que la tolerancia: se registra con la hora en que empezó el suelte.
			z.active = false;
			emit(TokenEventArgs::ANCHOR_RELEASED, z.label, z.lastTouch);
		}
	}
}

void Anchors::gameStarted() {
	if (!enabled()) return;
	float now = ofGetElapsedTimef();
	for (auto & z : zones)
		if (z.active) emit(TokenEventArgs::ANCHOR_TOUCHED, z.label, now);
}

std::set<std::string> Anchors::activeLabels() const {
	std::set<std::string> out;
	for (auto & z : zones)
		if (z.active) out.insert(z.label);
	return out;
}

std::map<std::string, float> Anchors::releaseTimes() const {
	std::map<std::string, float> out;
	for (auto & z : zones)
		if (!z.active && z.lastTouch >= 0) out[z.label] = z.lastTouch;
	return out;
}

std::vector<std::string> Anchors::warnings() const {
	std::vector<std::string> out;
	auto & s = settings();
	float clear = s.cm(s.ancla.clearanceCm);
	for (auto & z : zones) {
		if (z.center.x - z.radius < 0 || z.center.y - z.radius < 0 || z.center.x + z.radius > ofGetWidth()
			|| z.center.y + z.radius > ofGetHeight())
			out.push_back("Ancla " + z.label + " sale de la pantalla");
		// Zona de Ensamblaje (centro de la pantalla) y reloj / puntaje (borde superior)
		glm::vec2 c(ofGetWidth() * 0.5f, ofGetHeight() * 0.5f);
		if (glm::distance(z.center, c) - z.radius - s.cm(s.ensamblaje.zoneRadiusCm) < clear)
			out.push_back("Ancla " + z.label + " a menos de " + ofToString(s.ancla.clearanceCm, 0) + " cm de la zona de Ensamblaje");
		if (z.center.y - z.radius < s.cm(2.6f) + clear
			&& (z.center.x + z.radius > ofGetWidth() - s.cm(7.5f) - clear || std::fabs(z.center.x - c.x) < s.cm(4.0f) + clear))
			out.push_back("Ancla " + z.label + " cerca del reloj o del puntaje");
		for (auto & o : zones)
			if (o.label > z.label && glm::distance(o.center, z.center) < o.radius + z.radius + clear)
				out.push_back("Anclas " + z.label + " y " + o.label + " demasiado juntas");
	}
	return out;
}

bool Anchors::inKeepOut(const glm::vec2 & p, float extraPx) {
	auto & s = settings();
	if (!s.ancla.modoAncla) return false;
	float clear = s.cm(s.ancla.clearanceCm) + extraPx;
	for (auto & z : layout())
		if (glm::distance(p, z.center) < z.radius + clear) return true;
	return false;
}

void Anchors::draw(const TokenTracker & tracker) const {
	if (!enabled()) return;
	float t = ofGetElapsedTimef();
	ofPushStyle();
	for (auto & z : zones) {
		bool detected = false;
		for (auto & tok : tracker.getTokens())
			if (tok.label == z.label) detected = true;

		if (z.active) {
			// Tocada: círculo lleno, estable
			ofFill();
			ofSetColor(Ui::accent, 170);
			ofDrawCircle(z.center, z.radius);
		} else {
			// Libre: anillo que pulsa suavemente
			float pulse = 0.5f + 0.5f * sin(t * 2.4f);
			ofFill();
			ofSetColor(Ui::accent, 25 + 35 * pulse);
			ofDrawCircle(z.center, z.radius);
			ofNoFill();
			ofSetLineWidth(2 + 2 * pulse);
			ofSetColor(Ui::accent, 120 + 100 * pulse);
			ofDrawCircle(z.center, z.radius * (0.92f + 0.08f * pulse));
		}
		// Letra del token del ancla
		ofSetColor(z.active ? Ui::background : Ui::accent);
		Ui::text(z.label, z.center.x, z.center.y, 1);
		// Indicador del token: punto lleno si el token está sobre la mesa, vacío si no
		glm::vec2 dot = z.center + glm::vec2(0, -z.radius - settings().cm(0.6f));
		ofSetLineWidth(2);
		ofSetColor(Ui::accent, 220);
		if (detected)
			ofFill();
		else
			ofNoFill();
		ofDrawCircle(dot, settings().cm(0.25f));
	}
	ofPopStyle();
}

void Anchors::emit(TokenEventArgs::Type type, const std::string & label, float time) {
	TokenEventArgs args;
	args.type = type;
	args.labelA = label;
	for (auto & z : zones)
		if (z.label == label) args.pos = z.center;
	args.time = time;
	ofNotifyEvent(Events::token(), args);
}
