# Pending — things Julián will do

Commitments made while starting the minigame sprint (Oct 2026). Tick them off as they're done.

## 1. Build the new physical tokens
- [x] Fabricate tokens **A** and **B** so they are detected on their own *and*, when interlocked, are recognized as one unit.
  - Plan: fabrication starts the week of 2026-10-05. On Monday 2026-10-05 Julián asks last year's student for his 3D models, to use as a starting point.
  - Status 2026-10-15: pad layout defined (docs/TOKENS.md, v1); Julián is designing the token bodies in Fusion.
  - **Status 2026-11-30: tokens fabricated.** Next step is testing them (task 7, section 7).
- [x] **Tokens finalized (Julián, 2026-12-01):** B with 3 pads, failing contacts enlarged.
- [x] **Shape change in the fabricated tokens (2026-11-30):** (measured; values set — see below) A is **equilateral** and B is **isosceles** (not scalene as in TOKENS.md v1). Before testing:
  - measure B's real pad-centre distances (and A's) and send them to Claude, to update `tokenSidesMm` (B is still 15 / 23.25 / 35 mm) and the interlock distance `interlockedCentroidDistMm` (13.23 mm);
  - check in diagnostic mode (**P**) which letter B is read as (the old core may not read an isosceles triangle as 'E'); if it's another letter, add it to `tokenLetters` B;
  - update docs/TOKENS.md and the simulator shapes with the real geometry.
  - From the Fusion drawings (2026-11-30, estimated from screenshots, ±1 mm): A ≈ 23.6 / 23.6 / 26.0 mm (almost equilateral), B (its 3 right-hand pads) ≈ 17.0 / 17.0 / 28.7 mm. They interlock **side by side**. Backup plan: B with 4 pads (needs code changes: the pair would have 7 points).
  - ~~Risk to check: A read as B~~ → confirmed at the table (A read as 'C' 3 times); fixed by identifying tokens by side lengths (2026-11-30).
  - **First table test (2026-11-30, photos of the diagnostic panel):**
    - A alone ≈ **26.8 / 28.9 / 30.6 mm** (10 readings, ±1 mm). Usually read as 'A', but in 3 photos as 'C', and once labelled **B**: the near-equilateral risk is real.
    - B was used with **4 pads** (read as 'I'/'J', which match no token). Its isosceles trio ≈ **19.4 / 20.5 / 33.5 mm**; the 4th (middle) pad sits ≈ 26 / 27 / 31 mm from the others. Some readings dropped a pad or showed a ghost contact.
    - Interlocked: distance between A's centre and B's trio centre ≈ **59.6 mm** (5 photos, 59.2–60.1); one photo gave 49.5 (to check). The closest pads of the two trios are ≈ 46–50 mm apart, more than the 41 mm grouping distance (`clusterThresholdPx` 150).
    - "Par encajado: SI" also showed side by side and diagonally: with 7 contacts the pair decoding fails and the old fallback (any group of ≥ `joinedMinPoints` 6 contacts = joined) takes over.
    - Wrong placements (side by side, diagonal, further apart) give centre distances of 47.3 / 68.2 / 74.6 mm, so the 59.6 ± 2 mm check would reject them. In the correct interlock the distances from A's centre to B's pads are ≈ 58.3 / 59.0 / 66.6 mm (rigid signature, proposed as an extra check).
    - **Decided 2026-11-30: B's middle pad is disabled** (B = 3-pad isosceles). Retest planned by Julián on 2026-12-01 with clearer positions.
    - Open questions from the test (report 2026-11-30): one "correct" interlock photo gave 49.5 mm between centres (maybe not fully interlocked); some readings dropped a pad or showed a ghost contact 5.8 mm from another; high appear/disappear counts — unknown whether contacts flicker with the token held still.
    - **Done 2026-11-30 (simulator only):** new `settings.json` values (sides, 59.6 ± 2 mm, `clusterThresholdPx` 220, old fallback off via `proximityJoinFallback` = false), single tokens identified by side lengths (`singleFitTolMm` 3.5), and the rigid check (`interlockedPadDistMm` 58.3 / 59.0 / 66.6 ± 2.5). Simulator uses the measured pad positions. **To verify at the table.**
    - Side effect to watch: with grouping at ~60 mm, a finger touching the screen within 6 cm of a token joins its group (that token then isn't recognized while the finger is there).
  - **Diagnostic mode now shows calibration data (2026-11-30):** under each token its 3 sides in mm and which token it resembles (error in mm against each); with exactly 6 contacts, the best split into A and B, its error vs. `pairFitTolMm`, and the distance between both centres vs. `interlockedCentroidDistMm` ± `interlockedTolMm`.
- [x] Share their geometry (2026-10-15): full spec in [docs/TOKENS.md](docs/TOKENS.md). A = equilateral, 30 mm sides; B = scalene, 35 / 15 / 23.25 mm; Ø5 mm pads. When interlocked, the 6 pads interleave in a roughly circular layout, 42.5 × 38.2 mm.
- [x] ~~**Probe tests before fabricating**~~ → superseded (2026-11-30): the tokens were fabricated and measured directly in diagnostic mode. Original item: two Ø5 mm pads at **11 mm** between centres must read as 2 contacts; a Ø5 mm pad must register reliably; A and B alone must read as 'A' and 'E' in the debug panel.
- [x] **Interlocked-pair recognition by size matching** (2026-10-15, branch `tokens-v1`): `TokenTracker` tries the 10 ways of splitting 6 points into two trios and picks the best match with A's and B's side lengths (`tokenSidesMm`). It counts them as interlocked only if their centres are at the interlock distance (13.2 ± 3 mm). Otherwise they're just close. Falls back to the old spatial split for the current tokens. Verified in the simulator.
- [x] Token B mapped to 'E' (`tokenLetters` B = "BCE", keeps the current B working) and simulator updated with the new shapes (T key switches new / current tokens).
- [x] **Verify the recognition with the real new tokens** (done 2026-12-01: pair recognized, wrong placements rejected; contacts stable after enlarging) (fabricated 2026-11-30, now to test), including printing error and screen noise, and calibrate `pairFitTolMm` (2.5) and `interlockedTolMm` (3). Pad positions must be accurate to about **1–1.5 mm**: recognition drops to ~85 % at 2 mm error per pad. (Report 2026-10-15.)
- [x] **Branch `tokens-v1` merged into `main`** (Julián, 2026-12-01). ~~Branch `tokens-v1` stays separate from `main`~~ (decided 2026-10-15). Julián merges it into `main` himself after testing with the fabricated tokens. Until then `main` keeps the current detection (proximity joining at 5 cm, spatial split). To work on the new tokens: `git checkout tokens-v1`; to go back: `git checkout main`.

Until then, "joined" is inferred by proximity: two tokens whose centres are closer than `joinDistanceCm` (5 cm), or whose contacts merge into one group of ≥ `joinedMinPoints` (6) points. This means tokens that merely pass close to each other also count as joined for a moment. With the new tokens, `joinDistanceCm` can probably be set to `0`.

- [ ] **Electrical isolation when interlocked (confirmed by Julián 2026-11-10):** each token only registers while *its own* owner touches it, also when interlocked. If one person lets go of their token while interlocked, the screen stops seeing its 3 pads and the software logs a **Separación** even though the tokens are still physically joined. Julián identifies these cases when reviewing the log and the video after the session.

## 2. Report on occlusion
- [ ] During testing, tell Claude whether a token physically covering what's drawn under it (fragments, nodes, points) is a problem. All games currently use the token's own centre, with no offset.

## 3. Review the gap-filled ambiguities while testing
All values below live in `bin/data/settings.json` and can be changed without recompiling.

**Ensamblaje Progresivo**
- [ ] Central zone is a **10.5 cm radius**, around a figure of **8.5 cm radius** (both enlarged from 6 / 4.5 cm on 2026-10-04 so puzzle places are far enough apart for a token to aim at). The brief's 25–30 cm radius doesn't fit a ~29.6 cm tall screen. Pieces wait in columns on both sides of the zone.
- [ ] A token carries one fragment at a time and **keeps carrying it inside the zone**. With only 2 tokens, players have to make several trips.
- [x] ~~**One fragment is fixed per union:**~~ → replaced 2026-12-01: joined tokens can fix any number of pieces without separating (`onePiecePerUnion` = false). Old rule: when a token carrying a fragment is joined to another token inside the zone (`minJoinedTokens` = 2), that fragment is fixed into the figure. To fix the next one, the tokens must separate and join again. If both tokens carry a fragment, a union fixes only one. The figure completes when the last fragment is fixed.
  - History: 2026-10-01 fragments snapped into place with a single token. 2026-10-03 (first fix) they were dropped loose on entering the zone and fused all at once on joining, but that broke the game: the fragment was released at the zone border and couldn't be picked up again. 2026-10-03 (current) one fragment per union, as Julián asked.
- [ ] **Puzzle matching (2026-10-04):** each piece has exactly one place in the figure. Figures are cut at irregular angles, so every piece has its own shape. A piece is fixed only if the token carrying it is over its own place (within `matchMaxDistCm` = 3.5 cm) when the union happens. Only the carrying token has to be inside the zone; the partner can join from outside it.
- [ ] **Wrong place:** the piece shakes and flashes red, and the union is **not** used up. While still joined, the tokens can slide to the correct place and the piece fixes there.
- [ ] **Place outlines fade over the cycles** (`slotOutlineAlpha` = 1, 1, 0.6, 0.3, 0, 0): fully visible in cycles 1–2, fainter in 3–4, only the silhouette in 5–6.
- [ ] **Test the sizes at the table with the real tokens (Julián, week of 2026-10-05):** figure radius 8.5 cm, zone 10.5 cm, match distance 3.5 cm, and whether the token covering its target place (occlusion) makes aiming hard.
- [ ] 💡 **Future option, not implemented: rotation matching.** The piece turns with the token and must also be oriented correctly. On hold because the software can't tell token A's rotation apart in 120° steps (equilateral triangle), and joined tokens turn together, which makes fine rotation hard. Worth revisiting with the new tokens.
- [x] 💡 **Mechanic idea, implemented 2026-10-03 as "one fragment fixed per union"** (see above): players bring a fragment into the zone, then connect their tokens to fix it; repeat for each fragment.
- [ ] A token picks up a piece by touching it (inside its shape, or within 2.5 cm of its centre). A token already resting on a piece when a cycle starts can't pick it up until it moves off it.
- [ ] Success = **time per cycle**, shown after each figure. No time limit per cycle. 6 cycles with 3, 3, 4, 4, 5, 5 fragments, and a different shape each cycle.

**Resonancia Dividida** (rules changed 2026-11-10, task 4)
- [ ] **6 cycles of 20 s (2 min).** Each cycle shows **3–4 single nodes** (1 token, fill 2 s, **1 pt**) and **1 optional double node** at the centre (joined pair, fill 2.5 s, **3 pts**). The old separate "double phase" is gone, so joining is no longer forced.
- [ ] ~~Single-node spacing 6 / 14 / 24 cm~~ (removed 2026-12-01: random placement), balanced (each twice) and shuffled with a **fixed seed**. If 4 nodes don't fit at a cycle's spacing (always the case at 24 cm), fewer nodes are used; the spacing is never shrunk. Single nodes stay ≥ 7 cm from the double node (`centerClearCm`).
- [ ] Activation radius 3.5 cm; fill drains at 0.25/s when the token leaves. A joined pair can also activate single nodes. Completed nodes don't respawn within a cycle.
- [ ] Calibrate in bodystorming whether 20 s per cycle really makes splitting up necessary, and the double node's value (3).
- [ ] **Changed 2026-12-01 (later):** 4–5 single nodes, **20 s rounds**; nodes placed **at random** (≥ 8 cm apart, ≥ 7 cm from the double node), no more distance per round; **one double node per round at the centre, no respawn** (respawn tried and reverted the same day; `doubleRespawnSec` = −1). Test at the table: dead time.
- [ ] **Changed 2026-12-01:** single node 3.5 s with one token, **1.5 s joined** (`joinedFillSec`). Check at the table that the difference is noticeable and splitting still pays off with far nodes.
- [x] ~~**Spacing and node count aren't independent:**~~ (no longer applies, 2026-12-01) at 24 cm there are always 3 single nodes (4 don't fit), while at 6 and 14 cm there can be 4. Keep this in mind when analysing far-spacing cycles. (Report 2026-11-10.)

