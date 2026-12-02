#include "ofApp.h"
#include "Ensamblaje.h"
#include "Hibrido.h"
#include "Marea.h"
#include "Resonancia.h"
#include "Tutorial.h"
#include "Settings.h"
#include "Ui.h"

//--------------------------------------------------------------
void ofApp::setup() {
	ofSetWindowTitle("Titulo Julian Colab - Minijuegos");
	ofSetFrameRate(60);
	ofSetCircleResolution(64);
	ofEnableAlphaBlending();

	settings().load(ofToDataPath("settings.json", true));
	Ui::setup();

	// Initialize token tracking
	token.setup(ofVec2f(0, 0));
	tracker.setup(&token);
	diagnostic.setup();
	session.setup();
	sounds.setup();
	simulator.setup();

	games.push_back(std::make_unique<Ensamblaje>());
	games.push_back(std::make_unique<Resonancia>());
	games.push_back(std::make_unique<Marea>());
	games.push_back(std::make_unique<Tutorial>()); // también va al inicio del modo testeo
	games.push_back(std::make_unique<Hibrido>()); // solo desde "Sesión completa" (modo híbrido)

	layoutButtons();

	// Opciones de arranque: sesión, juego y pasos del tutorial a saltar.
	if (!launch.code.empty()) {
		typedCode = launch.code;
		session.start(launch.code);
		state = APP_MENU;
		if (!launch.game.empty() && gameIndex(launch.game) >= 0) startGame(gameIndex(launch.game));
		if (launch.sequence == "testeo") startTestMode(settings().testOrder, "modo testeo");
		if (launch.sequence == "hibrido") startTestMode(settings().hybridOrder, "modo híbrido", false);
		if (launch.captureEverySec > 0) ofDirectory::createDirectory("capturas", true, true);
	}

	// Modo ancla: avisar si la configuración deja un ancla fuera de pantalla o cerca del juego.
	anchors.filter({});
	for (auto & w : anchors.warnings())
		ofLogWarning("Anclas") << w;
}

void ofApp::layoutButtons() {
	// Dos grupos lado a lado. Izquierda: cada juego por separado en una grilla de 2 x 2
	// (tutorial y Ensamblaje arriba, Resonancia y Marea abajo). Derecha, uno sobre otro: el modo
	// testeo (tutorial y los tres juegos seguidos) y el modo híbrido (tutorial y un juego por etapas).
	float w = settings().cm(11.0f);
	float h = settings().cm(5.0f);
	float gap = settings().cm(1.2f); // entre botones de un grupo
	float groupGap = settings().cm(4.0f); // entre los dos grupos
	float pad = settings().cm(0.8f); // margen del marco de cada grupo
	float header = settings().cm(1.5f); // alto del título del grupo

	std::vector<int> order;
	int tut = gameIndex("tutorial");
	if (tut >= 0) order.push_back(tut);
	for (int i = 0; i < (int)games.size(); ++i)
		if (i != tut && games[i]->id() != "hibrido") order.push_back(i);

	int rows = ((int)order.size() + 1) / 2;
	float gridW = 2 * w + gap;
	float gridH = rows * h + (rows - 1) * gap;
	float x0 = (ofGetWidth() - (gridW + groupGap + w)) * 0.5f;
	float y0 = ofGetHeight() * 0.5f - (gridH - header) * 0.5f; // el bloque, título incluido, queda centrado

	menuButtons.clear();
	menuGroups.clear();
	for (size_t i = 0; i < order.size(); ++i) {
		float x = x0 + (i % 2) * (w + gap);
		float y = y0 + (i / 2) * (h + gap);
		menuButtons.push_back({ ofRectangle(x, y, w, h), games[order[i]]->title(), 0, order[i] });
	}
	menuGroups.push_back({ "Individuales", ofRectangle(x0 - pad, y0 - header - pad, gridW + 2 * pad, gridH + header + 2 * pad) });

	float tx = x0 + gridW + groupGap;
	float ty = y0; // alineados con las filas de la grilla
	menuButtons.push_back({ ofRectangle(tx, ty, w, h), "Modo testeo", 0, -1 });
	menuButtons.push_back({ ofRectangle(tx, ty + h + gap, w, h), "Modo híbrido", 0, -2 });
	menuGroups.push_back({ "Sesión completa", ofRectangle(tx - pad, ty - header - pad, w + 2 * pad, 2 * h + gap + header + 2 * pad) });

	resultButtons = { { ofRectangle(ofGetWidth() * 0.5f - w * 0.5f, ofGetHeight() * 0.75f, w, h * 0.7f), "Volver al menú" } };
	float bw = settings().cm(6.0f), bh = settings().cm(2.0f);
	backNowButton = { { ofRectangle(ofGetWidth() * 0.5f - bw * 0.5f, ofGetHeight() * 0.8f + settings().cm(1.6f), bw, bh), "Volver ahora" } };
}

