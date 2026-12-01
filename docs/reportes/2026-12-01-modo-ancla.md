---
fecha: 2026-12-01
cubre_desde_commit: 999fe4b
cubre_hasta_commit: 06a3549
---

# Reporte de progreso: modo ancla (1 de diciembre de 2026)

**Período:** desde el reporte del 01-12-2026 (`docs/reportes/2026-12-01.md`, commit `999fe4b`) hasta el commit `06a3549`, el mismo día.

**Dónde está cada cosa:** todo el trabajo está en la rama **`tokens-v1`**, publicada en GitHub. La rama `main` sigue en `2b588eb`.

## Contexto: el problema
El sistema detecta dos tokens, pero no sabe cuántas personas los usan. En todas las pruebas en la mesa hasta ahora, Julián operó los dos tokens solo. En una sesión podría pasar lo mismo, y la codependencia ocurriría entre tokens, no entre personas. Eso invalida la sesión para estudiar el trabajo en equipo.

## Cronología

| Fecha | Commit | Avance |
|---|---|---|
| 01-12-2026 | `fe22b60` | Reporte del día (antes del modo ancla). |
| 01-12-2026 | `06a3549` | Modo ancla: cada token solo cuenta mientras se toca su ancla. |

## 1. Qué existe y funciona

### Modo ancla (nuevo)
- **Anclas:** cada token tiene una zona fija en la pantalla. A está en la **esquina inferior izquierda** y B en la **inferior derecha**. Son círculos de 3 cm de radio, a unos 46 cm entre sí. Un token solo está activo mientras alguien toca su ancla. Una persona sola necesitaría cuatro manos: dos en los tokens y dos en las anclas.
- **Encendido por defecto**, porque es la condición de las sesiones. Se apaga desde `settings.json` o con la tecla **K** en cualquier momento, incluso a mitad de una partida o en el Modo testeo. Encenderlo o apagarlo queda en el registro. Así Julián puede seguir probando solo y comparar ambas condiciones en el bodystorming.
- **Toques del ancla separados de los tokens:** los toques dentro de un ancla se sacan antes de agrupar contactos. Nunca entran al reconocimiento de A, de B ni del par encajado.
- **Tolerancia:** soltar el ancla menos de 0,5 s, por ejemplo para reacomodar la mano, no inactiva el token.
- **Par encajado:** solo cuenta si ambas anclas están tocadas.
- **En los juegos**, un token inactivo equivale a un token retirado:
  - Ensamblaje: la pieza queda donde está, y se recoge de nuevo al volver a tocar el ancla.
  - Resonancia: el nodo se vacía.
  - Marea: el punto deja de estar sostenido.
- **Inicio de cada juego:** los tokens parten inactivos hasta que se toque su ancla. El menú funciona como antes, sin anclas.
- **Distancia al juego:** ningún juego pone piezas, nodos ni puntos a menos de 6 cm del borde de un ancla. En Ensamblaje, las columnas de piezas se acortan cerca de las esquinas inferiores. Si la configuración deja un ancla fuera de la pantalla o cerca de la zona de Ensamblaje, del reloj o del puntaje, se muestra un aviso.
- **Visual, sin texto narrativo:**
  - ancla libre: un círculo que pulsa suavemente, con la letra de su token;
  - ancla tocada: un círculo lleno y estable;
  - sobre cada ancla hay un punto lleno si su token está sobre la mesa y vacío si no;
  - un token inactivo se dibuja atenuado, con un anillo punteado.

### Registro (cuatro eventos nuevos, aprobados por Julián)

| Evento | Token | Cuándo |
|---|---|---|
| Ancla tocada | A o B | Se toca el ancla. Al empezar un juego, también las que ya estaban tocadas. |
| Ancla soltada | A o B | Se suelta más de 0,5 s. Lleva la hora en que empezó el suelte. |
| Modo ancla encendido | No aplica | Tecla K. |
| Modo ancla apagado | No aplica | Tecla K. |

Si se suelta un ancla estando unidos, el registro anota además «Separación voluntaria», con la misma hora que «Ancla soltada». Así se pueden distinguir en la planilla. Durante un juego, estos eventos van al CSV principal; fuera, a `_tokens.csv`.

### Modo diagnóstico (P)
- Muestra el estado de cada ancla, tocada o libre, con su número de toques.
- Muestra cuántos toques se excluyeron y los **contactos totales en pantalla**, que sirven para verificar el límite de toques.
- Junto a cada token indica si está «activo», «SIN ANCLA» (reconocido, pero sin ancla) o «NO RECONOCIDO» (falla de lectura). Así no se confunde una almohadilla perdida con un ancla soltada.
- La tecla K también funciona ahí.

### Parámetros nuevos (`settings.json` → `ancla`)

