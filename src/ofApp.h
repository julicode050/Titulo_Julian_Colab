#pragma once
#include "Anchors.h"
#include "Diagnostic.h"
#include "Minigame.h"
#include "Session.h"
#include "Simulator.h"
#include "Sounds.h"
#include "Token.hpp"
#include "TokenTracker.h"
#include "ofMain.h"
#include <map>
#include <memory>
#include <vector>

enum AppState { APP_SESSION_START, APP_MENU, APP_PLAYING, APP_RESULTS };

class ofApp : public ofBaseApp {
public:
	// Opciones de arranque (main.cpp): para probar sin teclado.
	struct {
		std::string code; // "" = pedir el código como siempre
		std::string game; // "" = quedarse en el menú
		int skipSteps = 0; // pasos del tutorial a saltar al abrirlo
		std::string sequence; // "testeo" o "hibrido"
		float captureEverySec = 0; // > 0: capturas de pantalla periódicas (bin/data/capturas)
		float nextCapture = 0;
		int captureCount = 0;
	} launch;

	void setup() override;
	void update() override;
	void draw() override;
	void exit() override;
	void keyPressed(int key) override;
	void mousePressed(int x, int y, int button) override;
	void mouseDragged(int x, int y, int button) override;
	void mouseReleased(int x, int y, int button) override;

	// Native Touch Event Callbacks
	void touchDown(ofTouchEventArgs & touch) override;
	void touchMoved(ofTouchEventArgs & touch) override;
	void touchUp(ofTouchEventArgs & touch) override;

private:
	struct Button {
		ofRectangle rect;
		std::string label;
		float dwell = 0; // segundos con un token encima
		int game = -1; // índice en `games`; -1 = modo testeo, -2 = modo híbrido (o el botón de resultados)
	};

	void startGame(int index);
	int gameIndex(const std::string & id) const; // -1 si no existe
	void goToMenu();
	void layoutButtons();
	// Avanza la permanencia de tokens sobre los botones; devuelve el índice elegido o -1.
	int updateDwell(std::vector<Button> & buttons, float dt);
	void drawButtons(const std::vector<Button> & buttons);
	void drawDebugPanel();
	void drawInstructionsPanel();
	void drawClock();
	void drawSessionStart();
	void abortGameIfRunning();
	// Corre los juegos de `order` seguidos (modo testeo: menu.testOrder; modo híbrido: menu.hybridOrder).
	// autoReturn = false: al final no hay cuenta regresiva, se vuelve con el botón "Volver al menú".
	void startTestMode(const std::vector<std::string> & order, const std::string & name, bool autoReturn = true);
	bool startTestStep(); // inicia el juego del paso actual; false si ya no quedan

	// --- Input & Tracking ---
	Token token; // recepción TUIO y clasificación de formas
	std::map<int, ofVec2f> nativeTouches; // Maps touch ID to screen coords
	TokenTracker tracker;
	Anchors anchors; // modo ancla: un token solo cuenta mientras su ancla está tocada
	Simulator simulator;
	Diagnostic diagnostic;
	Session session;
	Sounds sounds; // feedback auditivo (tecla V: silenciar)
	std::string typedCode; // código de pareja mientras se escribe

	// --- Juegos ---
	std::vector<std::unique_ptr<Minigame>> games;
	int currentGame = -1;
	AppState state = APP_SESSION_START;
	std::vector<Button> menuButtons;
	std::vector<std::pair<std::string, ofRectangle>> menuGroups; // título y marco de cada grupo del menú
	std::vector<Button> resultButtons;
	std::vector<Button> backNowButton; // "Volver ahora": fin del modo testeo / híbrido, sin esperar la cuenta
	bool lastTestStep() const { return testMode && testStep + 1 >= (int)testOrder.size(); }
	bool testAutoReturn = true; // false en el modo híbrido: su resumen final espera al botón
	bool waitsForMenuButton() const { return lastTestStep() && !testAutoReturn; }
	bool showDebug = true;
	bool showInstructions = false;
	bool testMode = false; // "Modo testeo": los juegos seguidos en orden fijo
	int testStep = 0;
	std::vector<std::string> testOrder; // juegos de la secuencia en curso
	std::string testName = "modo testeo"; // para el texto "Fin del ..."
	float resultsTime = 0;
	size_t contactCount = 0; // puntos de contacto crudos del último frame
};
