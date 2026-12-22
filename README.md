# Vault Heist · The Escape Network

The vault is behind you. To reach the airfield, you have to navigate a city where every district is a vertex and every street is an edge. Choose the next stop, connect the districts and work out how many cars can escape.

This C++17 and SFML game follows [Vault Heist: The Living Vault](https://github.com/tahamrahim0-gif/Vault-Heist-ARIA) with **10 graph missions across five acts**. Step through each algorithm and see the queue, distance table or residual network change as you play.

![Escape Capacity with a highlighted augmenting path and the flow table](docs/screenshots/10_decision.jpg)

[Download source and assets](https://github.com/tahamrahim0-gif/Vault-Heist-Escape-Network/archive/refs/heads/main.zip) · [Project report](REPORT.md) · [Algorithm tests](TEST_REPORT.md) · [Campaign tests](PLAYTHROUGH_TEST.md)

## Screenshots

| Main menu | Act 5 map |
| --- | --- |
| ![Campaign menu](docs/screenshots/00_menu.jpg) | ![The last two missions on the galaxy map](docs/screenshots/99_map_end.jpg) |
| **Mission briefing** | **Dijkstra’s shortest path** |
| ![The Fastest Escape notebook briefing](docs/screenshots/03_briefing.jpg) | ![Selecting the next district with ARIA](docs/screenshots/03_decision.jpg) |
| **Kruskal’s minimum spanning tree** | **Final mission result** |
| ![Choosing whether to accept a tunnel](docs/screenshots/05_decision.jpg) | ![Three stars for Escape Capacity](docs/screenshots/10_result.jpg) |

Captured from the compiled Linux game during a scripted mouse playthrough. All ten saved scores matched the expected results. The algorithm test suite passed 67 checks.

## Build and play

Extract the entire ZIP and keep all 14 files in `packs/` together. The launch scripts unpack the original 735 assets into `assets/` on first use. Save data stays in `vh2_save.txt` on your machine.

**Windows** — Install MinGW-w64 and a matching SFML SDK, then double-click `run.bat`. Place the SDK in `SFML` next to the launcher or set `SFML_DIR`. The supplied launcher can also install SFML using an existing MSYS2 UCRT64 installation. Windows tar is needed for extraction.

**Linux** — Install g++, tar and SFML with graphics, window, system and audio libraries. The build was tested with SFML 2.6.1. Run from the project folder.

```sh
sh build.sh
./VaultHeist2
```

Select **Campaign**, enter the first galaxy and choose a mission. Read the notebook briefing, then press **S** to advance one step. Watch the state panel before making a decision.

## Test the algorithms

```sh
g++ -std=c++11 -O2 tests/tests.cpp -o /tmp/escape-tests
/tmp/escape-tests
```

Windows users can run `run_tests.bat`. For the graphical playthroughs on Linux, install Xvfb and xauth, then run `sh tests/run_playthrough.sh`. Those runs use a temporary save directory.

## 3. Controls

Everything can be done with the **mouse** or the **keyboard**.

| Where | Mouse | Key |
|---|---|---|
| Any screen | | **M**: mute / unmute (remembered) |
| Mission | click the tab on the right edge | **P**: slide the STATE PANEL out / in (it slides in when a mission starts) |
| Instructions | Prev / Next / page dots | Left / Right arrows, 1-4, Esc |
| Intro | click | Space, Esc or Enter: skip the rocket launch |
| Menu | click Campaign / Instructions / Settings / Dev mode / Quit | Up/Down or W/S, ENTER, 1-5 |
| Galaxy map | click a galaxy | arrows or WASD + ENTER; Esc or MENU: back to the menu |
| Inside a galaxy | click a planet | arrows + ENTER; Esc: zoom back out; Q: menu; 1-9 and 0 jump to a mission |
| Galaxy scenes | | Space or Esc: skip |
| Galaxy map | | `!`: dev mode screen |
| Briefing | START MISSION / Back | ENTER / ESC |
| Mission | **Step** button | **S**, SPACE or ENTER: show the next algorithm state |
| Mission | **Run** button | **R**: the algorithm finishes on its own (counts for 1 star at most) |
| Mission | **Restart** button | **X**: back to the first state; heat and mistakes reset |
| Mission | **Map** button | **Q** or ESC: back to the campaign map |
| Mission | click ARIA or her bubble | skip to her next message |
| Decision: a district | click the district (orb) | its letter A-I |
| Decision: a street | click the street line or its `#n` label | type its number, then ENTER |
| Decision: a number | the keypad (0-9, -, Delete, OK) | digits, `-`, BACKSPACE, ENTER |
| Decision: yes / no | YES / NO buttons | Y / N |
| Result | Play again / Fly to next galaxy / Campaign map | X / F / ENTER |

**Tie-break rule:** when several answers are equally good, the algorithm's default is the smallest letter or street number. But any correct answer is accepted, and the algorithm then carries on from **your** choice. For example, in Kahn's algorithm you can pick any ready task, and in Prim you can pick either of two equally cheap streets.

## 4. Rules: heat and stars

- **Route mission (2.1, all costs >= 0):** every street you drive adds its cost to heat. Heat capacity = `ceil(1.5 x best cost) + 2`. The game computes the best cost with Dijkstra, so it is never typed in by hand.
  - 3 stars: best cost and no mistakes.
  - 2 stars: cost <= 1.25 x best and at most 1 mistake.
  - 1 star: you reached the Airfield before the heat ran out.
- **Every other mission:** each wrong answer adds a fixed penalty (2 heat, capacity 10). The route formula is **not** used. In Bellman-Ford (2.2) the street weights are never changed and never used as heat, because they can be negative.
  - 3 stars: no mistakes. 2 stars: one mistake. 1 star: finished in budget.
- Heat reaches capacity: **caught**, 0 stars, and you can restart.
- Using **Run** still completes the mission, for 1 star.
- A mission opens when the one before it has at least one star.

## 4b. Settings and dev mode

**Settings** (main menu): music on/off, sound effects on/off, galaxy scenes on/off, and reset progress (click twice). All are saved.

**Dev mode** (main menu, or `!` on the galaxy map). Password: **`8086`**.

- A correct password plays a dev sting sound and a short "DEV MODE UNLOCKED" glitch animation with a particle burst.
- Every mission is open. Stars earned in dev mode are **never saved**; "Leave dev mode" brings your real progress back.
- Two SpaceHeist ARIA features break the PDF's star rules, so they exist **only in dev mode**:
  - **Assist toggle** (key **T**, or the chip under ARIA): switches ARIA on or off. It is not on the A key, because A is a district letter.
  - **Hints** (key **?**, or the Hint chip): the first press points at the highlighted line of the state panel, the second gives the algorithm's own answer. Any hint caps that mission at **2 stars**.
- The dev screen also has previews of every galaxy scene (zoom, flight, FUEL INSUFFICIENT, FUEL RECHARGED) and a sound test for every effect.

In normal mode the game follows the PDF rules exactly: no hints, no assist toggle, all missions unlock in order.

## 5. The missions

| Act | Level | Mission | Algorithm | You decide |
|---|---|---|---|---|
| 1 | 1.1 | Map the City | adjacency list / matrix / edge list | degree, neighbour, edge test, which structure fits which job |
| 1 | 1.2 | Scout the Districts | BFS, DFS, components, cycle | next vertex out of the queue, where DFS goes deeper, an unreachable district, number of components, cycle yes/no |
| 2 | 2.1 | Fastest Escape | Dijkstra (binary heap) | the unsettled vertex with the smallest distance, then drive the route yourself |
| 2 | 2.2 | Toll Trap | Bellman-Ford | does each street relax (pass 1), the cost to the Airfield, negative cycle yes/no on the changed map |
| 3 | 3.1 | Build the Tunnel | Kruskal + Union-Find | accept or reject each street in sorted order |
| 3 | 3.2 | Power the District | Prim (binary heap) | the cheapest street that leaves the tree |
| 4 | 4.1 | Schedule the Heist | Kahn topological sort | any ready task; then: is a plan still possible after a new rule? |
| 4 | 4.2 | Crew Assignment | bipartite BFS two-colouring | the crew of each member; then the street that breaks the rule |
| 5 | 5.1 | Find the Weak Point | bridges and articulation points | every cut vertex and every bridge, using the disc/low table |
| 5 | 5.2 | Escape Capacity | Edmonds-Karp max flow | the bottleneck of each augmenting path and the max flow (checked against the min cut) |

**Map symbols:** colour is never the only signal. A legend is always under the map.

| State | District | Street | Colour |
|---|---|---|---|
| unseen | dim orb, no badge | dotted | grey |
| current | pulsing ring, badge `>` | thick, with a moving pulse | gold |
| frontier / candidate | dashed ring, badge `+` | dashed | blue |
| visited / processed | badge `v` | thin solid | teal |
| accepted (path, tree, answer) | green "clear" orb, badge `*` | double line | green |
| rejected / invalid | warning orb, badge `x` | x marks | red |

A wrong district click makes that orb shake and flash orange with a `!` badge (the wrong-click frames of the first game).

## 6. Project structure

```
VaultHeist_EscapeNetwork/
  main.cpp            game flow: menu, campaign, briefing, mission, result, settings, dev mode, save file
  DSA.h               the graph (GraphModel) and simple beginner versions of the 10 algorithms, no SFML
  StepAlgorithms.h    the game's step-by-step versions: same logic plus step recording, questions and panel text
  Validator.h         MODULE Validator       independent correctness checks of every result
  LevelManager.h      MODULE LevelManager    10 fixed graphs, mission text, mission scripts, reference answers
  StepController.h    MODULE Step controller Step / Run / Restart, follows the player's choices
  ScoreManager.h      MODULE ScoreManager    heat, mistakes, stars, rank names
  Renderer.h          MODULE Renderer        all mission screens, the city map (orbs + streets), HUD, legend, clicks
  StatePanel.h        MODULE StatePanel      the right-hand algorithm state panel
  Galaxy.h            the galaxy map: zoom, flight, warp, fuel scenes, planets, tooltips
  Aria.h              ARIA: hologram, speech bubble, message queue, walkthrough, heat warnings, idle nudge
  Screens.h           Settings, dev password, dev unlock animation, dev screen
  Gfx.h               SFML layer: window, fonts, shapes, sprites, menu video, keyboard + mouse
  Notebook.h          the desk + notebook paper of the briefing (from the first game)
  Space.h             the SpaceHeist ARIA theme: galaxies, planets, ship, star backdrop, ARIA portrait, music, sound effects
  assets/             fonts, orb images, menu video and music (assets/music) from SpaceHeist ARIA
  run.bat             build (MinGW + SFML) and run on Windows
  run_tests.bat       build and run the tests on Windows
  tests/tests.cpp     Section 7 test cases -> TEST_REPORT.md + EXECUTION_EVIDENCE.txt
  tests/autoplay.cpp  test tool: writes a full scripted campaign (keys or clicks)
  tests/run_playthrough.sh   Linux test: plays the whole campaign through the real SFML game
  tests/playthrough/  the scripts and logs of the three campaign runs
  TEST_REPORT.md      test inputs, expected and actual outputs
  EXECUTION_EVIDENCE.txt  every state of every mission (input, middle states, output, verification)
  PLAYTHROUGH_TEST.md end-to-end campaign test results
  REPORT.md           the project report (architecture, representation, algorithms, complexity, testing, limits)
  docs/screenshots/   selected captures from the mixed campaign run
```

Each module is its own namespace (`GraphModel`, `GraphAlgorithms`, `Validator`, `LevelManager`, `StepController`, `ScoreManager`, `Renderer`, `StatePanel`, `GalaxyMap`, `Aria`, `Screens`, `Gfx`, `Notebook`, `Space`). For a demo of the algorithms, open **DSA.h** alone: it has the simple versions and no drawing code. The source has no comments. `main.cpp` uses `using namespace std;` and `using namespace` for the modules. Every `{` and `}` sits on its own line.


## New in this version

- Video intro: your launch video plays at start (frames in `assets/intro`, sound `assets/intro/intro.ogg`; can be switched off in Settings; Space, Esc or a click skips). If `assets/intro` is missing, a built-in code rocket animation plays instead.
- When the right-hand panel is closed, the city map stretches to use the space, and a MISSION METERS rail shows states seen, heat, districts and streets done, mistakes, route cost, live stars and whose turn it is.
- The right-hand panel (state panel + mission log) slides in when a mission starts; the tab or **P** slides it out and in.
- Instructions are now 4 large pages.
- Settings: music and sound volume, intro, ARIA speech bubbles, auto-open panel, warning flashes (saved in `vh2_save.txt` as `VH2_OPT`).
- FUEL INSUFFICIENT now shows a blinking LOW FUEL meter.

Delete `VaultHeist2.exe` (already removed here) and run `run.bat` to rebuild.
