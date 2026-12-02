#include "ofMain.h"
#include "ofApp.h"
#include "ofAppGLFWWindow.h"

//========================================================================
// Opciones de arranque (para probar sin teclado; sin opciones, la app arranca como siempre):
//   --codigo PAREJA   inicia la sesión con ese código (sin pasar por la pantalla del código)
//   --juego ID        abre ese juego: tutorial, ensamblaje, resonancia, marea, hibrido
//   --saltar N        salta N pasos del tutorial (como la flecha derecha)
//   --secuencia S     inicia una secuencia: testeo o hibrido (en vez de --juego)
//   --capturar-cada X guarda una captura de la pantalla cada X segundos en bin/data/capturas/
// Ejemplo: cd bin && ./Titulo_Julian_Colab.app/Contents/MacOS/Titulo_Julian_Colab --codigo PRUEBA --juego tutorial --saltar 6
int main(int argc, char * argv[]){

    ofGLFWWindowSettings settings;
    settings.setSize(1920, 1080);
    settings.monitor = 0;
    settings.windowMode = OF_FULLSCREEN;
    
    auto mainWindow = ofCreateWindow(settings);

    //run the app
    shared_ptr<ofApp> mainApp(new ofApp);
    for (int i = 1; i + 1 < argc; i += 2) {
        std::string k = argv[i], v = argv[i + 1];
        if (k == "--codigo") mainApp->launch.code = v;
        else if (k == "--juego") mainApp->launch.game = v;
        else if (k == "--saltar") mainApp->launch.skipSteps = std::max(0, atoi(v.c_str()));
        else if (k == "--secuencia") mainApp->launch.sequence = v;
        else if (k == "--capturar-cada") mainApp->launch.captureEverySec = (float)atof(v.c_str());
    }

    ofRunApp(mainWindow, mainApp);
    ofRunMainLoop();
}
