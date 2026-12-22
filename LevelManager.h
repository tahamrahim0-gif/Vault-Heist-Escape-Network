#pragma once

#include <cstdio>
#include <cstdarg>
#include <cstring>
#include "StepAlgorithms.h"

namespace LevelManager
{
    using namespace GraphModel;
    using namespace GraphAlgorithms;

    const int NUM_LEVELS = 10;
    const int LABEL_NONE = 0;
    const int LABEL_WEIGHT = 1;
    const int LABEL_ID = 2;
    const int LABEL_FLOW = 3;

    struct Level
    {
        int index;
        char code[6];
        int act;
        char title[32];
        char algo[48];
        char story[5][104];
        int nStory;
        char goal[4][104];
        int nGoal;
        bool route;
        int penalty;
        int fixedCap;
        int labelMode;
        Graph g[2];
        int nGraphs;
        int src;
        int dst;
    };

    struct Outcome
    {
        Validator::Report checks;
        char reference[4][110];
        int nRef;
        char explain[3][110];
        int nExplain;
        int refCost;
        int walk[32];
        int walkLen;
        int walkCost;
    };

    const char* actName(int act)
    {
        if (act == 1)
        {
            return "Act 1 - The Blueprint District (graph basics)";
        }

        if (act == 2)
        {
            return "Act 2 - The Toll Roads (shortest paths)";
        }

        if (act == 3)
        {
            return "Act 3 - The Underground (spanning trees)";
        }

        if (act == 4)
        {
            return "Act 4 - The Planning Room (ordering and teams)";
        }

        return "Act 5 - The Final Getaway (weak points and flow)";
    }

    void setText(char* dst, const char* src, int size)
    {
        strncpy(dst, src, size - 1);
        dst[size - 1] = '\0';
    }

    void story(Level& L, const char* s)
    {
        setText(L.story[L.nStory], s, 104);
        L.nStory++;
    }

    void goal(Level& L, const char* s)
    {
        setText(L.goal[L.nGoal], s, 104);
        L.nGoal++;
    }

    void header(Level& L, int idx, const char* code, int act, const char* title, const char* algo)
    {
        L.index = idx;
        setText(L.code, code, 6);
        L.act = act;
        setText(L.title, title, 32);
        setText(L.algo, algo, 48);
        L.nStory = 0;
        L.nGoal = 0;
        L.route = false;
        L.penalty = 2;
        L.fixedCap = 10;
        L.labelMode = LABEL_WEIGHT;
        L.nGraphs = 1;
        L.src = 0;
        L.dst = 0;
    }