**Marea de Presión** (mechanic inverted 2026-12-01; items below the first are the old rules, kept for history)
- [ ] **New mechanic (2026-12-01):** pressure starts 40 % and rises 0.03/s (bursts in ~20 s, −5, «Punto perdido»); one token lowers it (~5 s to dissolve), joined ~2 s; dissolved = +5, «Punto disuelto». **60 s** (150 s until later on 2026-12-01), a point every 3–6 s, max 3. Bigger score with +N/−N marks. Calibrate at the table: is it understandable, is 60 s right, do pairs really choose between joining and splitting? Add «Punto disuelto» to the Excel sheet.
- [ ] ~~Session 330 s.~~ At most 3 points at once, a new one every 6–12 s. Each point lasts 40 s.
- [ ] Fill starts at 60 %, decays 0.04/s. Fill gain is +0.05/s with 1 token, **+0.125/s joined**. Score is 1/s low mode, **2.5/s high mode**. **A point that empties costs −10** (`lostPointPenalty`); one that expires costs nothing. (Changed 2026-11-10, task 3.)
- [ ] A point disappears when empty or at the end of its lifetime.
- [ ] Two tokens on the same point but *not* joined = low mode.
- [ ] Fusion: 2 points closer than 8 cm merge when a joined group of ≥ `fusionMinTokens` (4) covers both. Never happens with 2 people (expected).