//--------------------------------------------------------------
void ofApp::update() {
	float dt = std::min((float)ofGetLastFrameTime(), 0.1f);

	// Update token tracker (TUIO)
	token.update();

	simulator.update(dt);

	// Todos los contactos: TUIO + táctil nativo de macOS + simulador
	auto pts = token.getPoints();
	for (auto const & pair : nativeTouches)
		pts.push_back(pair.second);
	auto simPts = simulator.getPoints();
	pts.insert(pts.end(), simPts.begin(), simPts.end());

	contactCount = pts.size();
	// Modo ancla: los toques sobre un ancla se sacan antes de agrupar contactos.
	auto playPts = anchors.filter(pts);
	anchors.update();
	tracker.setGate(anchors.enabled(), anchors.activeLabels(), anchors.releaseTimes());
	tracker.update(playPts);

	// El sonido solo acompaña al juego en curso (no al menú, los resultados ni las pantallas intermedias).
	sounds.setActive(!diagnostic.active && state == APP_PLAYING && currentGame >= 0 && !games[currentGame]->isInterlude());

	// Modo diagnóstico: sin reglas de juego; el juego en curso queda en pausa.
	if (diagnostic.active) {
		diagnostic.update(playPts);
		return;
	}

	if (state == APP_MENU) {
		int chosen = updateDwell(menuButtons, dt);
		if (chosen >= 0 && menuButtons[chosen].game == -1)
			startTestMode(settings().testOrder, "modo testeo");
		else if (chosen >= 0 && menuButtons[chosen].game == -2)
			startTestMode(settings().hybridOrder, "modo híbrido", false);
		else if (chosen >= 0)
			startGame(menuButtons[chosen].game);
	} else if (state == APP_PLAYING) {
		if (launch.skipSteps > 0) { // opción de arranque --saltar: un paso por frame
			if (auto * t = dynamic_cast<Tutorial *>(games[currentGame].get())) t->skipStep();
			launch.skipSteps--;
		}
		if (auto * t = dynamic_cast<Tutorial *>(games[currentGame].get())) {
			// El paso del modo ancla del tutorial lo necesita encendido: si está apagado, se enciende
			// (queda en el registro como «Modo ancla encendido»).
			if (t->needsAnchorMode() && !anchors.enabled()) anchors.toggle();
			t->setAnchors(anchors.enabled(), anchors.activeLabels());
		}
		games[currentGame]->update(dt, tracker.forGames()); // sin los tokens inactivos (modo ancla)
		if (games[currentGame]->isFinished()) {
			state = APP_RESULTS;
			resultsTime = 0;
			for (auto & b : resultButtons)
				b.dwell = 0;
			for (auto & b : backNowButton)
				b.dwell = 0;
		}
	} else if (state == APP_RESULTS) {
		resultsTime += dt;
		if (waitsForMenuButton()) {
			// Fin del modo híbrido: el resumen queda en pantalla hasta elegir "Volver al menú".
			if (updateDwell(resultButtons, dt) >= 0) {
				testMode = false;
				goToMenu();
			}
		} else if (testMode) {
			// Modo testeo: tras unos segundos de resultados, sigue el próximo juego (o vuelve al menú)
			bool backNow = lastTestStep() && updateDwell(backNowButton, dt) >= 0;
			if (backNow || resultsTime >= settings().testResultsSec) {
				testStep++;
				if (!startTestStep()) {
					testMode = false;
					goToMenu();
				}
			}
		} else if (updateDwell(resultButtons, dt) >= 0) {
			goToMenu();
		}
	}
}

