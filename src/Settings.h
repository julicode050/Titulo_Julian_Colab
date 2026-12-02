#pragma once
#include "ofMain.h"

// Todos los parámetros calibrables viven aquí y se leen de bin/data/settings.json.
// Si el archivo no existe (o le faltan claves), se escriben los valores por defecto,
// así el archivo siempre muestra todos los parámetros disponibles.
// Las distancias de juego están en cm; las de detección en px (valores ya validados en hardware).
struct Settings {
	// --- Pantalla ---
	float pxPerCm = 36.43f; // ViewSonic TD2455: pixel pitch 0,2745 mm, área visible 527 x 296,5 mm

	// --- Detección ---
	// Puntos más cercanos que esto pertenecen al mismo grupo. 220 px ≈ 60 mm: con los tokens fabricados
	// (2026-11-30) las almohadillas más cercanas de A y B encajados quedan a ~46-50 mm.
	float clusterThresholdPx = 220.0f;
	int joinedMinPoints = 6; // un grupo con >= estos puntos se divide en tokens (k-means) si no se reconoce como par
	// Regla antigua: un grupo de >= joinedMinPoints puntos cuenta como tokens unidos aunque no se reconozca
	// el encaje. Con los tokens fabricados queda apagada: solo decide el reconocimiento del par.
	bool proximityJoinFallback = false;
	float joinDistanceCm = 0.0f; // dos tokens separados cuyos centros están más cerca que esto cuentan como unidos (0 = desactivado)
	// Pérdidas breves de contacto (p. ej. reacomodar la mano): durante la tolerancia el token sigue
	// contando en su última posición, y la separación o desaparición se registra con la hora en que empezó.
	float tokenLossToleranceSec = 0.5f; // un token puede desaparecer este tiempo sin contar como retirado
	float pairLossToleranceSec = 0.75f; // tiempo sin encaje antes de contar el par como separado
	int joinConfirmFrames = 5; // frames seguidos para confirmar una unión
	int labelConfirmFrames = 10; // frames seguidos para cambiar la etiqueta de un token
	float trackMaxJumpCm = 8.0f; // salto máximo por frame para seguir siendo el mismo token
	// Etiqueta de cada token físico -> letras que el clasificador puede devolver para él.
	// (En el juego anterior, un mismo token se leía como 'B' o 'C'.)
	// (B del diseño v1, escaleno, se leía como 'E'; el B fabricado, isósceles, se lee como 'B' o 'C'.)
	std::map<std::string, std::string> tokenLetters = { { "A", "A" }, { "B", "BCE" } };
	// Lados de cada token fabricado, en mm, medidos en la pantalla con el modo diagnóstico (2026-11-30):
	// A casi equilátero, B isósceles (3 almohadillas). Sirven para identificar cada token por sus lados
	// y para reconocer el par encajado. Vacío = desactivado (se usa solo la letra del clasificador).
	std::map<std::string, std::vector<float>> tokenSidesMm = { { "A", { 26.8f, 28.9f, 30.6f } }, { "B", { 19.4f, 20.5f, 33.5f } } };
	float singleFitTolMm = 3.5f; // error medio máximo por lado para identificar un token solo por sus lados
	float pairFitTolMm = 2.5f; // error medio máximo por lado para aceptar un reparto de los 6 puntos
	float interlockedCentroidDistMm = 59.6f; // distancia entre los centros de A y B al encajar
	float interlockedTolMm = 2.0f; // tolerancia de esa distancia para considerarlos encajados
	// Además, al encajar, las distancias del centro de A a las 3 almohadillas de B (ordenadas).
	// La punta de B queda más lejos que las otras dos. Vacío = no se comprueba.
	std::vector<float> interlockedPadDistMm = { 58.3f, 59.0f, 66.6f };
	float interlockedPadTolMm = 2.5f;

	// --- Menú ---
	float menuDwellSec = 1.5f;
	// Modo testeo: juegos seguidos en este orden, con sus resultados visibles unos segundos entre uno y otro.
	std::vector<std::string> testOrder = { "tutorial", "ensamblaje", "resonancia", "marea" };
	float testResultsSec = 8.0f;
	// Modo híbrido: como el modo testeo, pero con un solo juego que mezcla los tres por etapas.
	std::vector<std::string> hybridOrder = { "tutorial", "hibrido" };