    void loadLevel(int idx, Level& L)
    {
        Graph& g = L.g[0];

        if (idx == 0)
        {
            header(L, idx, "1.1", 1, "Map the City", "Adjacency list, matrix, edge list");
            story(L, "The thief is out of the vault, but the city alarm is ringing.");
            story(L, "Before running anywhere, read the city map. The same streets can be");
            story(L, "stored three ways: adjacency list, adjacency matrix and edge list.");
            goal(L, "Watch the streets being stored, then answer questions about degrees,");
            goal(L, "neighbours and which representation fits which job.");
            initGraph(g, false);
            addVertex(g, "Vault", 4, 2);
            addVertex(g, "Market", 28, 2);
            addVertex(g, "Docks", 52, 2);
            addVertex(g, "Station", 4, 11);
            addVertex(g, "Park", 28, 11);
            addVertex(g, "Airfield", 52, 11);
            addEdge(g, 0, 1, 4, 0);
            addEdge(g, 1, 2, 3, 0);
            addEdge(g, 0, 3, 2, 0);
            addEdge(g, 1, 4, 5, 0);
            addEdge(g, 3, 4, 1, 0);
            addEdge(g, 4, 5, 2, 0);
            addEdge(g, 2, 5, 6, 0);
        }
        else if (idx == 1)
        {
            header(L, idx, "1.2", 1, "Scout the Districts", "BFS, DFS, components, cycle check");
            story(L, "Scouts spread out from the Vault. BFS sweeps the city ring by ring");
            story(L, "with a queue; DFS dives down one street at a time with a stack.");
            story(L, "Some districts are cut off, and somewhere a loop of streets hides.");
            goal(L, "BFS: say which district leaves the queue next. DFS: choose where to");
            goal(L, "go deeper. Then count the connected components and spot the cycle.");
            L.labelMode = LABEL_NONE;
            initGraph(g, false);
            addVertex(g, "Vault", 4, 7);
            addVertex(g, "Market", 16, 2);
            addVertex(g, "Docks", 16, 12);
            addVertex(g, "Station", 28, 7);
            addVertex(g, "Park", 40, 7);
            addVertex(g, "Mall", 52, 7);
            addVertex(g, "Harbor", 36, 1);
            addVertex(g, "Tower", 56, 1);
            addVertex(g, "Mill", 56, 12);
            addEdge(g, 0, 1, 1, 0);
            addEdge(g, 0, 2, 1, 0);
            addEdge(g, 1, 3, 1, 0);
            addEdge(g, 2, 3, 1, 0);
            addEdge(g, 3, 4, 1, 0);
            addEdge(g, 4, 5, 1, 0);
            addEdge(g, 6, 7, 1, 0);
            addEdge(g, 7, 8, 1, 0);
        }
        else if (idx == 2)
        {
            header(L, idx, "2.1", 2, "Fastest Escape", "Dijkstra (binary heap)");
            story(L, "Police cars are on the way. Every street has a travel cost (all >= 0).");
            story(L, "Dijkstra finds the cheapest way from the Vault to every district.");
            story(L, "Then YOU drive the escape. Every street you use adds its cost to Heat.");
            goal(L, "Settle the unsettled district with the smallest distance each round.");
            goal(L, "Then move street by street from the Vault (A) to the Airfield (G).");
            L.route = true;
            L.penalty = 1;
            L.dst = 6;
            initGraph(g, false);
            addVertex(g, "Vault", 3, 7);
            addVertex(g, "Market", 16, 2);
            addVertex(g, "Docks", 16, 12);
            addVertex(g, "Station", 30, 7);
            addVertex(g, "Tower", 44, 2);
            addVertex(g, "Harbor", 44, 12);
            addVertex(g, "Airfield", 58, 7);
            addEdge(g, 0, 1, 4, 0);
            addEdge(g, 0, 2, 2, 0);
            addEdge(g, 1, 2, 1, 0);
            addEdge(g, 1, 3, 5, 0);
            addEdge(g, 2, 3, 8, 0);
            addEdge(g, 2, 5, 10, 0);
            addEdge(g, 3, 4, 2, 0);
            addEdge(g, 3, 5, 6, 0);
            addEdge(g, 4, 6, 3, 0);
            addEdge(g, 5, 6, 2, 0);
            addEdge(g, 1, 4, 12, 0);
        }
        else if (idx == 3)
        {
            header(L, idx, "2.2", 2, "Toll Trap", "Bellman-Ford");
            story(L, "One-way toll streets. Some pay YOU (negative cost), so Dijkstra is");
            story(L, "not allowed here. Bellman-Ford relaxes every street, pass after pass.");
            story(L, "Then the toll gang opens a new street that may create a money loop.");
            goal(L, "Pass 1: for each street say if it lowers a distance (Y/N).");
            goal(L, "Give the cost to the Airfield, then detect the negative cycle.");
            goal(L, "Heat here uses a fixed mistake penalty, never the (negative) tolls.");
            L.dst = 5;
            L.nGraphs = 2;
            initGraph(g, true);
            addVertex(g, "Vault", 3, 7);
            addVertex(g, "Market", 18, 2);
            addVertex(g, "Docks", 18, 12);
            addVertex(g, "Station", 34, 2);
            addVertex(g, "Tower", 34, 12);
            addVertex(g, "Airfield", 50, 7);
            addEdge(g, 0, 1, 6, 0);
            addEdge(g, 0, 2, 7, 0);
            addEdge(g, 1, 3, 5, 0);
            addEdge(g, 1, 4, -4, 0);
            addEdge(g, 2, 3, -3, 0);
            addEdge(g, 2, 4, 9, 0);
            addEdge(g, 4, 3, 7, 0);
            addEdge(g, 3, 5, 2, 0);
            copyGraph(g, L.g[1]);
            addEdge(L.g[1], 5, 2, -8, 0);
        }
        else if (idx == 4)
        {
            header(L, idx, "3.1", 3, "Build the Tunnel", "Kruskal + Union-Find");
            story(L, "The crew digs tunnels so every hideout is connected underground.");
            story(L, "Digging costs money, so we want the cheapest set of tunnels that");
            story(L, "still connects everything: a minimum spanning tree.");
            goal(L, "Streets come in order of cost. Accept (Y) a street if it joins two");
            goal(L, "different groups, reject (N) it if it would close a cycle.");
            initGraph(g, false);
            addVertex(g, "Vault", 3, 1);
            addVertex(g, "Bank", 28, 1);
            addVertex(g, "Docks", 56, 1);
            addVertex(g, "Cellar", 12, 7);
            addVertex(g, "Depot", 38, 7);
            addVertex(g, "Mill", 22, 13);
            addVertex(g, "Airfield", 56, 13);
            addEdge(g, 0, 1, 7, 0);
            addEdge(g, 0, 3, 5, 0);
            addEdge(g, 1, 2, 8, 0);
            addEdge(g, 1, 3, 9, 0);
            addEdge(g, 1, 4, 7, 0);
            addEdge(g, 2, 4, 5, 0);
            addEdge(g, 3, 4, 15, 0);
            addEdge(g, 3, 5, 6, 0);
            addEdge(g, 4, 5, 8, 0);
            addEdge(g, 4, 6, 9, 0);
            addEdge(g, 5, 6, 11, 0);
        }
        else if (idx == 5)
        {
            header(L, idx, "3.2", 3, "Power the District", "Prim (binary heap)");
            story(L, "The hideouts need power from the Vault's generator. Cables follow");
            story(L, "the streets. Grow the powered area one cable at a time, always");
            story(L, "taking the cheapest cable that leaves the powered area.");
            goal(L, "Type the number (#) of the cheapest crossing street each round.");
            goal(L, "The result is checked against Kruskal on the same map.");
            initGraph(g, false);
            addVertex(g, "Vault", 3, 7);
            addVertex(g, "Market", 16, 2);
            addVertex(g, "Docks", 16, 12);
            addVertex(g, "Station", 30, 7);
            addVertex(g, "Tower", 44, 2);
            addVertex(g, "Harbor", 44, 12);
            addVertex(g, "Airfield", 58, 7);
            addEdge(g, 0, 1, 3, 0);
            addEdge(g, 0, 2, 4, 0);
            addEdge(g, 1, 2, 2, 0);
            addEdge(g, 1, 3, 6, 0);
            addEdge(g, 2, 3, 5, 0);
            addEdge(g, 2, 5, 9, 0);
            addEdge(g, 3, 4, 4, 0);
            addEdge(g, 3, 5, 4, 0);
            addEdge(g, 4, 6, 7, 0);
            addEdge(g, 5, 6, 3, 0);
            addEdge(g, 1, 4, 9, 0);
        }
        else if (idx == 6)
        {
            header(L, idx, "4.1", 4, "Schedule the Heist", "Topological sort (Kahn)");
            story(L, "Seven tasks, and an arrow X -> Y means X must be done before Y.");
            story(L, "Find an order that respects every arrow (a topological order).");
            story(L, "Later a new rule arrives. Does a valid plan still exist?");
            goal(L, "Each round pick ANY task whose in-degree is 0 (many orders are OK).");
            goal(L, "Then decide if the new plan with the extra rule can be scheduled.");
            L.labelMode = LABEL_NONE;
            L.nGraphs = 2;
            initGraph(g, true);
            addVertex(g, "Recon", 4, 3);
            addVertex(g, "Cameras", 22, 1);
            addVertex(g, "Lockpick", 22, 7);
            addVertex(g, "Bribe", 4, 11);
            addVertex(g, "CrackVault", 38, 7);
            addVertex(g, "LoadVan", 52, 2);
            addVertex(g, "Escape", 52, 12);
            addEdge(g, 0, 1, 1, 0);
            addEdge(g, 0, 2, 1, 0);
            addEdge(g, 1, 4, 1, 0);
            addEdge(g, 2, 4, 1, 0);
            addEdge(g, 3, 4, 1, 0);
            addEdge(g, 4, 5, 1, 0);
            addEdge(g, 4, 6, 1, 0);
            addEdge(g, 5, 6, 1, 0);
            copyGraph(g, L.g[1]);
            addEdge(L.g[1], 6, 2, 1, 0);
        }
        else if (idx == 7)
        {
            header(L, idx, "4.2", 4, "Crew Assignment", "Bipartite check (BFS two-colouring)");
            story(L, "Eight crew members, and a street between two names means they know");
            story(L, "each other. People who know each other must work in DIFFERENT crews.");
            story(L, "Then a new friendship shows up. Can the split still work?");
            goal(L, "Put each new member in crew 1 or crew 2 (opposite of the neighbour).");
            goal(L, "In part two, find the street that breaks the two-crew rule.");
            L.labelMode = LABEL_ID;
            L.nGraphs = 2;
            initGraph(g, false);
            addVertex(g, "Ace", 4, 2);
            addVertex(g, "Blade", 24, 2);
            addVertex(g, "Cipher", 24, 12);
            addVertex(g, "Dash", 4, 12);
            addVertex(g, "Echo", 40, 12);
            addVertex(g, "Fox", 56, 12);
            addVertex(g, "Ghost", 40, 2);
            addVertex(g, "Hawk", 56, 2);
            addEdge(g, 0, 1, 1, 0);
            addEdge(g, 1, 2, 1, 0);
            addEdge(g, 2, 3, 1, 0);
            addEdge(g, 3, 0, 1, 0);
            addEdge(g, 2, 4, 1, 0);
            addEdge(g, 4, 5, 1, 0);
            addEdge(g, 1, 6, 1, 0);
            addEdge(g, 6, 7, 1, 0);
            copyGraph(g, L.g[1]);
            addEdge(L.g[1], 1, 3, 1, 0);
        }
        else if (idx == 8)
        {
            header(L, idx, "5.1", 5, "Find the Weak Point", "Bridges and articulation points");
            story(L, "The police want to block the city with as few roadblocks as possible.");
            story(L, "A weak district (articulation point) or weak street (bridge) is one");
            story(L, "whose removal splits the city into more pieces. Find them first.");
            goal(L, "Read the disc/low table built by DFS, then name every articulation");
            goal(L, "point (letter) and every bridge (street number #).");
            L.labelMode = LABEL_ID;
            initGraph(g, false);
            addVertex(g, "Vault", 4, 2);
            addVertex(g, "Market", 4, 12);
            addVertex(g, "Docks", 16, 7);
            addVertex(g, "Station", 30, 7);
            addVertex(g, "Tower", 40, 2);
            addVertex(g, "Harbor", 40, 12);
            addVertex(g, "Mill", 52, 12);
            addVertex(g, "Airfield", 58, 4);
            addEdge(g, 0, 1, 1, 0);
            addEdge(g, 0, 2, 1, 0);
            addEdge(g, 1, 2, 1, 0);
            addEdge(g, 2, 3, 1, 0);
            addEdge(g, 3, 4, 1, 0);
            addEdge(g, 3, 5, 1, 0);
            addEdge(g, 4, 5, 1, 0);
            addEdge(g, 5, 6, 1, 0);
            addEdge(g, 6, 7, 1, 0);
        }
        else
        {
            header(L, idx, "5.2", 5, "Escape Capacity", "Edmonds-Karp maximum flow");
            story(L, "The whole crew escapes at once. Each one-way street can carry only");
            story(L, "so many getaway cars (its capacity). How many cars can reach the");
            story(L, "Airfield together? The answer is limited by the tightest cut.");
            goal(L, "For each augmenting path found by BFS, give its bottleneck.");
            goal(L, "Then give the maximum flow and check it equals the min cut.");
            L.labelMode = LABEL_FLOW;
            L.dst = 5;
            initGraph(g, true);
            addVertex(g, "Vault", 3, 7);
            addVertex(g, "Market", 18, 2);
            addVertex(g, "Docks", 18, 12);
            addVertex(g, "Station", 38, 2);
            addVertex(g, "Harbor", 38, 12);
            addVertex(g, "Airfield", 56, 7);
            addEdge(g, 0, 1, 0, 10);
            addEdge(g, 0, 2, 0, 10);
            addEdge(g, 1, 2, 0, 2);
            addEdge(g, 1, 3, 0, 4);
            addEdge(g, 1, 4, 0, 8);
            addEdge(g, 2, 4, 0, 9);
            addEdge(g, 4, 3, 0, 6);
            addEdge(g, 3, 5, 0, 10);
            addEdge(g, 4, 5, 0, 10);
        }
    }

