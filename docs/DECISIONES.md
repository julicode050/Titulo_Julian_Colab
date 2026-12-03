# Registro de decisiones

Decisiones técnicas y de diseño del prototipo, en orden cronológico. Cada entrada indica qué se decidió, por qué, y quién lo decidió o qué lo motivó. Es la fuente del apartado "Decisiones" de cada reporte de progreso (`docs/reportes/`).

Formato: `### AAAA-MM-DD · Título` y luego **Decisión**, **Motivo** y, cuando aplica, **Commit** o **Reemplaza a**.

---

### 2026-10-01 · Reutilizar la detección capacitiva existente
**Decisión:** conservar sin reimplementar la recepción TUIO y el clasificador de formas (`Token::classifyShape`) del prototipo anterior. Construir encima un módulo de seguimiento (`TokenTracker`).
**Motivo:** el brief la define como la pieza más valiosa y validada del proyecto.
**Commit:** `2acff32`

### 2026-10-01 · Detección provisoria de tokens "unidos"
**Decisión:** dos tokens cuentan como unidos si sus contactos se funden en un grupo de 6 o más puntos (el grupo se divide con k-means para conservar la identidad de cada token), o si sus centros están a menos de 5 cm. La unión se confirma tras 5 cuadros y la separación tras 10.
**Motivo:** la detección existente solo reconocía tokens individuales, y al juntarlos se perdía la identidad de ambos. Julián acordó esta solución provisoria hasta fabricar tokens que se reconozcan como unidad al encajarse.
**Limitación aceptada:** no distingue "encajados" de "muy cerca".
**Commit:** `2acff32`

### 2026-10-01 · Tokens B y C como el mismo token físico
**Decisión:** mapear las letras `B` y `C` del clasificador al token físico B (`tokenLetters` en `settings.json`), sin modificar el clasificador.
**Motivo:** el clasificador etiqueta los triángulos isósceles como B o C según la rotación. Fence Builder ya aceptaba ambas letras para el mismo token.
**Commit:** `2acff32`

### 2026-10-01 · Parámetros en un archivo externo, en centímetros
**Decisión:** todos los umbrales y valores de juego viven en `bin/data/settings.json`, editable sin recompilar. La escala es 36,5 px/cm (1080 px / ~29,6 cm de alto). Ninguna regla compara contra un número fijo de tokens: se usan umbrales (`minJoinedTokens`, `fusionMinTokens`, `joinedMinPoints`).
**Motivo:** requisito del brief (número de piezas configurable) y necesidad de calibrar en bodystorming.
**Commit:** `2acff32`

### 2026-10-01 · Punto central de eventos para logging futuro
**Decisión:** todos los eventos de tokens (aparece, se retira, se une, se separa) y de juego pasan por `src/Events.h`. No se escribe ningún archivo.
**Motivo:** el brief excluye el logging automático en este sprint, pero pide que agregarlo después sea un cambio aislado.
**Commit:** `2acff32`

### 2026-10-01 · Simulador de escritorio
**Decisión:** agregar tokens virtuales A y B (tecla S) que generan puntos de contacto sintéticos y pasan por la misma detección que los tokens reales.
**Motivo:** probar sin la pantalla táctil ni los tokens, incluida la unión, que el hardware actual aún no produce.
**Commit:** `2acff32`

### 2026-10-01 · Eliminar Fence Builder, 2 tokens, textos en español
**Decisión:** se elimina el juego anterior. Se diseña para 2 tokens, uno por persona ("por ahora"). Los textos de pantalla van en español y la selección del menú se hace manteniendo un token 1,5 s sobre el botón.
**Motivo:** decisiones de Julián al revisar el brief. La permanencia sobre el botón evita activaciones accidentales, igual que la corrección `d6f2b1a` del prototipo anterior.
**Commit:** `2acff32`

### 2026-10-01 · Zona central de Ensamblaje de 6 cm de radio
**Decisión:** radio de 6 cm, ajustable.
**Motivo:** el brief pide ~25–30 cm de radio, pero la pantalla mide ~29,6 cm de alto, así que esa zona la cubriría entera.
**Commit:** `2acff32`

### 2026-10-01 · Reglas iniciales de los minijuegos (ambigüedades del brief)
**Decisión:**
- **Ensamblaje:** cada token lleva un fragmento a la vez. El éxito se mide como tiempo por ciclo. Un token que ya está sobre un fragmento al empezar el ciclo no puede recogerlo hasta salir de él.
- **Resonancia:** distancias de 6, 14 y 24 cm entre nodos individuales, repartidas en partes iguales y barajadas con semilla fija. Un par unido también activa nodos individuales.
- **Marea:** 1 token sostiene un punto en modo bajo; dos tokens sin unirse también cuentan como modo bajo. Un punto desaparece al vaciarse o a los 40 s. La fusión de puntos depende de `fusionMinTokens` (4).
**Motivo:** el brief dejaba estos puntos abiertos. Julián pidió completarlos y revisarlos durante las pruebas (ver `PENDING.md`).
**Commit:** `2acff32`

### 2026-10-03 · Ensamblaje: fragmentos sueltos hasta unir (revertida)
**Decisión:** al entrar a la zona, el fragmento se suelta y queda flotando. Se fusionan todos cuando los tokens se unen.
**Motivo:** en una prueba de bodystorming, Julián vio que la figura se armaba con un solo token, contrario al punto 7.1 del brief.
**Commit:** `b430cdf` · **Reemplazada el mismo día** (ver la entrada siguiente).

### 2026-10-03 · Ensamblaje: un fragmento fijado por unión
**Decisión:** el token sigue llevando su fragmento dentro de la zona. Al unirse con otro token dentro de la zona, se fija ese fragmento. Para fijar el siguiente, los tokens deben separarse y volver a unirse.
**Motivo:** en la prueba de Julián, la versión anterior soltaba el fragmento en el borde de la zona y no se podía volver a recoger, lo que hacía imposible completar el nivel. Además, esta regla implementa su idea de mecánica para aumentar la codependencia.
**Reemplaza a:** "fragmentos sueltos hasta unir".
**Commit:** `ac5b32b`

### 2026-10-03 · Panel de diagnóstico en pantalla
**Decisión:** panel arriba a la izquierda (tecla D) con cada token detectado: etiqueta, ID, letra cruda del clasificador, puntos de contacto, posición en cm y si está unido.
**Motivo:** pedido de Julián para las pruebas en la mesa.
**Commit:** `b430cdf`

### 2026-10-04 · No actualizar openFrameworks
**Decisión:** mantener openFrameworks 0.12.1.
**Motivo:** ya es la última versión estable, y cambiar de versión durante la tesis solo agrega riesgo.

### 2026-10-04 · Escala de pantalla según especificación del fabricante
**Decisión:** `pxPerCm` = 36,43, calculado a partir del pixel pitch de la ViewSonic TD2455 (modelo VS17978): 0,2745 mm, área visible 527 × 296,5 mm.
**Motivo:** reemplaza la estimación de 36,5 px/cm, hecha con medidas tomadas a mano. Los 50,3 cm de ancho medidos no calzaban con el panel; el ancho visible real es de 52,7 cm.

### 2026-10-04 · Ensamblaje: calce de rompecabezas por posición
**Decisión:**
- Cada pieza tiene un único lugar en la figura. Las figuras se cortan en ángulos irregulares (entre 0,6 y 1,4 veces el reparto parejo), así cada pieza tiene una forma propia.
- Una pieza se fija solo si el token que la lleva está sobre su lugar (a menos de 3,5 cm) al momento de la unión.
- Si el lugar es incorrecto, la pieza tiembla y se tiñe de rojo, y la unión no se gasta: unidos, pueden deslizarse al lugar correcto.
- Los contornos de cada lugar se ven en los primeros ciclos y se desvanecen hasta dejar solo la silueta.
**Motivo:** Julián pidió que hubiera calce de rompecabezas, en vez de que cualquier pieza sirviera en cualquier lugar. Se eligió calce por posición (no por rotación) para mantener la regla explicable en una frase.
**Commit:** `c4d9fd0`

### 2026-10-04 · Ensamblaje: figura y zona más grandes
**Decisión:** la figura pasa de 4,5 a 8,5 cm de radio y la zona de 6 a 10,5 cm. Las piezas esperan en columnas a ambos lados de la zona. Para fijar, solo el token que lleva la pieza debe estar dentro de la zona.
**Motivo:** con la figura chica, los lugares quedaban a 2–3 cm entre sí, menos que el ancho del token, así que apuntar a uno era impracticable. Exigir que ambos tokens estuvieran en la zona hacía que una unión hecha desde afuera, junto a un lugar del borde, se ignorara sin ninguna respuesta. Julián probará estas medidas con los tokens reales la semana del 2026-10-05.
**Commit:** `c4d9fd0`

### 2026-10-04 · Calce por rotación queda como opción futura
**Decisión:** no implementar por ahora el calce por rotación de la pieza. Queda anotado en `PENDING.md`.
**Motivo:** el token A (triángulo equilátero) no permite distinguir su rotación en pasos de 120°, y los tokens unidos giran juntos. Se reevaluará con los nuevos tokens.

### 2026-10-04 · Panel de instrucciones (tecla I)
**Decisión:** con la tecla I se muestra arriba a la derecha el objetivo, la mecánica y la condición para ganar del minijuego en curso. Empieza oculto. El texto se arma con los valores actuales de `settings.json`, así no queda desactualizado al calibrar. La línea de atajos del panel de debug ya no repite "debug".
**Motivo:** pedido de Julián para las pruebas. Es una ayuda para el investigador; el brief pide evitar instrucciones largas para los participantes, por eso empieza oculto.