**General**
- [ ] Menu buttons are chosen by holding a token on them for 1.5 s (or a mouse click / keys 1–4). Four buttons: the three games and "Modo testeo".
- [ ] On-screen text faces one side of the table only.

## 4. Screen measurements
- [x] Screen identified (2026-10-04): **ViewSonic TD2455** (model VS17978), 23.8", 1920 x 1080, pixel pitch 0.2745 mm, visible area 527 x 296.5 mm. `pxPerCm` set to **36.43** (was 36.5). The hand-measured 50.3 cm width was off; the real visible width is 52.7 cm.

## 5. Open issues from the progress report (2026-10-03)

**Testing**
- [ ] Systematic testing of all three games on the table with the physical tokens. So far: automated runs in the desktop simulator and Julián's preliminary solo bodystorming.
- [x] Bodystorming with other people (first sessions before 2026-10-15). **Finding:** with the current tokens the experience isn't good enough, because they don't interlock, so the game doesn't encourage working as a team. This supports building the new interlocking tokens.
- [ ] **More bodystorming, and take photos for the final report** (Julián, requested 2026-10-15).
- [x] Bodystorming with the new interlocking tokens once they're fabricated (first two-person games 2026-12-01), to check whether interlocking does encourage teamwork.

**Detection (unresolved limitations)**
- [x] The software can't tell "interlocked" from "very close" (verified with the real tokens 2026-12-01) (see section 1). **Solved in the simulator** on branch `tokens-v1` (2026-10-15); still to verify with the real new tokens. Proximity joining is now off (`joinDistanceCm` = 0).
- [x] ~~Splitting a merged cluster assumes 3 contact points per token.~~ The new tokens keep 3 points each (2026-10-15), so the assumption holds.

