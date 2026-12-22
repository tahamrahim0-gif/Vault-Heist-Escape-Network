# Vault Heist: The Escape Network: Project Report

*Deliverable 2, Design and Analysis of Algorithms*

## 1. Overview

*Vault Heist: The Escape Network* is a C++ game with an SFML window. It teaches ten graph algorithms through ten missions in five acts. A city is a graph:

- districts are vertices,
- streets are edges,
- weights are travel costs,
- arrows are one-way streets,
- capacities limit flow.

In every mission the real algorithm runs one state at a time. The screen shows the graph with highlights on the left and the algorithm's data structures on the right (queue, stack, distance table, union-find, in-degrees, disc/low values or flows). At the natural decision points the game stops and asks the player to make the algorithm's choice: which vertex comes out of the queue, accept this edge or not, which cheapest edge crosses the cut, and so on. A wrong answer costs heat. A correct answer lets the algorithm continue.

The look is the **SpaceHeist ARIA** theme. Its images and fonts are the same files as the first *Vault Heist* project; on top of them it adds the galaxy map, the ARIA hologram and two music tracks. `Space.h` ports that code (sfml_fx.hpp, galaxy.hpp, aria.hpp and the music part of sfml_audio.hpp):

- **Galaxy map** (campaign map): one procedural galaxy per act with ARIA's style table (spiral cyan, nebula magenta, ring orange, pinwheel gold, barred spiral green), a ringed planet per mission (locked = dark with padlock and static, ready, cleared = tinted green, or gold for 3 stars), the spaceship parked at the newest open galaxy, dotted routes and the FUEL gauge. All particles are textured quads from one atlas made in code, drawn in a few batched calls.
- **ARIA** speaks the feedback in the MISSION LOG: her braille-dot portrait plus a speech bubble labelled *nice* (pink), *careful* (orange) or *tip* (cyan), so the label and not only the colour tells the kind.
- **Music:** `assets/music/menu_theme.ogg` on menu, instructions, map and briefing; `mission_theme.ogg` in missions and results, cross-faded over 1.5 s.

The assets in `assets/` are used as follows:

| Asset | Used in the first game for | Used here for |
|---|---|---|
| `menu/f0001..f0240.jpg` (ringed planet video) | main menu background, played forward then backward | the main menu |
| `music/menu_theme.ogg`, `music/mission_theme.ogg` (SpaceHeist ARIA) | menu / map music, mission music | the same |
| `font.ttf` (DejaVu Sans) | all UI text | all UI text |
| `hand.ttf` (Patrick Hand) | the notebook briefing | the notebook briefing |
| `mono.ttf` (DejaVu Sans Mono) | monospace text | the STATE PANEL tables, so columns line up |
| `orb_plain.png` | tree / heap nodes | districts (vertices) |
| `orb_clear.png` | cleared nodes (green) | accepted districts, cleared missions on the map |
| `orb_warn1-4.png` | orange frames of a wrong click | a wrong district click (the orb shakes and flashes) and rejected districts |
| `orb_shield1-3.png` | sorted heap cells (animated shield) | (kept in the folder; the galaxy map shows padlocks instead) |

The drawing helpers were ported too: the palette, the glass `cardBox` panels, the buttons and key caps, the ALARM bar (here the HEAT bar), the lightning inside the orbs, the faceted gold stars, the confetti, the space backdrop with the planet horizon, and the procedural desk and notebook paper (`Notebook.h`). The rank names follow the same idea (Pickpocket ... Master Thief, plus "Legend of the Escape Network").

## 2. Architecture

The design follows the pipeline in Section 4.1 of the brief:

```
PLAYER INPUT  ->  LEVEL CONTROLLER  ->  GRAPH + ALGORITHMS  ->  VISUALIZATION  ->  FEEDBACK
main.cpp          StepController.h       StepAlgorithms.h        Renderer.h          ScoreManager.h
(keys, clicks)    LevelManager.h         (GraphModel,            StatePanel.h        Validator.h
                                          GraphAlgorithms)       Galaxy.h, Aria.h
```