### 2026-10-04 · Ensamblaje: los cortes de las figuras siguen siendo aleatorios (por ahora)
**Decisión:** se mantienen aleatorios, en cada sesión, los ángulos de corte de las figuras y la posición inicial de las piezas. Queda pendiente evaluar una semilla fija, como ya tienen Resonancia y Marea.
**Motivo:** hallazgo del reporte del 04-10. Con el calce de rompecabezas, la dificultad de cada ciclo depende de la forma de las piezas, así que dos grupos pueden enfrentar figuras de distinta dificultad y sus sesiones no son directamente comparables. Para el bodystorming no es un problema, pero conviene resolverlo antes de las sesiones con participantes.
**Commit:** `c4d9fd0` (introdujo los cortes irregulares).

### 2026-10-15 · Diseño de los tokens A y B (versión 1)
**Decisión:**
- **A:** triángulo equilátero de 30 mm.
- **B:** triángulo escaleno (35 / 15 / 23,25 mm).
- Almohadillas de Ø5 mm.
- Al encajar, los patrones se superponen y los 6 puntos quedan intercalados en un arreglo aproximadamente circular de 42,5 × 38,2 mm. B1 se ubicó a 35 mm de B3 (no a 30) para que ningún par de puntos quede a menos de 11 mm entre centros.

Especificación completa en `docs/TOKENS.md`.
**Motivo:** reducir la huella del par unido, que pasa a ocupar casi lo mismo que un token, y lograr que el par encajado sea reconocible como unidad. El análisis en el computador mostró que solo el reparto correcto de los 6 puntos calza con las medidas de A y B (99,8 % de acierto con 1 mm de error por punto). En la primera versión, con B1 a 30 mm, dos puntos quedaban a 7,8 mm entre centros, con riesgo de que la pantalla los fundiera en un solo toque.
**Pendiente:** probar con probetas la separación de 11 mm y el registro de almohadillas de Ø5 mm, e implementar el reconocimiento por calce de medidas en `TokenTracker`.

### 2026-10-15 · Reconocimiento del par encajado por calce de medidas
**Decisión:**
- Cuando un grupo tiene 6 puntos, `TokenTracker` prueba los 10 repartos posibles en dos tríos y elige el que mejor calza con las medidas conocidas de A y B (`tokenSidesMm`).
- Si los centros resultantes están a la distancia de encaje (13,2 ± 3 mm), el par cuenta como **encajado**. Si no, solo están cerca.
- Si los puntos no calzan con los tokens nuevos, se usa el método anterior (separación espacial), para que los tokens actuales sigan funcionando.
- Se desactiva la unión por proximidad (`joinDistanceCm` = 0).
- El simulador incorpora las formas nuevas (tecla T para alternar con las actuales).
**Motivo:** con los tokens nuevos, los puntos de A y B quedan intercalados y la separación espacial los mezclaría. El calce de medidas además permite distinguir "encajados" de "muy cerca", una limitación abierta desde el inicio. La unión por proximidad se desactiva porque contaba como unidos a dos tokens solo cercanos. Con los tokens actuales no se pierde nada: al juntarse, sus contactos ya se funden en un grupo.
**Verificación:** en el simulador, el par encajado se reconoció como unido con cada punto asignado a su token, también tras girarlo 180°. Dos tokens nuevos a 45 mm (contactos en el mismo grupo) no se dieron por unidos, y los tokens actuales siguieron uniéndose. Falta verificarlo con los tokens reales.
**Rama:** `tokens-v1`.

### 2026-10-15 · La rama `tokens-v1` queda separada de `main` hasta probar con tokens reales
**Decisión:** el reconocimiento de los tokens nuevos queda en la rama `tokens-v1`, sin fusionar con `main`. Julián hará el merge después de probarlo con los tokens fabricados.
**Motivo:** el cambio solo se verificó en el simulador. `main` conserva la detección que funciona con los tokens actuales mientras los nuevos no existan físicamente.

### 2026-11-09 · Cambio en la investigación: comparación encajados vs. separados
**Decisión:**
- **Hipótesis:** la calidad de la interacción de una pareja es mayor cuando trabaja con los tokens encajados que cuando trabaja separada. La comparación se hace dentro de cada pareja.
- **El software no fuerza la unión:** la pareja elige cuándo encajarse. La única excepción es fijar piezas en Ensamblaje Progresivo.
- **El encaje debe ser fácil:** las fallas técnicas contaminarían la comparación.
- **Registro de eventos automático**, con formato fijo para analizarlo en Excel.
**Motivo:** redefinición del diseño de investigación por parte de Julián. Reemplaza la exclusión del logging automático del brief original.

### 2026-11-10 · Plan de trabajo en `tokens-v1`; aislamiento eléctrico al encajar; "Modo testeo"
**Decisión:**
- Las tareas del plan del 09-11 se hacen en la rama `tokens-v1`, porque dependen del reconocimiento del par encajado, que solo existe ahí. Se fusiona con `main` al validar con los tokens reales.
- **Aislamiento eléctrico:** cada token solo se detecta mientras su dueño lo toca, también estando encajados. Si una persona suelta su token encajado, el software registra una separación. Julián identificará esos casos al revisar el registro y el video; el software no intenta distinguirlos.
- **Orden de los juegos:** el menú suma un cuarto botón, "Modo testeo", que corre Ensamblaje, Resonancia y Marea seguidos y en ese orden. Los botones de cada juego se mantienen.
**Motivo:** respuestas de Julián del 10-11.

### 2026-11-10 · Modo diagnóstico (tecla P)
**Decisión:** un modo aparte, sin reglas de juego, para las probetas y la prueba de agarre. Muestra:
- cada contacto crudo, con un número estable y su posición en mm;
- las distancias entre contactos, de centro a centro y de borde a borde;
- el mínimo y el máximo de contactos de los últimos 5 s, y cuántos contactos aparecieron, desaparecieron o duraron menos de 0,5 s, para detectar parpadeos;
- qué reconoce el sistema: A, B (leído como E) o el par encajado;
- un registro con hora de las apariciones y desapariciones de contactos y tokens.

La tecla C reinicia los contadores. Mientras está activo, el juego queda en pausa.
**Motivo:** tarea 1 del plan del 09-11; se necesita antes de fabricar los tokens.

### 2026-11-10 · Registro automático de eventos y reloj de sesión
**Decisión:**
- **Inicio de sesión:** al abrir la app se pide el código de la pareja. Desde ese momento corren un único reloj, visible en la **esquina superior derecha** («P01 mm:ss»), y un CSV por sesión con el formato fijo de la planilla: `Pareja;Juego;t (s);Evento;Token`, separador «;», coma decimal y UTF-8 con BOM. El separador, el decimal y la carpeta están en `settings.json`.
- **Textos de eventos:** los de la lista fija, más **«Juego interrumpido»**, a pedido de Julián, cuando se sale de un juego a la mitad.
- **Token de cada evento:**
  - «Pieza fijada» y uniones o separaciones: Par;
  - «Nodo completado»: A, B o Par, según quién lo activaba;
  - el resto: No aplica.
- **Qué no se registra:**
  - «Punto perdido» solo cuando un punto se vacía, no cuando expira;
  - el primer «Cambio de fase» de Resonancia, que coincide con el inicio del juego;
  - nada fuera de los juegos.
- **Archivo aparte:** las apariciones y desapariciones de tokens van a un segundo archivo.
- **Privacidad:** los registros quedan fuera de Git, para no subir datos de participantes a GitHub.

**Motivo:** tarea 2 del plan del 09-11. Los datos se analizarán en Excel y se sincronizan con el video de la cámara cenital mediante el reloj.

### 2026-11-10 · Marea: el par rinde 2,5 veces un token y perder un punto cuesta
**Decisión:**
- El par llena a 0,125/s (antes 0,15) y puntúa 2,5/s (antes 4); un token sigue en 0,05/s y 1/s.
- Un punto que se vacía descuenta 10 puntos (`lostPointPenalty`); uno que expira no cuesta nada.
- La pérdida se muestra con un «−10» rojo sobre el punto y en la pantalla de resultados.
**Motivo:** el código confirmó que unirse siempre convenía. El par llenaba 3 veces más en bruto, pero 11 veces más en neto una vez restado el decaimiento, y puntuaba 4 veces más; además, perder un punto no tenía costo. Con la nueva hipótesis (09-11), la pareja debe elegir de verdad cuándo unirse:
- con un solo punto activo, unirse conviene (2,5 contra 1 por segundo);
- con dos puntos, separarse conviene (≈30 contra 27,5 en los ~15 s que tarda en vaciarse el punto desatendido).

Valores aprobados por Julián; quedan por calibrar en bodystorming.

### 2026-11-10 · Resonancia: nodo doble opcional y de mayor valor, ciclos de 20 s
**Decisión:**
- Se elimina la fase doble separada. Cada ciclo tiene **3 a 4 nodos individuales** (1 punto) y **1 nodo doble opcional** al centro (3 puntos).
- Son **6 ciclos de 20 s (2 minutos)**. Julián pidió 2 minutos; la propuesta inicial eran 12 ciclos, unos 4 minutos.
- Se mantiene la distancia variable entre nodos individuales (6, 14 y 24 cm, semilla fija, cada distancia dos veces). Si 4 nodos no caben a la distancia del ciclo, se usan menos nodos en vez de achicar la distancia. A 24 cm siempre quedan 3, porque 4 no caben en los 29,6 cm de alto.
- Los nodos individuales quedan a 7 cm o más del nodo doble.
- Se muestra el puntaje durante el juego y en los resultados.
- «Cambio de fase» en el registro marca ahora el inicio de cada ciclo.

**Motivo:** el código confirmó que, en la fase doble, el único nodo disponible exigía unirse, así que la unión era obligatoria y valía lo mismo que un nodo individual. Con la nueva hipótesis (09-11), unirse debe ser una elección. En 20 s no alcanza a hacerse todo unidos, así que conviene repartirse los nodos individuales y unirse para el doble.