**Research workflow**
- [ ] There's no time reference on screen to sync the game with the session video. The brief asks to point to specific moments in the interview. Consider a small session clock, or rely on automatic logging once it exists.

**Ensamblaje Progresivo**
- [ ] Calibrate the pickup radius (2.5 cm); figure, zone and match sizes are covered by the table test above.
- [ ] Calibrate how the place outlines fade (`slotOutlineAlpha` = 1, 1, 0.6, 0.3, 0, 0 per cycle). (Report 2026-10-04.)
- [ ] Re-test the rule that only the **carrying** token must be inside the zone. It was added after the last simulator run on 2026-10-04 and hasn't been tested since. (Report 2026-10-04.)
- [ ] **No fixed seed** for the starting piece positions **or the cut angles of the figures** (unlike Resonancia and Marea), so every session gets differently shaped pieces. With puzzle matching, difficulty depends on piece shape, so sessions aren't comparable. Fine for bodystorming; consider a fixed seed before sessions with participants. (Report 2026-10-04.)

**Resonancia Dividida**
- [x] ~~Session length vs. the brief's 6–7 min~~ → Julián set Resonancia to 2 min (2026-11-10).

**Marea de Presión**
- [ ] Calibrate the exact visual difference between low and high mode (currently colour, ring thickness and pulse speed).