    void addRef(Outcome& out, const char* fmt, ...)
    {
        if (out.nRef >= 4)
        {
            return;
        }

        va_list args;
        va_start(args, fmt);
        vsnprintf(out.reference[out.nRef], 110, fmt, args);
        va_end(args);
        out.nRef++;
    }

    void explain(Outcome& out, const char* s)
    {
        if (out.nExplain < 3)
        {
            setText(out.explain[out.nExplain], s, 110);
            out.nExplain++;
        }
    }

    void letters(const Graph& g, const int* list, int n, char* buf, const char* sep)
    {
        buf[0] = '\0';

        for (int i = 0; i < n; i++)
        {
            char t[8];
            sprintf(t, "%c%s", g.v[list[i]].label, i + 1 < n ? sep : "");
            strcat(buf, t);
        }
    }

    void clearMarks(Trace* tr)
    {
        for (int i = 0; i < MAXV; i++)
        {
            markV(tr, i, ST_UNSEEN);
        }

        for (int i = 0; i < MAXE; i++)
        {
            markE(tr, i, ST_UNSEEN);
        }
    }

    void script11(const Level& L, Trace* tr, Outcome& out)
    {
        const Graph& g = L.g[0];
        buildRepresentations(g, tr);
        int c[MAXC];
        int B = 1;
        int E = 4;

        markV(tr, B, ST_CURRENT);
        c[0] = g.deg[B];
        ask(tr, ASK_NUMBER, c, nullptr, 1, c[0], "What is the DEGREE of %c (%s)? (how many streets touch it)", g.v[B].label, g.v[B].name);
        snap(tr, "Correct: the list of %c holds %d entries, so deg(%c) = %d.", g.v[B].label, g.deg[B], g.v[B].label, g.deg[B]);
        markV(tr, B, ST_VISITED);

        int nc = 0;

        for (int i = 0; i < g.deg[E]; i++)
        {
            c[nc] = other(g, g.adj[E][i], E);
            nc++;
        }

        markV(tr, E, ST_CURRENT);
        int nb = ask(tr, ASK_VERTEX, c, nullptr, nc, c[0], "Name ANY neighbour of %c (%s).", g.v[E].label, g.v[E].name);
        markV(tr, nb, ST_ACCEPTED);
        snap(tr, "Correct: %c is in the adjacency list of %c (row %c of the matrix has a 1 in column %c).", g.v[nb].label, g.v[E].label, g.v[E].label, g.v[nb].label);
        markV(tr, E, ST_VISITED);
        markV(tr, nb, ST_VISITED);

        c[0] = findEdge(g, 0, 4) >= 0 ? 1 : 0;
        markV(tr, 0, ST_CURRENT);
        markV(tr, 4, ST_CURRENT);
        ask(tr, ASK_YESNO, c, nullptr, 1, c[0], "Is there a street between %c and %c? (Y/N)  Tip: matrix cell (%c,%c).", g.v[0].label, g.v[4].label, g.v[0].label, g.v[4].label);
        snap(tr, "Correct: matrix cell (%c,%c) is %s. With a matrix this check takes O(1) time.", g.v[0].label, g.v[4].label, c[0] ? "1" : "0 (no street)");
        markV(tr, 0, ST_VISITED);
        markV(tr, 4, ST_VISITED);

        int ones = 0;

        for (int u = 0; u < g.nV; u++)
        {
            for (int v = 0; v < g.nV; v++)
            {
                if (findEdge(g, u, v) >= 0)
                {
                    ones++;
                }
            }
        }

        c[0] = ones;
        ask(tr, ASK_NUMBER, c, nullptr, 1, ones, "How many 1s are in the adjacency matrix? (count, or think: E streets, two-way)");
        snap(tr, "Correct: %d streets, each stored twice (u,v) and (v,u) = %d ones.", g.nE, ones);

        c[0] = 2;
        ask(tr, ASK_NUMBER, c, nullptr, 1, 2, "Best structure to answer 'is u next to v?' in O(1)?  1 = list, 2 = matrix, 3 = edge list");
        snap(tr, "Correct: the matrix answers in O(1) but always uses V x V = %d cells of memory.", g.nV * g.nV);

        c[0] = 1;
        ask(tr, ASK_NUMBER, c, nullptr, 1, 1, "Best structure to visit all neighbours of u quickly (BFS/DFS)?  1 = list, 2 = matrix, 3 = edge list");
        snap(tr, "Correct: the adjacency list gives the neighbours in O(deg u) and needs only O(V + E) memory.");

        c[0] = 3;
        ask(tr, ASK_NUMBER, c, nullptr, 1, 3, "Best structure to sort ALL streets by cost (Kruskal)?  1 = list, 2 = matrix, 3 = edge list");
        snap(tr, "Correct: the edge list is just the streets in a row; sorting it is O(E log E). The map is understood!");

        Validator::checkRepresentations(g, out.checks);
        addRef(out, "deg(%c) = %d, neighbours of %c are in its list, street %c-%c: %s, matrix ones = %d", g.v[B].label, g.deg[B], g.v[E].label, g.v[0].label, g.v[4].label, findEdge(g, 0, 4) >= 0 ? "yes" : "no", ones);
        addRef(out, "O(1) edge test: matrix.  Neighbour scan: list.  Sort by cost: edge list.");
        explain(out, "List: O(V+E) memory, fast neighbour scans. Matrix: O(V^2) memory, O(1) edge test.");
        explain(out, "Edge list: O(E) memory, easiest to sort; used by Kruskal.");
    }