### 2026-11-10 · "Modo testeo": los tres juegos seguidos en orden fijo
**Decisión:** cuarto botón en el menú (y tecla 4) que corre Ensamblaje → Resonancia → Marea. Entre un juego y otro se muestran sus resultados durante 8 s con una cuenta regresiva; después del último se vuelve al menú. El orden y la pausa están en `settings.json`. Los botones de cada juego por separado se mantienen. Elegir un juego a mano, o presionar M o N, sale del modo testeo. Se confirmó en el código que Ensamblaje fija una pieza por unión; no se modificó.
**Motivo:** tarea 5 del plan del 09-11. Julián pidió mantener el menú y sumar el modo testeo como cuarta opción.

### 2026-11-10 · Tolerancia a pérdidas breves de contacto, en segundos
**Decisión:**
- Las tolerancias pasan de cuadros a segundos y quedan en `settings.json`:
  - **0,5 s** para un token: puede desaparecer ese tiempo sin contar como retirado (antes 15 cuadros, ~0,25 s);
  - **0,75 s** para el par: tiempo sin encaje antes de contarse como separado (antes 10 cuadros, ~0,17 s).
- Mientras dura la tolerancia, el token sigue contando en su última posición en los tres juegos. Antes, en Resonancia el nodo empezaba a vaciarse y en Marea el punto perdía el modo bajo de inmediato.
- Las desapariciones y separaciones confirmadas se registran con la hora en que **empezaron**, para coincidir con el video.

**Motivo:** tarea 6 del plan del 09-11: que reacomodar la mano no cuente como separación, porque eso contaminaría la comparación entre trabajo encajado y separado. Los valores son provisorios hasta probarlos con los tokens reales.

### 2026-11-30 · Tokens fabricados: A equilátero, B isósceles
**Decisión:** los tokens fabricados son un triángulo **equilátero (A)** y uno **isósceles (B)**, en vez del B escaleno (15 / 23,25 / 35 mm) de docs/TOKENS.md v1. Empiezan las pruebas con los tokens reales (tarea 7).
**Motivo:** decisión de Julián en la fabricación. Pendiente: medir las distancias reales entre almohadillas para actualizar `tokenSidesMm` e `interlockedCentroidDistMm`, y verificar con el modo diagnóstico qué letra reconoce el sistema para B.

### 2026-11-30 · Modo diagnóstico con datos de calibración de los tokens
**Decisión:** el modo diagnóstico (P) muestra, bajo cada token, sus 3 lados en mm y a qué token se parece (error en mm contra A y contra B, según `tokenSidesMm`). Con exactamente 6 contactos muestra el mejor reparto en A y B, su error frente a `pairFitTolMm` y la distancia entre los dos centros frente a `interlockedCentroidDistMm` ± `interlockedTolMm`; se muestra aunque el sistema no reconozca el par, para poder calibrar. No cambia la detección.
**Motivo:** los tokens fabricados (A casi equilátero, B isósceles, encajan uno al lado del otro) no coinciden con el diseño v1; hay que medir sus valores reales en la mesa antes de ponerlos en `settings.json`.

### 2026-11-30 · Identificar un token solo por sus lados: en espera
**Decisión:** no se implementa por ahora. Se propuso reconocer A y B (cuando están solos) comparando sus lados con `tokenSidesMm`, en vez de la letra del núcleo antiguo, porque A fabricado es casi equilátero (lados 23,6 / 23,6 / 26 mm) y el núcleo lo llama equilátero solo si sus lados difieren menos de ~3,7 mm.
**Motivo:** Julián no está seguro de que sea el cambio correcto. Se decide con los datos del modo diagnóstico: si A se lee como B, se retoma.

### 2026-11-30 · Token B con 3 almohadillas: se anula la del medio
**Decisión:** el token B fabricado tiene 4 almohadillas; se anula la del medio (la más cercana a A al encajar) y B queda como el isósceles de 3 almohadillas que se planeó al principio (lados medidos ≈ 19,4 / 20,5 / 33,5 mm). La 4ª almohadilla queda como respaldo si el isósceles falla.
**Motivo:** en la primera prueba en la mesa (30-11), con 4 almohadillas:
- B se leía como cuadrilátero ('I'/'J'), que no corresponde a ningún token;
- el par encajado sumaba 7 contactos, y el reconocimiento del par supone 3 + 3. Al fallar, se usaba la regla antigua (6 o más contactos juntos = unidos), y por eso marcaba "encajado" también lado a lado, en diagonal y separados;
- si B perdía la almohadilla de la punta, las otras 3 formaban un triángulo parecido a A (~27 / 27 / 32 mm).

Con 3 almohadillas no hace falta cambiar el reconocimiento del par, y perder una almohadilla deja 2 puntos, que el sistema ignora. En las fotos, la distancia entre el centro de A y el del isósceles de B encajados fue 59,2–60,1 mm, y las posiciones incorrectas dieron 47, 68 y 75 mm.

### 2026-11-30 · Calibración de la detección con las medidas de los tokens fabricados
**Decisión:** valores nuevos en `settings.json`, medidos en la mesa con el modo diagnóstico:
- lados de A **26,8 / 28,9 / 30,6 mm** (10 lecturas) y de B **19,4 / 20,5 / 33,5 mm** (11 lecturas, sin la almohadilla del medio). Son ~4 mm más que en el plano: la pantalla ubica el contacto en otro punto de la almohadilla alargada;
- encajados, distancia entre el centro de A y el de B **59,6 ± 2 mm** (antes 13,2 ± 3, del diseño v1);
- distancia de agrupación de contactos **150 → 220 px** (~60 mm): encajados, las almohadillas más cercanas de A y B quedan a 46–50 mm;
- **se apaga la regla antigua** «6 o más contactos juntos = unidos» (`proximityJoinFallback` = false). Solo decide el reconocimiento del par. Los grupos que no se reconocen igual se dividen en tokens, pero no cuentan como unidos. Se prefirió esto a subir `joinedMinPoints` a 99, porque así un grupo mal leído no se convierte en un token de 6 puntos.

**Motivo:** con los valores del diseño v1 el par nunca se reconocía, y la regla antigua marcaba "encajado" también lado a lado, en diagonal y separados.

### 2026-11-30 · Encaje: también se comprueba la geometría rígida
**Decisión:** además de la distancia entre centros, el par cuenta como encajado solo si las distancias del centro de A a las 3 almohadillas de B (ordenadas) son **58,3 / 59,0 / 66,6 mm ± 2,5** (`interlockedPadDistMm`, `interlockedPadTolMm`; vacío = no se comprueba). El modo diagnóstico muestra estas distancias.
**Motivo:** la distancia sola acepta cualquier giro relativo a ~60 mm. En el encaje correcto la punta de B queda siempre ~8 mm más lejos que las otras dos almohadillas (5 fotos, variación < 1,5 mm); en diagonal dio 51 / 70 / 84 mm.

### 2026-11-30 · Cada token se identifica por sus lados (antes «en espera»)
**Decisión:** un trío de contactos se etiqueta como el token de `tokenSidesMm` al que más se parecen sus lados, si el error medio es ≤ 3,5 mm (`singleFitTolMm`). Si no se parece a ninguno, se usa la letra del clasificador, como antes. `classifyShape` no se modificó.
**Motivo:** en la prueba en la mesa A se leyó 3 veces como 'C' (isósceles) y una vez quedó etiquetado como B. Por lados, A siempre estuvo a 1,3–3 mm de su medida y a 7–9 mm de la de B. Julián aprobó el cambio con los datos de la prueba.

### 2026-12-01 · La almohadilla del medio de B se quita físicamente, no por software
**Decisión:** Julián quita el contacto físico de la almohadilla del medio de B. Se descartó ignorarla por software, que habría consistido en probar a quitar cada contacto del grupo y quedarse con el reparto que coincide con A y B.
**Motivo:** quitarla físicamente no requiere cambiar el código y elimina el riesgo de que B, si pierde la punta del isósceles, forme con la almohadilla del medio un triángulo parecido a A. El software no puede resolver ese riesgo.

### 2026-12-01 · Ensamblaje: unidos pueden fijar varias piezas sin separarse
**Decisión:** mientras estén unidos, los tokens pueden fijar todas las piezas que quieran: llevan una a su lugar, se fija, toman la siguiente, y así. Fijar sigue requiriendo estar unidos. La regla anterior queda como opción (`ensamblaje.onePiecePerUnion`, ahora `false`).
**Motivo:** con la regla «un fragmento fijado por unión» (03-10) había que separarse después de cada pieza. Eso contradice la regla del 09-11 de que la pareja elige cuándo y cuánto tiempo estar encajada. Además, en la prueba PR01 cada unión iba seguida de una «Separación voluntaria» medio segundo después que en realidad forzaba el juego, y eso ensuciaba el dato. Unirse sigue teniendo costo: unidos llevan una pieza a la vez y separados pueden llevar dos.
**Reemplaza a:** "un fragmento fijado por unión" (2026-10-03).

### 2026-12-01 · Ensamblaje: pausa entre rondas de 5,2 s a 2,3 s
**Decisión:** animación de ensamblado 1,2 → 0,8 s (`assembleAnimSec`) y tiempo de la ronda en pantalla 4 → 1,5 s (`resultShowSec`).
**Motivo:** pedido de Julián tras su prueba con los tokens reales: la espera entre figuras era demasiado larga.