	// --- Tutorial "Conoce tu token" (primer paso del modo testeo) ---
	struct {
		float holdSec = 1.0f; // segundos seguidos cumpliendo un paso para darlo por hecho
		float targetRadiusCm = 3.0f; // círculos de los pasos "mover"
		float targetSpreadCm = 10.0f; // distancia de cada círculo al centro de la pantalla
		float readySec = 1.5f; // los dos tokens sobre "Listo" a la vez para terminar
		float readyGapCm = 6.0f; // separación entre los dos botones "Listo"
		float trailSec = 2.0f; // duración de la estela en la exploración libre
		// Práctica tras cada ejemplo, con el juego real y una sola ronda: una figura de Ensamblaje,
		// una ronda de Resonancia (resonancia.cycleSec) y una ronda de Marea de practiceMareaSec.
		// Al terminar muestra su resultado y espera el toque en el botón, igual que los ejemplos.
		float practiceMareaSec = 20.0f;
		// Botón "Practicar" / "Siguiente": no responde durante este tiempo al aparecer, y un toque
		// cuenta solo si el dedo estuvo fuera del botón al menos tapGapSec (evita saltarse una pantalla).
		float nextCooldownSec = 1.0f;
		float tapGapSec = 0.3f;
		// Tamaño del texto propio del tutorial respecto del resto de la app (las prácticas usan el del juego).
		float textScale = 1.35f;
	} tutorial;

	// --- Modo híbrido: un solo juego por etapas que mezcla las tres mecánicas ---
	struct {
		int ensamblajeStages = 3; // figuras de Ensamblaje (una por etapa)
		int resonanciaStages = 3; // rondas de Resonancia (una por etapa, de resonancia.cycleSec)
		int mareaStages = 3; // rondas de Marea
		// Figura de Ensamblaje de cada etapa, en orden (índices de fragmentsPerCycle: 0, 2, 4 = 3, 4 y 5 piezas).
		std::vector<int> ensamblajeCycles = { 0, 2, 4 };
		float mareaStageSec = 20.0f; // duración de cada ronda de Marea
		float transitionSec = 2.5f; // pantalla "Siguiente: ..." entre etapas
		// Orden de las etapas: al azar con esta semilla (igual para todas las parejas; -1 = distinto cada vez),
		// sin repetir la misma mecánica dos veces seguidas. Si `order` no está vacío, se usa tal cual
		// (p. ej. ["ensamblaje", "resonancia", "marea", ...]) y se ignoran las cantidades.
		int seed = 2468;
		std::vector<std::string> order = {};
	} hibrido;

	// --- Registro de eventos (CSV por sesión, para Excel en español) ---
	struct {
		std::string separator = ";";
		std::string decimal = ",";
		std::string folder = "registros"; // dentro de bin/data
		bool tokensFile = true; // archivo aparte con apariciones y desapariciones de tokens
	} registro;

	// --- Ensamblaje Progresivo ---
	struct {
		std::vector<int> fragmentsPerCycle = { 3, 3, 4, 4, 5, 5 };
		float zoneRadiusCm = 10.5f;
		float pickupRadiusCm = 2.5f;
		int minJoinedTokens = 2; // tokens unidos que deben estar en la zona para fijar un fragmento
		// true: una pieza por unión (hay que separarse y volver a unir para fijar la siguiente).
		// false: unidos pueden fijar todas las piezas que quieran sin separarse (desde 2026-12-01).
		bool onePiecePerUnion = false;
		float figureRadiusCm = 8.5f;
		float matchMaxDistCm = 3.5f; // distancia máxima del token a su lugar para fijar el fragmento
		// Opacidad de los contornos de cada lugar, por ciclo (1 = visible, 0 = solo la silueta).
		std::vector<float> slotOutlineAlpha = { 1.0f, 1.0f, 0.6f, 0.3f, 0.0f, 0.0f };
		float edgeMarginCm = 3.5f;
		float assembleAnimSec = 0.8f;
		float resultShowSec = 1.5f;
		// Semilla fija: todas las parejas ven las mismas figuras, cortes y posiciones (-1 = al azar).
		int seed = 5678;
	} ensamblaje;

	// --- Resonancia Dividida ---
	// Cada ciclo: 3-4 nodos individuales (1 token) y 1 nodo doble opcional al centro (par unido),
	// que vale más. El tiempo no alcanza para hacerlo todo unidos: conviene repartirse.
	struct {
		int cycles = 6;
		float cycleSec = 20.0f; // 6 x 20 s = 2 min
		int minIndividualNodes = 4;
		int maxIndividualNodes = 5; // si no caben a la distancia del ciclo, se usan menos (la distancia no se achica)
		float doubleRespawnSec = -1.0f; // el nodo doble reaparece este tiempo después de completarse (< 0 = no reaparece)
		float minNodeDistanceCm = 8.0f; // separación mínima entre nodos simples (posiciones al azar)
		float individualValue = 1.0f; // puntos por nodo individual
		float doubleValue = 3.0f; // puntos por el nodo doble (opcional)
		float centerClearCm = 7.0f; // los nodos simples se mantienen a esta distancia del nodo doble
		float doubleMoveMinCm = 12.0f; // el nodo doble reaparece al menos a esta distancia de donde estaba
		float nodeRadiusCm = 2.2f;
		float activationRadiusCm = 3.5f;
		float fillSec = 3.5f; // nodo simple con 1 token
		float joinedFillSec = 1.5f; // nodo simple con los 2 tokens unidos (más del doble de rápido)
		float doubleFillSec = 2.5f;
		float drainPerSec = 0.25f;
		float edgeMarginCm = 4.0f;
		int seed = 1234;
	} resonancia;

