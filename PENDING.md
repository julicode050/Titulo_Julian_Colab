# Pending — things Julián will do

Open commitments and the rules still to review while testing. Tick items off as they're done.

**Cleaned 2026-12-01:** finished items and outdated rules were removed. The full previous version is in Git (commit `3bf280d`), and every decision with its reason is in [docs/DECISIONES.md](docs/DECISIONES.md).

**State on 2026-12-03 (end of day):** four external tests loaded (EX01–EX04), all Tutorial + Modo híbrido. Flickering much lower after cleaning the pads. No code changes; openFrameworks needed AGL removed from linking after the macOS/Xcode update (outside the repo). Report: [docs/reportes/2026-12-03.md](docs/reportes/2026-12-03.md).

**State on 2026-12-02 (end of day):** first two external tests done (EX01: FER and PAC; EX02: REN and CAR), both Tutorial + Modo híbrido, both loaded in the analysis sheet. EX02 had heavy pad flickering (false separations marked). `testeo` merged into `main` at Julián's request. Report: [docs/reportes/2026-12-02.md](docs/reportes/2026-12-02.md).

**State on 2026-12-01 (end of day):** branch `testeo` has the tutorial (guided steps, exploration, an example and a practice per game, advancing by finger tap), the Modo híbrido, sound, and Marea with up to 5 points. Julián tried all of it at the table; impressions not recorded yet. Report: [docs/reportes/2026-12-01-final.md](docs/reportes/2026-12-01-final.md).

**Earlier on 2026-12-01:** tokens fabricated and finalized; recognition, stable contacts, loss tolerances and anchors confirmed at the table; Ensamblaje, Resonancia and Marea played with two people; `tokens-v1` merged into `main`.