int ofApp::updateDwell(std::vector<Button> & buttons, float dt) {
	// Un token debe permanecer sobre el botón para elegirlo; evita activaciones accidentales.
	for (int i = 0; i < (int)buttons.size(); ++i) {
		bool covered = false;
		for (auto & t : tracker.getTokens())
			if (t.visible && buttons[i].rect.inside(t.pos.x, t.pos.y)) covered = true;
		buttons[i].dwell = covered ? buttons[i].dwell + dt : 0;
		if (buttons[i].dwell >= settings().menuDwellSec) {
			buttons[i].dwell = 0;
			return i;
		}
	}
	return -1;
}

void ofApp::abortGameIfRunning() {
	if (state == APP_PLAYING) Events::notifyGame(games[currentGame]->id(), "game_aborted");
}

void ofApp::startTestMode(const std::vector<std::string> & order, const std::string & name, bool autoReturn) {
	if (state == APP_SESSION_START) return;
	testAutoReturn = autoReturn;
	testOrder = order;
	testName = name;
	testMode = true;
	testStep = 0;
	if (!startTestStep()) testMode = false;
}

int ofApp::gameIndex(const std::string & id) const {
	for (int i = 0; i < (int)games.size(); ++i)
		if (games[i]->id() == id) return i;
	return -1;
}

bool ofApp::startTestStep() {
	auto & order = testOrder;
	while (testStep < (int)order.size()) {
		int i = gameIndex(order[testStep]);
		if (i >= 0) {
			startGame(i);
			return true;
		}
		ofLogWarning("ofApp") << "Juego desconocido en testOrder: " << order[testStep];
		testStep++;
	}
	return false;
}

void ofApp::startGame(int index) {
	if (state == APP_SESSION_START) return; // primero el código de la pareja
	abortGameIfRunning(); // reiniciar o cambiar de juego a la mitad cuenta como interrumpido
	currentGame = index;
	state = APP_PLAYING;
	games[index]->start();
	anchors.gameStarted(); // las anclas ya tocadas quedan registradas en el juego nuevo
}

void ofApp::goToMenu() {
	if (state == APP_SESSION_START) return;
	abortGameIfRunning();
	state = APP_MENU;
	for (auto & b : menuButtons)
		b.dwell = 0;
}

//--------------------------------------------------------------
void ofApp::exit() {
	abortGameIfRunning();
	session.exit();
	sounds.exit();
	diagnostic.exit();
}