**Tooling**
- [ ] The Xcode project (`Titulo3D.xcodeproj`) doesn't include the new source files. Build with `make`, or regenerate the Xcode project if needed.

## 6. Later
- [ ] Confirm the final number of tokens (2 for now, one per person).
- [ ] ~~Automatic event logging~~ → now in scope: task 2 of the 2026-11-09 plan (section 7).
- [ ] Scaling to 4 people (out of scope this sprint). Note: the interlocked-pair recognition assumes exactly **two** tokens of 3 pads each; it would need generalizing for more tokens. (Report 2026-10-15.)

## 7. Plan after the research update (2026-11-09)
New hypothesis: a pair's interaction quality is higher when working with the tokens interlocked than when working apart (compared within each pair). The pair chooses when to interlock; the software must not force it, except to fix pieces in Ensamblaje. Easy interlocking is a requirement. Data goes to an Excel sheet via an event log.

All tasks are done on branch `tokens-v1` (Julián, 2026-11-10), merged into `main` in task 7.

- [x] **1. Diagnostic mode** (2026-11-10): **P** key. Raw contacts with stable numbers and positions in mm, distances between contacts (centre to centre and edge to edge), min/max contacts in the last 5 s, counts of appearances / disappearances / brief contacts (< 0.5 s), what the system recognizes (A, B read as E, interlocked pair), and a timed log of contact and token events. **C** resets the counters. No game runs while it's on. Verified in the simulator; still to use with the real probes.
- [x] **2. Event log and session clock** (2026-11-10):
  - **Session start:** the app opens asking for the pair code (typed, Enter). The session clock starts there and shows `P01 mm:ss` in the **top-right corner**. **N** closes the session and asks for a new code.
  - **CSV:** one file per session in `bin/data/registros/<code>_<date-time>.csv`, `Pareja;Juego;t (s);Evento;Token`, UTF-8 with BOM. Separator, decimal and folder are in `settings.json` → `registro`.
  - **Events → token:** Inicio / Fin de juego (No aplica), Unión / Separación voluntaria (Par), Pieza fijada (Par), Nodo completado (A, B or Par), Punto perdido (only when a point empties, not when it expires), Cambio de fase (Resonancia, not counting the first phase).
  - **Extra event, asked by Julián: «Juego interrumpido»** when a game is left halfway (M, R, another game, N or quitting the app).
  - **Outside a game nothing goes to the main CSV.** Token appear/disappear goes to `<...>_tokens.csv` (Juego = «Menú» outside games).
  - `bin/data/registros/` is **excluded from Git**, so participants' data never goes to GitHub.
  - Verified with a simulated session. «Pieza fijada» wasn't exercised in that run.