## 1. Before sessions with participants (most urgent)
- [ ] **Try the new tutorial** (branch `testeo`: its own menu button «Conoce tu token», key 0, or Modo testeo): do the five guided steps read well at the table? Are the circles and the «Listo» buttons in good places? Does the free exploration add something? Values in `tutorial` in `settings.json`. *Julián tried it at the table (2026-12-01); tell Claude how it went (steps, positions, timing) so values can be tuned.*
- [ ] **Decide: Modo testeo, Modo híbrido or both** for the sessions (Julián, 2026-12-01: not decided yet). Also decide whether all sessions use sound.
- [ ] **Try the Modo híbrido** (tried at the table 2026-12-01; played by EX01 and EX02 on 2026-12-02; tell Claude how it went) (key 5: Tutorial → 9 stages, ~4–6 min): is the stage order clear? Is 2.5 s between stages enough (was 4 s)? Are 20 s Marea rounds and 3 figures right? Does the score make sense when it accumulates across Resonancia and Marea? Values in `hibrido` in `settings.json`. Then decide whether sessions use Modo testeo, Modo híbrido, or both.
- [x] Add the game «Híbrido» to `Planilla_analisis_sesiones.xlsx` (its stages already appear as «Ensamblaje», «Resonancia» and «Marea»). **Done 2026-12-02** (Listas A9; Guía row 74 explains how stages are counted).
- [x] **Try the modo ancla step of the tutorial** (2026-12-02; key 0 or `--juego tutorial --saltar 6`): is the example clear? Does the 4-task practice work with the real tokens? Task 4 (join with both anchors touched) was not simulated. Add «Tarea modo ancla: …» to the analysis sheet. **OK at the table (Julián, 2026-12-02).**
- [ ] **Look at the new tutorial examples and practices** (key 0, then → six times to jump to them): are the three animations clear and neutral? Do the practices feel useful? Examples wait for a finger tap on «Practicar»; each practice is one round, then shows its result and waits for «Siguiente juego» / «Terminar» (2026-12-02); the button also works earlier: **check that a finger tap is detected** at the table (with modo ancla, the free hand has to leave the token or the anchor to tap). Tried at the table 2026-12-01 (Julián); tell Claude how it went.
- [x] Marea: starts with 2 points, a new one every 1.5–3 s (was 3–6), up to 5 on screen, and 0.5 s after one is dissolved; **15 points per minute in total** (5 per 20 s round), and it ends early if all are resolved (2026-12-02). Is 15/min achievable but demanding? Does the screen saturate? **OK at the table (Julián, 2026-12-02).**
- [ ] **Sound** (added 2026-12-01; only during play; joining/separating are now soft thuds; tried at the table 2026-12-01): tell Claude how it sounded. Are any clips annoying or too loud (`sonido.volume` 0.7)? Is «punto nuevo» too frequent in Marea? To change a clip, edit its recipe in `tools/generar_sonidos.py` and run it again. Decide whether all sessions use sound. Key V mutes.
- [x] **Merge `testeo` into `main`.** Done 2026-12-02 at Julián's request, after the first two external tests.
- [x] **Play Modo testeo once in full** with a test pair code (Tutorial → Ensamblaje → Resonancia → Marea). It's the flow of the real sessions and has never been played end to end. Also check the pause between games (`menu.testResultsSec` = 8 s). **Done (Julián, 2026-12-02).**
- [ ] **Finish EX01 in the analysis sheet** (first external test, 2026-12-02; Registro and Sesiones loaded by Claude): consent (Sí) and camera (1 cenital) done. Julián's impressions are in Afinidad A5–A7. From the video: «Tipo de unión» for every Unión row in Registro, then Estados, Episodios and Entrevistas. ~~Open it in Excel and check Resumen~~ **OK in Excel Online (Julián, 2026-12-02).** Julián works on the sheet in the desktop Excel (Mac), on the Desktop file; the Excel Online copy is not used for editing. Before Claude writes to the sheet, Julián saves and closes Excel.
- [ ] **Finish EX02 in the analysis sheet** (second external test, 2026-12-02; REN and CAR; Registro rows 277–474, Sesiones row 6, Afinidad A8–A10 loaded by Claude). From the video: «Tipo de unión», Estados, Episodios, Entrevistas. **Check the 16 separations marked «Posible separación falsa» in Registro column Nota** (heavy pad flickering this session): delete the false Separación/Unión pairs or keep them, so % encajados and N uniones are right.
- [ ] **Finish EX03 in the analysis sheet** (third external test, 2026-12-03; DOM and VIC; Registro rows 475–662, Sesiones row 7, loaded by Claude): consent (Sí) and camera (1 cenital) done; impressions in Afinidad A11–A15. Much less flickering than EX02 (pads cleaned), but Julián may have missed some: 14 separations marked «Posible separación falsa» to check. From the video: «Tipo de unión», Estados, Episodios, Entrevistas.
- [ ] **Finish EX04 in the analysis sheet** (fourth external test, 2026-12-03; ONE (was CAR, renamed to avoid confusion with EX02's CAR) and POL; Registro rows 663–843, Sesiones row 8, Afinidad A16–A18, loaded by Claude): consent (Sí) and camera (1 cenital) done. From the video: «Tipo de unión», Estados, Episodios, Entrevistas, and the 7 separations marked «Posible separación falsa».
- [ ] **Pad flickering (EX02, 2026-12-02):** Julián saw a lot of it. *EX03 (2026-12-03): much less after Julián cleaned the pads before the session (he may have missed some). Likely cause: dirty pads. **Clean the pads before every session.*** Tell Claude when it happened (which game, joined or not, hands on the tokens?) so it can be checked whether a longer loss tolerance or another fix is needed before the next sessions.
- [x] **Open a real session CSV in Excel / the analysis sheet.** Done 2026-12-02: EX01 and EX02 loaded, Resumen OK in Excel Online. «Pieza fijada» appears (15 per session).
- [x] **Add the new events to `Planilla_analisis_sesiones.xlsx`:** «Ancla tocada», «Ancla soltada», «Modo ancla encendido», «Modo ancla apagado», «Punto disuelto». From the tutorial: game «Tutorial», «Paso completado: <paso>», «Paso saltado: <paso>». **Done 2026-12-02:** Listas B33–B52 adds the tutorial examples/practices (completed and skipped) and the four «Tarea modo ancla». Backup of the previous version on the Desktop.
- [x] **Fixed seed for Ensamblaje** (2026-12-01, `ensamblaje.seed` = 5678; −1 = random). Every pair gets the same figures, cuts and piece positions.
- [x] Check that the **clock** (top-right, 7.5 × 2.3 cm; pair code now small above the time, 2026-12-01) and the **score** (top-centre, Resonancia and Marea) don't cover nodes or points near the top edge. *Claude, 2026-12-01: checked in the code. Resonancia was already safe; Marea points and Ensamblaje piece tips could reach under the clock/score and now stay below that strip. Only a quick look at the table is left.* **OK at the table (Julián, 2026-12-02).**
- [ ] **Thesis, spec 3.3:** rewrite it. With modo ancla on, the software (not the token's shape) prevents one-person use; the physical interlock sustains codependence.

- [x] **Decide how many more pairs.** Decided 2026-12-03: no more; the study has 4 pairs (EX01–EX04, all in Modo híbrido). **Next: video analysis.**
- [ ] **Run it on the Windows laptop** (2026-12-02): follow [docs/GUIA_WINDOWS.md](docs/GUIA_WINDOWS.md). Bring `ofxTuio` on a USB stick (not in Git) and note which TUIO bridge the Mac uses. Tell Claude about any build errors and whether touches arrive as mouse clicks.

## 2. Tell Claude after testing
- [ ] Impressions from the two-person games (2026-12-01): is the solo/joined time difference noticeable in Resonancia? Is there dead time? Is Marea understandable, and is 60 s right? Do pairs really choose between joining and splitting?
- [ ] **Next: play again with an external person** (Julián, 2026-12-02). *First one done: EX01 (FER and PAC), 2026-12-02. They valued the tutorial, picked up the mechanics more as the games went on, and often chose to stay apart, joining and separating when needed (40 unions in the Híbrido run). Still open: their answers on sound, timing and Marea.* and ask them the questions above and those in section 1 (tutorial, Modo híbrido, sound). Tell Claude the answers.
- [x] **Occlusion:** Resonancia and Marea now repeat the progress / pressure in an outer ring 2.6 cm outside the element while a token is on it (2026-12-02, `visual.outerRingGapCm`). Check at the table that the ring is outside the hand and doesn't overlap neighbouring nodes too much. Ensamblaje unchanged. **OK at the table (Julián, 2026-12-02).**

## 3. Current rules to review while testing
All values are in `bin/data/settings.json` and can be changed without recompiling.

**Ensamblaje Progresivo**
- [ ] 6 figures with 3, 3, 4, 4, 5, 5 pieces. Success = time per figure, no time limit. Pause between figures 2.3 s (`assembleAnimSec` 0.8 + `resultShowSec` 1.5).
- [ ] Figure radius 8.5 cm inside a zone of 10.5 cm; pieces wait in columns on both sides (shortened near the anchors).
- [ ] A token picks up a piece by touching it (inside its shape or within 2.5 cm of its centre, `pickupRadiusCm`) and carries one at a time.
- [ ] Each piece has one place. It's fixed when the carrying token is over its place (≤ 3.5 cm, `matchMaxDistCm`) **while joined**. Only the carrying token has to be inside the zone. Joined tokens can fix any number of pieces without separating (`onePiecePerUnion` = false).
- [ ] Wrong place: the piece shakes and flashes red; the pair can slide to the right place while still joined.
- [ ] Place outlines fade over the figures (`slotOutlineAlpha` 1, 1, 0.6, 0.3, 0, 0).

**Resonancia Dividida**
- [ ] 6 rounds of 20 s (2 min). Each round: 4–5 single nodes placed at random (≥ 8 cm apart, ≥ 7 cm from the centre), plus one double node at the centre that doesn't reappear once completed (`doubleRespawnSec` = −1).
- [ ] Single node: 3.5 s with one token, **1.5 s joined**, 1 pt. Double node: joined pair only, 2.5 s, 3 pts. Activation radius 3.5 cm; fill drains at 0.25/s when the token leaves.

**Marea de Presión**
- [ ] 60 s. 15 points in total (15 per minute; ends early if all are resolved). Starts with 2; up to 5 at once; a new one every 1.5–3 s (2026-12-02), or 0.5 s after one is dissolved. Pressure starts at 40 % and rises 0.03/s (an untouched point bursts in ~20 s: −5, «Punto perdido»).
- [ ] One token (or two not joined) lowers it at 0.11/s (~5 s to dissolve); joined at 0.23/s (~2 s). Dissolved = +5, «Punto disuelto». Hold radius 3.5 cm.
- [ ] Fusion of two close points needs a joined group of ≥ 4 tokens (`fusionMinTokens`), so it never happens with 2 people (kept from the brief).

**Modo ancla and general**
- [ ] Anchors A (bottom-left) and B (bottom-right), 3 cm radius, on by default; **K** toggles it. Release tolerance 0.5 s. Game elements stay ≥ 6 cm away.
- [ ] Menu buttons are chosen by holding a token 1.5 s (or mouse / keys 1–4).
- [ ] On-screen text faces one side of the table only.

## 4. Known limitations (no action unless they show up)
- **Electrical isolation:** each token only registers while its own owner touches it. Letting go while interlocked logs a «Separación» even though the tokens are still joined. Identify these cases with the video.
- A finger within ~6 cm of a token joins its contact group, and the token isn't recognized while it's there.
- Three interlocked photos (2026-12-01) showed contacts 9–10 mm apart that match neither token. Unexplained; watch for it.
- The screen's touch limit wasn't measured (Julián's call, 2026-12-01). If a token drops out while anchors are touched, check this first.
- A backdated separation is written when it's confirmed, so a CSV row can come after one with a later time. **Sort by `t (s)`** before analysing.
- The Xcode project is out of date. Build with `make -j8 && make run`.

## 5. Documentation
- [ ] More bodystorming, and **photos for the final report**.
- [x] Claude: update [docs/TOKENS.md](docs/TOKENS.md) with the fabricated geometry (done 2026-12-01, version 2).
- [ ] Claude: progress report when Julián asks. *Last: [docs/reportes/2026-12-03.md](docs/reportes/2026-12-03.md).*

## 6. Later / ideas
- [x] 💡 **Participant's idea (two-person test, 2026-12-01):** a single minigame that goes through stages and mixes the three mechanics. **Implemented 2026-12-01 as «Modo híbrido»** (branch `testeo`, menu «Sesión completa», key 5). See section 1 to try it.
- [ ] 💡 Rotation matching in Ensamblaje (the piece must also be oriented). On hold: joined tokens turn together, which makes fine rotation hard.
- [ ] Confirm the final number of tokens (2, one per person).
- [ ] Scaling to 4 people (out of scope). Pair recognition assumes exactly two 3-pad tokens.