    void script12(const Level& L, Trace* tr, Outcome& out)
    {
        const Graph& g = L.g[0];
        TraversalResult br;
        bfs(g, 0, br, tr, true);
        int c[MAXC];
        int nc = 0;

        for (int v = 0; v < g.nV; v++)
        {
            if (!br.visited[v])
            {
                c[nc] = v;
                nc++;
            }
        }

        int cut = ask(tr, ASK_VERTEX, c, nullptr, nc, c[0], "Name ANY district that the Vault CANNOT reach.");
        markV(tr, cut, ST_REJECTED);
        snap(tr, "Correct: %c was never put in the queue, so no street path joins it to the Vault.", g.v[cut].label);

        clearMarks(tr);

        for (int v = 0; v < g.nV; v++)
        {
            setTag(tr, v, "");
        }

        ComponentResult cr;
        dfsComponents(g, 0, cr, tr, true);
        c[0] = cr.nComp;
        ask(tr, ASK_NUMBER, c, nullptr, 1, cr.nComp, "How many CONNECTED COMPONENTS does the city have?");
        snap(tr, "Correct: DFS had to restart %d time(s), one start per component.", cr.nComp - 1);
        c[0] = cr.hasCycle ? 1 : 0;
        ask(tr, ASK_YESNO, c, nullptr, 1, c[0], "Does the city contain a CYCLE (a loop of streets)? (Y/N)");
        snap(tr, "Correct: %s", cr.hasCycle ? "DFS met an already visited district through a non-tree street (marked xxx)." : "no non-tree street was found.");

        TraversalResult rb;
        bfs(g, 0, rb, nullptr, false);
        ComponentResult rc;
        dfsComponents(g, 0, rc, nullptr, false);
        Validator::checkTraversal(g, 0, br, out.checks, "BFS");
        Validator::checkComponents(g, cr, out.checks);
        char ord[32];
        letters(g, rb.order, rb.n, ord, " ");
        addRef(out, "BFS order from A: %s  (%d districts reached)", ord, rb.n);
        letters(g, rc.order, rc.n, ord, " ");
        addRef(out, "DFS order (smallest letter first): %s", ord);
        char nm[8];
        edgeName(g, rc.cycleEdge, nm);
        addRef(out, "Components: %d.  Cycle: %s (street %s closes it)", rc.nComp, rc.hasCycle ? "yes" : "no", nm);
        explain(out, "BFS uses a FIFO queue and visits by layers; DFS uses a LIFO stack and goes deep first.");
        explain(out, "Each fresh DFS start is a new component. A non-tree street closes a cycle. Both are O(V+E).");
    }