	// --- Marea de Presión ---
	struct {
		// Cada punto es una presión que sube sola; si llega al máximo revienta (resta).
		// Un token encima la baja; al llegar a cero el punto se disuelve (suma). Unidos la bajan más rápido.
		float sessionSec = 60.0f;
		int maxActivePoints = 5; // desde 2026-12-01 (antes 3)
		float spawnMinSec = 1.5f; // desde 2026-12-02 (antes 3 a 6 s)
		float spawnMaxSec = 3.0f;
		int startPoints = 2; // puntos que aparecen juntos al empezar (partida o ronda del modo híbrido)
		// Total de puntos por partida o ronda, proporcional a su duración (15 por minuto: 15 en la
		// partida de 60 s, 5 en una ronda de 20 s). Es posible disolverlos todos a tiempo; si lo
		// logran, la partida o ronda termina antes. 0 = sin límite.
		float pointsPerMinute = 15.0f;
		// Al disolver un punto, el siguiente aparece a lo más en este tiempo (−1 = sin adelantar).
		float spawnAfterDissolveSec = 0.5f;
		float startPressure = 0.4f;
		float risePerSec = 0.03f; // sin atender: de 0,4 a 1 en 20 s
		float lowReliefPerSec = 0.11f; // con 1 token (neto -0,08/s: disuelve en ~5 s)
		float highReliefPerSec = 0.23f; // con 2 tokens unidos (neto -0,20/s: 2,5 veces un token, ~2 s)
		float dissolveScore = 5.0f; // por punto disuelto
		float burstPenalty = 5.0f; // por punto reventado
		float pointRadiusCm = 2.6f;
		float holdRadiusCm = 3.5f;
		float edgeMarginCm = 4.0f;
		float minSpawnDistanceCm = 5.0f;
		float fusionDistanceCm = 8.0f;
		int fusionMinTokens = 4; // con 2 personas nunca se alcanza: esperado
		int seed = 4321;
	} marea;

	// --- Modo ancla ---
	// Cada token solo está activo mientras alguien toca su ancla (una zona fija de la pantalla).
	// Así una persona sola no puede usar los dos tokens. Posición en cm desde la esquina superior
	// izquierda; un valor negativo se mide desde el borde derecho (x) o inferior (y).
	struct AnchorZone {
		float xCm = 4.0f;
		float yCm = -4.0f;
		float radiusCm = 3.0f;
	};
	struct {
		bool modoAncla = true; // encendido por defecto: es la condición de las sesiones
		float releaseToleranceSec = 0.5f; // soltar el ancla menos que esto (reacomodar la mano) no inactiva el token
		float clearanceCm = 6.0f; // los juegos no ponen elementos a menos de esto del borde de un ancla
		// Ancla de cada token (la clave es la etiqueta del token).
		std::map<std::string, AnchorZone> zones = { { "A", { 4.0f, -4.0f, 3.0f } }, { "B", { -4.0f, -4.0f, 3.0f } } };
	} ancla;

	// --- Sonido (feedback auditivo; clips en bin/data/sonidos, generados con tools/generar_sonidos.py) ---
	struct {
		bool enabled = true;
		float volume = 0.7f; // 0..1
		float minGapSec = 0.08f; // el mismo clip no se repite antes de este tiempo
	} sonido;

	// --- Visual ---
	// Oclusión: el token (y la mano) tapan lo que está debajo. El progreso de un nodo de
	// Resonancia y la presión de un punto de Marea se repiten en un anillo exterior, a esta
	// distancia del borde del elemento, mientras un token está encima.
	struct {
		float outerRingGapCm = 2.6f;
		float outerRingWidthCm = 0.35f;
	} visual;

	// --- Simulador ---
	float simTokenSideCm = 2.5f;

	float cm(float v) const { return v * pxPerCm; }

	void load(const std::string & path);
	void save(const std::string & path) const;
};

// Instancia global de configuración (se carga en ofApp::setup).
Settings & settings();