void ofApp::draw() {
	ofBackground(Ui::background);

	if (diagnostic.active) {
		diagnostic.draw(tracker, anchors);
		simulator.draw();
		drawClock();
		return;
	}
	if (state == APP_SESSION_START) {
		drawSessionStart();
		return;
	}

	if (state == APP_MENU) {
		ofPushStyle();
		for (auto & [title, r] : menuGroups) {
			ofNoFill();
			ofSetLineWidth(1);
			ofSetColor(Ui::neutral, 110);
			ofDrawRectRounded(r, 16);
			ofSetColor(Ui::neutral);
			Ui::text(title, r.getCenter().x, r.y + settings().cm(0.8f) + settings().cm(0.6f), 0);
		}
		ofPopStyle();
		drawButtons(menuButtons);
	} else if (state == APP_PLAYING) {
		games[currentGame]->draw(tracker);
	} else if (state == APP_RESULTS) {
		games[currentGame]->drawResults();
		if (waitsForMenuButton()) {
			drawButtons(resultButtons); // sin cuenta regresiva
		} else if (testMode) {
			// En modo testeo no hay botón: cuenta regresiva al próximo juego
			auto & order = testOrder;
			int left = std::max(0, (int)std::ceil(settings().testResultsSec - resultsTime));
			std::string next;
			for (auto & g : games)
				if (testStep + 1 < (int)order.size() && g->id() == order[testStep + 1]) next = g->title();
			ofSetColor(Ui::neutral);
			Ui::text(next.empty() ? "Fin del " + testName + ". Volviendo al menú en " + ofToString(left) + " s"
								  : "Siguiente: " + next + " en " + ofToString(left) + " s",
				ofGetWidth() * 0.5f, ofGetHeight() * 0.8f, 1);
			if (next.empty()) {
				// Botón pequeño para no esperar la cuenta regresiva (token 1,5 s encima, o clic)
				auto & b = backNowButton[0];
				ofPushStyle();
				ofNoFill();
				ofSetLineWidth(2);
				ofSetColor(b.dwell > 0 ? Ui::accent : Ui::neutral);
				ofDrawRectRounded(b.rect, 10);
				ofSetColor(255);
				Ui::text(b.label, b.rect.getCenter().x, b.rect.getCenter().y, 0);
				if (b.dwell > 0) {
					ofSetColor(Ui::accent);
					Ui::ring(glm::vec2(b.rect.getRight() + settings().cm(0.9f), b.rect.getCenter().y), settings().cm(0.45f),
						b.dwell / settings().menuDwellSec, 4);
				}
				ofPopStyle();
			}
		} else {
			drawButtons(resultButtons);
		}
	}
	anchors.draw(tracker);
	if (state != APP_PLAYING) Minigame::drawTokens(tracker);

	simulator.draw();

	if (showDebug) {
		tracker.drawDebug();
		drawDebugPanel();
	}
	if (showInstructions) drawInstructionsPanel();
	drawClock();

	// Opción de arranque --capturar-cada: captura periódica de la pantalla (para revisar sin mirar)
	if (launch.captureEverySec > 0 && ofGetElapsedTimef() >= launch.nextCapture) {
		launch.nextCapture = ofGetElapsedTimef() + launch.captureEverySec;
		ofSaveScreen("capturas/captura_" + ofToString(launch.captureCount++, 3, '0') + ".png");
	}
}

// Reloj de la sesión en la esquina superior derecha, grande para que lo lea la cámara cenital.
void ofApp::drawClock() {
	if (!session.started()) return;
	// Código de la pareja pequeño arriba y tiempo grande abajo. El ancho de la caja es fijo:
	// un código largo se recorta con "…" para no empujar el reloj fuera de la pantalla.
	float w = settings().cm(7.5f), h = settings().cm(2.3f);
	ofRectangle box(ofGetWidth() - w - 12, 12, w, h);
	std::string code = session.pairCode();
	float maxW = w - settings().cm(0.6f);
	if (Ui::textWidth(code, 0) > maxW) {
		while (!code.empty() && Ui::textWidth(code + "…", 0) > maxW) {
			// Quita un carácter completo (UTF-8), para no cortar una tilde a medias.
			while (!code.empty() && ((unsigned char)code.back() & 0xC0) == 0x80) code.pop_back();
			if (!code.empty()) code.pop_back();
		}
		code += "…";
	}
	ofPushStyle();
	ofFill();
	ofSetColor(0, 0, 0, 220);
	ofDrawRectRounded(box, 8);
	ofSetColor(200);
	Ui::text(code, box.getCenter().x, box.y + h * 0.22f, 0);
	ofSetColor(255);
	Ui::text(session.clockText(), box.getCenter().x, box.y + h * 0.64f, 2);
	ofPopStyle();
}