    void script21(const Level& L, Trace* tr, Outcome& out)
    {
        const Graph& g = L.g[0];
        PathResult pr;
        dijkstra(g, L.src, pr, tr, true);

        PathResult toGoal;
        dijkstra(g, L.dst, toGoal, nullptr, false);

        clearMarks(tr);
        int cur = L.src;
        out.walkLen = 1;
        out.walk[0] = cur;
        out.walkCost = 0;
        markV(tr, cur, ST_CURRENT);
        snap(tr, "Now ESCAPE! You are at the Vault. Move one street at a time to the Airfield. Each street adds its cost to Heat.");

        while (cur != L.dst && out.walkLen < 30)
        {
            int c[MAXC];
            int cost[MAXC];
            int nc = 0;
            int best = -1;

            for (int i = 0; i < g.deg[cur]; i++)
            {
                int e = g.adj[cur][i];
                int v = other(g, e, cur);
                c[nc] = v;
                cost[nc] = g.e[e].weight;

                if (best < 0 || cost[nc] + toGoal.dist[v] < cost[best] + toGoal.dist[c[best]])
                {
                    best = nc;
                }

                nc++;
            }

            char pt[64];
            letters(g, out.walk, out.walkLen, pt, ">");
            panelClear(tr);
            panelAdd(tr, 'h', "ESCAPE ROUTE");
            panelAdd(tr, 'G', "Your route: %s", pt);
            panelAdd(tr, 'n', "Route cost so far: %d", out.walkCost);
            panelAdd(tr, 'd', " ");
            panelAdd(tr, 'h', "Dijkstra table from the Vault:");

            for (int v = 0; v < g.nV; v++)
            {
                panelAdd(tr, 't', " %c %-8s dist %3d   prev %c", g.v[v].label, g.v[v].name, pr.dist[v], pr.parent[v] < 0 ? '-' : g.v[pr.parent[v]].label);
            }

            panelAdd(tr, 'd', "Tip: follow prev back from G to find the path.");

            for (int i = 0; i < nc; i++)
            {
                int e = findEdge(g, cur, c[i]);

                if (tr->cur.es[e] == ST_UNSEEN)
                {
                    markE(tr, e, ST_FRONTIER);
                }
            }

            int next = ask(tr, ASK_MOVE, c, cost, nc, c[best], "You are at %c. Type the letter of the next district to drive to.", g.v[cur].label);

            for (int i = 0; i < nc; i++)
            {
                int e = findEdge(g, cur, c[i]);

                if (tr != nullptr && tr->cur.es[e] == ST_FRONTIER)
                {
                    markE(tr, e, ST_UNSEEN);
                }
            }

            int e = findEdge(g, cur, next);
            markE(tr, e, ST_ACCEPTED);
            markV(tr, cur, ST_ACCEPTED);
            markV(tr, next, ST_CURRENT);
            out.walkCost += g.e[e].weight;
            out.walk[out.walkLen] = next;
            out.walkLen++;
            letters(g, out.walk, out.walkLen, pt, ">");
            panelClear(tr);
            panelAdd(tr, 'h', "ESCAPE ROUTE");
            panelAdd(tr, 'G', "Your route: %s", pt);
            panelAdd(tr, 'n', "Route cost so far: %d", out.walkCost);
            snap(tr, "Drive %c -> %c (cost %d). Route cost is now %d.", g.v[cur].label, g.v[next].label, g.e[e].weight, out.walkCost);
            cur = next;
        }

        markV(tr, cur, ST_ACCEPTED);
        snap(tr, "You reached the Airfield with route cost %d. The shortest possible cost is %d.", out.walkCost, pr.dist[L.dst]);

        PathResult clean;
        dijkstra(g, L.src, clean, nullptr, false);
        int path[MAXV];
        int n = reconstructPath(clean.parent, L.src, L.dst, path);
        out.refCost = clean.dist[L.dst];
        Validator::checkShortestPaths(g, L.src, pr, out.checks, "Dijkstra");
        Validator::checkRoute(g, L.src, L.dst, path, n, clean.dist[L.dst], out.checks, "Shortest path");
        Validator::checkRoute(g, L.src, L.dst, out.walk, out.walkLen, out.walkCost, out.checks, "Your route");
        char pt[64];
        letters(g, path, n, pt, " > ");
        addRef(out, "Shortest route: %s   cost %d", pt, clean.dist[L.dst]);
        letters(g, out.walk, out.walkLen, pt, " > ");
        addRef(out, "Your route:     %s   cost %d", pt, out.walkCost);
        explain(out, "Dijkstra settles the closest unsettled district each round; with no negative streets that");
        explain(out, "distance can never improve later. Binary heap: O((V+E) log V).");
    }