| Module (namespace) | Responsibility |
|---|---|
| **DSA.h** | `GraphModel` and short beginner versions of the ten algorithms (namespace `DSA`), for an easy demo. No SFML |
| **StepAlgorithms.h** | The game's step-by-step versions (`GraphAlgorithms`): the same logic plus the step recording, questions and panel text. It includes `Validator.h` |
| `GraphModel` (DSA.h) | `Vertex {id, label, name, x, y}`, `Edge {id, from, to, weight, capacity, directed}`, `Graph {vertices[], edges[], adjacency list}` |
| `GraphAlgorithms` | The ten algorithms. Each fills a result struct and, when asked, a **Trace**: a list of simple `Step` records |
| `LevelManager` | The ten fixed graphs with fixed coordinates, the mission text, and a short "script" per mission: which algorithm runs, which questions are asked, and the reference answer |
| `Renderer` | Draws every screen with SFML: menu, instructions, map, briefing, mission, result. Marks districts and streets as clickable while it draws them |
| `StatePanel` | Draws the algorithm state panel of the current step (monospace font) |
| `ScoreManager` | Heat, mistakes, stars and rank |
| `Validator` | Independent correctness checks (Section 7.1). It has its own flood fill, cycle check and brute force, so it does not trust the algorithm code |
| `StepController` | The simplified animation controller: Step, Run, Restart, and answer checking |
| `Gfx` (Gfx.h) | The SFML layer: window scaled to a fixed 1280 x 760 game area, fonts, shapes, sprites, the menu video, keyboard and mouse. Works with SFML 2.6 and SFML 3.x |
| `Notebook` | The procedural desk and paper picture of the briefing (ported from the first game) |
| `Space` (Space.h) | The SpaceHeist ARIA theme: batched glow particles, galaxies, planets, ship, star backdrop, ARIA portrait, music, 11 sound effects + engine hum + dev sting, all made in code |
| `GalaxyMap` (Galaxy.h) | The campaign map: galaxy hover and tooltips, zoom in/out, ship flight with trail, sparks and warp, FUEL INSUFFICIENT / FUEL RECHARGED scenes, saved ship position |
| `Aria` (Aria.h) | The big hologram assistant: message queue, greeting, mission walkthrough, feedback, heat warnings at 50% and 80%, 30-second idle nudge |
| `Screens` (Screens.h) | Settings, dev password, dev unlock animation, dev screen (scene previews, sound test) |

**The key idea: algorithms record states, the interface only replays them.**

An algorithm never prints anything. While it runs it changes a working `Step`: vertex and edge states, small tags such as `d=7` or `3/1`, and the panel lines. Then it calls `snap()` to save a copy with one line of explanation. At a decision point it calls `ask()`, which saves a decision step together with the list of **all correct answers**. Those answers come from the running algorithm, never from typed-in tables.

**Following the player's own choices.** Many decisions have more than one correct answer: any ready task in Kahn, either of two equal edges in Prim, any unvisited neighbour in DFS. The default tie-break is the smallest letter or id. When the player gives a different correct answer, `StepController` collects all earlier answers plus the new one, and rebuilds the trace. `ask()` returns the player's answer instead of the default, so from that point the algorithm really continues from the player's choice. Every later state, and the final result that is validated, belong to that choice. The test `DAG, another order chosen by the player` checks this, and so does the mixed campaign run.

**Separate from the interface.** All the algorithm code is in `DSA.h` and `StepAlgorithms.h`, which have no SFML. `tests/tests.cpp` uses them and LevelManager without any SFML code. The same headers compile into the game and into the tests.

## 3. Graph representation

- **Vertices and edges** are fixed arrays with stable integer ids: vertex `i` is `v[i]` and edge `i` is `e[i]`. The graphs are small (at most 12 vertices and 24 edges), so fixed arrays are simple and fast.
- **Adjacency list:** `adj[u][k]` stores *edge ids*, not neighbour ids. So an algorithm reaches the weight, capacity and direction of an edge in O(1), and the renderer can colour the exact edge. An undirected edge is stored in the lists of both end points. A directed edge is stored only in the list of its tail. Each list is kept sorted by neighbour id, which gives the alphabetical tie-break.
- **Edge list:** the `e[]` array itself. Kruskal and Bellman-Ford scan it.
- **Adjacency matrix:** built for display in mission 1.1, where the three forms are compared.
- **Weight vs capacity:** weight is used in path and spanning-tree missions. Capacity is used only in the max-flow mission, as the brief requires.
- **Residual graph (Edmonds-Karp):** this is not a second graph. Each edge `e` has `flow[e]`. The forward residual is `cap - flow` and the reverse residual is `flow`. An *incidence list* (all edges that touch `u`, in or out) lets the BFS use reverse edges in O(deg).

## 4. Algorithms and complexity

V is the number of vertices and E the number of edges. All bounds assume the adjacency list and the stated heap. The data structures are written by hand: `IntQueue` (ring buffer), `IntStack`, `MinHeap` (binary heap of key/value pairs, ties broken by value) and `UnionFind` (union by rank, path compression).

