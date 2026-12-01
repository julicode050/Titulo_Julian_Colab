# Especificación de los tokens A y B (Mecánica B)

**Versión:** 2 · **Fecha:** 2026-12-01 · **Estado:** fabricados, finalizados y validados en la mesa.
**Fuentes:** planos de Julián (`docs/tokens/token final 28.6x1.8 v4 Dibujo.pdf` y `.dxf`) y mediciones en el modo diagnóstico (30-11 y 01-12-2026). Las fotos de las pruebas están en `docs/tokens/fotos/`, solo en el computador (excluidas de Git).

Dos tokens pasivos, uno por persona. Cada uno toca la pantalla con **3 almohadillas conductoras**. Los tokens **encajan uno al lado del otro**, con sus centros a unos 6 cm. Encajados, el programa los reconoce como un par unido. Separados, reconoce a cada uno por las medidas de su triángulo.

Todas las medidas de esta página son **las que lee la pantalla** (centro a centro de cada contacto). Son las que usa el programa, y difieren algunos milímetros de las cotas del plano.

## Token A: triángulo casi equilátero
- Lados medidos: **26,8 / 28,9 / 30,6 mm** (10 lecturas, ± 1 mm).
- Según el plano: ≈ 23,6 / 23,6 / 26,0 mm (estimado de capturas, ± 1 mm).
- El clasificador por forma suele leerlo como 'A', pero a veces como 'C'. Por eso el programa identifica los tokens **por las medidas de sus lados**, no por la letra (ver abajo).

## Token B: triángulo isósceles
- Lados medidos: **19,4 / 20,5 / 33,5 mm**.
- Según el plano: ≈ 17,0 / 17,0 / 28,7 mm.
- Originalmente tenía **4 almohadillas**. La del medio, en el eje central y del lado de la pestaña, se **quitó físicamente** el 01-12-2026: con 4, el par sumaba 7 contactos y no se reconocía. Se descartó ignorarla por software.

## Almohadillas
- **Tamaño:** variable, hechas a mano. La mayoría mide **≈ 5 × 5 mm** y algunas **≈ 4 × 7 mm** (Julián, 01-12-2026).
- Las que fallaban (una de la base de B y una de A cercana a B) se **agrandaron** el 01-12-2026 porque eran demasiado pequeñas. Desde entonces los contactos se leen estables, según Julián.
- Como la pantalla lee el centro de cada contacto, una almohadilla alargada puede correr ese centro 1–2 mm según cómo apoye. Las tolerancias del programa (± 2 a 3,5 mm) lo absorben.

## Par encajado
Medidas con los tokens bien encajados (7 lecturas el 01-12, con las 6 almohadillas leídas):

| Medida | Valor | Tolerancia en el programa |
|---|---|---|
| Distancia entre el centro de A y el centro de B | **59,6 mm** (58,5–60,3) | ± 2 mm |
| Distancias del centro de A a las 3 almohadillas de B | **58,3 / 59,0 / 66,6 mm** | ± 2,5 mm |
| Almohadillas más cercanas entre A y B | ≈ 46–50 mm | — |

Las posiciones mal encajadas (lado a lado, en diagonal, más separados) dieron entre 45 y 72 mm entre centros, y el programa las rechazó en todas las fotos.

### Posición aproximada de las almohadillas (mm, par encajado)
Origen en una almohadilla de A; eje X hacia la derecha y eje Y hacia abajo, como en la pantalla. Reconstruidas de las fotos del diagnóstico; son las que usa el simulador.

| Punto | X | Y |
|---|---|---|
| A1 | 0,0 | 0,0 |
| A2 | 25,1 | −17,2 |
| A3 | −0,4 | −28,8 |
| B1 | 45,3 | 40,7 |
| B2 | 24,9 | 40,6 |
| B3 | 53,6 | 23,3 |

## Cómo los reconoce el programa
1. **Agrupación:** los contactos a menos de 220 px (≈ 60 mm) se juntan en un grupo (`clusterThresholdPx`). Como los tokens encajados tienen sus almohadillas a 46–50 mm, el par forma un solo grupo de 6 contactos.
2. **Token solo (grupo de 3):** se comparan sus lados con los de A y B (`tokenSidesMm`). Se asigna el que calce con menos de 3,5 mm de error (`singleFitTolMm`). Si ninguno calza, se usa la letra del clasificador por forma como respaldo.
3. **Par (grupo de 6):** se prueban los 10 repartos posibles en dos tríos y se elige el que mejor calza con A y B (error ≤ 2,5 mm, `pairFitTolMm`). Cuenta como **encajado** solo si además se cumplen las dos medidas de la tabla del par. Si no, son dos tokens que solo están cerca. Ya no hay unión por proximidad (`proximityJoinFallback` = false, `joinDistanceCm` = 0).
4. **Pérdidas breves:** un token puede desaparecer hasta 0,5 s y el par desencajarse hasta 0,75 s sin que cuente como retiro o separación.

Todos estos valores están en `bin/data/settings.json` → `deteccion`.

## Resultados en la mesa
- **30-11-2026 (primera prueba):** A se confundía a veces con B por ser casi equilátero, lo que se resolvió identificando por lados. B con 4 almohadillas no se reconocía. Con el respaldo antiguo, cualquier grupo de 6 o más contactos contaba como unido, incluso mal encajado.
- **01-12-2026 (segunda prueba, 31 fotos, B con 3 almohadillas):** la identificación por lados acertó siempre (error de A 0,3–1,8 mm; de B 0,6–1,6 mm). El par se reconoció en todas las fotos con las 6 almohadillas leídas y se rechazaron todas las posiciones mal encajadas. El problema principal fueron almohadillas que se perdían (A incompleto en 8 de 31 fotos, B en 6), lo que llevó a agrandarlas.
- **01-12-2026 (después de agrandarlas):** según Julián, los contactos se leen estables, el par se reconoce bien, no hubo separaciones falsas y se jugaron los tres juegos con dos personas y el modo ancla.

## Limitaciones conocidas
- **Aislamiento eléctrico:** cada token solo se registra mientras su dueño lo toca. Si alguien suelta su token estando encajados, se registra una separación aunque sigan unidos.
- **Dedos cerca:** un dedo a menos de ~6 cm de un token se suma a su grupo, y el token no se reconoce mientras esté ahí.
- **Lecturas sin explicar:** en tres fotos con los tokens encajados aparecieron 6 contactos a 9–10 mm entre sí, que no corresponden a ningún token.
- **Rotación:** el programa no distingue giros de A en pasos de 120° (es casi equilátero).

## Historia
- **Versión 1 (15-10-2026):** diseño previo a la fabricación. A equilátero de 30 mm y B escaleno (35 / 15 / 23,25 mm) que encajaban superpuestos, con los 6 puntos intercalados en un arreglo circular de 42,5 × 38,2 mm y los centros a 13,2 mm. Al fabricarlos, el diseño cambió a A casi equilátero y B isósceles, encajados lado a lado. La versión 1 completa está en el historial de Git.