### 2026-12-01 · Modo ancla: cada token exige una persona distinta
**Decisión:** cada token queda asociado a una zona fija de la pantalla, su ancla: A en la esquina inferior izquierda y B en la inferior derecha, de 3 cm de radio, a unos 46 cm entre sí. Un token solo está activo mientras alguien toca su ancla.
- **Encendido por defecto** (`ancla.modo_ancla` = true), porque es la condición de las sesiones. Se apaga desde `settings.json` o con la tecla **K** durante una partida, y eso queda en el registro.
- Los toques dentro de un ancla se excluyen **antes** de agrupar contactos, así nunca entran al reconocimiento de A, de B ni del par.
- Soltar el ancla tiene una tolerancia de 0,5 s (`releaseToleranceSec`), así que reacomodar la mano no inactiva el token.
- El par solo cuenta como unido si ambas anclas están tocadas. Si se suelta un ancla estando unidos, se registra «Separación voluntaria» con la hora en que empezó el suelte, junto a «Ancla soltada».
- Al iniciar cada juego, los tokens parten inactivos hasta que se toque su ancla. El menú no exige anclas.
- Los juegos no ponen piezas, nodos ni puntos a menos de 6 cm del borde de un ancla (`clearanceCm`). El software advierte en el panel D, en el diagnóstico y en el log si un ancla sale de la pantalla o queda cerca de la zona de Ensamblaje, del reloj o del puntaje.

**Motivo:** el sistema no sabe cuántas personas usan los tokens. Julián prueba solo con ambos, y en una sesión una persona podría operar los dos. Así, la codependencia sería entre tokens y no entre personas. Costos aceptados, que se declararán en la tesis: fija a cada persona en un lugar (afecta la proxémica y los territorios), ocupa una mano (dificulta señalar y gesticular), y el uso individual lo impide el software, no la forma del token. Por eso la posición de las anclas es configurable.

### 2026-12-01 · Modo ancla: un token inactivo equivale a un token retirado
**Decisión:** para los juegos, un token cuya ancla no está tocada equivale a un token retirado, la misma regla que la pérdida de contacto ya confirmada:
- **Ensamblaje:** la pieza que llevaba queda donde está y se recoge de nuevo al volver a tocar el ancla.
- **Resonancia:** el nodo deja de llenarse y se vacía.
- **Marea:** el punto deja de estar sostenido.

El token se sigue detectando y se dibuja atenuado, con un anillo punteado. Técnicamente, los juegos reciben una vista del tracker sin los tokens inactivos, así que su código no cambió.
**Motivo:** reutilizar una regla existente en vez de inventar una nueva. Aprobado por Julián.

### 2026-12-01 · Modo ancla: eventos nuevos en el registro
**Decisión:** cuatro eventos nuevos:
- «Ancla tocada» (Token A o B);
- «Ancla soltada» (Token A o B), con la hora en que empezó el suelte;
- «Modo ancla encendido» y «Modo ancla apagado» (No aplica).

Durante un juego van al CSV principal; fuera de los juegos, a `_tokens.csv`. Al empezar un juego se registran como «Ancla tocada» las anclas que ya estaban tocadas. Los tokens no reconocidos (falla de lectura) solo se muestran en el modo diagnóstico, como «NO RECONOCIDO», distinto de «SIN ANCLA».
**Motivo:** soltar un ancla es un dato para el análisis, no solo un estado técnico. Aprobado por Julián. La planilla `Planilla_analisis_sesiones.xlsx` deberá actualizarse.

### 2026-12-01 · Resonancia: unidos llenan los nodos simples más del doble de rápido
**Decisión:** un nodo simple tarda **3,5 s** con un token (antes 2 s) y **1,5 s** con los dos tokens unidos (`joinedFillSec`, nuevo). El nodo doble sigue igual: 2,5 s y 3 puntos.
**Motivo:** Julián pidió que se notara la diferencia de tiempo entre usar los tokens separados o juntos. Antes, unidos o solos llenaban un nodo simple igual de rápido, y la única ventaja de unirse era el nodo doble. Ahora separados llenan dos nodos a la vez (2 cada 3,5 s) y unidos uno cada 1,5 s, aunque deben moverse juntos. Con nodos cercanos conviene unirse; con nodos lejanos, separarse.

### 2026-12-01 · Marea de Presión: mecánica invertida (la presión sube, el token la disuelve)
**Decisión:**
- Cada punto aparece con 40 % de presión, que **sube sola** (0,03/s). Si llega al máximo, **revienta**: resta 5 y se registra «Punto perdido».
- Un token encima **baja la presión** (neto −0,08/s, ~5 s). Los dos tokens unidos la bajan 2,5 veces más rápido (~2 s).
- Cuando la presión llega a cero, el punto **se disuelve**: suma 5 y se registra «Punto disuelto», con Token A, B o Par.
- La partida dura **150 s** (antes 330). Aparece un punto cada 3–6 s, con un máximo de 3 a la vez.
- Se eliminan el puntaje por segundo, la vida máxima de 40 s y el «vaciado».
- La fusión con 4 tokens se mantiene, porque es requisito del brief. Con 2 personas no ocurre.

**Motivo:** Julián encontró el juego muy largo y no entendía la mecánica. Sostener un punto nunca lo hacía desaparecer: solo evitaba perderlo, y el efecto de un token era casi invisible (+0,01/s neto). Con la mecánica invertida, la acción es clara (ir a disolver puntos) y la decisión de unirse se mantiene: unidos disuelven más rápido, pero dejan los otros puntos subiendo.
**Reemplaza a:** el balance de Marea del 2026-11-10.

### 2026-12-01 · Puntaje más visible en Resonancia y Marea
**Decisión:**
- El puntaje se muestra grande arriba al centro, y destella en verde al sumar y en rojo al restar.
- Donde ocurre cada cambio sube un «+N» o «−N» que se desvanece: al completar un nodo, al disolver un punto o al reventar uno.
- Los resultados de Marea muestran el puntaje, los puntos disueltos (con un token o unidos) y los reventados.

**Motivo:** Julián dijo que el puntaje no se entendía.

### 2026-12-01 · Marea de Presión dura 1 minuto
**Decisión:** la partida pasa de 150 s a **60 s** (`marea.sessionSec`). El resto no cambia: un punto cada 3–6 s y un máximo de 3 a la vez.
**Motivo:** pedido de Julián. Con estos valores aparecen unos 10 a 15 puntos por partida.

### 2026-12-01 · Resonancia: un nodo más, rondas de 18 s y nodo doble que reaparece
**Decisión:**
- Cada ronda pide **4 a 5 nodos simples** (antes 3 a 4).
- Las rondas duran **18 s** (antes 20); 6 rondas son 1,8 min.
- El nodo doble **reaparece** en el centro 1 s después de completarse (`doubleRespawnSec`; −1 lo desactiva). Puede completarse varias veces por ronda.

**Motivo:** Julián vio mucho tiempo muerto: los nodos se terminaban antes del final de la ronda.
**Límite comprobado:** los nodos simples se ubican en un polígono regular cuyo lado es la distancia de la ronda. A 6 cm caben 5; a 14 cm, 4; a 24 cm, 3. Si no caben, se usan menos nodos y la distancia no se achica (regla del 10-11). Pedir un nodo más solo cambia las rondas cercanas.

### 2026-12-01 · Resonancia: nodos al azar, sin distancia controlada; el doble reaparece en otro lugar
**Decisión:**
- Los nodos simples se reparten **al azar** por la pantalla, con semilla fija.
  - Ya no se ubican en un polígono regular, que se veía como un círculo, y se elimina la variable de distancia por ronda (6, 14 o 24 cm, `spacingsCm`).
  - Solo se exige una separación mínima de 8 cm entre nodos simples (`minNodeDistanceCm`) y de 7 cm al nodo doble.
  - Los nodos quedan dentro de los márgenes, lejos de las anclas y fuera de la franja del reloj y el puntaje.
- El nodo doble empieza cada ronda al centro. Al completarse **reaparece en otro lugar al azar**, al menos a 12 cm de donde estaba (`doubleMoveMinCm`).

**Motivo:** el círculo era solo la forma de controlar la distancia de la ronda (decisión del 10-11). Julián lo encontró innecesario y poco útil: era predecible y limitaba cuántos nodos cabían. Se eligió la opción B (al azar), sin conservar la distancia mínima por ronda. Ahora caben todos los nodos pedidos (4 a 5). El doble se muda para que unirse implique moverse.
**Reemplaza a:** la distancia variable entre nodos (10-11) y la cadena propuesta antes en el mismo día.

### 2026-12-01 · Resonancia: el nodo doble vuelve a ser uno por ronda; rondas de 20 s (revierte en parte)
**Decisión:** el nodo doble ya no reaparece (`doubleRespawnSec` = −1). Hay uno por ronda, al centro, y al completarlo queda lleno hasta la siguiente ronda. Las rondas vuelven a **20 s** (6 rondas, 2 min). Se mantienen los 4–5 nodos simples repartidos al azar.
**Motivo:** pedido de Julián tras revisar el cambio. La reaparición (en el centro y luego en otro lugar al azar) se probó solo en el simulador y se revirtió el mismo día. Queda como opción en `settings.json`.
**Revierte:** la reaparición del nodo doble y las rondas de 18 s (ambas del 01-12).

### 2026-12-01 · Se fusiona `tokens-v1` con `main`
**Decisión:** `main` pasa de `2b588eb` a la punta de `tokens-v1` (fusión por avance rápido, sin conflictos). Desde ahora `main` tiene los tokens fabricados (A casi equilátero, B isósceles de 3 almohadillas), la detección por lados y encaje, el modo ancla y las reglas actuales de los tres juegos.
**Motivo:** pedido de Julián. Las pruebas en la mesa con los tokens reales confirmaron el reconocimiento del par cuando se leen las 6 almohadillas. Quedan sin probar en la mesa el modo ancla con dos personas y el límite de toques; se seguirán probando sobre `main`.
**Reemplaza a:** la regla de mantener `tokens-v1` separada hasta terminar las pruebas (15-10).

### 2026-12-01 · No se verifica el límite de toques de la pantalla
**Decisión:** se da por cerrada la prueba en la mesa con dos personas (hecha por Julián) y no se medirá cuántos toques simultáneos admite la pantalla.
**Motivo:** decisión de Julián tras la prueba con dos personas; el límite no le parece relevante para el prototipo. Si aparecieran tokens que se pierden con las anclas tocadas, esta sería la primera causa a revisar.