| Parámetro | Valor | Qué hace |
|---|---|---|
| `modo_ancla` | `true` | Enciende el modo. |
| `zonas.A` / `zonas.B` | x 4 / −4 cm, y −4 cm, radio 3 cm | Posición y tamaño. Un valor negativo se mide desde el borde derecho o inferior. La clave es el token asociado. |
| `releaseToleranceSec` | 0,5 | Tolerancia al soltar el ancla. |
| `clearanceCm` | 6 | Distancia libre entre un ancla y los elementos de juego. |

### Cómo se probó
- **Simulador** (con un clic en un ancla se sostiene o se suelta). Una prueba automática verificó:
  - con los tokens encajados y sin anclas, ningún token activo y ningún par;
  - con solo el ancla A, un token activo y ningún par;
  - con ambas anclas, par unido, y en el registro «Ancla tocada» A y B seguidas de «Unión»;
  - soltar A 0,3 s no produce ningún evento;
  - soltar A más de 0,5 s registra «Ancla soltada» A y «Separación voluntaria», con la misma hora (el inicio del suelte);
  - la tecla K registra «Modo ancla apagado» y, sin anclas, el par vuelve a contar;
  - las piezas de Ensamblaje quedaron a 12,3 cm o más del centro de un ancla (lo mínimo eran 9 cm);
  - el modo diagnóstico muestra 8 contactos totales: 6 de los tokens y 2 excluidos en las anclas.
- **No probado en la mesa:**
  - si la pantalla admite 8 o más toques a la vez;
  - si las esquinas son cómodas para dos personas;
  - si una palma sobre el ancla genera contactos fuera de ella;
  - ningún juego con el modo ancla y dos personas.

## 2. Decisiones del período
1. **Modo ancla encendido por defecto, con posición configurable.** Los costos aceptados, que se declararán en la tesis:
   - fija a cada persona en un lugar, lo que afecta la proxémica y los territorios;
   - ocupa una mano, lo que dificulta señalar y gesticular;
   - el uso individual lo impide el software y no la forma del token.
2. **Un token inactivo equivale a un token retirado.** Se reutiliza la regla de pérdida de contacto en vez de crear una nueva. Técnicamente, los juegos reciben una vista del tracker sin los tokens inactivos, así que su código de reglas no cambió.
3. **Cuatro eventos nuevos en el registro.** «No reconocido» queda solo en el diagnóstico, no en el CSV.

## 3. Limitaciones
- **Límite de toques sin verificar.** Si la pantalla admite pocos toques, los de las anclas podrían desplazar a los de los tokens. Creo que la pantalla admite 10 toques, pero no lo he confirmado.
- **Mano grande sobre el ancla.** Si la mano apoyada sobre el ancla toca la pantalla fuera del círculo, esos toques no se excluyen. Lo mitiga la distancia libre de 6 cm a los elementos de juego.
- **Con el mouse del simulador** no se pueden sostener dos anclas a la vez. Por eso un clic deja el ancla tocada hasta el siguiente clic.
- **Al encender el modo con K estando unidos,** si alguien no tiene su ancla tocada, se registra una separación inmediata. Es correcto, pero conviene saberlo al leer el CSV.

## 4. Qué falta
- **En la mesa:**
  - con el par encajado y ambas anclas tocadas, el diagnóstico debe mostrar 8 contactos totales estables; luego se agregan dedos hasta ver el límite;
  - probar la comodidad de las esquinas con dos personas y ajustar `zonas` si hace falta;
  - jugar el Modo testeo completo con dos personas y el modo ancla.
- **Fuera del código** (Julián):
  - reescribir la **especificación 3.3** de la memoria de título. Hoy dice que la morfología del token impide el uso por una sola persona; con el modo ancla encendido por defecto, eso lo impide el software. Debe decir que el sistema asegura dos personas mediante las anclas y que el encaje físico sostiene la codependencia;
  - agregar los cuatro eventos nuevos a `Planilla_analisis_sesiones.xlsx`.
- Sigue pendiente todo lo del reporte anterior, como medir los contactos agrandados y fusionar con `main`.

## 5. Estado de los requisitos no negociables

| Requisito | Estado |
|---|---|
| **No actualizar openFrameworks** | **Cumple.** |
| **2 personas, un token cada una** | **Mejoró.** Con el modo ancla, el software lo exige. |
| **Área de ~60 cm** | **Cumple.** Las anclas están dentro de la pantalla. |
| **Sin motores ni actuadores** | **Cumple.** |
| **Software abstracto, sin narrativa** | **Cumple.** Las anclas son círculos y letras, sin texto. |
| **Valores ajustables en `settings.json`** | **Cumple.** Todo el modo ancla es configurable. |
| **El software no fuerza la unión** | **Cumple.** Las anclas no obligan a unirse. |
| **No fusionar `tokens-v1` con `main`** | **Cumple.** |

---

Para la redacción, el modo ancla es un cambio de **dónde reside la garantía de colaboración**: pasa de la forma del token al software. Es una decisión metodológica con costos explícitos sobre la proxémica, y conviene presentarla así, junto con la reescritura de la especificación 3.3.