    void script22(const Level& L, Trace* tr, Outcome& out)
    {
        PathResult r1;
        bellmanFord(L.g[0], L.src, r1, tr, true);
        int c[MAXC];
        c[0] = r1.dist[L.dst];
        ask(tr, ASK_NUMBER, c, nullptr, 1, c[0], "What is the cheapest toll cost from the Vault to the Airfield? (can be negative: type - first)");
        int path[MAXV];
        int n = reconstructPath(r1.parent, L.src, L.dst, path);

        for (int i = 0; i + 1 < n; i++)
        {
            markE(tr, findEdge(L.g[0], path[i], path[i + 1]), ST_ACCEPTED);
            markV(tr, path[i], ST_ACCEPTED);
        }

        markV(tr, L.dst, ST_ACCEPTED);
        snap(tr, "Correct: dist[%c] = %d. The cheapest route is marked ===.", L.g[0].v[L.dst].label, r1.dist[L.dst]);

        traceReset(tr, 1);
        snap(tr, "ALERT: the toll gang opens street #8 Airfield->Docks that PAYS 8. Run Bellman-Ford again on the new map.");
        PathResult r2;
        bellmanFord(L.g[1], L.src, r2, tr, false);
        c[0] = r2.negCycle ? 1 : 0;
        ask(tr, ASK_YESNO, c, nullptr, 1, c[0], "Is there a NEGATIVE CYCLE reachable from the Vault? (Y/N)");
        snap(tr, "Correct: %s", r2.negCycle ? "going round the loop again and again lowers the cost forever, so 'shortest path' has no meaning." : "no loop lowers the cost.");

        Validator::checkBellmanFord(L.g[0], L.src, r1, out.checks, "Bellman-Ford (map 1)");
        Validator::checkBellmanFord(L.g[1], L.src, r2, out.checks, "Bellman-Ford (map 2)");
        PathResult dj;
        bool used = dijkstra(L.g[0], L.src, dj, nullptr, false);
        Validator::add(out.checks, !used, "Dijkstra refuses this map because it has negative streets");
        char pt[48];
        letters(L.g[0], path, n, pt, " > ");
        addRef(out, "Map 1: cheapest route %s, cost %d (no negative cycle)", pt, r1.dist[L.dst]);
        char nm[8];
        edgeName(L.g[1], r2.negEdge, nm);
        addRef(out, "Map 2: negative cycle reachable from A (street %s still relaxes in pass V)", nm);
        explain(out, "Bellman-Ford relaxes all E streets V-1 times: O(VE). It allows negative weights.");
        explain(out, "If pass V still improves a distance, a negative cycle is reachable from the source.");
    }