void ofApp::drawSessionStart() {
	float cx = ofGetWidth() * 0.5f, cy = ofGetHeight() * 0.5f;
	ofSetColor(255);
	Ui::text("Código de la pareja", cx, cy - settings().cm(3.0f), 1);
	std::string shown = typedCode.empty() ? "_" : typedCode + ((int)(ofGetElapsedTimef() * 2) % 2 ? "_" : " ");
	Ui::text(shown, cx, cy, 2);
	ofSetColor(Ui::neutral);
	Ui::text("Enter para comenzar la sesión (inicia el reloj y el registro)", cx, cy + settings().cm(3.0f), 0);
}

// La fuente bitmap del panel de debug no tiene tildes: se reemplazan por letras simples.
static std::string asciiFold(std::string s) {
	static const std::vector<std::pair<std::string, std::string>> map = {
		{ "á", "a" }, { "é", "e" }, { "í", "i" }, { "ó", "o" }, { "ú", "u" }, { "ü", "u" }, { "ñ", "n" },
		{ "Á", "A" }, { "É", "E" }, { "Í", "I" }, { "Ó", "O" }, { "Ú", "U" }, { "Ñ", "N" },
	};
	for (auto & [from, to] : map)
		ofStringReplace(s, from, to);
	return s;
}

void ofApp::drawInstructionsPanel() {
	// Mismo estilo que el panel de debug, alineado a la derecha.
	std::vector<std::string> lines;
	if (state == APP_MENU || currentGame < 0) {
		lines = { "INSTRUCCIONES (I para ocultar)", "",
			"Izquierda: cada juego por separado (y el tutorial). Derecha: modo testeo y modo hibrido.",
			"Elige un minijuego para ver sus instrucciones:",
			"teclas 1/2/3, clic, o un token 1,5 s sobre el boton.",
			"Modo testeo (tecla 4): tutorial y los tres juegos seguidos, en orden fijo.",
			"Modo hibrido (tecla 5): tutorial y un solo juego por etapas que mezcla los tres.",
			"Tutorial solo (tecla 0). Flecha derecha: saltar un paso del tutorial." };
	} else {
		lines = games[currentGame]->instructions();
		lines.insert(lines.begin(), { "INSTRUCCIONES: " + ofToUpper(games[currentGame]->title()) + " (I para ocultar)", "" });
	}

	size_t maxChars = 0;
	for (auto & l : lines) {
		l = asciiFold(l);
		maxChars = std::max(maxChars, l.size());
	}
	float x = ofGetWidth() - 16 - maxChars * 8; // la fuente bitmap mide 8 px por carácter

	ofPushStyle();
	int y = session.started() ? 24 + (int)settings().cm(1.9f) + 12 : 24; // debajo del reloj
	for (auto & l : lines) {
		if (!l.empty()) ofDrawBitmapStringHighlight(l, x, y, ofColor(0, 0, 0, 180), ofColor(255));
		y += 18;
	}
	ofPopStyle();
}

