#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>

using namespace std;

#include "../StepAlgorithms.h"
#include "../LevelManager.h"

using namespace GraphModel;
using namespace GraphAlgorithms;

namespace TestRunner
{
    FILE* report = nullptr;
    int passed = 0;
    int failed = 0;

    void section(const char* name)
    {
        fprintf(report, "\n### %s\n\n", name);
        fprintf(report, "| # | Test | Input | Expected | Actual | Result |\n");
        fprintf(report, "|---|------|-------|----------|--------|--------|\n");
        printf("[%s]\n", name);
    }

    void row(const char* test, const char* input, const char* expected, const char* actual, bool ok)
    {
        if (ok)
        {
            passed++;
        }
        else
        {
            failed++;
            printf("  FAIL: %s  expected %s, got %s\n", test, expected, actual);
        }

        fprintf(report, "| %d | %s | %s | %s | %s | %s |\n", passed + failed, test, input, expected, actual, ok ? "PASS" : "**FAIL**");
    }

    void checkRow(const char* test, const char* input, const char* expected, const Validator::Report& rep)
    {
        bool ok = Validator::allPass(rep);
        char actual[160];
        snprintf(actual, 160, "%d/%d validator checks pass", ok ? rep.n : 0, rep.n);

        if (!ok)
        {
            for (int i = 0; i < rep.n; i++)
            {
                if (!rep.pass[i])
                {
                    snprintf(actual, 160, "failed: %s", rep.line[i]);
                }
            }
        }

        row(test, input, expected, actual, ok);
    }

    void orderText(const Graph& g, const int* order, int n, char* buf)
    {
        buf[0] = '\0';

        for (int i = 0; i < n; i++)
        {
            char t[4];
            sprintf(t, "%c", g.v[order[i]].label);
            strcat(buf, t);
        }
    }

    void makeGraph(Graph& g, int n, bool directed)
    {
        initGraph(g, directed);

        for (int i = 0; i < n; i++)
        {
            char name[4];
            sprintf(name, "%c", 'A' + i);
            addVertex(g, name, 4 + i * 6, 2);
        }
    }

    void testTraversal()
    {
        section("BFS / DFS");
        Graph g;
        char a[64];
        TraversalResult r;
        Validator::Report rep;

        makeGraph(g, 5, false);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 0, 2, 1, 0);
        addEdge(g, 1, 3, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        addEdge(g, 3, 4, 1, 0);
        bfs(g, 0, r, nullptr, false);
        orderText(g, r.order, r.n, a);
        row("BFS connected graph: order", "A-B A-C B-D C-D D-E, start A", "ABCDE", a, strcmp(a, "ABCDE") == 0);
        sprintf(a, "%d", r.dist[4]);
        row("BFS connected graph: hops to E", "same graph", "3", a, r.dist[4] == 3);
        Validator::reportInit(rep);
        Validator::checkTraversal(g, 0, r, rep, "BFS");
        checkRow("BFS validation (visited once, parents real, all reachable)", "same graph", "all pass", rep);

        makeGraph(g, 4, false);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        bfs(g, 0, r, nullptr, false);
        orderText(g, r.order, r.n, a);
        row("BFS disconnected graph", "A-B, C-D, start A", "AB (C, D not reached)", a, strcmp(a, "AB") == 0 && !r.visited[2]);
        Validator::reportInit(rep);
        Validator::checkTraversal(g, 0, r, rep, "BFS");
        checkRow("BFS validation on disconnected graph", "same graph", "all pass", rep);

        makeGraph(g, 1, false);
        bfs(g, 0, r, nullptr, false);
        sprintf(a, "%d visited", r.n);
        row("BFS single vertex", "one vertex A, no edges", "1 visited", a, r.n == 1);

        ComponentResult c;
        makeGraph(g, 5, false);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 0, 2, 1, 0);
        addEdge(g, 1, 3, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        addEdge(g, 3, 4, 1, 0);
        dfsComponents(g, 0, c, nullptr, false);
        orderText(g, c.order, c.n, a);
        row("DFS connected graph: order", "A-B A-C B-D C-D D-E, start A", "ABDCE", a, strcmp(a, "ABDCE") == 0);

        makeGraph(g, 1, false);
        dfsComponents(g, 0, c, nullptr, false);
        sprintf(a, "%d visited, %d component", c.n, c.nComp);
        row("DFS single vertex", "one vertex A", "1 visited, 1 component", a, c.n == 1 && c.nComp == 1);
    }