| Algorithm | How it is done here | Time | Notes |
|---|---|---|---|
| BFS | FIFO queue; mark a vertex when it is enqueued | O(V+E) | hop distances and parent links |
| DFS + components + cycle | explicit stack; restart from an unvisited vertex = new component; a non-tree edge to a visited vertex = cycle (undirected) | O(V+E) | validator checks the cycle answer with the rule E > V - C |
| Dijkstra | binary heap with lazy deletion (stale entries skipped) | O((V+E) log V) | refuses graphs with a negative weight |
| Bellman-Ford | V-1 passes over the edge list with early stop, then one extra pass | O(VE) | the extra pass finds only negative cycles reachable from the source |
| Kruskal | insertion sort of edges (stable, by weight then id) + union-find | O(E log E) with a heap or merge sort; insertion sort is O(E²) but E <= 24 | builds a forest on a disconnected graph |
| Prim | binary heap of crossing edges, lazy deletion | O(E log V) | starts a new tree on a disconnected graph, so it gives a forest |
| Kahn | in-degree array + ready list | O(V+E) | leftover vertices = directed cycle |
| Bipartite | BFS two-colouring over every component | O(V+E) | first same-colour edge = odd cycle |
| Bridges / cut vertices | recursive DFS with disc[] and low[] | O(V+E) | bridge: low[v] > disc[u]; cut vertex: low[v] >= disc[u], root with 2+ children |
| Edmonds-Karp | BFS shortest augmenting path in the residual graph | O(VE²) | last BFS gives side S of the minimum cut |

**Sorting in Kruskal.** I used insertion sort because the city has at most 24 streets, it is stable (equal weights keep id order, which matches the tie-break rule shown to the player), and it is easy to follow. The O(E log E) bound in the brief assumes a comparison sort such as merge sort. Swapping in one would not change anything else.

**Correctness conditions from Section 5.1, and how they are enforced:**

- Dijkstra returns `false` and shows "refused" on any negative weight.
- Bellman-Ford leaves weights untouched. The heat in 2.2 is a separate mistake penalty.
- Mission 2.2 changes the map to show a *reachable* negative cycle. The tests also cover an *unreachable* one, which is correctly not reported.
- MST is reported as a tree only if it has V-1 edges. Otherwise it is a forest.
- Topological sort reports "impossible" when vertices are left over.
- Bridges and cut vertices are computed on undirected graphs only.
- Max flow uses reverse residual edges, and the cut capacity is compared with the flow value.

## 5. Gameplay rules (heat and stars)

- **Route mission 2.1** (non-negative costs): driving a street adds its cost to heat. Capacity = `ceil(1.5 x optimal) + 2`. It is computed in whole numbers as `(3·opt + 1)/2 + 2`. The optimal cost comes from Dijkstra. Stars: 3 for the optimal cost with no mistakes; 2 for cost <= 1.25 x optimal with at most one mistake; 1 for any valid arrival before the budget runs out.
- **All other missions:** heat = mistakes x penalty (2), capacity 10. Stars depend on correctness and mistakes only (3 / 2 / 1 for 0 / 1 / more mistakes). The route formula and path costs are never used there, as the brief requires.
- **Bellman-Ford:** weights stay as given. Heat is the separate non-negative mistake penalty.
- **Run** finishes the mission automatically and caps it at 1 star. **Restart** resets the state, heat and mistakes. Heat reaching capacity ends the mission with 0 stars, and the player can restart.

## 6. Interface