void ofApp::drawDebugPanel() {
	// Texto solo ASCII: la fuente bitmap no tiene tildes.
	std::vector<std::string> lines;
	std::string screen = state == APP_MENU ? "Menu"
		: state == APP_PLAYING              ? "Jugando: " + games[currentGame]->id()
											: "Resultados: " + games[currentGame]->id();
	lines.push_back("DEBUG (D para ocultar)");
	lines.push_back("FPS " + ofToString(ofGetFrameRate(), 0) + "  |  " + screen);
	lines.push_back("Contactos: " + ofToString(contactCount) + "  |  Dedos/sueltos: " + ofToString(tracker.getFingers().size())
		+ "  |  Simulador: " + (simulator.active ? "ON" : "off")
		+ "  |  Sonido: " + (!settings().sonido.enabled ? "apagado (settings)" : sounds.isMuted() ? "silenciado (V)" : "ON"));
	{
		std::string st = std::string("Modo ancla: ") + (anchors.enabled() ? "ON" : "off");
		if (anchors.enabled())
			for (auto & z : anchors.states())
				st += "  |  " + z.label + ": " + (z.active ? "tocada" : "libre");
		lines.push_back(st);
		for (auto & w : anchors.warnings())
			lines.push_back("  AVISO: " + w);
	}
	lines.push_back("");

	auto & tokens = tracker.getTokens();
	lines.push_back("Tokens detectados: " + ofToString(tokens.size()));
	if (tokens.empty()) lines.push_back("  (ninguno)");
	for (auto & t : tokens) {
		std::string line = "  " + t.label + " #" + ofToString(t.uid)
			+ "  forma '" + std::string(1, t.rawLetter) + "'"
			+ "  " + ofToString(t.points.size()) + " pts"
			+ "  (" + ofToString(t.pos.x / settings().pxPerCm, 1) + ", " + ofToString(t.pos.y / settings().pxPerCm, 1) + ") cm";
		if (!t.visible) line += "  [perdido " + ofToString(t.missingFrames) + " frames]";
		if (anchors.enabled() && !tracker.isActive(t)) line += "  [sin ancla]";

		int g = tracker.groupIndexOf(t.uid);
		if (g >= 0 && tracker.getGroups()[g].isJoined()) {
			std::string others;
			for (int uid : tracker.getGroups()[g].uids) {
				if (uid == t.uid) continue;
				auto * o = tracker.findToken(uid);
				others += (others.empty() ? "" : ", ") + o->label + "#" + ofToString(uid);
			}
			line += "  UNIDO con " + others;
		}
		lines.push_back(line);
	}

	int joined = 0;
	for (auto & g : tracker.getGroups())
		if (g.isJoined()) joined++;
	lines.push_back("Grupos unidos: " + ofToString(joined));
	lines.push_back("");
	lines.push_back("1/2/3 juego | 4 modo testeo | 5 modo hibrido | 0 tutorial | -> saltar paso | M menu | R reiniciar | S simulador | I instrucciones | P diagnostico | K anclas | V sonido | N nueva sesion | F pantalla completa");

	ofPushStyle();
	int y = 24;
	for (auto & l : lines) {
		if (!l.empty()) ofDrawBitmapStringHighlight(l, 16, y, ofColor(0, 0, 0, 180), ofColor(255));
		y += 18;
	}
	ofPopStyle();
}