    void testComponents()
    {
        section("Components / cycle detection");
        Graph g;
        ComponentResult c;
        Validator::Report rep;
        char a[64];

        makeGraph(g, 7, false);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        addEdge(g, 3, 4, 1, 0);
        dfsComponents(g, 0, c, nullptr, false);
        sprintf(a, "%d components, cycle %s", c.nComp, c.hasCycle ? "yes" : "no");
        row("Multiple components", "A-B, C-D-E, F, G", "4 components, cycle no", a, c.nComp == 4 && !c.hasCycle);
        Validator::reportInit(rep);
        Validator::checkComponents(g, c, rep);
        checkRow("Validator: components recounted independently", "same graph", "all pass", rep);

        makeGraph(g, 6, false);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 0, 2, 1, 0);
        addEdge(g, 1, 3, 1, 0);
        addEdge(g, 1, 4, 1, 0);
        addEdge(g, 2, 5, 1, 0);
        dfsComponents(g, 0, c, nullptr, false);
        sprintf(a, "cycle %s", c.hasCycle ? "yes" : "no");
        row("Tree with no cycle", "A-B A-C B-D B-E C-F", "cycle no", a, !c.hasCycle && c.nComp == 1);

        makeGraph(g, 5, false);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 1, 2, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        addEdge(g, 3, 1, 1, 0);
        addEdge(g, 3, 4, 1, 0);
        dfsComponents(g, 0, c, nullptr, false);
        char nm[8];
        edgeName(g, c.cycleEdge, nm);
        sprintf(a, "cycle yes, closing street %s", nm);
        row("Graph containing a cycle", "A-B B-C C-D D-B D-E", "cycle yes", a, c.hasCycle);
        Validator::reportInit(rep);
        Validator::checkComponents(g, c, rep);
        checkRow("Validator: cycle answer matches E > V - C", "same graph", "all pass", rep);
    }

    void testDijkstra()
    {
        section("Dijkstra");
        Graph g;
        PathResult r;
        Validator::Report rep;
        char a[96];

        makeGraph(g, 5, false);
        addEdge(g, 0, 1, 4, 0);
        addEdge(g, 0, 2, 1, 0);
        addEdge(g, 2, 1, 2, 0);
        addEdge(g, 1, 3, 1, 0);
        addEdge(g, 2, 3, 5, 0);
        addEdge(g, 3, 4, 3, 0);
        dijkstra(g, 0, r, nullptr, false);
        int path[MAXV];
        int n = reconstructPath(r.parent, 0, 4, path);
        char p[32];
        orderText(g, path, n, p);
        sprintf(a, "dist %d, path %s", r.dist[4], p);
        row("Multiple candidate paths", "A-B4 A-C1 C-B2 B-D1 C-D5 D-E3, A to E", "dist 7, path ACBDE", a, r.dist[4] == 7 && strcmp(p, "ACBDE") == 0);
        Validator::reportInit(rep);
        Validator::checkShortestPaths(g, 0, r, rep, "Dijkstra");
        Validator::checkRoute(g, 0, 4, path, n, r.dist[4], rep, "Path");
        checkRow("Validator: route valid, weight = reported distance, optimal", "same graph", "all pass", rep);

        makeGraph(g, 4, false);
        addEdge(g, 0, 1, 3, 0);
        addEdge(g, 1, 2, 2, 0);
        dijkstra(g, 0, r, nullptr, false);
        sprintf(a, "dist[D] = %s", r.dist[3] == INF ? "infinity" : "finite");
        row("Unreachable vertex", "A-B3 B-C2, D alone", "dist[D] = infinity", a, r.dist[3] == INF);

        makeGraph(g, 4, false);
        addEdge(g, 0, 1, 0, 0);
        addEdge(g, 1, 2, 0, 0);
        addEdge(g, 0, 2, 1, 0);
        addEdge(g, 2, 3, 2, 0);
        dijkstra(g, 0, r, nullptr, false);
        sprintf(a, "dist[C] = %d, dist[D] = %d", r.dist[2], r.dist[3]);
        row("Zero-weight edges", "A-B0 B-C0 A-C1 C-D2", "dist[C] = 0, dist[D] = 2", a, r.dist[2] == 0 && r.dist[3] == 2);

        makeGraph(g, 3, true);
        addEdge(g, 0, 1, 2, 0);
        addEdge(g, 1, 2, -1, 0);
        bool used = dijkstra(g, 0, r, nullptr, false);
        row("Reject negative weights", "A->B 2, B->C -1", "refused", used ? "ran" : "refused", !used);
    }

    void testBellmanFord()
    {
        section("Bellman-Ford");
        Graph g;
        PathResult r;
        Validator::Report rep;
        char a[96];

        makeGraph(g, 4, true);
        addEdge(g, 0, 1, 4, 0);
        addEdge(g, 0, 2, 5, 0);
        addEdge(g, 2, 1, -3, 0);
        addEdge(g, 1, 3, 2, 0);
        bellmanFord(g, 0, r, nullptr, false);
        sprintf(a, "dist B=%d D=%d, neg cycle %s", r.dist[1], r.dist[3], r.negCycle ? "yes" : "no");
        row("Negative edge, no negative cycle", "A->B4 A->C5 C->B-3 B->D2", "dist B=2 D=4, neg cycle no", a, r.dist[1] == 2 && r.dist[3] == 4 && !r.negCycle);
        Validator::reportInit(rep);
        Validator::checkBellmanFord(g, 0, r, rep, "BF");
        checkRow("Validator: no street can still relax", "same graph", "all pass", rep);

        makeGraph(g, 4, true);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 1, 2, -2, 0);
        addEdge(g, 2, 1, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        bellmanFord(g, 0, r, nullptr, false);
        row("Source-reachable negative cycle", "A->B1 B->C-2 C->B1 C->D1", "detected", r.negCycle ? "detected" : "not detected", r.negCycle);
        Validator::reportInit(rep);
        Validator::checkBellmanFord(g, 0, r, rep, "BF");
        checkRow("Validator: walks the cycle, weight < 0, reachable", "same graph", "all pass", rep);

        makeGraph(g, 4, true);
        addEdge(g, 0, 1, 3, 0);
        addEdge(g, 2, 3, -5, 0);
        addEdge(g, 3, 2, 1, 0);
        bellmanFord(g, 0, r, nullptr, false);
        sprintf(a, "%s, dist B=%d", r.negCycle ? "detected" : "not detected", r.dist[1]);
        row("Unreachable negative cycle", "A->B3; C->D-5 D->C1 (not reachable from A)", "not detected, dist B=3", a, !r.negCycle && r.dist[1] == 3);
    }

    void testMST()
    {
        section("Minimum spanning tree (Kruskal + Union-Find, Prim)");
        Graph g;
        MSTResult k;
        MSTResult p;
        Validator::Report rep;
        char a[96];

        makeGraph(g, 5, false);
        addEdge(g, 0, 1, 2, 0);
        addEdge(g, 0, 3, 6, 0);
        addEdge(g, 1, 2, 3, 0);
        addEdge(g, 1, 3, 8, 0);
        addEdge(g, 1, 4, 5, 0);
        addEdge(g, 2, 4, 7, 0);
        addEdge(g, 3, 4, 9, 0);
        kruskal(g, k, nullptr, false);
        prim(g, 0, p, nullptr, false);
        sprintf(a, "Kruskal %d, Prim %d, %d edges", k.total, p.total, k.n);
        row("Connected graph", "A-B2 A-D6 B-C3 B-D8 B-E5 C-E7 D-E9", "both 16, 4 edges", a, k.total == 16 && p.total == 16 && k.n == 4);
        Validator::reportInit(rep);
        Validator::checkMST(g, k, rep, "Kruskal");
        Validator::checkMST(g, p, rep, "Prim");
        checkRow("Validator: V-1 edges, connected, acyclic (both)", "same graph", "all pass", rep);

        makeGraph(g, 4, false);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 1, 2, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        addEdge(g, 3, 0, 1, 0);
        addEdge(g, 0, 2, 1, 0);
        kruskal(g, k, nullptr, false);
        prim(g, 0, p, nullptr, false);
        sprintf(a, "Kruskal %d, Prim %d", k.total, p.total);
        row("Equal-weight edges", "square A-B-C-D-A + A-C, all weight 1", "both 3", a, k.total == 3 && p.total == 3);
        Validator::reportInit(rep);
        Validator::checkMST(g, k, rep, "Kruskal");
        Validator::checkMST(g, p, rep, "Prim");
        checkRow("Validator on equal weights", "same graph", "all pass", rep);

        makeGraph(g, 4, false);
        addEdge(g, 0, 1, 4, 0);
        addEdge(g, 2, 3, 1, 0);
        kruskal(g, k, nullptr, false);
        prim(g, 0, p, nullptr, false);
        sprintf(a, "Kruskal %s (%d edges), Prim %s (%d edges)", k.spanning ? "tree" : "forest", k.n, p.spanning ? "tree" : "forest", p.n);
        row("Disconnected graph", "A-B4, C-D1", "forest with 2 edges (both)", a, !k.spanning && !p.spanning && k.n == 2 && p.n == 2);
    }

    void testTopo()
    {
        section("Topological sort (Kahn)");
        Graph g;
        TopoResult r;
        Validator::Report rep;
        char a[96];

        makeGraph(g, 5, true);
        addEdge(g, 0, 2, 1, 0);
        addEdge(g, 1, 2, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        addEdge(g, 2, 4, 1, 0);
        kahn(g, r, nullptr, false);
        orderText(g, r.order, r.n, a);
        Validator::reportInit(rep);
        Validator::checkTopo(g, r, rep);
        row("DAG with multiple valid orders (default)", "A->C B->C C->D C->E", "valid order", a, r.isDAG && Validator::allPass(rep));

        Trace tr;
        traceInit(tr);
        traceReset(&tr, 0);
        tr.forced[0] = 1;
        tr.forced[1] = 0;
        tr.forced[2] = 2;
        tr.forced[3] = 4;
        tr.nForced = 4;
        kahn(g, r, &tr, true);
        traceFree(tr);
        orderText(g, r.order, r.n, a);
        Validator::reportInit(rep);
        Validator::checkTopo(g, r, rep);
        row("DAG, another order chosen by the player", "same DAG, picks B, A, C, E", "BACED (valid)", a, strcmp(a, "BACED") == 0 && Validator::allPass(rep));

        makeGraph(g, 4, true);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 1, 2, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        addEdge(g, 3, 1, 1, 0);
        kahn(g, r, nullptr, false);
        sprintf(a, "%s, %d of 4 ordered", r.isDAG ? "order found" : "impossible", r.n);
        row("Directed graph with a cycle", "A->B B->C C->D D->B", "impossible", a, !r.isDAG);
        Validator::reportInit(rep);
        Validator::checkTopo(g, r, rep);
        checkRow("Validator: independent DFS confirms the cycle", "same graph", "all pass", rep);
    }

    void testBipartite()
    {
        section("Bipartite check");
        Graph g;
        BipartiteResult r;
        Validator::Report rep;

        makeGraph(g, 5, false);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 0, 2, 1, 0);
        addEdge(g, 1, 3, 1, 0);
        addEdge(g, 1, 4, 1, 0);
        bipartite(g, r, nullptr, false, false);
        Validator::reportInit(rep);
        Validator::checkBipartite(g, r, rep);
        row("Tree", "A-B A-C B-D B-E", "bipartite", r.ok ? "bipartite" : "not bipartite", r.ok && Validator::allPass(rep));

        makeGraph(g, 6, false);

        for (int i = 0; i < 6; i++)
        {
            addEdge(g, i, (i + 1) % 6, 1, 0);
        }

        bipartite(g, r, nullptr, false, false);
        Validator::reportInit(rep);
        Validator::checkBipartite(g, r, rep);
        row("Even cycle", "cycle of 6", "bipartite", r.ok ? "bipartite" : "not bipartite", r.ok && Validator::allPass(rep));

        makeGraph(g, 5, false);

        for (int i = 0; i < 5; i++)
        {
            addEdge(g, i, (i + 1) % 5, 1, 0);
        }

        bipartite(g, r, nullptr, false, false);
        Validator::reportInit(rep);
        Validator::checkBipartite(g, r, rep);
        row("Odd cycle", "cycle of 5", "not bipartite + conflict street", r.ok ? "bipartite" : "not bipartite + conflict street", !r.ok && Validator::allPass(rep));
    }

    void testCuts()
    {
        section("Bridges / articulation points");
        Graph g;
        CutResult r;
        Validator::Report rep;
        char a[96];

        makeGraph(g, 4, false);
        addEdge(g, 0, 1, 1, 0);
        addEdge(g, 1, 2, 1, 0);
        addEdge(g, 2, 3, 1, 0);
        bridgesAndAPs(g, r, nullptr, true);
        sprintf(a, "%d bridges, %d cut vertices (%s%s)", r.nBridge, r.nAP, r.isAP[1] ? "B" : "", r.isAP[2] ? "C" : "");
        row("Path graph", "A-B-C-D", "3 bridges, 2 cut vertices (BC)", a, r.nBridge == 3 && r.nAP == 2 && r.isAP[1] && r.isAP[2]);
        Validator::reportInit(rep);
        Validator::checkCuts(g, r, rep);
        checkRow("Validator: remove each vertex / edge and recount", "same graph", "all pass", rep);

        makeGraph(g, 5, false);

        for (int i = 0; i < 5; i++)
        {
            addEdge(g, i, (i + 1) % 5, 1, 0);
        }

        bridgesAndAPs(g, r, nullptr, true);
        sprintf(a, "%d bridges, %d cut vertices", r.nBridge, r.nAP);
        row("Simple cycle", "cycle of 5", "0 bridges, 0 cut vertices", a, r.nBridge == 0 && r.nAP == 0);

        makeGraph(g, 4, false);

        for (int u = 0; u < 4; u++)
        {
            for (int v = u + 1; v < 4; v++)
            {
                addEdge(g, u, v, 1, 0);
            }
        }

        bridgesAndAPs(g, r, nullptr, true);
        sprintf(a, "%d bridges, %d cut vertices", r.nBridge, r.nAP);
        row("Graph with no cut vertex", "complete graph K4", "0 bridges, 0 cut vertices", a, r.nBridge == 0 && r.nAP == 0);
        Validator::reportInit(rep);
        Validator::checkCuts(g, r, rep);
        checkRow("Validator on K4", "same graph", "all pass", rep);
    }

    void testFlow()
    {
        section("Maximum flow (Edmonds-Karp)");
        Graph g;
        FlowResult r;
        Validator::Report rep;
        char a[96];

        makeGraph(g, 6, true);
        addEdge(g, 0, 1, 0, 16);
        addEdge(g, 0, 2, 0, 13);
        addEdge(g, 2, 1, 0, 4);
        addEdge(g, 1, 3, 0, 12);
        addEdge(g, 3, 2, 0, 9);
        addEdge(g, 2, 4, 0, 14);
        addEdge(g, 4, 3, 0, 7);
        addEdge(g, 3, 5, 0, 20);
        addEdge(g, 4, 5, 0, 4);
        edmondsKarp(g, 0, 5, r, nullptr, false);
        sprintf(a, "flow %d, cut %d, %d augmenting paths", r.maxFlow, r.cutCap, r.nAug);
        row("Network with multiple augmenting paths", "classic 6-vertex network (A source, F sink)", "flow 23 = cut 23", a, r.maxFlow == 23 && r.cutCap == 23 && r.nAug >= 2);
        Validator::reportInit(rep);
        Validator::checkFlow(g, 0, 5, r, rep);
        checkRow("Validator: capacity, conservation, flow = min cut", "same graph", "all pass", rep);

        makeGraph(g, 4, true);
        addEdge(g, 0, 1, 0, 1);
        addEdge(g, 0, 2, 0, 1);
        addEdge(g, 1, 2, 0, 1);
        addEdge(g, 1, 3, 0, 1);
        addEdge(g, 2, 3, 0, 1);
        edmondsKarp(g, 0, 3, r, nullptr, false);
        sprintf(a, "flow %d", r.maxFlow);
        row("Unit capacities (needs the right paths)", "A->B A->C B->C B->D C->D, all 1", "flow 2", a, r.maxFlow == 2);
    }

    unsigned int seed = 12345;

    int rnd(int n)
    {
        seed = seed * 1103515245u + 12345u;
        return (int)((seed >> 16) % (unsigned int)n);
    }

    void testRandom()
    {
        section("Randomized cross-checks (200 small random graphs)");
        int dijOk = 0;
        int mstOk = 0;
        int cutOk = 0;
        int flowOk = 0;
        int total = 200;

        for (int t = 0; t < total; t++)
        {
            Graph g;
            int n = 3 + rnd(6);
            makeGraph(g, n, false);

            for (int k = 0; k < n + rnd(n + 2) && g.nE < MAXE; k++)
            {
                int u = rnd(n);
                int v = rnd(n);

                if (u != v && findEdge(g, u, v) < 0)
                {
                    addEdge(g, u, v, rnd(10), 0);
                }
            }

            PathResult d;
            PathResult b;
            dijkstra(g, 0, d, nullptr, false);
            bellmanFord(g, 0, b, nullptr, false);
            bool same = true;

            for (int v = 0; v < n; v++)
            {
                if (d.dist[v] != b.dist[v])
                {
                    same = false;
                }
            }

            if (same)
            {
                dijOk++;
            }

            MSTResult k;
            MSTResult p;
            kruskal(g, k, nullptr, false);
            prim(g, 0, p, nullptr, false);

            if (k.total == p.total && k.n == p.n)
            {
                mstOk++;
            }

            CutResult c;
            bridgesAndAPs(g, c, nullptr, true);
            Validator::Report rep;
            Validator::reportInit(rep);

            if (Validator::checkCuts(g, c, rep))
            {
                cutOk++;
            }

            Graph f;
            makeGraph(f, n, true);

            for (int e = 0; e < g.nE; e++)
            {
                addEdge(f, g.e[e].from, g.e[e].to, 0, 1 + rnd(9));
            }

            FlowResult fr;
            edmondsKarp(f, 0, n - 1, fr, nullptr, false);
            Validator::reportInit(rep);

            if (Validator::checkFlow(f, 0, n - 1, fr, rep))
            {
                flowOk++;
            }
        }

        char a[64];
        char e[32];
        sprintf(e, "%d/%d", total, total);
        sprintf(a, "%d/%d", dijOk, total);
        row("Dijkstra = Bellman-Ford distances (weights 0..9)", "200 random graphs, 3-8 vertices", e, a, dijOk == total);
        sprintf(a, "%d/%d", mstOk, total);
        row("Kruskal total = Prim total (trees or forests)", "same graphs", e, a, mstOk == total);
        sprintf(a, "%d/%d", cutOk, total);
        row("Bridges/cut vertices = brute-force removal", "same graphs", e, a, cutOk == total);
        sprintf(a, "%d/%d", flowOk, total);
        row("Max flow valid and = min cut", "same graphs, random capacities", e, a, flowOk == total);
    }

    bool sameInts(const int* a, const int* b, int n)
    {
        for (int i = 0; i < n; i++)
        {
            if (a[i] != b[i])
            {
                return false;
            }
        }

        return true;
    }

    void compareBasic(const Graph& g, int src, int* ok, int* runs)
    {
        int order[MAXV];
        int dist[MAXV];
        int comp[MAXV];
        bool isAP[MAXV];
        bool isBridge[MAXE];
        int count = 0;

        if (!g.directed)
        {
            TraversalResult t;
            bfs(g, src, t, nullptr, false);
            int n = DSA::bfs(g, src, order, dist);
            ok[0] += (n == t.n && sameInts(order, t.order, n) && sameInts(dist, t.dist, g.nV)) ? 1 : 0;
            runs[0]++;
            ComponentResult c;
            dfsComponents(g, src, c, nullptr, false);
            int nc = DSA::components(g, src, comp, order);
            ok[1] += (nc == c.nComp && sameInts(order, c.order, g.nV) && DSA::hasCycle(g, nc) == c.hasCycle) ? 1 : 0;
            runs[1]++;
            MSTResult k;
            kruskal(g, k, nullptr, false);
            int kt = DSA::kruskal(g, count);
            ok[4] += (kt == k.total && count == k.n) ? 1 : 0;
            runs[4]++;
            MSTResult p;
            prim(g, src, p, nullptr, false);
            ok[5] += (DSA::prim(g, src) == p.total) ? 1 : 0;
            runs[5]++;
            BipartiteResult b;
            bipartite(g, b, nullptr, false, false);
            ok[7] += (DSA::isBipartite(g, comp) == b.ok) ? 1 : 0;
            runs[7]++;
            CutResult cr;
            bridgesAndAPs(g, cr, nullptr, false);
            DSA::bridgesAndAPs(g, isAP, isBridge);
            bool same = true;

            for (int v = 0; v < g.nV; v++)
            {
                same = same && isAP[v] == cr.isAP[v];
            }

            for (int i = 0; i < g.nE; i++)
            {
                same = same && isBridge[i] == cr.isBridge[i];
            }

            ok[8] += same ? 1 : 0;
            runs[8]++;
        }
        else
        {
            TopoResult tp;
            kahn(g, tp, nullptr, false);
            int n = DSA::topoSort(g, order);
            ok[6] += (n == tp.n && sameInts(order, tp.order, n)) ? 1 : 0;
            runs[6]++;
            FlowResult f;
            int sink = (src + 1) % g.nV;
            edmondsKarp(g, src, sink, f, nullptr, false);
            ok[9] += (DSA::maxFlow(g, src, sink) == f.maxFlow) ? 1 : 0;
            runs[9]++;
        }

        PathResult d;

        if (dijkstra(g, src, d, nullptr, false))
        {
            DSA::dijkstra(g, src, dist);
            ok[2] += sameInts(dist, d.dist, g.nV) ? 1 : 0;
            runs[2]++;
        }

        PathResult bf;
        bellmanFord(g, src, bf, nullptr, false);
        bool noCycle = DSA::bellmanFord(g, src, dist);
        ok[3] += (noCycle == !bf.negCycle && (bf.negCycle || sameInts(dist, bf.dist, g.nV))) ? 1 : 0;
        runs[3]++;
    }

    void testBasic()
    {
        section("Simple DSA.h versions give the same answers as the game's step-by-step versions");
        int ok[10] = {0};
        int runs[10] = {0};

        for (int t = 0; t < 300; t++)
        {
            Graph g;
            int n = 2 + rnd(9);
            makeGraph(g, n, t % 2 == 1);

            for (int k = 0; k < n + rnd(n + 3) && g.nE < MAXE; k++)
            {
                int u = rnd(n);
                int v = rnd(n);

                if (u != v && findEdge(g, u, v) < 0 && findEdge(g, v, u) < 0)
                {
                    addEdge(g, u, v, rnd(12) - (t % 5 == 0 ? 3 : 0), 1 + rnd(9));
                }
            }

            compareBasic(g, rnd(n), ok, runs);
        }

        for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
        {
            LevelManager::Level* L = new LevelManager::Level;
            LevelManager::loadLevel(i, *L);

            for (int k = 0; k < L->nGraphs; k++)
            {
                compareBasic(L->g[k], L->src, ok, runs);
            }

            delete L;
        }

        const char* names[10] = {"BFS order and hops", "DFS order, components, cycle", "Dijkstra distances", "Bellman-Ford distances and negative cycle", "Kruskal total and edge count", "Prim total", "Kahn topological order", "Bipartite yes/no", "Bridges and articulation points", "Edmonds-Karp max flow"};

        for (int i = 0; i < 10; i++)
        {
            char e[32];
            char a[32];
            sprintf(e, "%d/%d", runs[i], runs[i]);
            sprintf(a, "%d/%d", ok[i], runs[i]);
            row(names[i], "300 random graphs + the mission maps", e, a, runs[i] > 0 && ok[i] == runs[i]);
        }
    }

    void testLevels()
    {
        section("The ten campaign missions (default answers)");
        Trace tr;
        traceInit(tr);

        for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
        {
            LevelManager::Level* L = new LevelManager::Level;
            LevelManager::Outcome* out = new LevelManager::Outcome;
            LevelManager::loadLevel(i, *L);
            tr.nForced = 0;
            LevelManager::buildTrace(*L, tr, *out);
            int decisions = 0;
            int longest = 0;

            for (int s = 0; s < tr.n; s++)
            {
                if (tr.steps[s].ask != ASK_NONE)
                {
                    decisions++;
                }

                for (int p = 0; p < tr.steps[s].nPanel; p++)
                {
                    int len = (int)strlen(tr.steps[s].panel[p]);

                    if (len > longest)
                    {
                        longest = len;
                    }
                }
            }

            char name[96];
            char a[128];
            sprintf(name, "Mission %s %s", L->code, L->title);
            sprintf(a, "%d states, %d decisions, %d/%d checks pass, widest panel line %d", tr.n, decisions, Validator::allPass(out->checks) ? out->checks.n : 0, out->checks.n, longest);
            row(name, L->algo, "all checks pass, fits the 52-column panel", a, Validator::allPass(out->checks) && !tr.overflow && longest <= 52);
            delete L;
            delete out;
        }

        traceFree(tr);
    }

    const char* stateName(int s)
    {
        const char* n[6];
        n[0] = "unseen";
        n[1] = "current";
        n[2] = "frontier";
        n[3] = "visited";
        n[4] = "accepted";
        n[5] = "rejected";
        return n[s];
    }

    void writeEvidence(const char* fileName)
    {
        FILE* f = fopen(fileName, "w");

        if (f == nullptr)
        {
            return;
        }

        fprintf(f, "VAULT HEIST: THE ESCAPE NETWORK - ALGORITHM EXECUTION EVIDENCE (Section 7.2)\n");
        fprintf(f, "Every state below was recorded while the algorithm code ran (default tie-break answers).\n");
        fprintf(f, "For each mission: 1) initial graph and parameters, 2) intermediate states, 3) final output, 4) verification.\n");
        Trace tr;
        traceInit(tr);

        for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
        {
            LevelManager::Level* L = new LevelManager::Level;
            LevelManager::Outcome* out = new LevelManager::Outcome;
            LevelManager::loadLevel(i, *L);
            tr.nForced = 0;
            LevelManager::buildTrace(*L, tr, *out);
            fprintf(f, "\n\n==========================================================================\n");
            fprintf(f, "MISSION %s  %s   (%s)\n", L->code, L->title, L->algo);
            fprintf(f, "==========================================================================\n");

            for (int gi = 0; gi < L->nGraphs; gi++)
            {
                const Graph& g = L->g[gi];
                fprintf(f, "1) INPUT GRAPH %d: %d vertices, %d edges, %s\n", gi + 1, g.nV, g.nE, g.directed ? "directed" : "undirected");

                for (int v = 0; v < g.nV; v++)
                {
                    fprintf(f, "   vertex %c = %s\n", g.v[v].label, g.v[v].name);
                }

                for (int e = 0; e < g.nE; e++)
                {
                    char nm[8];
                    edgeName(g, e, nm);
                    fprintf(f, "   edge #%d %s  weight %d  capacity %d\n", e, nm, g.e[e].weight, g.e[e].capacity);
                }
            }

            fprintf(f, "   source %c", L->g[0].v[L->src].label);

            if (L->dst != L->src)
            {
                fprintf(f, ", target %c", L->g[0].v[L->dst].label);
            }

            fprintf(f, "\n2) STATES\n");

            for (int s = 0; s < tr.n; s++)
            {
                const Step& st = tr.steps[s];
                const Graph& g = L->g[st.graphIndex];
                fprintf(f, "\n-- state %d --  %s\n", s + 1, st.text);

                if (st.ask != ASK_NONE)
                {
                    fprintf(f, "   player decision, correct answers: ");

                    for (int c = 0; c < st.nCand; c++)
                    {
                        if (st.ask == ASK_VERTEX || st.ask == ASK_MOVE)
                        {
                            fprintf(f, "%c ", g.v[st.cand[c]].label);
                        }
                        else if (st.ask == ASK_YESNO)
                        {
                            fprintf(f, "%s ", st.cand[c] ? "Y" : "N");
                        }
                        else
                        {
                            fprintf(f, "%d ", st.cand[c]);
                        }
                    }

                    fprintf(f, "\n");
                }

                fprintf(f, "   vertices:");

                for (int v = 0; v < g.nV; v++)
                {
                    fprintf(f, " %c=%s%s%s%s", g.v[v].label, stateName(st.vs[v]), st.tag[v][0] ? "(" : "", st.tag[v], st.tag[v][0] ? ")" : "");
                }

                fprintf(f, "\n");

                for (int p = 0; p < st.nPanel; p++)
                {
                    fprintf(f, "   | %s\n", st.panel[p]);
                }
            }

            fprintf(f, "\n3) FINAL OUTPUT\n");

            for (int r = 0; r < out->nRef; r++)
            {
                fprintf(f, "   %s\n", out->reference[r]);
            }

            fprintf(f, "4) VERIFICATION (Validator, independent of the algorithm code)\n");

            for (int c = 0; c < out->checks.n; c++)
            {
                fprintf(f, "   [%s] %s\n", out->checks.pass[c] ? "PASS" : "FAIL", out->checks.line[c]);
            }

            delete L;
            delete out;
        }

        traceFree(tr);
        fclose(f);
    }
}

