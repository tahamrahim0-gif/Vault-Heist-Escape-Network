# End-to-end campaign test (SFML version)

**Goal:** prove that the real game (menus, campaign map, briefings, missions, Step / Run / Restart / Map, mouse clicks on districts and streets, result screens and the save file) works for the whole campaign, not only the algorithm code.

**How it works**

1. `tests/autoplay.cpp` runs the same `StepController` the game uses, and writes the input a player would give for a planned campaign: key presses, or clicks.
2. The real `main.cpp` (SFML) is started under a virtual X display (`xvfb-run`) with `VH_SCRIPT=<script>`. `Gfx.h` then reads its input from the script instead of the keyboard and mouse.
   - `key X` is a key press.
   - `tap X` is a mouse click on the item that has key X (a district, a street `EDGEn`, a mission card `PICKn`, a button, a keypad key). The click goes to the centre of that item **through the same hit test as a real mouse click**, and the test fails if the click lands on anything else or if the item is not on screen.
   - `shot NAME` saves a screenshot.
3. At the end, the stars the game wrote to `vh2_save.txt` are compared with the stars the tool expected.

Command: `tests/run_playthrough.sh` (add `SFML_DIR=/path` to use another SFML build).

## Results

| Run | Input | Expected stars (1.1 ... 5.2) | Saved by the game | Clicks | Click errors | Result |
|---|---|---|---|---|---|---|
| perfect | keyboard | 3 3 3 3 3 3 3 3 3 3 | 3 3 3 3 3 3 3 3 3 3 | 0 | 0 | PASS |
| mixed | mouse | 1 3 2 2 3 1 3 3 3 3 | 1 3 2 2 3 1 3 3 3 3 | 378 | 0 | PASS |
| perfect | mouse | 3 3 3 3 3 3 3 3 3 3 | 3 3 3 3 3 3 3 3 3 3 | 356 | 0 | PASS |

All three runs passed with **SFML 2.6.1** and again with **SFML 3.1.0** (the version MSYS2 installs), after adding the full ARIA feature set (zoom, flight and fuel scenes, the big ARIA, dev mode, settings) and removing all comments. In the mouse runs the script clicks a galaxy (`tap GALn`, which flies the ship there and zooms in), then a planet (`tap PICKn`); Esc zooms back out; after the last mission of an act it clicks **Fly to next galaxy**. The game exited normally (exit code 0) every time. Test runs skip the music (no sound card).

## What the mixed run does

| Mission | What the script did | Expected | Saved |
|---|---|---|---|
| 1.1 | 3 wrong answers (heat 6/10) | 1 | 1 |
| 1.2 | always picked the LAST valid choice (other DFS order, other unreachable district), so the trace is rebuilt from the player's choices | 3 | 3 |
| 2.1 | 1 wrong district click, then drove the longer route A>C>F>G by clicking districts (cost 14, best 13, 2-star limit 16) | 2 | 2 |
| 2.2 | clicked **Map** in the middle, came back, played with 1 mistake (YES / NO buttons, keypad) | 2 | 2 |
| 3.1 | 2 wrong answers, then **Restart** (heat and mistakes reset), then perfect | 3 | 3 |
| 3.2 | clicked **Run** after 2 decisions (assisted: 1 star) | 1 | 1 |
| 4.1 | picked another valid topological order | 3 | 3 |
| 4.2 | last valid choices; the street that breaks the rule was clicked on the map | 3 | 3 |
| 5.1 | clicked the cut vertices and bridges in another order | 3 | 3 |
| 5.2 | 5 wrong answers: heat 10/10, **CAUGHT** screen (0 stars), then **Play again**, then perfect | 3 | 3 |

The screenshots in `screenshots/` were taken during this run: every briefing, the first decision of every mission, the first wrong answer, every result screen, the caught screen, the menu, the instructions and the campaign map before and after.

## Other checks

- **Dev mode run:** a separate script typed a wrong password (ACCESS DENIED), then `8086` (unlock animation), played all four scene previews and a sound, opened Settings, jumped to mission 4.1, asked for two hints (stars capped at 2, second hint gives the answer) and switched assist off. Passed on SFML 2.6 and 3.1; pictures are `screenshots/d*.png` and `screenshots/scene_*.png`.

- **Unit tests:** `tests/tests.cpp`, 67 of 67 pass (`TEST_REPORT.md`, `EXECUTION_EVIDENCE.txt`).
- **Windows build:** `main.cpp` compiles and links with the Windows compiler (`x86_64-w64-mingw32-g++ -std=c++17 -O2`) against a Windows build of SFML 3.1 made from SFML's source, giving `VaultHeist2.exe` (built with `-DVH_NO_AUDIO`, since that Windows SFML has no audio module; run.bat links sfml-audio on a real PC). `tests.cpp` also builds for Windows.
- **Code style:** a script checked every `.h` and `.cpp`: every `{` and `}` is on its own line, with a blank line after each block. 0 problems.

## What was not checked

- Music was not heard (no sound card here). The two tracks open and decode with SFML.
- The `.exe` was **not run on a real Windows PC** (no Windows machine here). So these still need one quick check on Windows:
  - `run.bat` itself (finding MSYS2, installing SFML with pacman, or using an SFML folder),
  - that the window opens and the menu video plays.
- The game logic, screens and clicks are the same code that passed the three runs above; only the operating system around SFML differs.
