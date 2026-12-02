# Guía: correr el prototipo en un laptop Windows

Escrita el 2026-12-01. El proyecto se desarrolla en Mac con openFrameworks 0.12.1. El código no tiene nada exclusivo de macOS: no usa rutas absolutas, llamadas al sistema ni APIs de Apple, y lo de `bin/data` (settings, sonidos) es portable. Lo que cambia en Windows es **cómo se compila** y **cómo llega el tacto** a la app.

---

## Versión corta: solo con el simulador (sin pantalla táctil ni tokens)

Sirve para probar **reglas, ritmo, textos y visuales** en cualquier laptop. **No** valida la detección de los tokens físicos: el simulador genera formas perfectas.

Qué hacer:
- **Parte A:** solo los pasos 1 (push), 2 (pendrive con el proyecto y **`ofxTuio`**, que sigue siendo obligatorio porque el código lo incluye) y 4 (openFrameworks 0.12.1 para VS; Touch2Tuio no hace falta).
- **Parte B:** completa.
- **Parte C:** se salta entera. Cuando el firewall pregunte por el puerto 3333 se puede **cancelar**; el simulador funciona igual.
- **Parte D:** solo el paso 1, más un juego completo para revisar el CSV.
- Escala de pantalla: conviene 100 %. Si el laptop tiene otra resolución o escala, los juegos se ven más grandes o más chicos que en la mesa.

Controles del simulador (**S** lo activa):
- arrastrar con el mouse los tokens virtuales A y B;
- **J** une o separa;
- **Q / E** giran el último token movido;
- **Z / X** hacen aparecer o desaparecer A o B;
- con el modo ancla encendido, las anclas se "tocan" con un clic (**K** apaga el modo ancla).

---

## Parte A — En el Mac, antes de ir (la noche anterior)

1. **Subir lo último a GitHub.** Revisar con `git status` que no haya cambios sin commit y hacer `git push` de la rama `testeo`. En Windows se baja con `git clone` (o el ZIP desde github.com, rama `testeo`).
2. **Copiar a un pendrive** (por si en Windows no hay internet o no hay acceso a GitHub):
   - la carpeta del proyecto completa: `OF2025/apps/myApps/Titulo_Julian_Colab` (sin `obj/` ni `bin/*.app`, que son del Mac);
   - **el addon `ofxTuio`**: `OF2025/addons/ofxTuio`. **No está en el repositorio ni viene con openFrameworks.** Sin él no compila.
   - Opcional: `bin/data/registros/`, si se quieren los registros anteriores (no están en Git).
3. **Anotar cómo llega el TUIO en el Mac.** La app no lee la pantalla directamente: escucha TUIO por UDP en el **puerto 3333** (`src/Token.cpp`). Anotar qué programa traduce los toques de la ViewSonic a TUIO en el Mac y con qué ajustes (host, puerto). En Windows hay que replicarlo (Parte C).
4. **Bajar los instaladores al pendrive**, si se puede (son pesados):
   - openFrameworks **0.12.1 para Visual Studio**: `of_v0.12.1_vs_release.zip` (openframeworks.cc/download). Tiene que ser la **misma versión**.
   - Visual Studio 2022 Community (instalador web; igual necesita internet).
   - Un puente táctil → TUIO para Windows (ver Parte C), por ejemplo **Touch2Tuio**.
5. **Sacar una foto del panel de diagnóstico (tecla P) y del modo debug (tecla D)** con los tokens funcionando en el Mac. Sirve para comparar en Windows.

---

## Parte B — Instalar y compilar en Windows

Calcular **1 a 1,5 h** la primera vez, sobre todo por la instalación de Visual Studio.

1. **Visual Studio 2022 Community.** En el instalador marcar la carga de trabajo **«Desarrollo para el escritorio con C++»**. Si openFrameworks lo pide, agregar también el SDK de Windows 10/11.
2. **openFrameworks.** Descomprimir `of_v0.12.1_vs_release` en una ruta corta, **sin espacios ni tildes**, por ejemplo `C:\of\`. Las rutas largas o con espacios dan errores raros al compilar.
3. **Addon.** Copiar `ofxTuio` a `C:\of\addons\ofxTuio`. `ofxOsc` y `ofxXmlSettings` ya vienen incluidos.
4. **Proyecto.** Poner la carpeta del proyecto en `C:\of\apps\myApps\Titulo_Julian_Colab` (misma profundidad que en el Mac: `apps/myApps/<proyecto>`).
5. **Generar el proyecto de Visual Studio.** Abrir `C:\of\projectGenerator\projectGenerator.exe` → *Import* → elegir la carpeta del proyecto → revisar que aparezcan los tres addons (ofxOsc, ofxTuio, ofxXmlSettings) → **Update**. Esto crea `Titulo_Julian_Colab.sln`. El `Makefile` y el proyecto de Xcode no se usan en Windows.
6. **Compilar.** Abrir el `.sln` en Visual Studio, elegir **Release** y **x64** arriba, y apretar *Local Windows Debugger* (o Ctrl+F5). La primera vez compila todo openFrameworks y tarda varios minutos.
7. **Si sale un error de compilación**, suele ser algo menor: Clang (Mac) acepta cosas que el compilador de Microsoft no (un `#include` que falta, como `<algorithm>` o `<cmath>`, o `M_PI` sin definir). Copiar el error y pedírselo a Claude; se arregla en minutos.