- [ ] Check at the table that the clock box (top-right, 7.5 × 1.9 cm) and the score (top-centre, Marea and Resonancia) don't cover nodes or pressure points near the top edge; if they do, keep games out of those areas.
- [x] **3. Marea** (2026-11-10): the pair now fills and scores **2.5×** a single token (0.125/s fill, 2.5 pts/s), and a point that empties costs **−10**, shown as a red "−10" over the lost point and in the results. Verified in the simulator. With one active point joining pays off (2.5 vs 1/s); with two, splitting up does (≈30 vs 27.5 over the ~15 s it takes the neglected point to empty).
- [ ] Calibrate the Marea balance in bodystorming: check whether pairs really face a choice, and adjust `highScorePerSec`, `lostPointPenalty` and `decayPerSec` if they don't.
- [x] **4. Resonancia** (2026-11-10): one phase per cycle with 3–4 single nodes (1 pt) + 1 optional double node (3 pts); 6 cycles of 20 s = 2 min; spacing 6 / 14 / 24 cm kept (seeded, never shrunk). Score shown during the game and in the results. Verified in the simulator.
- [x] **5. Ensamblaje and game order** (2026-11-10): one piece per union confirmed in the code (plus puzzle matching), unchanged. New 4th menu button **"Modo testeo"** (also key **4**) runs Ensamblaje → Resonancia → Marea; after each game its results show for **8 s** with a countdown, then the next starts by itself; after the last one it goes back to the menu. Order and seconds in `settings.json` (`menu.testOrder`, `menu.testResultsSec`). Choosing a game by hand, M, or N leaves the test mode. Verified in the simulator.
- [x] **6. Brief contact losses** (2026-11-10): tolerances now in **seconds** in `settings.json`: `tokenLossToleranceSec` = **0.5** (a token can vanish this long without counting as removed) and `pairLossToleranceSec` = **0.75** (time without interlock before the pair counts as separated). During the tolerance the token keeps counting at its last position in all three games (piece kept, node keeps filling, Marea mode kept). Confirmed «Desaparece» / «Separación» events carry the time the loss **started**, to match the video. Verified in the simulator.
- [x] **Calibrate both tolerances with the real tokens** (2026-12-01: Julián found no false separations with 0.5 / 0.75 s; values kept) (Julián: "for now"; to test at the table).
- [ ] Note for the Excel sheet: a backdated separation is written when it's confirmed, so a row can come after another with a later time. **Sort by `t (s)`** before analysing.
- [ ] **Open a real session CSV in the Excel sheet** and check columns, accents and decimals. So far only the file's bytes were checked. (Report 2026-11-10.)
- [ ] Check that **«Pieza fijada»** reaches the log in a real Ensamblaje game; it wasn't exercised in the simulated session. (Report 2026-11-10.)
- [ ] Calibrate the pause between games in Modo testeo (`menu.testResultsSec` = 8 s). (Report 2026-11-10.)
- [x] **7. Real tokens** (merged into `main` 2026-12-01; two-person test done; touch limit not checked, Julián's call) (fabricated 2026-11-30, A equilateral / B isosceles; testing now): verify pair recognition, calibrate `pairFitTolMm` / `interlockedTolMm`, then merge `tokens-v1` into `main`.
- [ ] **8. Report** at the end of each working day.

## 8. Plan for Tuesday 2026-12-01 (from report 2026-11-30)
**Retest results (2026-12-01, 31 photos in `docs/tokens/fotos/2026-12-01/`, not in Git; B with 3 pads):**
- Recognition works when all 6 contacts are read: 7/7 such interlocked photos → "Par encajado: SI" with all checks OK (centres 58.5–60.3 mm). All 7 wrong placements with both tokens read → "no" (45–72 mm). Yesterday's 49.5 mm "correct" photo was probably a wrong placement (today 49.9 mm in a wrong one).
- Single labels by side lengths always right (A error 0.3–1.8 mm, B 0.6–1.6), even when the shape letter said 'C' or 'E'.
- **Main problem: pads dropping out.** A incomplete in 8/31 photos, B in 6/31. Then the cluster shows as 'J'/'K' (4–5 pts) and no pair is recognized.
- **Which pads fail** (from which contact reappeared most recently with the token held still, and which ones remain when one is missing):
  - **B: the right base pad** (looking from above, cylinder end/apex away from you, tab towards you). Last to reappear in 10/12 complete readings. When B has 2 contacts they are always apex + a base pad; the apex never dropped. Interlocked (A left, B right, seen from above) it is B's pad nearest to A on the side **towards you**.
  - **A: its pad nearest to B on the far side** (interlocked, A left, B right, seen from above: the pad close to B, away from you). Last to reappear in 5/7 readings; the pad far from B never dropped.
- [x] Julián: fix those two pads physically (contacts enlarged; stable per Julián 2026-12-01) (decided 2026-12-01; software workaround on hold): height/flatness vs the others, conductive connection to the cylinder. Then retest in diagnostic mode.
- After Julián's first physical fix (2026-12-01, 8 more photos): B alone read 3 stable contacts once (18.1 / 20.0 / 33.2 mm), but then lost a pad for > 3 s; now it is B's **other base pad** (looking from above, apex away, tab towards you: the **left** one; interlocked: B's pad near A, on the side away from you). A alone (one photo) still had a pad reappear ~3 s before, probably again one of its pads next to B. Three photos show contacts 9–10 mm apart that match neither token (asked Julián what they were).
- 2026-12-01: Julián enlarged the failing contact(s) ("it was too small") and reports it reads better; no photos after the change. The 3 interlocked photos with contacts 9–10 mm apart (not matching either token) remain unexplained — watch for it while playing.
- [x] ~~Possible software help, not decided:~~ not needed after the physical fix (2026-12-01). recognize a token with one pad missing (2 contacts at a known distance) or a pair with 5 contacts.
Most urgent first. Everything on branch `tokens-v1` (`git pull` first, then `make -j8 && make run`).
- [x] **1. Remove B's middle pad physically** (Julián, 2026-12-01). It is the lone pad on the centre line, on the tab side, the one closest to A when interlocked (≈ 26 / 27 / 31 mm from the other three). Ignoring it by software was offered and declined.
- [x] **2. Retest in diagnostic mode (P)** (done 2026-12-01, see results above), pressing **C** first and holding each token **still for 10 s** before each photo (label each photo):
  - A alone and B alone, 3 positions each: label must be A / B, "se parece a" error under ~3.5 mm;
  - correctly interlocked, 3–5 photos: "Par encajado: SI", the calibration block OK on all three lines;
  - wrong placements (side by side, diagonal, further apart, nearly touching): must say "no";
  - note whether contacts flicker while still (appear/disappear counters).
- [x] **3. Send the photos to Claude** to adjust tolerances if needed (`interlockedTolMm`, `interlockedPadTolMm`, `singleFitTolMm`).
- [ ] **4. Play each game once with the real tokens** — Ensamblaje, Resonancia and Marea played with two people (2026-12-01). **Still open:** Modo testeo with a pair code and check the CSV: «Unión» / «Separación voluntaria» when expected, «Pieza fijada» in Ensamblaje, no spurious separations. Open the CSV in Excel.
- [ ] 5. Check whether the clock/score cover game elements near the top edge.
- [x] 6. (Merged 2026-12-01 at Julián's request.) If all of the above works: decide with Claude whether to merge `tokens-v1` into `main` (task 7).
- [ ] Claude: update docs/TOKENS.md with the fabricated geometry; report at the end of the day.

## 9. Open after report 2026-12-01
- [x] Measure the enlarged contacts in diagnostic mode (Julián 2026-12-01: stable): "Contactos ahora" must stay fixed with the tokens still (no photos after the fix yet).
- [x] Play Ensamblaje (new rule), Resonancia and Marea full games with the real tokens (two people, 2026-12-01).
- [ ] Play Modo testeo with a test code.
- [x] ~~All table games so far were played by one person holding both tokens.~~ Two-person test done (Julián, 2026-12-01).
- [x] **Modo ancla implemented (2026-12-01, simulator only).** Anchors A (bottom-left) and B (bottom-right), 3 cm radius; on by default; **K** toggles it.
- [x] Test the anchors at the table (Julián 2026-12-01: comfortable for two people, no palm leakage):
  - ~~check that the screen accepts 8+ simultaneous contacts~~ dropped by Julián 2026-12-01 — (pair + 2 anchors + stray fingers); the diagnostic shows "Contactos totales en pantalla";
  - check that the anchor positions are reachable and comfortable for two people;
  - check that resting a palm on an anchor doesn't leak contacts outside it, closer than 6 cm to a token.
- [ ] Julián (outside the code): rewrite spec 3.3 of the thesis (with anchors on, the software, not the token's shape, prevents one-person use; the physical interlock sustains codependence) and add the 4 new events to `Planilla_analisis_sesiones.xlsx`.