int main()
{
    TestRunner::report = fopen("TEST_REPORT.md", "w");

    if (TestRunner::report == nullptr)
    {
        cout << "Cannot write TEST_REPORT.md" << endl;
        return 1;
    }

    fprintf(TestRunner::report, "# Vault Heist: The Escape Network - Test Report\n\n");
    fprintf(TestRunner::report, "Generated by `tests/tests.cpp`. Every row runs the real algorithm code on the input shown ");
    fprintf(TestRunner::report, "and compares its output with the hand-worked expected answer (Section 7 of the brief). ");
    fprintf(TestRunner::report, "\"Validator\" rows run the independent checks of Section 7.1 on that output.\n");

    TestRunner::testTraversal();
    TestRunner::testComponents();
    TestRunner::testDijkstra();
    TestRunner::testBellmanFord();
    TestRunner::testMST();
    TestRunner::testTopo();
    TestRunner::testBipartite();
    TestRunner::testCuts();
    TestRunner::testFlow();
    TestRunner::testRandom();
    TestRunner::testBasic();
    TestRunner::testLevels();

    fprintf(TestRunner::report, "\n## Summary\n\n**%d passed, %d failed** (out of %d tests).\n", TestRunner::passed, TestRunner::failed, TestRunner::passed + TestRunner::failed);
    fclose(TestRunner::report);
    TestRunner::writeEvidence("EXECUTION_EVIDENCE.txt");
    cout << endl << "RESULT: " << TestRunner::passed << " passed, " << TestRunner::failed << " failed" << endl;
    cout << "Wrote TEST_REPORT.md and EXECUTION_EVIDENCE.txt" << endl;
    return TestRunner::failed == 0 ? 0 : 1;
}