### 2026-12-01 · Reloj de la sesión: código de la pareja arriba, pequeño
**Decisión:** en la caja del reloj (esquina superior derecha), el código de la pareja va en letra pequeña arriba y el tiempo, del mismo tamaño que antes, abajo. La caja mantiene el ancho (7,5 cm) y crece de 1,9 a 2,3 cm de alto. Si el código no cabe, se recorta con «…».
**Motivo:** Julián vio que un código largo empujaba el reloj fuera de la pantalla, y la cámara cenital necesita leer el tiempo.

### 2026-12-01 · Ensamblaje con semilla fija
**Decisión:** Ensamblaje usa una semilla fija (`ensamblaje.seed` = 5678). Cada ronda genera sus cortes, el giro de la figura y la posición de las piezas con la semilla más el número de ronda, así que la ronda N es igual en todas las sesiones. Con `seed` = −1 vuelve a ser al azar (útil para bodystorming).
**Motivo:** sin semilla, cada pareja recibía piezas distintas y la dificultad dependía de la suerte. La hipótesis compara a cada pareja consigo misma, así que no era imprescindible, pero con la semilla también se pueden comparar los tiempos entre parejas. Resonancia y Marea ya tenían semilla fija. Pedido de Julián.

### 2026-12-01 · Rama `testeo` para trabajar el modo testeo y las visuales
**Decisión:** se crea la rama `testeo` desde `main` (`4f02ad5`). El trabajo sobre el modo testeo (tutorial) y, más adelante, las visuales se hace ahí; `main` queda como la versión probada en la mesa.
**Motivo:** pedido de Julián: un fork del estado actual antes de los cambios.

### 2026-12-01 · Tutorial "Conoce tu token" al inicio del modo testeo
**Decisión:** el modo testeo empieza con un tutorial antes de Ensamblaje (`testOrder` = tutorial, ensamblaje, resonancia, marea).
- **Pasos guiados** que avanzan solos al cumplirse 1 s seguido (`tutorial.holdSec`): 1) poner los dos tokens (con su ancla tocada si el modo ancla está encendido); 2) llevar cada token a un círculo; 3) encajar los tokens; 4) llevar los tokens unidos a un círculo, al lado contrario de donde se unieron; 5) separarse.
- Después, **exploración libre** sin reglas: cada token deja una estela (amarilla solo, verde unidos). Termina cuando cada persona deja su token sobre uno de los dos botones «Listo» al mismo tiempo durante 1,5 s (`tutorial.readySec`).
- Se registra en el CSV como el juego «Tutorial»: «Inicio de juego», «Paso completado: <paso>», uniones, separaciones y «Fin de juego». El investigador puede saltar un paso con la flecha derecha («Paso saltado: <paso>»).
- El tutorial no tiene botón en el menú (el menú no cabe con cinco botones). Se corre con el modo testeo o solo con la tecla 0.
**Motivo:** pedido de Julián. El modo testeo empezaba directamente con Ensamblaje, sin un momento para conocer el token, el ancla y el encaje. Se eligió una introducción guiada más una exploración libre, una sola vez al inicio, que la pareja termina cuando decide, y que queda registrada para ver cuánto tarda cada pareja en entender el token.
**Commit:** `6fd8807`

### 2026-12-01 · Menú en dos grupos: individuales y sesión completa
**Decisión:** la pantalla de inicio agrupa los botones en dos marcos.
- **Individuales** (arriba): Conoce tu token (tutorial), Ensamblaje Progresivo, Resonancia Dividida y Marea de Presión, cada uno por separado.
- **Sesión completa** (abajo): Modo testeo, que corre el tutorial y los tres juegos seguidos.
El tutorial ahora sí tiene botón propio. Los botones mantienen su tamaño (11 × 5 cm); los cuatro de arriba ocupan 47,6 cm de los 52,7 cm de ancho.
**Motivo:** pedido de Julián, para separar los juegos sueltos del recorrido completo de una sesión.
**Reemplaza a:** «el tutorial no tiene botón en el menú» (entrada anterior del mismo día).
**Commit:** `9edce83`

### 2026-12-01 · Menú: individuales a la izquierda en 2 × 2, modo testeo a la derecha
**Decisión:** los dos grupos del menú quedan lado a lado. A la izquierda, «Individuales» en una grilla de 2 × 2 (Conoce tu token y Ensamblaje arriba; Resonancia y Marea abajo). A la derecha, «Sesión completa» con el Modo testeo, centrado en alto con la grilla. Botones de 11 × 5 cm; el conjunto mide 38,2 cm de ancho.
**Motivo:** pedido de Julián, con un boceto de esa distribución.
**Reemplaza a:** los dos grupos uno sobre otro (entrada anterior del mismo día).
**Commit:** `d9cb23e`

### 2026-12-01 · Marea y Ensamblaje dejan libre la franja del reloj y del puntaje
**Decisión:** los puntos de Marea aparecen como mínimo 2 cm más abajo del margen superior (igual que los nodos de Resonancia), y ninguna punta de una pieza de Ensamblaje queda en espera a menos de 3 cm del borde superior. Así el reloj (arriba a la derecha) y el puntaje (arriba al centro) no tapan elementos del juego.
**Motivo:** revisión del pendiente del reloj y el puntaje. En el código, un punto de Marea (radio 2,6 cm, centro a ≥ 4 cm del borde) podía quedar hasta ~1,2 cm bajo el reloj o el puntaje, y una pieza de Ensamblaje en la columna derecha podía asomar bajo el reloj. Resonancia ya dejaba esa franja libre. Con la semilla fija, las piezas siguen en la misma posición en todas las sesiones.
**Commit:** `260cf07`

### 2026-12-01 · Modo híbrido: un solo juego por etapas que mezcla los tres
**Decisión:** nuevo modo de sesión, junto al Modo testeo (grupo «Sesión completa» del menú, tecla 5): Tutorial → **Modo híbrido**. El Modo híbrido es un solo juego que pasa por etapas cortas de los tres minijuegos en orden al azar.
- **Etapas por defecto (9):** 3 figuras de Ensamblaje (las de 3, 4 y 5 piezas, `ensamblajeCycles` = 0, 2, 4), 3 rondas de Resonancia de 20 s y 3 rondas de Marea de 20 s (`mareaStageSec`).
- **Orden al azar con semilla fija** (`hibrido.seed` = 2468): igual para todas las parejas y sin repetir la misma mecánica dos veces seguidas. Con `seed` = −1 cambia cada vez. Con `hibrido.order` se puede fijar un orden a mano.
- **Entre etapas**, una pantalla de 4 s (`transitionSec`) con el nombre de la siguiente, una línea de ayuda, el avance (un punto por etapa) y lo ganado en la etapa anterior.
- **Reglas:** cada etapa usa el juego original sin cambios, con su semilla propia por etapa.
- **Puntaje:** el de Resonancia y Marea se acumula entre etapas; Ensamblaje se mide en tiempo, como en su juego.
- **Registro:** cada etapa aparece en el CSV con el nombre de su juego («Ensamblaje», «Resonancia», «Marea»), con su propio «Inicio de juego» y «Fin de juego», así que la planilla las puede analizar por mecánica sin cambios. Todo el modo queda entre un «Inicio de juego» y un «Fin de juego» del juego **«Híbrido»**, y lo que ocurre entre etapas (uniones, anclas) se anota como «Híbrido».
**Motivo:** idea del participante de la prueba con dos personas (01-12), que Julián decidió implementar como modo alternativo. Se construyó encima del Modo testeo y de los juegos existentes para no tocar sus reglas ni el formato del CSV; lo único nuevo en la planilla es el juego «Híbrido».
**Commit:** `493c32a`

### 2026-12-01 · Modo híbrido: 2,5 s entre etapas
**Decisión:** la pantalla entre etapas dura **2,5 s** (`hibrido.transitionSec`; antes 4 s).
**Motivo:** pedido de Julián.
**Commit:** `08fbc65`

### 2026-12-01 · Marea: al disolver un punto aparece otro enseguida
**Decisión:** cuando la pareja disuelve un punto, el siguiente aparece a lo más 0,5 s después (`marea.spawnAfterDissolveSec`; −1 lo desactiva), en vez de esperar los 3–6 s habituales. Se mantiene el máximo de 3 puntos a la vez.
**Motivo:** pedido de Julián: que vayan apareciendo más puntos al resolver uno. Así el ritmo lo marca la pareja: cuanto más rápido disuelven, más puntos reciben. También aplica a las rondas de Marea del Modo híbrido.
**Commit:** `58e9763`

### 2026-12-01 · Botón «Volver ahora» al final del Modo testeo y del Modo híbrido
**Decisión:** en la pantalla final de una secuencia, bajo «Volviendo al menú en N s», hay un botón pequeño «Volver ahora» (6 × 2 cm) que se elige con un token 1,5 s encima o con un clic. Solo aparece al final, no entre juegos.
**Motivo:** pedido de Julián, para no esperar la cuenta regresiva.
**Commit:** `58e9763`

### 2026-12-01 · Tutorial: ejemplos animados de cada juego, separados frente a unidos
**Decisión:** después de la exploración libre, el tutorial muestra tres ejemplos animados (Ensamblaje, Resonancia y Marea), de 14 s cada uno (`tutorial.demoSec`). Cada ejemplo tiene dos paneles lado a lado en bucle:
- **Separados** (izquierda, amarillo) y **Unidos** (derecha, verde), con fichas A y B dibujadas, el «+N» de cada acción y dos líneas de texto que resumen la diferencia.
- **Ensamblaje:** separados llevan una pieza cada uno, pero no se fija («no se fija»); unidos la fijan en su lugar.
- **Resonancia:** separados llenan dos nodos a la vez en 3,5 s; unidos llenan uno en 1,5 s y activan el nodo doble.
- **Marea:** separados disuelven dos puntos a la vez en ~5 s; unidos, uno en ~2 s, mientras el tercero «sigue subiendo».
- Los tiempos de las animaciones se calculan con los valores de `settings.json`, así que siempre coinciden con el juego.
- Avanzan solos; el investigador puede saltarlos con la flecha derecha. Se registran como «Paso completado: Ejemplo …».
**Motivo:** pedido de Julián: que antes de jugar se vea cómo es cada juego y qué cambia al hacerlo juntos o separados, de forma clara y visual. Las animaciones no leen los tokens reales, para que todas las parejas vean lo mismo.
**Commit:** `58e9763`