void ofApp::drawButtons(const std::vector<Button> & buttons) {
	ofPushStyle();
	for (auto & b : buttons) {
		ofNoFill();
		ofSetLineWidth(2);
		ofSetColor(Ui::neutral);
		ofDrawRectRounded(b.rect, 12);
		ofSetColor(255);
		Ui::text(b.label, b.rect.getCenter().x, b.rect.getCenter().y, 1);

		if (b.dwell > 0) {
			ofSetColor(Ui::accent);
			Ui::ring(glm::vec2(b.rect.getCenter().x, b.rect.getBottom() - settings().cm(1.0f)), settings().cm(0.5f),
				b.dwell / settings().menuDwellSec, 4);
		}
	}
	ofPopStyle();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	if (state == APP_SESSION_START) {
		if (key == OF_KEY_RETURN) {
			session.start(typedCode.empty() ? "SIN_CODIGO" : typedCode);
			state = APP_MENU;
		} else if (key == OF_KEY_BACKSPACE || key == OF_KEY_DEL) {
			if (!typedCode.empty()) typedCode.pop_back();
		} else if (key < 128 && (isalnum(key) || key == '-' || key == '_') && typedCode.size() < 12) {
			typedCode += (char)toupper(key);
		}
		return;
	}
	if (simulator.keyPressed(key)) return;

	switch (key) {
	case '1':
	case '2':
	case '3':
		testMode = false; // elegir un juego a mano sale del modo testeo
		startGame(key - '1');
		break;
	case '4':
		startTestMode(settings().testOrder, "modo testeo");
		break;
	case '5':
		startTestMode(settings().hybridOrder, "modo híbrido", false);
		break;
	case '0':
		testMode = false;
		if (gameIndex("tutorial") >= 0) startGame(gameIndex("tutorial"));
		break;
	case OF_KEY_RIGHT: // saltar un paso del tutorial (queda en el registro)
		if (state == APP_PLAYING)
			if (auto * t = dynamic_cast<Tutorial *>(games[currentGame].get())) t->skipStep();
		break;
	case 'm':
	case 'M':
		testMode = false;
		goToMenu();
		break;
	case 'r':
	case 'R':
		if (currentGame >= 0 && state != APP_MENU) startGame(currentGame);
		break;
	case 's':
	case 'S':
		simulator.active = !simulator.active;
		break;
	case 'i':
	case 'I':
		showInstructions = !showInstructions;
		break;
	case 'n':
	case 'N': // nueva sesión: cierra el registro actual y pide otro código
		testMode = false;
		abortGameIfRunning();
		session.stop();
		typedCode.clear();
		diagnostic.active = false;
		state = APP_SESSION_START;
		break;
	case 'p':
	case 'P':
		diagnostic.active = !diagnostic.active;
		if (diagnostic.active) diagnostic.resetCounters();
		break;
	case 'c':
	case 'C':
		if (diagnostic.active) diagnostic.resetCounters();
		break;
	case 'd':
	case 'D':
		showDebug = !showDebug;
		break;
	case 'v':
	case 'V': // silenciar / activar el sonido
		sounds.toggleMute();
		break;
	case 'k':
	case 'K': // modo ancla: encender / apagar (queda en el registro)
		anchors.toggle();
		break;
	case 'f':
	case 'F':
		ofToggleFullscreen();
		break;
	}
}

void ofApp::mousePressed(int x, int y, int button) {
	if (simulator.mousePressed(x, y)) return;

	// Clic directo del investigador (sin permanencia)
	if (state == APP_PLAYING) {
		if (auto * t = dynamic_cast<Tutorial *>(games[currentGame].get())) t->click(x, y); // "Siguiente"
		return;
	}
	if (state == APP_RESULTS && testMode) {
		// En una secuencia solo hay botón al final: "Volver al menú" (híbrido) o "Volver ahora"
		ofRectangle r = waitsForMenuButton() ? resultButtons[0].rect : backNowButton[0].rect;
		if (lastTestStep() && r.inside(x, y)) {
			testMode = false;
			goToMenu();
		}
		return;
	}
	auto & buttons = state == APP_MENU ? menuButtons : resultButtons;
	for (int i = 0; i < (int)buttons.size(); ++i) {
		if (!buttons[i].rect.inside(x, y)) continue;
		if (state == APP_MENU && buttons[i].game == -1)
			startTestMode(settings().testOrder, "modo testeo");
		else if (state == APP_MENU && buttons[i].game == -2)
			startTestMode(settings().hybridOrder, "modo híbrido", false);
		else if (state == APP_MENU)
			startGame(buttons[i].game);
		else {
			testMode = false;
			goToMenu();
		}
		return;
	}
}

void ofApp::mouseDragged(int x, int y, int button) {
	simulator.mouseDragged(x, y);
}

void ofApp::mouseReleased(int x, int y, int button) {
	simulator.mouseReleased();
}

//--------------------------------------------------------------
void ofApp::touchDown(ofTouchEventArgs & touch) {
	nativeTouches[touch.id] = ofVec2f(touch.x, touch.y);
}

//--------------------------------------------------------------
void ofApp::touchMoved(ofTouchEventArgs & touch) {
	nativeTouches[touch.id] = ofVec2f(touch.x, touch.y);
}

//--------------------------------------------------------------
void ofApp::touchUp(ofTouchEventArgs & touch) {
	nativeTouches.erase(touch.id);
}