- **Required screens:** main menu (Campaign, Instructions, Settings, Dev mode, Quit); campaign galaxy map (5 galaxies with zoom and flight scenes, 10 planets, LOCKED / NEW / stars, FUEL gauge); briefing; mission screen (HUD with the HEAT bar, the city map, STATE PANEL, MISSION LOG with the decision, Step / Run / Restart / Map buttons, a progress bar through the states); result view (cleared or caught, animated stars, stat tiles, reference answer, explanation and the validator's PASS/FAIL list).
- **Mouse and keyboard.** Districts (orbs) and streets (the line or its label) are clickable when the decision asks for one; YES / NO and a number keypad appear when needed. Every action also has a key. While a screen is drawn, each clickable thing registers a "hot spot"; a click is tested against the hot spots of the frame on screen, so what you see is what you click. Streets are hit within 9 pixels of the line.
- **Visual rule:** every state has a colour *and* a second cue. Districts: a dim orb with no badge (unseen), a pulsing ring and badge `>` (current), a dashed ring and badge `+` (frontier), badge `v` (visited), the green "clear" orb and badge `*` (accepted), the warning orb and badge `x` (rejected). Streets: dotted, thick with a moving pulse, dashed, thin solid, double line, and x marks. A legend is always on screen. Graphs use fixed coordinates.
- **ARIA:** the hologram sits bottom-left of the city map (the map was moved right to make room). She speaks in a bubble that never covers a district. Click her to skip a message.
- **Dev mode (password `8086`):** unlocks all missions without saving stars, and holds the two ARIA features that break the PDF's star rules: the Assist toggle (T) and hints (?), which cap a mission at 2 stars. Normal mode follows the PDF rules exactly.
- **Drawing:** the game draws into a fixed 1280 x 760 area that is scaled to fit the window with black bars, so resizing never stretches it (same as the first game).

## 7. Testing

1. **Unit tests (`tests/tests.cpp` → `TEST_REPORT.md`):** 67 tests, all passing. Ten of them check that the simple versions in `DSA.h` give the same answers as the game's step-by-step versions on 300 random graphs and every mission map. They cover every case in the Section 7 table: connected, disconnected and single-vertex graphs; multiple components, a tree and a cycle; Dijkstra with several paths, an unreachable vertex, a zero-weight edge and a rejected negative weight; Bellman-Ford with a negative edge, a reachable negative cycle and an unreachable one; MST on connected, equal-weight and disconnected graphs; a DAG with several orders (including a player-chosen order) and a cyclic graph; a tree, an even cycle and an odd cycle; a path, a cycle and K4 for bridges; and a classic network (flow 23) plus a unit-capacity network.
2. **Validator checks (Section 7.1):** each result is also checked by `Validator`:
   - visited at most once, and parent links are real edges;
   - the route is valid and its weight equals the distance; plus a triangle-inequality certificate that the distances are optimal;
   - MST has V-1 edges, is connected and acyclic, and the Kruskal total equals the Prim total;
   - every edge goes forward in the topological order, and an independent DFS confirms the cycle when there is none;
   - no edge joins two vertices of the same colour, and a brute force over all 2^V splits confirms "not bipartite";
   - every vertex and edge is removed and the components recounted;
   - flow obeys capacity and conservation, and the flow value equals the cut capacity.
3. **Randomized cross-checks:** 200 random graphs. Dijkstra matches Bellman-Ford, Kruskal matches Prim, the bridges and cut vertices match brute force, and every max flow is valid and equals the min cut.
4. **Execution evidence (Section 7.2, `EXECUTION_EVIDENCE.txt`):** for each mission, the input graph and parameters, *every* intermediate state (narration, vertex states, panel contents and decision answers), the final output and the verification lines.
5. **End-to-end play (`PLAYTHROUGH_TEST.md`):** the real SFML game played the full campaign three times from a script (under a virtual X display on Linux): a perfect run with the keyboard, a mixed run where every answer was *clicked* (378 clicks: districts, streets, YES/NO, keypad, buttons, galaxies, planets, Fly to next galaxy) with wrong answers, alternative valid choices, a longer route, Quit, Restart, Run, a caught mission and a replay, and a perfect run with clicks only. Each click goes through the same hit test as a real mouse click and must land on the intended item. In every run the stars saved by the game matched the expected stars exactly, on both SFML 2.6 and SFML 3.1.

## 8. Limitations

- **SFML is not a basic library.** The brief's "basic libraries" idea is kept for the logic (no STL containers; the queue, stack, heap and union-find are hand-written, and the tests build without SFML), but the window, fonts and images need SFML, as in the first project.
- **Not run on real Windows.** The game was cross-compiled for Windows (MinGW-w64 against an SFML 3.1 Windows build) and played on Linux. A real Windows run of `run.bat` (which installs SFML with MSYS2's pacman) still needs one manual check.
- **Music was not heard.** The test machine has no sound card, so test runs skip the music. Both tracks were checked to open and decode with SFML (718 s and 102 s), and the SFML 3 build was started without a sound device and kept running. The Windows cross-build was made without audio (`-DVH_NO_AUDIO`), because the Windows SFML here was built without its audio module.
- **Sound effects were not heard either.** They are made in code (ported from the ARIA project) and were built and played on a machine with no sound card, so only "no crash" is proven.
- **The menu video is 240 JPG files (about 9 MB).** It is read one frame at a time from disk. If the folder is missing, the menu falls back to the drawn space backdrop.
- **Small fixed graphs.** Up to 12 vertices and 24 edges, as fixed arrays. Kruskal uses insertion sort, which is fine at this size but not O(E log E).
- **Heat is a game rule,** not a measure of complexity. The fixed penalty of 2 and capacity of 10 for non-route missions are design choices.