### 2026-12-01 · Marea: hasta 5 puntos a la vez
**Decisión:** `marea.maxActivePoints` pasa de 3 a **5**. Junto con el punto nuevo a los 0,5 s de disolver uno, la pantalla puede llenarse más.
**Motivo:** pedido de Julián.
**Commit:** `9183e4c`

### 2026-12-01 · Sonido: clips de feedback generados por código
**Decisión:** el prototipo tiene feedback auditivo. Un módulo (`Sounds`) escucha los mismos eventos que el registro y toca un clip corto en cada uno:
- tokens: unión (dos notas que suben) y separación (dos notas que bajan, más suave);
- Ensamblaje: pieza recogida, pieza fijada, pieza rechazada (zumbido grave) y figura completa (arpegio);
- Resonancia: nodo completado y nodo doble (acorde);
- Marea: punto nuevo (muy suave), punto disuelto (burbuja que sube) y punto reventado (golpe grave);
- inicio y fin de juego, paso del tutorial y «Listo».

Los 15 clips son **sintetizados** (campanitas, barridos y ruido filtrado) con `tools/generar_sonidos.py`, que solo usa Python estándar y los escribe en `bin/data/sonidos/` (WAV, 772 KB). No hay clips externos ni licencias. Volumen y encendido en `settings.json` (`sonido`); la tecla **V** silencia durante la sesión, y el panel D muestra el estado. Las animaciones del tutorial no suenan.
**Motivo:** pedido de Julián: feedback auditivo con algo ya diseñado, sin tener que buscar clips. Se eligió generarlos por código en vez de descargar una biblioteca para no depender de archivos externos y poder ajustar cada sonido editando su receta.
**A considerar en la tesis:** el sonido refuerza ciertas acciones (unirse tiene un sonido propio y agradable), así que es parte de las condiciones del estudio. Conviene decidir si todas las sesiones lo usan.
**Commit:** `9183e4c`

### 2026-12-01 · Sonido solo durante el juego; unión y separación como golpe sordo
**Decisión:**
- Los clips suenan **solo mientras se juega**: no en el menú, las pantallas de resultados y cuenta regresiva, las pantallas entre etapas del Modo híbrido ni el modo diagnóstico.
- La unión y la separación pasan de dos notas (que subían o bajaban) a un **golpe sordo y sutil** («thud»): la unión, un poco más grave y llena; la separación, más liviana y suave.
**Motivo:** pedido de Julián. Las notas que subían al unirse y bajaban al separarse sugerían que unirse es lo bueno; un golpe neutro solo confirma la acción.
**Commit:** `1535270`

### 2026-12-01 · Tutorial: ejemplos sin valoración y práctica tras cada ejemplo
**Decisión:**
- **Ejemplos más neutrales.** En Ensamblaje, el panel «Separados» ya no termina en «no se fija»: tras el aviso, A y B se unen sobre el lugar, la pieza se fija, y luego fijan la otra. Los textos de los tres ejemplos describen lo que pasa sin decir qué es mejor (p. ej. «Separados: dos nodos a la vez» / «Unidos: uno a la vez; también el nodo doble»). En Marea, el punto sin atender tiene el mismo rótulo neutro («sin atender: sube») en ambos paneles; antes solo aparecía en rojo en «Unidos».
- **Práctica después de cada ejemplo**, con el juego real: una figura de Ensamblaje (3 piezas, cortes distintos a los del juego; termina al armarla), una ronda de Resonancia (20 s, nodos distintos) y 20 s de Marea (`tutorial.practiceMareaSec`). Tope de 60 s por práctica (`practiceMaxSec`); la flecha derecha la salta. Abajo se lee «Práctica · … · no cuenta para el juego».
- Lo que ocurre en la práctica (piezas, nodos, puntos, uniones) se registra con el juego **«Tutorial»**, sin «Inicio de juego» ni «Fin de juego» propios, para no mezclarse con los juegos medidos. Cada práctica termina con «Paso completado: Práctica …».
- El tutorial queda así: 5 pasos guiados, exploración libre, y por cada juego ejemplo + práctica (12 pasos).
**Motivo:** pedido de Julián. El ejemplo de Ensamblaje tenía una carga valorativa (sugería que unirse es mejor), lo que podía influir en la conducta que se estudia. Practicar después de ver cada ejemplo ayuda a entender las reglas antes de las rondas medidas.
**Commit:** `1535270`

### 2026-12-01 · Guía para correr el prototipo en Windows
**Decisión:** se documenta en `docs/GUIA_WINDOWS.md` cómo compilar y correr el prototipo en un laptop Windows (openFrameworks 0.12.1 para Visual Studio + `ofxTuio` copiado a mano + un puente táctil → TUIO en UDP 3333). No se cambia el código: la app sigue recibiendo el tacto solo por TUIO.
**Motivo:** Julián necesita probar en otro computador con Windows. El código no depende de macOS, pero `ofxTuio` no está en el repositorio, y en Windows hace falta otro programa que traduzca los toques a TUIO, además de ajustar la escala de pantalla, el firewall y los gestos.
**Commit:** `e4a3d8d`

### 2026-12-01 · Tutorial: ejemplos y prácticas avanzan con un botón, sin tiempo
**Decisión:** los ejemplos animados y las prácticas del tutorial ya no tienen tiempo. Avanzan cuando alguien **toca con un dedo** el botón de abajo al centro: «Practicar» (en cada ejemplo), «Siguiente juego» (en las prácticas de Ensamblaje y Resonancia) y «Terminar» (en la de Marea). El investigador puede usar un clic o la flecha derecha.
- Los ejemplos se repiten en bucle hasta tocar «Practicar». Se quitó la barra de tiempo.
- Las prácticas se repiten con otra variante (otra figura, otra ronda) hasta tocar «Siguiente juego» o «Terminar». Ya no hay tope de 60 s.
- Cuenta el toque, no la permanencia: un dedo que ya estaba sobre el botón al cambiar de paso no avanza el siguiente. Los tokens no activan este botón, para evitar avances accidentales al jugar cerca.
- Se eliminan `tutorial.demoSec` y `tutorial.practiceMaxSec` de `settings.json`.
**Motivo:** pedido de Julián: el tiempo fijo dificultaba la lectura. Ahora cada pareja mira y practica a su ritmo, y el tiempo que se toma queda en el registro («Paso completado: …»).
**Commit:** `0b05dfb`

### 2026-12-02 · Tutorial: el botón «Siguiente» no se salta pantallas
**Decisión:** el botón de abajo del tutorial («Practicar», «Siguiente juego», «Terminar») ahora:
- **no responde durante 1 s** al aparecer (`tutorial.nextCooldownSec`) y se ve atenuado mientras tanto;
- cuenta un toque solo si el dedo estuvo **fuera del botón al menos 0,3 s** antes (`tutorial.tapGapSec`).
**Motivo:** Julián vio en la mesa que, al tocar «Practicar», a veces se saltaba la práctica entera. Todos los botones están en el mismo lugar, y un contacto de dedo que parpadea (se pierde un frame y vuelve) contaba como un toque nuevo sobre el botón siguiente. La regla anterior solo exigía que el dedo no estuviera encima en el instante del cambio.
**Commit:** `c13d752`

### 2026-12-02 · Opciones de arranque para probar sin teclado
**Decisión:** la app acepta opciones al lanzarla: `--codigo PAREJA` (inicia la sesión sin la pantalla del código), `--juego ID` (abre tutorial, ensamblaje, resonancia, marea o hibrido) y `--saltar N` (salta N pasos del tutorial). Sin opciones arranca como siempre. Ejemplo: `cd bin && ./Titulo_Julian_Colab.app/Contents/MacOS/Titulo_Julian_Colab --codigo PRUEBA --juego tutorial --saltar 6`.
**Motivo:** Julián pidió que Claude probara el arreglo del botón «Siguiente». El Mac no permite enviar teclas desde el terminal, así que se agregaron estas opciones y los toques se simularon por TUIO (UDP 3333, el mismo camino que la pantalla táctil). También sirven para llegar rápido a un paso al probar en la mesa.
**Prueba del arreglo del botón (02-12):** con la regla anterior (sin espera, 1 frame sin dedo) la prueba reprodujo el error: la práctica de Ensamblaje se saltó 0,2 s después de tocar «Practicar», por un parpadeo del dedo. Con la regla nueva (1 s de espera, 0,3 s sin dedo) pasaron los cuatro casos: dedo mantenido con parpadeos (no salta), toque normal (avanza), toque antes de 1 s (se ignora) y toque normal siguiente (avanza). Verificado en el CSV de la sesión; las capturas de pantalla no funcionaron (sin permiso de grabación de pantalla).
**Commit:** `e1d2da7`