    void script31(const Level& L, Trace* tr, Outcome& out)
    {
        MSTResult kr;
        kruskal(L.g[0], kr, tr, true);
        MSTResult pr;
        prim(L.g[0], 0, pr, nullptr, false);
        Validator::checkMST(L.g[0], kr, out.checks, "Kruskal");
        Validator::add(out.checks, kr.total == pr.total, "Kruskal total %d = Prim total %d on the same map", kr.total, pr.total);
        char es[96];
        es[0] = '\0';

        for (int i = 0; i < kr.n; i++)
        {
            char nm[8];
            char t[16];
            edgeName(L.g[0], kr.edges[i], nm);
            sprintf(t, "%s(%d) ", nm, L.g[0].e[kr.edges[i]].weight);
            strcat(es, t);
        }

        addRef(out, "MST streets: %s", es);
        addRef(out, "Total cost %d with %d streets (V-1).", kr.total, kr.n);
        explain(out, "Kruskal sorts streets (O(E log E)) and keeps one if Union-Find says its ends are in");
        explain(out, "different groups. A street inside one group would close a cycle.");
    }

    void script32(const Level& L, Trace* tr, Outcome& out)
    {
        MSTResult pr;
        prim(L.g[0], 0, pr, tr, true);
        MSTResult kr;
        kruskal(L.g[0], kr, nullptr, false);
        Validator::checkMST(L.g[0], pr, out.checks, "Prim");
        Validator::add(out.checks, kr.total == pr.total, "Prim total %d = Kruskal total %d on the same map", pr.total, kr.total);
        char es[96];
        es[0] = '\0';

        for (int i = 0; i < pr.n; i++)
        {
            char t[16];
            sprintf(t, "#%d ", pr.edges[i]);
            strcat(es, t);
        }

        addRef(out, "Prim from A took streets: %s", es);
        addRef(out, "Total cost %d (Kruskal also gives %d). Ties may pick different streets, same total.", pr.total, kr.total);
        explain(out, "Prim grows one tree, always adding the cheapest street that leaves it (cut property).");
        explain(out, "With a binary heap of candidate streets it runs in O(E log V).");
    }

    void script41(const Level& L, Trace* tr, Outcome& out)
    {
        TopoResult t1;
        kahn(L.g[0], t1, tr, true);
        traceReset(tr, 1);
        snap(tr, "NEW RULE: the guard must have left (Escape) before we pick the lock: arrow G -> C is added. Run Kahn again.");
        TopoResult t2;
        kahn(L.g[1], t2, tr, false);
        int c[1];
        c[0] = t2.isDAG ? 1 : 0;
        ask(tr, ASK_YESNO, c, nullptr, 1, c[0], "With the new rule, can the heist still be scheduled? (Y/N)");
        snap(tr, "Correct: %s", t2.isDAG ? "an order still exists." : "C needs G, G needs E, E needs C. A directed cycle means NO valid order.");

        Validator::checkTopo(L.g[0], t1, out.checks);
        Validator::checkTopo(L.g[1], t2, out.checks);
        TopoResult clean;
        kahn(L.g[0], clean, nullptr, false);
        char a[32];
        char b[32];
        letters(L.g[0], t1.order, t1.n, a, " ");
        letters(L.g[0], clean.order, clean.n, b, " ");
        addRef(out, "Your order: %s   (one other valid order: %s)", a, b);
        addRef(out, "With arrow G->C: impossible, %d tasks stuck in a cycle.", L.g[1].nV - t2.n);
        explain(out, "Kahn repeatedly removes a task with in-degree 0: O(V+E). Any ready task is a valid pick.");
        explain(out, "If tasks remain but none is ready, they form a directed cycle: no topological order.");
    }

    void script42(const Level& L, Trace* tr, Outcome& out)
    {
        BipartiteResult b1;
        bipartite(L.g[0], b1, tr, true, false);
        traceReset(tr, 1);
        snap(tr, "NEW INTEL: Blade and Dash know each other (street #8). Colour again from scratch.");
        BipartiteResult b2;
        bipartite(L.g[1], b2, tr, false, true);
        Validator::checkBipartite(L.g[0], b1, out.checks);
        Validator::checkBipartite(L.g[1], b2, out.checks);
        int one[MAXV];
        int two[MAXV];
        int n1 = 0;
        int n2 = 0;

        for (int v = 0; v < L.g[0].nV; v++)
        {
            if (b1.color[v] == 1)
            {
                one[n1] = v;
                n1++;
            }
            else
            {
                two[n2] = v;
                n2++;
            }
        }

        char a[32];
        char b[32];
        letters(L.g[0], one, n1, a, " ");
        letters(L.g[0], two, n2, b, " ");
        addRef(out, "Part 1: crew 1 = %s   crew 2 = %s", a, b);
        char nm[8];
        edgeName(L.g[1], b2.conflictEdge, nm);
        addRef(out, "Part 2: street #%d %s joins one crew: an odd cycle, not bipartite.", b2.conflictEdge, nm);
        explain(out, "BFS gives each new member the opposite crew of the one who found it: O(V+E).");
        explain(out, "A street inside one crew means an odd cycle, and then no two-crew split exists.");
    }