El ejecutable queda en `bin\Titulo_Julian_Colab.exe` y usa la misma carpeta `bin\data` (settings, sonidos, registros).

---

## Parte C — El tacto: el punto crítico

La ViewSonic TD2455 funciona en Windows como pantalla táctil nativa (multitáctil HID), pero eso **no le llega a la app**: la app solo escucha **TUIO en UDP 3333**. Hace falta un programa que traduzca los toques de Windows a TUIO:

- **Touch2Tuio** (gratuito, de código abierto): toma los toques de Windows y los manda como TUIO a `127.0.0.1:3333`. Revisar su README para el modo de uso.
- O **TouchDesigner** (gratis para uso no comercial), si en el Mac ya se usa: el operador *Multi Touch In* más una salida OSC/TUIO.
- O el software de la pantalla, si ofrece salida TUIO.

Ajustes de Windows a revisar:
1. **Firewall:** la primera vez que corra la app (y el puente), Windows pregunta si permite el acceso a la red. **Permitir** en redes privadas. Si no, no llega nada por UDP.
2. **Escala de pantalla al 100 %:** Configuración → Pantalla → Escala. Con 125 % o 150 % la ventana y las coordenadas no calzan con `pxPerCm` (36,43), y los anclas y las medidas en cm quedan corridos.
3. **Resolución 1920 × 1080** y la ViewSonic como **pantalla principal**. La app abre a pantalla completa en el monitor 0 (`src/main.cpp`).
4. **Gestos táctiles de Windows:** desactivar los gestos de borde y de tres o cuatro dedos (Configuración → Bluetooth y dispositivos → Pantalla táctil), y las «respuestas visuales» de toque. Un token apoyado cerca del borde puede abrir menús del sistema.
5. **Toque = clic:** en Windows cada toque también genera un clic del mouse, y la app acepta clics (botones del menú, «Volver ahora», simulador). Si aparecen selecciones que nadie pidió, es esto. Hay que contarle a Claude para filtrarlo en el código.
6. **Energía:** desactivar la suspensión y el apagado de pantalla durante las sesiones.

---

## Parte D — Verificación en la mesa (en este orden)

1. **Sin pantalla táctil:** abrir la app, tecla **S** (simulador) y jugar con el mouse. Confirma que compiló bien y que lee `settings.json` y los sonidos (tecla **V** silencia).
2. **Con el puente TUIO:** tecla **P** (diagnóstico). Al apoyar un dedo deben aparecer contactos. Si no aparece nada, revisar el puerto 3333, el firewall y que el puente esté corriendo.
3. **Tokens:** tecla **D** (debug) y apoyar A y B. Deben reconocerse como en el Mac (comparar con las fotos de la Parte A). Medir con una regla que un objeto de 10 cm en pantalla mida 10 cm; si no, la escala de Windows no está al 100 %.
4. **Anclas:** tocar las anclas A y B y probar la unión.
5. **Un juego completo** (teclas 1, 2 o 3) y revisar que se escriba el CSV en `bin\data\registros`.

Atajos útiles: **S** simulador · **P** diagnóstico · **D** debug · **K** modo ancla · **V** sonido · **M** menú · **N** nueva sesión · **0** tutorial · **1–3** juegos · **4** modo testeo · **5** modo híbrido.

---

## Si algo falla

| Síntoma | Causa probable |
|---|---|
| No compila: `ofxTuio.h` no encontrado | Falta `ofxTuio` en `C:\of\addons`, o no se marcó en el Project Generator |
| Compila pero la ventana sale negra o sin sonidos | Se ejecutó desde otra carpeta; el `.exe` tiene que estar en `bin\` junto a `data\` |
| No llega ningún toque | Puente TUIO apagado, puerto distinto de 3333, o el firewall lo bloquea |
| Los toques llegan corridos o a otra escala | La escala de Windows no está al 100 %, o la ViewSonic no es la pantalla principal |
| Se eligen botones solos | Windows convierte los toques en clics (Parte C, punto 5) |
| Los tokens no se reconocen, pero los dedos sí | Comparar en el diagnóstico las distancias entre puntos con las del Mac; el puente puede estar suavizando o fundiendo contactos |