### 2026-12-02 · Tutorial: paso del modo ancla antes de los juegos
**Decisión:** después de la exploración libre y antes del ejemplo de Ensamblaje, el tutorial enseña el modo ancla en dos pasos:
- **Ejemplo animado** con dos paneles: «ANCLA TOCADA» (una mano sobre el ancla, el token funciona y llena un nodo, «+1») y «ANCLA SUELTA» (el ancla pulsa vacía, el token se ve apagado con anillo punteado y «no cuenta», el nodo no se llena). Avanza con «Practicar».
- **Práctica guiada** con una lista de cuatro tareas que se cumplen en orden: 1) cada uno toca su ancla y pone su token; 2) una persona suelta su ancla (su token se apaga); 3) la vuelve a tocar; 4) con las dos anclas tocadas, encajan los tokens. Las anclas se resaltan con su nombre y estado («Ancla A · tocada / suelta»). Al terminar la lista aparece el botón «Siguiente».
- **Si el modo ancla está apagado, el tutorial lo enciende** al llegar a este paso (queda en el registro como «Modo ancla encendido»), y queda encendido.
- Cada tarea cumplida se registra como «Tarea modo ancla: Tocar ambas anclas / Soltar un ancla / Volver a tocarla / Unirse con ambas anclas».
- El tutorial queda en 14 pasos.
**Motivo:** pedido de Julián. El primer paso del tutorial solo pedía tocar el ancla; no se explicaba qué pasa al soltarla ni que unirse exige las dos anclas.
**Prueba (02-12, toques TUIO simulados, con el modo ancla apagado al inicio):** el tutorial encendió el modo ancla, y se registraron en orden «Ancla tocada» A y B, «Tocar ambas anclas», «Ancla soltada» B, «Soltar un ancla», «Ancla tocada» B y «Volver a tocarla». La tarea 4 (unirse) no se simuló, porque requiere la geometría exacta del encaje; queda por probar en la mesa.
**Commit:** `4a2c41b`

### 2026-12-02 · Modo híbrido: resumen final de los tres juegos, sin cuenta regresiva
**Decisión:** al terminar el Modo híbrido aparece «Resumen del modo híbrido»: el puntaje total (Resonancia + Marea) y una columna por juego. Ensamblaje muestra las figuras armadas, el tiempo de cada una y el total. Resonancia muestra sus puntos, los nodos simples y los dobles. Marea muestra sus puntos, los disueltos (unidos o con un token) y los reventados. **No hay cuenta regresiva:** el resumen queda en pantalla hasta elegir «Volver al menú» (token 1,5 s encima o clic). El Modo testeo mantiene su cuenta regresiva y el botón «Volver ahora».
**Motivo:** pedido de Julián: al final del híbrido se necesita ver lo que hizo la pareja en cada juego, sin que la pantalla se cierre sola.
**Commit:** `185b72c`

### 2026-12-02 · Oclusión: el progreso se repite en un anillo exterior
**Decisión:** mientras un token está sobre un nodo de Resonancia, su progreso de llenado se repite en un **anillo exterior**, 2,6 cm por fuera del borde del nodo (`visual.outerRingGapCm`; grosor `outerRingWidthCm` = 0,35 cm). En Marea pasa lo mismo con la presión de un punto mientras un token lo atiende. El indicador interior se mantiene.
**Motivo:** Julián vio que los tokens (y la mano) tapaban el indicador de progreso de Resonancia y Marea. Es el pendiente de oclusión abierto desde el 10-11, para estos dos juegos. Ensamblaje no cambia: la pieza va bajo el token, pero el lugar de destino queda visible.
**Commit:** `185b72c`

### 2026-12-02 · Marea: más puntos por ronda
**Decisión:** cada partida o ronda de Marea empieza con **2 puntos a la vez** (`marea.startPoints`), y los siguientes aparecen cada **1,5 a 3 s** (antes 3 a 6 s; `spawnMinSec` / `spawnMaxSec`). Se mantienen el máximo de 5 y el punto nuevo a los 0,5 s de disolver uno. Cada ronda del Modo híbrido usa su propia semilla desde el primer punto.
**Motivo:** pedido de Julián: en las rondas de Marea aparecían pocos puntos. Con 20 s por ronda, antes llegaban unos 4; ahora 8 o más.
**Commit:** `185b72c`

### 2026-12-02 · Opciones de arranque: secuencia y capturas
**Decisión:** dos opciones más al lanzar la app: `--secuencia testeo|hibrido` (inicia el Modo testeo o el híbrido) y `--capturar-cada X` (la app guarda una captura de su pantalla cada X segundos en `bin/data/capturas/`, excluida de Git).
**Motivo:** para que Claude pueda revisar las pantallas sin permiso de grabación del sistema.
**Prueba (02-12, toques TUIO simulados, el par encajado calculado con la geometría del encaje, error 0,13 mm²):** el par se reconoció como unido sobre el nodo doble de Resonancia y la captura mostró el anillo exterior completo por fuera de los tokens. El resumen del híbrido siguió en pantalla 16 s después del final, con «Volver al menú». Marea empezó con 2 puntos. El anillo exterior de Marea no se vio en captura (sus puntos aparecen al azar).
**Commit:** `185b72c`

### 2026-12-02 · Marea: número fijo de puntos, alcanzable a tiempo
**Decisión:** cada partida o ronda de Marea tiene un **total de puntos** proporcional a su duración: 15 por minuto (`marea.pointsPerMinute`), es decir, 15 en la partida de 60 s y 5 en una ronda de 20 s del Modo híbrido o de la práctica del tutorial. Cuando aparecen todos, no salen más. Si la pareja los resuelve todos (disueltos o reventados) antes del tiempo, la partida o ronda **termina antes**, 0,8 s después del último. Bajo el puntaje se lee «Quedan N de M», y los resultados dicen «Disueltos X de M». Con 0 vuelve a no haber límite.
**Motivo:** pedido de Julián: que haya un máximo de puntos y que sea posible hacerlos todos a tiempo. Antes los puntos seguían apareciendo sin fin, así que nunca se podía «terminar». Cálculo: separados disuelven dos puntos cada ~6 s (con el traslado) y unidos uno cada ~3 s, o sea unos 20 por minuto en ambos casos; 15 por minuto deja margen.
**Prueba (02-12):** partida de 30 s con 3 puntos y presión acelerada para que revienten solos: los tres reventaron y la partida terminó a los 4,4 s; la captura mostró «Quedan 3 de 3».
**Commit:** `14a65e8`

### 2026-12-02 · Planilla de análisis al día con el software; visuales fuera del pendiente
**Decisión:**
- En `Planilla_analisis_sesiones.xlsx` (Escritorio) se agregan, en la hoja **Listas**, el juego «Híbrido» (A9, debajo de «Tutorial», para no tocar el rango A5:A7 que usa Resumen) y 20 eventos nuevos (B33–B52): «Paso completado / Paso saltado» de los ejemplos y prácticas del modo ancla y de cada juego, y las cuatro «Tarea modo ancla». En **Guía** se actualiza la fila del Tutorial y se agrega la del Modo híbrido: sus etapas cuentan en Resumen como partidas de su juego, así que si una pareja juega ambos modos conviene usar códigos distintos (p. ej. P01 y P01H). Ninguna fórmula cambió (13.143, verificadas iguales); respaldo de la versión anterior en el Escritorio.
- Las **visuales** dejan de ser un pendiente.
- Julián jugó el **Modo testeo completo** y confirmó que el reloj no tapa nada. El próximo paso es jugar con una persona externa y hacerle las preguntas pendientes.
**Motivo:** pedido de Julián (02-12).

### 2026-12-02 · Tutorial: cada práctica dura una ronda y avanza sola
**Decisión:** las prácticas del tutorial ya no se repiten. Cada una es **una sola ronda** del juego real (una figura de Ensamblaje, una ronda de 20 s de Resonancia, una ronda de 20 s de Marea con 5 puntos) y al terminar **pasa sola** al paso siguiente; la de Marea cierra el tutorial. El botón «Siguiente juego» / «Terminar» sigue disponible para salir antes. Los ejemplos animados siguen esperando el toque en «Practicar» (para leerlos sin apuro).
**Motivo:** pedido de Julián: las prácticas se repetían hasta tocar el botón y el tutorial podía no terminar nunca, sobre todo en Resonancia y Marea.
**Reemplaza a:** «las prácticas se repiten con otra variante hasta tocar el botón» (02-12).
**Prueba (02-12, rondas acortadas a 4 s):** la práctica de Resonancia terminó sola a los 4,2 s, el ejemplo de Marea esperó el toque y la práctica de Marea terminó sola 4 s después, cerrando el tutorial.
**Commit:** `2010bfa`

### 2026-12-02 · Tutorial: la práctica termina en una ronda pero espera el botón
**Decisión:** cada práctica sigue durando **una sola ronda**, pero al terminar **no avanza sola**: muestra «Práctica terminada» con el resultado de la ronda (puntaje, nodos, puntos o tiempo de la figura) y espera el toque en «Siguiente juego» / «Terminar». Todo el tutorial avanza así, con el botón.
**Motivo:** pedido de Julián, el mismo día: que el paso dependa de presionar el botón, no del tiempo.
**Reemplaza a:** «cada práctica dura una ronda y avanza sola» (02-12, entrada anterior).
**Prueba (02-12, ronda acortada a 4 s):** la ronda terminó a los 4 s y la pantalla quedó en «Práctica terminada» con el resultado; el paso se completó recién con el toque, a los 7,5 s.
**Commit:** `86b4194`

### 2026-12-02 · Tutorial: texto más grande
**Decisión:** todo el texto propio del tutorial (instrucciones, ayudas, rótulos de los ejemplos, lista del modo ancla, botón y resumen final) se dibuja 1,35 veces más grande que el resto de la app. Las prácticas mantienen el tamaño de su juego para que se vean igual que en el juego real. El botón se ensancha según su rótulo («Siguiente juego» ya no cabía). Ajustes de espacio: «no cuenta» del ejemplo de ancla más abajo (tapaba el círculo) y filas del resumen más separadas.
**Motivo:** pedido de Julián: que el texto del tutorial sea más grande, para leerlo bien en la mesa.
**Parámetro:** `tutorial.textScale` = 1.35 en `settings.json` (se puede subir o bajar sin recompilar).
**Prueba (02-12):** capturas de los pasos 1, ejemplo de ancla, práctica de ancla, ejemplo de Ensamblaje, práctica de Resonancia y resumen final; sin textos encimados.
**Commit:** `391a7d8`