    void script51(const Level& L, Trace* tr, Outcome& out)
    {
        const Graph& g = L.g[0];
        CutResult cr;
        bridgesAndAPs(g, cr, tr, false);
        clearMarks(tr);
        int left[MAXC];
        int nl = 0;

        for (int v = 0; v < g.nV; v++)
        {
            if (cr.isAP[v])
            {
                left[nl] = v;
                nl++;
            }
        }

        for (int k = 1; k <= cr.nAP; k++)
        {
            int v = ask(tr, ASK_VERTEX, left, nullptr, nl, left[0], "Name an ARTICULATION POINT (district) - %d of %d still to find.", cr.nAP - k + 1, cr.nAP);
            int pos = 0;

            while (left[pos] != v)
            {
                pos++;
            }

            for (int i = pos; i < nl - 1; i++)
            {
                left[i] = left[i + 1];
            }

            nl--;
            markV(tr, v, ST_ACCEPTED);
            snap(tr, "Correct: removing %c splits the city into more pieces.", g.v[v].label);
        }

        nl = 0;

        for (int i = 0; i < g.nE; i++)
        {
            if (cr.isBridge[i])
            {
                left[nl] = i;
                nl++;
            }
        }

        for (int k = 1; k <= cr.nBridge; k++)
        {
            int e = ask(tr, ASK_EDGE, left, nullptr, nl, left[0], "Type the number (#) of a BRIDGE street - %d of %d still to find.", cr.nBridge - k + 1, cr.nBridge);
            int pos = 0;

            while (left[pos] != e)
            {
                pos++;
            }

            for (int i = pos; i < nl - 1; i++)
            {
                left[i] = left[i + 1];
            }

            nl--;
            markE(tr, e, ST_ACCEPTED);
            char nm[8];
            edgeName(g, e, nm);
            snap(tr, "Correct: street #%d %s is on no cycle, so removing it disconnects the city.", e, nm);
        }

        snap(tr, "All weak points found: %d articulation points and %d bridges.", cr.nAP, cr.nBridge);
        Validator::checkCuts(g, cr, out.checks);
        char as[32];
        int aps[MAXV];
        int na = 0;

        for (int v = 0; v < g.nV; v++)
        {
            if (cr.isAP[v])
            {
                aps[na] = v;
                na++;
            }
        }

        letters(g, aps, na, as, " ");
        char bs[64];
        bs[0] = '\0';

        for (int i = 0; i < g.nE; i++)
        {
            if (cr.isBridge[i])
            {
                char nm[8];
                char t[16];
                edgeName(g, i, nm);
                sprintf(t, "#%d %s  ", i, nm);
                strcat(bs, t);
            }
        }

        addRef(out, "Articulation points: %s", as);
        addRef(out, "Bridges: %s", bs);
        explain(out, "One DFS computes disc and low for every district: O(V+E). Bridge u-v: low[v] > disc[u].");
        explain(out, "Cut vertex: low[v] >= disc[u] for a child v (root: 2+ children).");
    }

    void script52(const Level& L, Trace* tr, Outcome& out)
    {
        FlowResult fr;
        edmondsKarp(L.g[0], L.src, L.dst, fr, tr, true);
        Validator::checkFlow(L.g[0], L.src, L.dst, fr, out.checks);
        char cs[64];
        cs[0] = '\0';

        for (int i = 0; i < L.g[0].nE; i++)
        {
            if (fr.sourceSide[L.g[0].e[i].from] && !fr.sourceSide[L.g[0].e[i].to])
            {
                char nm[8];
                char t[20];
                edgeName(L.g[0], i, nm);
                sprintf(t, "%s(%d) ", nm, L.g[0].e[i].capacity);
                strcat(cs, t);
            }
        }

        addRef(out, "Maximum flow: %d cars, found with %d augmenting paths.", fr.maxFlow, fr.nAug);
        addRef(out, "Minimum cut: %s= %d", cs, fr.cutCap);
        explain(out, "Edmonds-Karp: BFS finds the shortest augmenting path in the residual graph; reverse");
        explain(out, "residual edges let it undo flow. O(VE^2). Max flow always equals the min cut.");
    }

    void buildTrace(const Level& L, Trace& tr, Outcome& out)
    {
        tr.n = 0;
        tr.nAsked = 0;
        tr.overflow = false;
        traceReset(&tr, 0);
        Validator::reportInit(out.checks);
        out.nRef = 0;
        out.nExplain = 0;
        out.refCost = 0;
        out.walkLen = 0;
        out.walkCost = 0;

        if (L.index == 0)
        {
            script11(L, &tr, out);
        }
        else if (L.index == 1)
        {
            script12(L, &tr, out);
        }
        else if (L.index == 2)
        {
            script21(L, &tr, out);
        }
        else if (L.index == 3)
        {
            script22(L, &tr, out);
        }
        else if (L.index == 4)
        {
            script31(L, &tr, out);
        }
        else if (L.index == 5)
        {
            script32(L, &tr, out);
        }
        else if (L.index == 6)
        {
            script41(L, &tr, out);
        }
        else if (L.index == 7)
        {
            script42(L, &tr, out);
        }
        else if (L.index == 8)
        {
            script51(L, &tr, out);
        }
        else
        {
            script52(L, &tr, out);
        }

        snap(&tr, "MISSION COMPLETE. Press S (Step) to see the result screen.");
    }
}