### 2026-12-02 · Primer testeo (EX01) cargado en la planilla
**Decisión:** el CSV de la sesión `EX01_2026-12-02_15-20-31.csv` (Tutorial y luego Modo híbrido completo; 272 eventos) se pega en la hoja **Registro** de `Planilla_analisis_sesiones.xlsx`, ordenado por `t (s)`, con el tiempo como número. En **Sesiones** se agrega la pareja: persona A «FER» (token A) y persona B «PAC» (token B), ambas diestras; orden de juegos «Tutorial → Híbrido». Consentimiento y cámaras quedan en blanco hasta que Julián los confirme. Las columnas que salen del video (tipo de unión, segundos para encajar) y las hojas Estados, Episodios y Entrevistas se llenan al revisar la grabación. El `_tokens.csv` (lo que ocurre fuera de los juegos) no se carga.
**Motivo:** primera sesión con una pareja externa; Julián pidió que la cargara Claude. Ordenar por tiempo sigue la limitación conocida de las separaciones con fecha retroactiva.
**Verificación:** las 13.143 fórmulas quedaron iguales; respaldo previo en el Escritorio (`Planilla_analisis_sesiones_respaldo_antes_PACITA01.xlsx`, luego enviado a la Papelera a pedido de Julián). Los resultados se calculan al abrir la planilla en Excel.
**Commit:** (sin cambios de código; esta entrada)

### 2026-12-02 · EX01: datos de la sesión e impresiones
**Decisión:** en Sesiones, consentimiento «Sí» (firmado) y cámaras «1 cenital». Las impresiones de Julián se registran en **Afinidad** (A5–A7, fuente «Observación libre»): las participantes valoraron el tutorial; fueron captando las mecánicas a medida que avanzaban los juegos; muchas veces eligieron estar por separado, y se unían y separaban cada vez que hacía falta.
**Motivo:** datos que Julián entregó después del testeo. Que la pareja elija separarse con frecuencia es relevante para la hipótesis: el encaje funciona como opción, no como obligación (el registro muestra 40 uniones en el Híbrido).
**Commit:** (esta entrada)

### 2026-12-02 · Segundo testeo (EX02) cargado; separaciones falsas marcadas
**Decisión:** el CSV `EX02_2026-12-02_16-41-31.csv` (Tutorial y Modo híbrido completo; 198 eventos) se agrega a **Registro** (filas 277–474), ordenado por `t (s)`. En **Sesiones** (fila 6): persona A «REN», persona B «CAR», ambas diestras, consentimiento «Sí», cámara «1 cenital», nota sobre el parpadeo. En **Afinidad** (A8–A10), las impresiones de Julián: se comunicaron mucho, coordinaron bien y siempre estuvieron unidas.
Julián reporta **mucho parpadeo de los pads** en esta sesión: parte de las 48 separaciones registradas son falsas. No se borra ninguna fila: en la columna **Nota** de Registro se marcan como «Posible separación falsa» las 16 separaciones seguidas de una nueva unión en ≤ 1 s, para confirmarlas o descartarlas con el video.
**Motivo:** la impresión de Julián («siempre unidas») contradice el registro (unidas ~50 % del tiempo de las etapas). Marcar en vez de borrar conserva el dato crudo, y el umbral de 1 s separa los cortes breves de las separaciones reales; es una propuesta que el video debe validar. Si el parpadeo se repite, afecta las fórmulas de % encajados y N uniones.
**Commit:** (esta entrada)

### 2026-12-02 · El primer testeo pasa de «PACITA01» a «EX01»
**Decisión:** el código de la primera pareja externa cambia de «PACITA01» a **«EX01»**, en línea con «EX02». Se cambió en la planilla (Registro, Sesiones y Afinidad: 276 celdas), en los dos CSV de la sesión (contenido y nombre: `EX01_2026-12-02_15-20-31.csv` y `_tokens.csv`; los originales quedaron en la Papelera) y en este registro y en `PENDING.md`.
**Motivo:** pedido de Julián: un código uniforme para los experimentos (EX01, EX02…).
**Commit:** (esta entrada)

### 2026-12-03 · Se quita el framework AGL del enlazado de openFrameworks
**Decisión:** en `libs/openFrameworksCompiled/project/osx/config.osx.default.mk` (fuera del repositorio, en la instalación de openFrameworks) se comenta la línea `PLATFORM_FRAMEWORKS += AGL`.
**Motivo:** después de actualizar macOS/Xcode (SDK 27.2), `make` fallaba al enlazar con `ld: framework 'AGL' not found`. Apple eliminó AGL, un framework de OpenGL antiguo, y ni openFrameworks 0.12.1 ni el prototipo lo usan. Si se reinstala openFrameworks o se compila en otro computador con el SDK nuevo, hay que repetir el cambio.
**Commit:** (esta entrada)

### 2026-12-03 · Tercer testeo (EX03) cargado en la planilla
**Decisión:** la sesión se jugó con el código «EX3» y se renombra a **«EX03»** para seguir la serie (CSV y `_tokens.csv` renombrados y corregidos por dentro; los originales quedaron en la Papelera). Un arranque vacío de las 17:36 con el mismo código no se carga. El CSV (Tutorial y Modo híbrido completo; 188 eventos, 38 uniones y 37 separaciones) se agrega a **Registro** (filas 475–662), ordenado por `t (s)`. En **Sesiones** (fila 7): persona A «DOM», persona B «VIC», ambos diestros, orden «Tutorial → Híbrido»; consentimiento y cámara quedan en blanco hasta que Julián los confirme. Con el mismo criterio que en EX02, se marcan en la columna Nota las 14 separaciones seguidas de una nueva unión en ≤ 1 s, como «Posible separación falsa», para revisarlas con el video.
**Motivo:** pedido de Julián. Aplicar el mismo criterio a todas las sesiones permite comparar; no se borra ningún dato.
**Commit:** (esta entrada)

### 2026-12-03 · EX03: impresiones; sin parpadeo tras limpiar los pads
**Decisión:** en **Afinidad** (A11–A15, «Observación libre») se registran las impresiones de Julián: les pareció divertido; eran amigos de antes y tuvieron buena comunicación; se coordinaron y cada uno dirigía en momentos con «acá» o «allá»; entendieron la diferencia entre estar separados y unidos, y eligieron según cuál daba más puntaje. **No hubo parpadeo**: Julián limpió los pads antes de la sesión. Por eso se quitan las 14 marcas de «Posible separación falsa» de EX03: sin parpadeo, las separaciones breves se tratan como reales (cambios de estrategia rápidos).
**Motivo:** la marca dependía de que hubiera parpadeo. Que la limpieza lo haya evitado sugiere que la suciedad de los pads causó el parpadeo de EX02; limpiarlos pasa a ser parte de la preparación de cada sesión. La elección de ruta según el puntaje es relevante para la hipótesis: la pareja trata el encaje como una opción estratégica.
**Commit:** (esta entrada)

### 2026-12-03 · EX03: consentimiento, cámara y marcas de separación repuestas
**Decisión:** en Sesiones (fila 7), consentimiento «Sí» y cámara «1 cenital». Julián precisa que **puede haber habido algo de parpadeo** que no vio, aunque mucho menos que en EX02. Por eso se reponen las 14 marcas de «Posible separación falsa» de EX03 (mismo criterio: separación seguida de una nueva unión en ≤ 1 s), y la observación de Afinidad A15 dice «mucho menos parpadeo» en vez de «sin parpadeo».
**Reemplaza a:** «sin parpadeo; se quitan las 14 marcas» (03-12, entrada anterior).
**Motivo:** con duda, el video decide; el mismo criterio en todas las sesiones permite compararlas.
**Commit:** (esta entrada)

### 2026-12-03 · Cuarto testeo (EX04) cargado en la planilla
**Decisión:** el CSV `EX04_2026-12-03_18-11-41.csv` (Tutorial y Modo híbrido completo; 181 eventos, 38 uniones y 37 separaciones) se agrega a **Registro** (filas 663–843), ordenado por `t (s)`. En **Sesiones** (fila 8): persona A «CAR» (luego renombrada «ONE»), persona B «POL», ambos diestros, orden «Tutorial → Híbrido»; consentimiento y cámara en blanco hasta que Julián los confirme. En **Afinidad** (A16–A18), las impresiones de Julián: se apoyaron más en la comunicación no verbal y en la **fricción material** (encajados, cuando uno se mueve el otro también se mueve, o recibe ese feedback mecánico); les gustó y lo pasaron bien. Con el mismo criterio que en EX02 y EX03, se marcan 7 separaciones como «Posible separación falsa».
**Motivo:** pedido de Julián. La fricción material como canal de coordinación es un hallazgo directo sobre el token: el encaje físico transmite el movimiento del otro sin palabras.
**Commit:** (esta entrada)

### 2026-12-03 · EX04: consentimiento; persona A pasa a «ONE»
**Decisión:** en Sesiones (fila 8), consentimiento «Sí», cámara «1 cenital», y el código de la persona A cambia de «CAR» a **«ONE»**.
**Motivo:** «CAR» ya era la persona B de EX02 y es otra persona; un código distinto evita confundirlas en el análisis.
**Commit:** (esta entrada)

### 2026-12-03 · Fin de las sesiones: cuatro parejas
**Decisión:** no se harán más sesiones. El estudio queda con **cuatro parejas** (EX01–EX04), todas con Tutorial y Modo híbrido. El siguiente paso es el análisis del video: tipo de unión, separaciones marcadas, Estados, Episodios y Entrevistas. Con esto, el Modo testeo no se usó con participantes.
**Motivo:** decisión de Julián al cerrar el 03-12.
**Commit:** (esta entrada)
