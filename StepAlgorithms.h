#pragma once

#include <cstdio>
#include <cstdarg>
#include <cstring>
#include "DSA.h"

namespace GraphAlgorithms
{
    using namespace GraphModel;

    void setAll(int* a, int n, int x)
    {
        for (int i = 0; i < n; i++)
        {
            a[i] = x;
        }
    }

    void setAll(bool* a, int n, bool x)
    {
        for (int i = 0; i < n; i++)
        {
            a[i] = x;
        }
    }

    struct IntQueue
    {
        int a[128];
        int head;
        int tail;
    };

    void qInit(IntQueue& q)
    {
        q.head = 0;
        q.tail = 0;
    }

    void qPush(IntQueue& q, int x)
    {
        q.a[q.tail % 128] = x;
        q.tail++;
    }

    int qPop(IntQueue& q)
    {
        int x = q.a[q.head % 128];
        q.head++;
        return x;
    }

    bool qEmpty(const IntQueue& q)
    {
        return q.head == q.tail;
    }

    struct IntStack
    {
        int a[64];
        int n;
    };

    struct MinHeap
    {
        int key[256];
        int val[256];
        int n;
    };

    bool heapLess(const MinHeap& h, int i, int j)
    {
        if (h.key[i] != h.key[j])
        {
            return h.key[i] < h.key[j];
        }

        return h.val[i] < h.val[j];
    }

    void heapSwap(MinHeap& h, int i, int j)
    {
        int k = h.key[i];
        h.key[i] = h.key[j];
        h.key[j] = k;
        int v = h.val[i];
        h.val[i] = h.val[j];
        h.val[j] = v;
    }

    void heapPush(MinHeap& h, int key, int val)
    {
        int i = h.n;
        h.key[i] = key;
        h.val[i] = val;
        h.n++;

        while (i > 0 && heapLess(h, i, (i - 1) / 2))
        {
            heapSwap(h, i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    void heapPop(MinHeap& h)
    {
        h.n--;
        h.key[0] = h.key[h.n];
        h.val[0] = h.val[h.n];
        int i = 0;

        while (true)
        {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int s = i;

            if (l < h.n && heapLess(h, l, s))
            {
                s = l;
            }

            if (r < h.n && heapLess(h, r, s))
            {
                s = r;
            }

            if (s == i)
            {
                break;
            }

            heapSwap(h, i, s);
            i = s;
        }
    }

    struct UnionFind
    {
        int parent[MAXV];
        int rank[MAXV];
    };

    void ufInit(UnionFind& u, int n)
    {
        for (int i = 0; i < n; i++)
        {
            u.parent[i] = i;
            u.rank[i] = 0;
        }
    }

    int ufFind(UnionFind& u, int x)
    {
        int root = x;

        while (u.parent[root] != root)
        {
            root = u.parent[root];
        }

        while (u.parent[x] != root)
        {
            int next = u.parent[x];
            u.parent[x] = root;
            x = next;
        }

        return root;
    }

    bool ufUnite(UnionFind& u, int a, int b)
    {
        int ra = ufFind(u, a);
        int rb = ufFind(u, b);

        if (ra == rb)
        {
            return false;
        }

        if (u.rank[ra] < u.rank[rb])
        {
            u.parent[ra] = rb;
        }
        else if (u.rank[ra] > u.rank[rb])
        {
            u.parent[rb] = ra;
        }
        else
        {
            u.parent[rb] = ra;
            u.rank[ra]++;
        }

        return true;
    }

    struct TraversalResult
    {
        int order[MAXV];
        int n;
        int parent[MAXV];
        int parentEdge[MAXV];
        int dist[MAXV];
        bool visited[MAXV];
    };

    struct ComponentResult
    {
        int comp[MAXV];
        int nComp;
        int order[MAXV];
        int n;
        int parent[MAXV];
        int parentEdge[MAXV];
        bool hasCycle;
        int cycleEdge;
        int nCycleEdges;
    };

    struct PathResult
    {
        int dist[MAXV];
        int parent[MAXV];
        int parentEdge[MAXV];
        int settleOrder[MAXV];
        int nSettled;
        bool ok;
        bool negCycle;
        int negEdge;
        int passes;
    };

    int reconstructPath(const int* parent, int src, int dst, int* path)
    {
        int tmp[MAXV];
        int n = 0;
        int x = dst;

        while (x != -1 && n < MAXV)
        {
            tmp[n] = x;
            n++;

            if (x == src)
            {
                break;
            }

            x = parent[x];
        }

        if (n == 0 || tmp[n - 1] != src)
        {
            return 0;
        }

        for (int i = 0; i < n; i++)
        {
            path[i] = tmp[n - 1 - i];
        }

        return n;
    }

    struct MSTResult
    {
        int edges[MAXV];
        int n;
        int total;
        bool spanning;
    };

    void sortEdgesByWeight(const Graph& g, int* ids)
    {
        for (int i = 0; i < g.nE; i++)
        {
            ids[i] = i;
        }

        for (int i = 1; i < g.nE; i++)
        {
            int x = ids[i];
            int j = i - 1;

            while (j >= 0 && g.e[ids[j]].weight > g.e[x].weight)
            {
                ids[j + 1] = ids[j];
                j--;
            }

            ids[j + 1] = x;
        }
    }

    struct TopoResult
    {
        int order[MAXV];
        int n;
        bool isDAG;
        int indeg[MAXV];
    };

    struct BipartiteResult
    {
        int color[MAXV];
        bool ok;
        int conflictEdge;
    };

    struct CutResult
    {
        bool isAP[MAXV];
        bool isBridge[MAXE];
        int disc[MAXV];
        int low[MAXV];
        int parent[MAXV];
        int nAP;
        int nBridge;
    };

    struct FlowResult
    {
        int flow[MAXE];
        int maxFlow;
        bool sourceSide[MAXV];
        int cutCap;
        int nAug;
    };
}

namespace GraphAlgorithms
{
    using namespace GraphModel;

    const int ST_UNSEEN = 0;
    const int ST_CURRENT = 1;
    const int ST_FRONTIER = 2;
    const int ST_VISITED = 3;
    const int ST_ACCEPTED = 4;
    const int ST_REJECTED = 5;

    const int ASK_NONE = 0;
    const int ASK_VERTEX = 1;
    const int ASK_EDGE = 2;
    const int ASK_NUMBER = 3;
    const int ASK_YESNO = 4;
    const int ASK_MOVE = 5;

    const int PANEL_LINES = 18;
    const int PANEL_W = 56;
    const int MAXC = 12;
    const int MAXSTEPS = 700;
    const int MAXFORCED = 200;

    struct Step
    {
        int graphIndex;
        char vs[MAXV];
        char es[MAXE];
        int flow[MAXE];
        bool showFlow;
        char tag[MAXV][8];
        char text[224];
        char panel[PANEL_LINES][PANEL_W];
        char pcol[PANEL_LINES];
        int nPanel;
        int ask;
        char prompt[112];
        int cand[MAXC];
        int cost[MAXC];
        int nCand;
        int chosen;
    };

    struct Trace
    {
        Step* steps;
        int n;
        Step cur;
        int forced[MAXFORCED];
        int nForced;
        int nAsked;
        bool overflow;
    };

    void traceInit(Trace& tr)
    {
        tr.steps = new Step[MAXSTEPS];
        tr.n = 0;
        tr.nForced = 0;
        tr.nAsked = 0;
        tr.overflow = false;
    }

    void traceFree(Trace& tr)
    {
        delete[] tr.steps;
        tr.steps = nullptr;
    }

    void traceReset(Trace* tr, int graphIndex)
    {
        if (tr == nullptr)
        {
            return;
        }

        tr->cur.graphIndex = graphIndex;
        tr->cur.showFlow = false;
        tr->cur.nPanel = 0;
        tr->cur.ask = ASK_NONE;
        tr->cur.nCand = 0;
        tr->cur.chosen = -1;
        tr->cur.prompt[0] = '\0';
        tr->cur.text[0] = '\0';

        for (int i = 0; i < MAXV; i++)
        {
            tr->cur.vs[i] = ST_UNSEEN;
            tr->cur.tag[i][0] = '\0';
        }

        for (int i = 0; i < MAXE; i++)
        {
            tr->cur.es[i] = ST_UNSEEN;
            tr->cur.flow[i] = 0;
        }
    }

    void markV(Trace* tr, int v, int st)
    {
        if (tr != nullptr)
        {
            tr->cur.vs[v] = (char)st;
        }
    }

    void markE(Trace* tr, int e, int st)
    {
        if (tr != nullptr)
        {
            tr->cur.es[e] = (char)st;
        }
    }

    void setTag(Trace* tr, int v, const char* fmt, ...)
    {
        if (tr == nullptr)
        {
            return;
        }

        va_list args;
        va_start(args, fmt);
        vsnprintf(tr->cur.tag[v], 8, fmt, args);
        va_end(args);
    }

    void panelClear(Trace* tr)
    {
        if (tr != nullptr)
        {
            tr->cur.nPanel = 0;
        }
    }

    void panelAdd(Trace* tr, char col, const char* fmt, ...)
    {
        if (tr == nullptr || tr->cur.nPanel >= PANEL_LINES)
        {
            return;
        }

        va_list args;
        va_start(args, fmt);
        vsnprintf(tr->cur.panel[tr->cur.nPanel], PANEL_W, fmt, args);
        va_end(args);
        tr->cur.pcol[tr->cur.nPanel] = col;
        tr->cur.nPanel++;
    }

    void pushStep(Trace* tr)
    {
        if (tr->n >= MAXSTEPS)
        {
            tr->overflow = true;
            return;
        }

        tr->steps[tr->n] = tr->cur;
        tr->n++;
    }

    void snap(Trace* tr, const char* fmt, ...)
    {
        if (tr == nullptr)
        {
            return;
        }

        va_list args;
        va_start(args, fmt);
        vsnprintf(tr->cur.text, 224, fmt, args);
        va_end(args);
        tr->cur.ask = ASK_NONE;
        tr->cur.nCand = 0;
        tr->cur.chosen = -1;
        pushStep(tr);
    }

    bool inList(int x, const int* list, int n)
    {
        for (int i = 0; i < n; i++)
        {
            if (list[i] == x)
            {
                return true;
            }
        }

        return false;
    }

    int askV(Trace* tr, int kind, const int* cand, const int* cost, int n, int def, const char* fmt, va_list args)
    {
        if (tr == nullptr)
        {
            return def;
        }

        int k = tr->nAsked;
        tr->nAsked++;
        int pick = def;

        if (k < tr->nForced && inList(tr->forced[k], cand, n))
        {
            pick = tr->forced[k];
        }

        vsnprintf(tr->cur.prompt, 112, fmt, args);
        tr->cur.ask = kind;
        tr->cur.nCand = 0;

        for (int i = 0; i < n && i < MAXC; i++)
        {
            tr->cur.cand[i] = cand[i];
            tr->cur.cost[i] = (cost == nullptr) ? 0 : cost[i];
            tr->cur.nCand++;
        }

        tr->cur.chosen = pick;
        snprintf(tr->cur.text, 224, "DECISION: %s", tr->cur.prompt);
        pushStep(tr);
        tr->cur.ask = ASK_NONE;
        tr->cur.nCand = 0;
        return pick;
    }

    int ask(Trace* tr, int kind, const int* cand, const int* cost, int n, int def, const char* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        int pick = askV(tr, kind, cand, cost, n, def, fmt, args);
        va_end(args);
        return pick;
    }

    int askOne(Trace* tr, int kind, int answer, const char* fmt, ...)
    {
        int c[1];
        c[0] = answer;
        va_list args;
        va_start(args, fmt);
        int pick = askV(tr, kind, c, nullptr, 1, answer, fmt, args);
        va_end(args);
        return pick;
    }

    void addLabel(const Graph& g, char* buf, int v)
    {
        char t[4];
        sprintf(t, "%c ", g.v[v].label);
        strcat(buf, t);
    }

    void edgeName(const Graph& g, int e, char* buf)
    {
        if (g.e[e].directed)
        {
            sprintf(buf, "%c->%c", g.v[g.e[e].from].label, g.v[g.e[e].to].label);
        }
        else
        {
            sprintf(buf, "%c-%c", g.v[g.e[e].from].label, g.v[g.e[e].to].label);
        }
    }

    void qText(const Graph& g, const IntQueue& q, char* buf)
    {
        buf[0] = '\0';

        for (int i = q.head; i < q.tail; i++)
        {
            char t[4];
            sprintf(t, "%c ", g.v[q.a[i % 128]].label);
            strcat(buf, t);
        }

        if (buf[0] == '\0')
        {
            strcpy(buf, "(empty)");
        }
    }

    void panelAdjList(const Graph& g, Trace* tr, int upToEdge)
    {
        panelAdd(tr, 'h', "ADJACENCY LIST  (neighbour:weight)");

        for (int u = 0; u < g.nV; u++)
        {
            char line[PANEL_W];
            sprintf(line, " %c | ", g.v[u].label);

            for (int i = 0; i < g.deg[u]; i++)
            {
                int eid = g.adj[u][i];

                if (eid <= upToEdge)
                {
                    char t[12];
                    sprintf(t, "%c:%d ", g.v[other(g, eid, u)].label, g.e[eid].weight);
                    strcat(line, t);
                }
            }

            panelAdd(tr, 'n', "%s", line);
        }
    }

    void panelMatrix(const Graph& g, Trace* tr)
    {
        char line[PANEL_W];
        strcpy(line, "    ");

        for (int v = 0; v < g.nV; v++)
        {
            char t[4];
            sprintf(t, "%c ", g.v[v].label);
            strcat(line, t);
        }

        panelAdd(tr, 'h', "ADJACENCY MATRIX  (1 = street)");
        panelAdd(tr, 'd', "%s", line);

        for (int u = 0; u < g.nV; u++)
        {
            sprintf(line, " %c  ", g.v[u].label);

            for (int v = 0; v < g.nV; v++)
            {
                strcat(line, findEdge(g, u, v) >= 0 ? "1 " : ". ");
            }

            panelAdd(tr, 'n', "%s", line);
        }
    }

    void panelEdgeList(const Graph& g, Trace* tr)
    {
        panelAdd(tr, 'h', "EDGE LIST  (#id from-to weight)");

        for (int i = 0; i < g.nE; i += 2)
        {
            char a[8];
            char b[8];
            edgeName(g, i, a);

            if (i + 1 < g.nE)
            {
                edgeName(g, i + 1, b);
                panelAdd(tr, 'n', " #%d %s w%-3d    #%d %s w%d", i, a, g.e[i].weight, i + 1, b, g.e[i + 1].weight);
            }
            else
            {
                panelAdd(tr, 'n', " #%d %s w%d", i, a, g.e[i].weight);
            }
        }
    }

    void buildRepresentations(const Graph& g, Trace* tr)
    {
        panelClear(tr);
        panelAdjList(g, tr, -1);
        snap(tr, "An empty city: %d districts, no streets stored yet. We add the streets one by one.", g.nV);

        for (int i = 0; i < g.nE; i++)
        {
            markE(tr, i, ST_CURRENT);
            markV(tr, g.e[i].from, ST_CURRENT);
            markV(tr, g.e[i].to, ST_CURRENT);
            panelClear(tr);
            panelAdjList(g, tr, i);
            char nm[8];
            edgeName(g, i, nm);
            snap(tr, "Street #%d %s (cost %d): it goes into the list of %c AND of %c, because streets are two-way.", i, nm, g.e[i].weight, g.v[g.e[i].from].label, g.v[g.e[i].to].label);
            markE(tr, i, ST_VISITED);
            markV(tr, g.e[i].from, ST_VISITED);
            markV(tr, g.e[i].to, ST_VISITED);
        }

        for (int u = 0; u < g.nV; u++)
        {
            setTag(tr, u, "deg%d", g.deg[u]);
        }

        panelClear(tr);
        panelMatrix(g, tr);
        snap(tr, "The same city as an adjacency MATRIX: V x V cells, cell (u,v) = 1 when a street joins u and v. It is symmetric.");
        panelClear(tr);
        panelEdgeList(g, tr);
        snap(tr, "The same city as an EDGE LIST: one row per street. Easy to sort by cost (Kruskal uses this).");
        panelClear(tr);
        panelAdjList(g, tr, g.nE);
        panelAdd(tr, 'd', " ");
        panelMatrix(g, tr);
    }

    void bfsPanel(const Graph& g, Trace* tr, const IntQueue& q, const TraversalResult& r)
    {
        if (tr == nullptr)
        {
            return;
        }

        char qs[128];
        char os[64];
        qText(g, q, qs);
        os[0] = '\0';

        for (int i = 0; i < r.n; i++)
        {
            char t[4];
            sprintf(t, "%c ", g.v[r.order[i]].label);
            strcat(os, t);
        }

        panelClear(tr);
        panelAdd(tr, 'h', "BFS  (queue = first in, first out)");
        panelAdd(tr, 'b', "Queue  front> %s", qs);
        panelAdd(tr, 't', "Order  %s", os);
        panelAdd(tr, 'd', " ");
        panelAdd(tr, 'h', "District   hops  parent");

        for (int v = 0; v < g.nV; v++)
        {
            char d[16];
            char p[8];

            if (r.dist[v] == INF)
            {
                strcpy(d, "-");
            }
            else
            {
                sprintf(d, "%d", r.dist[v]);
            }

            if (r.parent[v] < 0)
            {
                strcpy(p, "-");
            }
            else
            {
                sprintf(p, "%c", g.v[r.parent[v]].label);
            }

            panelAdd(tr, r.visited[v] ? 'n' : 'd', " %c %-8s %4s    %s", g.v[v].label, g.v[v].name, d, p);
        }
    }

    void dfsPanel(const Graph& g, Trace* tr, const IntStack& s, const ComponentResult& r)
    {
        if (tr == nullptr)
        {
            return;
        }

        char ss[64];
        char os[64];
        ss[0] = '\0';
        os[0] = '\0';

        for (int i = 0; i < s.n; i++)
        {
            char t[4];
            sprintf(t, "%c ", g.v[s.a[i]].label);
            strcat(ss, t);
        }

        if (s.n == 0)
        {
            strcpy(ss, "(empty) ");
        }

        for (int i = 0; i < r.n; i++)
        {
            char t[4];
            sprintf(t, "%c ", g.v[r.order[i]].label);
            strcat(os, t);
        }

        panelClear(tr);
        panelAdd(tr, 'h', "DFS  (stack = last in, first out)");
        panelAdd(tr, 'b', "Stack  bottom> %s<top", ss);
        panelAdd(tr, 't', "Order  %s", os);

        if (r.hasCycle)
        {
            char nm[8];
            edgeName(g, r.cycleEdge, nm);
            panelAdd(tr, 'r', "Components so far: %d    cycle found: %s", r.nComp, nm);
        }
        else
        {
            panelAdd(tr, 'g', "Components so far: %d    cycle: none yet", r.nComp);
        }

        panelAdd(tr, 'd', " ");
        panelAdd(tr, 'h', "District   component  parent");

        for (int v = 0; v < g.nV; v++)
        {
            char c[16];
            char p[8];

            if (r.comp[v] < 0)
            {
                strcpy(c, "-");
            }
            else
            {
                sprintf(c, "%d", r.comp[v] + 1);
            }

            if (r.parent[v] < 0)
            {
                strcpy(p, "-");
            }
            else
            {
                sprintf(p, "%c", g.v[r.parent[v]].label);
            }

            panelAdd(tr, r.comp[v] < 0 ? 'd' : 'n', " %c %-8s     %3s      %s", g.v[v].label, g.v[v].name, c, p);
        }
    }

    void dijkstraPanel(const Graph& g, Trace* tr, const MinHeap& h, const PathResult& r, const bool* settled)
    {
        if (tr == nullptr)
        {
            return;
        }

        MinHeap c = h;
        char hs[128];
        hs[0] = '\0';
        int shown = 0;

        while (c.n > 0 && shown < 6)
        {
            int k = c.key[0];
            int v = c.val[0];
            heapPop(c);

            if (settled[v] || k != r.dist[v])
            {
                continue;
            }

            char t[16];
            sprintf(t, "(%d,%c) ", k, g.v[v].label);
            strcat(hs, t);
            shown++;
        }

        if (hs[0] == '\0')
        {
            strcpy(hs, "(empty)");
        }

        char so[48];
        so[0] = '\0';

        for (int i = 0; i < r.nSettled; i++)
        {
            char t[4];
            sprintf(t, "%c ", g.v[r.settleOrder[i]].label);
            strcat(so, t);
        }

        panelClear(tr);
        panelAdd(tr, 'h', "DIJKSTRA  (binary min-heap of (dist,vertex))");
        panelAdd(tr, 'b', "Heap  %s", hs);
        panelAdd(tr, 't', "Settled  %s", so);
        panelAdd(tr, 'd', " ");
        panelAdd(tr, 'h', "District   dist  prev  state");

        for (int v = 0; v < g.nV; v++)
        {
            char d[16];
            char p[8];

            if (r.dist[v] == INF)
            {
                strcpy(d, "inf");
            }
            else
            {
                sprintf(d, "%d", r.dist[v]);
            }

            if (r.parent[v] < 0)
            {
                strcpy(p, "-");
            }
            else
            {
                sprintf(p, "%c", g.v[r.parent[v]].label);
            }

            const char* st = settled[v] ? "settled" : (r.dist[v] == INF ? "unseen" : "tentative");
            panelAdd(tr, settled[v] ? 't' : (r.dist[v] == INF ? 'd' : 'b'), " %c %-8s %5s   %s    %s", g.v[v].label, g.v[v].name, d, p, st);
        }
    }

    void bfPanel(const Graph& g, Trace* tr, const PathResult& r, int pass, int curEdge, const char* status)
    {
        if (tr == nullptr)
        {
            return;
        }

        panelClear(tr);

        if (pass < g.nV)
        {
            panelAdd(tr, 'h', "BELLMAN-FORD  pass %d of %d (V-1)", pass, g.nV - 1);
        }
        else
        {
            panelAdd(tr, 'r', "BELLMAN-FORD  extra pass V: negative cycle check");
        }

        panelAdd(tr, 'h', " street     cost   result");

        for (int i = 0; i < g.nE; i++)
        {
            char nm[8];
            edgeName(g, i, nm);
            const char* res = "";

            if (i == curEdge)
            {
                res = status;
            }

            panelAdd(tr, i == curEdge ? 'g' : (i < curEdge ? 'n' : 'd'), " %s#%-2d %-5s %4d   %s", i == curEdge ? ">" : " ", i, nm, g.e[i].weight, res);
        }

        char ds[96];
        ds[0] = '\0';

        for (int v = 0; v < g.nV; v++)
        {
            char t[12];

            if (r.dist[v] == INF)
            {
                sprintf(t, "%c:inf ", g.v[v].label);
            }
            else
            {
                sprintf(t, "%c:%d ", g.v[v].label, r.dist[v]);
            }

            strcat(ds, t);
        }

        panelAdd(tr, 'd', " ");
        panelAdd(tr, 'b', "dist  %s", ds);
    }

    void kruskalPanel(const Graph& g, Trace* tr, const int* ids, const char* status, int curPos, UnionFind& uf, const MSTResult& r)
    {
        if (tr == nullptr)
        {
            return;
        }

        panelClear(tr);
        panelAdd(tr, 'h', "KRUSKAL  streets sorted by cost (low -> high)");

        for (int k = 0; k < g.nE; k++)
        {
            int e = ids[k];
            char nm[8];
            edgeName(g, e, nm);
            const char* st = "";
            char col = 'd';

            if (status[e] == 'A')
            {
                st = "ACCEPT (+)";
                col = 'G';
            }
            else if (status[e] == 'R')
            {
                st = "REJECT (cycle)";
                col = 'r';
            }
            else if (status[e] == 'S')
            {
                st = "not needed";
            }

            if (k == curPos)
            {
                col = 'g';
            }

            panelAdd(tr, col, " %s#%-2d %-4s %3d  %s", k == curPos ? ">" : " ", e, nm, g.e[e].weight, st);
        }

        char us[80];
        us[0] = '\0';

        for (int v = 0; v < g.nV; v++)
        {
            char t[8];
            sprintf(t, "%c>%c ", g.v[v].label, g.v[ufFind(uf, v)].label);
            strcat(us, t);
        }

        panelAdd(tr, 'b', "Union-Find root: %s", us);
        panelAdd(tr, 't', "Tree: %d of %d streets, total cost %d", r.n, g.nV - 1, r.total);
    }

    void primPanel(const Graph& g, Trace* tr, const bool* inTree, const MinHeap& h, const MSTResult& r)
    {
        if (tr == nullptr)
        {
            return;
        }

        char ts[48];
        ts[0] = '\0';

        for (int v = 0; v < g.nV; v++)
        {
            if (inTree[v])
            {
                char t[4];
                sprintf(t, "%c ", g.v[v].label);
                strcat(ts, t);
            }
        }

        panelClear(tr);
        panelAdd(tr, 'h', "PRIM  (binary min-heap of crossing streets)");
        panelAdd(tr, 't', "Powered: %s", ts);
        panelAdd(tr, 'd', " ");
        panelAdd(tr, 'h', "Crossing streets (one end powered):");

        int ids[MAXE];
        sortEdgesByWeight(g, ids);
        int shown = 0;

        for (int k = 0; k < g.nE; k++)
        {
            int e = ids[k];

            if (inTree[g.e[e].from] != inTree[g.e[e].to])
            {
                char nm[8];
                edgeName(g, e, nm);
                panelAdd(tr, shown == 0 ? 'g' : 'b', "  #%-2d %-4s cost %d", e, nm, g.e[e].weight);
                shown++;
            }
        }

        if (shown == 0)
        {
            panelAdd(tr, 'd', "  (none)");
        }

        MinHeap c = h;

        while (c.n > 0 && inTree[g.e[c.val[0]].from] && inTree[g.e[c.val[0]].to])
        {
            heapPop(c);
        }

        if (c.n > 0)
        {
            char nm[8];
            edgeName(g, c.val[0], nm);
            panelAdd(tr, 'n', "Heap top: (%d, #%d %s)   heap size %d", c.key[0], c.val[0], nm, h.n);
        }
        else
        {
            panelAdd(tr, 'n', "Heap: empty");
        }

        panelAdd(tr, 't', "Tree: %d of %d streets, total cost %d", r.n, g.nV - 1, r.total);
    }

    void kahnPanel(const Graph& g, Trace* tr, const int* indeg, const bool* done, const int* ready, int nr, const TopoResult& r)
    {
        if (tr == nullptr)
        {
            return;
        }

        panelClear(tr);
        panelAdd(tr, 'h', "KAHN'S ALGORITHM  (remove in-degree 0 tasks)");
        panelAdd(tr, 'h', "Task          in-degree   state");

        for (int v = 0; v < g.nV; v++)
        {
            const char* st = done[v] ? "done" : (indeg[v] == 0 ? "READY" : "waiting");
            panelAdd(tr, done[v] ? 't' : (indeg[v] == 0 ? 'b' : 'd'), " %c %-10s     %d      %s", g.v[v].label, g.v[v].name, indeg[v], st);
        }

        char rs[48];
        char os[48];
        rs[0] = '\0';
        os[0] = '\0';

        for (int i = 0; i < nr; i++)
        {
            char t[4];
            sprintf(t, "%c ", g.v[ready[i]].label);
            strcat(rs, t);
        }

        for (int i = 0; i < r.n; i++)
        {
            char t[4];
            sprintf(t, "%c ", g.v[r.order[i]].label);
            strcat(os, t);
        }

        panelAdd(tr, 'd', " ");
        panelAdd(tr, 'b', "Ready (in-degree 0): %s", nr > 0 ? rs : "(none)");
        panelAdd(tr, 'G', "Order: %s", os);
    }

    void bipPanel(const Graph& g, Trace* tr, const IntQueue& q, const BipartiteResult& r)
    {
        if (tr == nullptr)
        {
            return;
        }

        char qs[128];
        qText(g, q, qs);
        panelClear(tr);
        panelAdd(tr, 'h', "TWO-COLOURING WITH BFS");
        panelAdd(tr, 'b', "Queue  front> %s", qs);
        panelAdd(tr, 'd', " ");
        panelAdd(tr, 'h', "Member         crew");

        for (int v = 0; v < g.nV; v++)
        {
            if (r.color[v] == 0)
            {
                panelAdd(tr, 'd', " %c %-10s  -", g.v[v].label, g.v[v].name);
            }
            else
            {
                panelAdd(tr, r.color[v] == 1 ? 'b' : 'g', " %c %-10s  crew %d", g.v[v].label, g.v[v].name, r.color[v]);
            }
        }

        panelAdd(tr, 'd', " ");

        if (r.conflictEdge >= 0)
        {
            char nm[8];
            edgeName(g, r.conflictEdge, nm);
            panelAdd(tr, 'r', "CONFLICT on %s: same crew at both ends", nm);
        }
        else
        {
            panelAdd(tr, 'G', "No conflict so far");
        }
    }

    void cutPanel(const Graph& g, Trace* tr, const CutResult& r, bool reveal)
    {
        if (tr == nullptr)
        {
            return;
        }

        panelClear(tr);
        panelAdd(tr, 'h', "DFS DISCOVERY TIME AND LOW-LINK");
        panelAdd(tr, 'h', "District      disc  low  parent");

        for (int v = 0; v < g.nV; v++)
        {
            char p[8];

            if (r.parent[v] < 0)
            {
                strcpy(p, r.disc[v] > 0 ? "root" : "-");
            }
            else
            {
                sprintf(p, "%c", g.v[r.parent[v]].label);
            }

            if (r.disc[v] == 0)
            {
                panelAdd(tr, 'd', " %c %-10s   -    -    -", g.v[v].label, g.v[v].name);
            }
            else
            {
                panelAdd(tr, 'n', " %c %-10s %3d  %3d    %s", g.v[v].label, g.v[v].name, r.disc[v], r.low[v], p);
            }
        }

        panelAdd(tr, 'd', " ");
        panelAdd(tr, 'd', "Bridge u-v (tree edge):  low[v] >  disc[u]");
        panelAdd(tr, 'd', "Cut vertex u (not root): low[v] >= disc[u]");
        panelAdd(tr, 'd', "Root: cut vertex if it has 2+ DFS children");

        if (reveal)
        {
            char as[40];
            as[0] = '\0';

            for (int v = 0; v < g.nV; v++)
            {
                if (r.isAP[v])
                {
                    char t[4];
                    sprintf(t, "%c ", g.v[v].label);
                    strcat(as, t);
                }
            }

            panelAdd(tr, 'G', "Articulation points: %s", as);
        }
    }

    void flowPanel(const Graph& g, Trace* tr, const FlowResult& r, const char* pathText, int bottleneck)
    {
        if (tr == nullptr)
        {
            return;
        }

        panelClear(tr);
        panelAdd(tr, 'h', "EDMONDS-KARP  (BFS on the residual graph)");
        panelAdd(tr, 'h', " street    flow/cap   residual fwd  back");

        for (int i = 0; i < g.nE; i++)
        {
            char nm[8];
            edgeName(g, i, nm);
            int f = r.flow[i];
            int c = g.e[i].capacity;
            panelAdd(tr, f == c ? 'g' : (f > 0 ? 't' : 'd'), " #%-2d %-5s %3d/%-3d       %3d   %3d", i, nm, f, c, c - f, f);
        }

        panelAdd(tr, 'd', " ");
        panelAdd(tr, 'b', "Path: %s", pathText);

        if (bottleneck > 0)
        {
            panelAdd(tr, 'g', "Bottleneck: %d", bottleneck);
        }

        panelAdd(tr, 'G', "Total flow so far: %d", r.maxFlow);
    }

    void syncFlow(Trace* tr, const Graph& g, const FlowResult& r)
    {
        if (tr == nullptr)
        {
            return;
        }

        tr->cur.showFlow = true;

        for (int i = 0; i < g.nE; i++)
        {
            tr->cur.flow[i] = r.flow[i];
        }
    }

    void markCrossing(const Graph& g, Trace* tr, const bool* inTree)
    {
        for (int i = 0; i < g.nE; i++)
        {
            if (inTree[g.e[i].from] != inTree[g.e[i].to])
            {
                markE(tr, i, ST_FRONTIER);
            }
        }
    }

    void clearFrontierEdges(const Graph& g, Trace* tr)
    {
        for (int i = 0; i < g.nE; i++)
        {
            if (tr != nullptr && tr->cur.es[i] == ST_FRONTIER)
            {
                markE(tr, i, ST_UNSEEN);
            }
        }
    }

    void markStuck(const Graph& g, Trace* tr, const bool* done)
    {
        for (int v = 0; v < g.nV; v++)
        {
            if (!done[v])
            {
                markV(tr, v, ST_REJECTED);
            }
        }

        for (int i = 0; i < g.nE; i++)
        {
            if (!done[g.e[i].from] && !done[g.e[i].to])
            {
                markE(tr, i, ST_REJECTED);
            }
        }
    }

    bool pathText(const Graph& g, const int* path, int n, const bool* viaBack, char* pt)
    {
        pt[0] = '\0';
        bool usesBack = false;

        for (int i = n - 1; i >= 0; i--)
        {
            char c[16];
            sprintf(c, i > 0 ? "%c>" : "%c", g.v[path[i]].label);
            strcat(pt, c);

            if (i < n - 1 && viaBack[path[i]])
            {
                usesBack = true;
            }
        }

        return usesBack;
    }

    void markAugPath(const Graph& g, Trace* tr, const bool* seen, const int* path, int n, const int* viaEdge)
    {
        for (int v = 0; v < g.nV; v++)
        {
            markV(tr, v, seen[v] ? ST_VISITED : ST_UNSEEN);
        }

        for (int i = 0; i < n - 1; i++)
        {
            markE(tr, viaEdge[path[i]], ST_CURRENT);
            markV(tr, path[i], ST_CURRENT);
        }

        markV(tr, path[n - 1], ST_CURRENT);
    }

    void markFlowEdges(const Graph& g, Trace* tr, const FlowResult& r)
    {
        syncFlow(tr, g, r);

        for (int i = 0; i < g.nE; i++)
        {
            markE(tr, i, r.flow[i] == 0 ? ST_UNSEEN : (r.flow[i] == g.e[i].capacity ? ST_REJECTED : ST_VISITED));
        }
    }

    int tiedVertices(const Graph& g, const int* dist, const bool* settled, int best, int* cand)
    {
        int nc = 0;

        for (int v = 0; v < g.nV; v++)
        {
            if (!settled[v] && dist[v] == dist[best])
            {
                cand[nc] = v;
                nc++;
            }
        }

        return nc;
    }

    int tiedCrossing(const Graph& g, const bool* inTree, int w, int* cand)
    {
        int nc = 0;

        for (int i = 0; i < g.nE; i++)
        {
            if (inTree[g.e[i].from] != inTree[g.e[i].to] && g.e[i].weight == w)
            {
                cand[nc] = i;
                nc++;
            }
        }

        return nc;
    }

    void addEdgeId(char* buf, int e)
    {
        char t[12];
        sprintf(t, "#%d ", e);

        if (strlen(buf) < 80)
        {
            strcat(buf, t);
        }
    }
}

namespace GraphAlgorithms
{
    using namespace GraphModel;

    void bfs(const Graph& g, int src, TraversalResult& r, Trace* tr, bool interactive)
    {
        IntQueue q;
        qInit(q);
        r.n = 0;

        setAll(r.parent, g.nV, -1);
        setAll(r.parentEdge, g.nV, -1);
        setAll(r.dist, g.nV, INF);
        setAll(r.visited, g.nV, false);

        r.visited[src] = true;
        r.dist[src] = 0;
        qPush(q, src);
        markV(tr, src, ST_FRONTIER);
        setTag(tr, src, "h0");
        bfsPanel(g, tr, q, r);
        snap(tr, "BFS starts at %c (%s): it is marked seen and put in the queue.", g.v[src].label, g.v[src].name);

        while (!qEmpty(q))
        {
            if (interactive)
            {
                bfsPanel(g, tr, q, r);
                askOne(tr, ASK_VERTEX, q.a[q.head % 128], "Which district does BFS take out of the queue next?");
            }

            int u = qPop(q);
            r.order[r.n] = u;
            r.n++;
            markV(tr, u, ST_CURRENT);
            char list[64];
            list[0] = '\0';

            for (int i = 0; i < g.deg[u]; i++)
            {
                int eid = g.adj[u][i];
                int v = other(g, eid, u);

                if (!r.visited[v])
                {
                    r.visited[v] = true;
                    r.parent[v] = u;
                    r.parentEdge[v] = eid;
                    r.dist[v] = r.dist[u] + 1;
                    qPush(q, v);
                    markV(tr, v, ST_FRONTIER);
                    markE(tr, eid, ST_VISITED);
                    setTag(tr, v, "h%d", r.dist[v]);
                    addLabel(g, list, v);
                }
            }

            bfsPanel(g, tr, q, r);

            if (list[0] != '\0')
            {
                snap(tr, "Visit %c. New neighbours found (alphabetical): %s-> added to the back of the queue, %d hop(s) from the start.", g.v[u].label, list, r.dist[u] + 1);
            }
            else
            {
                snap(tr, "Visit %c. All its neighbours were already seen, nothing is added.", g.v[u].label);
            }

            markV(tr, u, ST_VISITED);
        }

        bfsPanel(g, tr, q, r);
        snap(tr, "Queue empty: BFS is finished. It reached %d of %d districts.", r.n, g.nV);
    }

    void dfsComponents(const Graph& g, int src, ComponentResult& r, Trace* tr, bool interactive)
    {
        IntStack s;
        s.n = 0;
        bool treeEdge[MAXE];
        bool checked[MAXE];
        r.nComp = 0;
        r.n = 0;
        r.hasCycle = false;
        r.cycleEdge = -1;
        r.nCycleEdges = 0;

        setAll(r.comp, g.nV, -1);
        setAll(r.parent, g.nV, -1);
        setAll(r.parentEdge, g.nV, -1);
        setAll(treeEdge, g.nE, false);
        setAll(checked, g.nE, false);

        while (r.n < g.nV)
        {
            int start = src;

            if (r.nComp > 0 || r.comp[src] >= 0)
            {
                int cand[MAXV];
                int nc = 0;

                for (int v = 0; v < g.nV; v++)
                {
                    if (r.comp[v] < 0)
                    {
                        cand[nc] = v;
                        nc++;
                    }
                }

                start = cand[0];
                dfsPanel(g, tr, s, r);

                if (interactive)
                {
                    start = ask(tr, ASK_VERTEX, cand, nullptr, nc, cand[0], "The stack is empty but districts are left. Pick ANY unvisited district to start component %d.", r.nComp + 1);
                }
            }

            r.nComp++;
            r.comp[start] = r.nComp - 1;
            r.order[r.n] = start;
            r.n++;
            s.a[s.n] = start;
            s.n++;
            markV(tr, start, ST_CURRENT);
            setTag(tr, start, "c%d", r.nComp);
            dfsPanel(g, tr, s, r);
            snap(tr, "Start component %d at %c: push it on the stack.", r.nComp, g.v[start].label);

            while (s.n > 0)
            {
                int u = s.a[s.n - 1];
                markV(tr, u, ST_CURRENT);

                for (int i = 0; i < g.deg[u]; i++)
                {
                    int eid = g.adj[u][i];
                    int w = other(g, eid, u);

                    if (r.comp[w] >= 0 && !treeEdge[eid] && !checked[eid])
                    {
                        checked[eid] = true;
                        r.nCycleEdges++;

                        if (!r.hasCycle)
                        {
                            r.hasCycle = true;
                            r.cycleEdge = eid;
                        }

                        markE(tr, eid, ST_REJECTED);
                        dfsPanel(g, tr, s, r);
                        snap(tr, "Street %c-%c leads to %c, which is already visited and is not %c's parent: this street CLOSES A CYCLE.", g.v[u].label, g.v[w].label, g.v[w].label, g.v[u].label);
                    }
                }

                int cand[MAXV];
                int nc = 0;

                for (int i = 0; i < g.deg[u]; i++)
                {
                    int v = other(g, g.adj[u][i], u);

                    if (r.comp[v] < 0 && !inList(v, cand, nc))
                    {
                        cand[nc] = v;
                        nc++;
                    }
                }

                if (nc == 0)
                {
                    s.n--;
                    markV(tr, u, ST_VISITED);
                    dfsPanel(g, tr, s, r);
                    snap(tr, "%c has no unvisited neighbour: pop it from the stack (backtrack).", g.v[u].label);
                    continue;
                }

                int v = cand[0];

                if (interactive)
                {
                    dfsPanel(g, tr, s, r);
                    v = ask(tr, ASK_VERTEX, cand, nullptr, nc, cand[0], "DFS is at %c. Which unvisited neighbour does it go deeper into?", g.v[u].label);
                }

                int eid = findEdge(g, u, v);
                treeEdge[eid] = true;
                r.parent[v] = u;
                r.parentEdge[v] = eid;
                r.comp[v] = r.nComp - 1;
                r.order[r.n] = v;
                r.n++;
                s.a[s.n] = v;
                s.n++;
                markE(tr, eid, ST_VISITED);
                markV(tr, u, ST_FRONTIER);
                markV(tr, v, ST_CURRENT);
                setTag(tr, v, "c%d", r.nComp);
                dfsPanel(g, tr, s, r);
                snap(tr, "Go deeper from %c to %c and push %c on the stack.", g.v[u].label, g.v[v].label, g.v[v].label);
            }
        }

        dfsPanel(g, tr, s, r);
        snap(tr, "DFS finished: %d connected component(s); %s.", r.nComp, r.hasCycle ? "the city HAS a cycle" : "no cycle (a forest)");
    }

    bool dijkstra(const Graph& g, int src, PathResult& r, Trace* tr, bool interactive)
    {
        MinHeap h;
        h.n = 0;
        bool settled[MAXV];
        r.nSettled = 0;
        r.ok = true;
        r.negCycle = false;
        r.negEdge = -1;
        r.passes = 0;

        setAll(r.dist, g.nV, INF);
        setAll(r.parent, g.nV, -1);
        setAll(r.parentEdge, g.nV, -1);
        setAll(settled, g.nV, false);

        if (hasNegativeWeight(g))
        {
            r.ok = false;
            panelClear(tr);
            panelAdd(tr, 'r', "REJECTED: negative street cost found.");
            panelAdd(tr, 'n', "Use Bellman-Ford for negative weights.");
            snap(tr, "Dijkstra refuses this map: a street has a NEGATIVE cost, so a settled distance could still change later.");
            return false;
        }

        r.dist[src] = 0;
        heapPush(h, 0, src);
        markV(tr, src, ST_FRONTIER);

        for (int v = 0; v < g.nV; v++)
        {
            setTag(tr, v, v == src ? "d=0" : "d=inf");
        }

        dijkstraPanel(g, tr, h, r, settled);
        snap(tr, "Start: dist[%c] = 0, every other district = infinity. (%c,0) goes into the heap.", g.v[src].label, g.v[src].label);

        while (true)
        {
            while (h.n > 0 && (settled[h.val[0]] || h.key[0] != r.dist[h.val[0]]))
            {
                heapPop(h);
            }

            if (h.n == 0)
            {
                break;
            }

            int def = h.val[0];
            int u = def;

            if (interactive)
            {
                int cand[MAXV];
                int nc = tiedVertices(g, r.dist, settled, def, cand);
                dijkstraPanel(g, tr, h, r, settled);
                u = ask(tr, ASK_VERTEX, cand, nullptr, nc, def, "Which UNSETTLED district has the smallest tentative distance?");
            }

            if (u == h.val[0])
            {
                heapPop(h);
            }

            settled[u] = true;
            r.settleOrder[r.nSettled] = u;
            r.nSettled++;
            markV(tr, u, ST_CURRENT);
            dijkstraPanel(g, tr, h, r, settled);
            snap(tr, "Settle %c: its distance %d is now final. Next, relax every street leaving %c.", g.v[u].label, r.dist[u], g.v[u].label);

            for (int i = 0; i < g.deg[u]; i++)
            {
                int eid = g.adj[u][i];
                int v = other(g, eid, u);

                if (settled[v])
                {
                    continue;
                }

                markE(tr, eid, ST_CURRENT);
                int nd = r.dist[u] + g.e[eid].weight;

                if (nd < r.dist[v])
                {
                    int old = r.dist[v];

                    if (r.parentEdge[v] >= 0)
                    {
                        markE(tr, r.parentEdge[v], ST_UNSEEN);
                    }

                    r.dist[v] = nd;
                    r.parent[v] = u;
                    r.parentEdge[v] = eid;
                    heapPush(h, nd, v);
                    markV(tr, v, ST_FRONTIER);
                    setTag(tr, v, "d=%d", nd);
                    dijkstraPanel(g, tr, h, r, settled);

                    if (old == INF)
                    {
                        snap(tr, "Relax %c-%c: %d + %d = %d < infinity, so dist[%c] = %d (via %c).", g.v[u].label, g.v[v].label, r.dist[u], g.e[eid].weight, nd, g.v[v].label, nd, g.v[u].label);
                    }
                    else
                    {
                        snap(tr, "Relax %c-%c: %d + %d = %d < %d, so dist[%c] improves to %d (via %c).", g.v[u].label, g.v[v].label, r.dist[u], g.e[eid].weight, nd, old, g.v[v].label, nd, g.v[u].label);
                    }

                    markE(tr, eid, ST_VISITED);
                }
                else
                {
                    dijkstraPanel(g, tr, h, r, settled);
                    snap(tr, "Relax %c-%c: %d + %d = %d is not better than %d. No change.", g.v[u].label, g.v[v].label, r.dist[u], g.e[eid].weight, nd, r.dist[v]);
                    markE(tr, eid, ST_UNSEEN);
                }
            }

            markV(tr, u, ST_VISITED);
        }

        dijkstraPanel(g, tr, h, r, settled);
        snap(tr, "Heap empty: Dijkstra is done. Every reachable district has its shortest distance.");
        return true;
    }

    void bellmanFord(const Graph& g, int src, PathResult& r, Trace* tr, bool interactive)
    {
        r.ok = true;
        r.negCycle = false;
        r.negEdge = -1;
        r.nSettled = 0;
        r.passes = 0;

        for (int i = 0; i < g.nV; i++)
        {
            r.dist[i] = INF;
            r.parent[i] = -1;
            r.parentEdge[i] = -1;
            setTag(tr, i, "d=inf");
        }

        r.dist[src] = 0;
        setTag(tr, src, "d=0");
        markV(tr, src, ST_FRONTIER);
        bfPanel(g, tr, r, 1, -1, "");
        snap(tr, "Start: dist[%c] = 0, others infinity. Each pass relaxes EVERY street in order #0, #1, ... Weights stay exactly as given (negatives too).", g.v[src].label);

        for (int pass = 1; pass <= g.nV - 1; pass++)
        {
            bool changed = false;
            bool detail = (pass == 1);
            char relaxedList[96];
            relaxedList[0] = '\0';
            r.passes = pass;

            for (int i = 0; i < g.nE; i++)
            {
                for (int dir = 0; dir < (g.e[i].directed ? 1 : 2); dir++)
                {
                    int u = (dir == 0) ? g.e[i].from : g.e[i].to;
                    int v = (dir == 0) ? g.e[i].to : g.e[i].from;
                    int w = g.e[i].weight;

                    if (detail)
                    {
                        markE(tr, i, ST_CURRENT);
                    }

                    if (r.dist[u] == INF)
                    {
                        if (detail)
                        {
                            bfPanel(g, tr, r, pass, i, "skip");
                            snap(tr, "Pass %d, street #%d: %c is not reached yet (infinity), so nothing can be relaxed.", pass, i, g.v[u].label);
                            markE(tr, i, ST_UNSEEN);
                        }

                        continue;
                    }

                    bool can = r.dist[u] + w < r.dist[v];

                    if (interactive && detail)
                    {
                        bfPanel(g, tr, r, pass, i, "?");
                        askOne(tr, ASK_YESNO, can ? 1 : 0, "Street %c->%c costs %d. Is dist[%c] + %d smaller than dist[%c]? (Y/N)", g.v[u].label, g.v[v].label, w, g.v[u].label, w, g.v[v].label);
                    }

                    if (can)
                    {
                        int old = r.dist[v];
                        r.dist[v] = r.dist[u] + w;
                        r.parent[v] = u;
                        r.parentEdge[v] = i;
                        changed = true;
                        markV(tr, v, ST_FRONTIER);
                        setTag(tr, v, "d=%d", r.dist[v]);
                        addEdgeId(relaxedList, i);

                        if (detail)
                        {
                            bfPanel(g, tr, r, pass, i, "relaxed");

                            if (old == INF)
                            {
                                snap(tr, "Pass %d, street #%d %c->%c: %d + (%d) = %d < infinity. dist[%c] = %d.", pass, i, g.v[u].label, g.v[v].label, r.dist[u], w, r.dist[v], g.v[v].label, r.dist[v]);
                            }
                            else
                            {
                                snap(tr, "Pass %d, street #%d %c->%c: %d + (%d) = %d < %d. dist[%c] = %d.", pass, i, g.v[u].label, g.v[v].label, r.dist[u], w, r.dist[v], old, g.v[v].label, r.dist[v]);
                            }
                        }

                        markE(tr, i, ST_VISITED);
                    }
                    else if (detail)
                    {
                        bfPanel(g, tr, r, pass, i, "no change");
                        snap(tr, "Pass %d, street #%d %c->%c: %d + (%d) = %d is not smaller than %d.", pass, i, g.v[u].label, g.v[v].label, r.dist[u], w, r.dist[u] + w, r.dist[v]);
                        markE(tr, i, (r.parentEdge[v] == i) ? ST_VISITED : ST_UNSEEN);
                    }
                }
            }

            if (!changed)
            {
                bfPanel(g, tr, r, pass, -1, "");
                snap(tr, "Pass %d changed nothing, so later passes cannot change anything either: stop early.", pass);
                break;
            }

            if (!detail)
            {
                bfPanel(g, tr, r, pass, -1, "");
                snap(tr, "Pass %d: all streets relaxed again. Streets that lowered a distance: %s", pass, relaxedList);
            }
        }

        for (int i = 0; i < g.nE; i++)
        {
            for (int dir = 0; dir < (g.e[i].directed ? 1 : 2); dir++)
            {
                int u = (dir == 0) ? g.e[i].from : g.e[i].to;
                int v = (dir == 0) ? g.e[i].to : g.e[i].from;

                if (r.dist[u] != INF && r.dist[u] + g.e[i].weight < r.dist[v])
                {
                    if (!r.negCycle)
                    {
                        r.negEdge = i;
                        r.parent[v] = u;
                        r.parentEdge[v] = i;
                    }

                    r.negCycle = true;
                    markE(tr, i, ST_REJECTED);
                    markV(tr, v, ST_REJECTED);
                }
            }
        }

        bfPanel(g, tr, r, g.nV, r.negEdge, r.negCycle ? "STILL improves!" : "");

        if (r.negCycle)
        {
            char nm[8];
            edgeName(g, r.negEdge, nm);
            snap(tr, "Extra check pass: street %s can STILL lower a distance after V-1 passes. A negative cycle is reachable from %c: no shortest paths exist.", nm, g.v[src].label);
        }
        else
        {
            for (int v = 0; v < g.nV; v++)
            {
                if (r.dist[v] != INF)
                {
                    markV(tr, v, ST_VISITED);
                }
            }

            snap(tr, "Extra check pass: no street can lower any distance. No negative cycle is reachable from %c; all distances are final.", g.v[src].label);
        }
    }

    void kruskal(const Graph& g, MSTResult& r, Trace* tr, bool interactive)
    {
        int ids[MAXE];
        char status[MAXE];
        UnionFind uf;
        ufInit(uf, g.nV);
        sortEdgesByWeight(g, ids);
        r.n = 0;
        r.total = 0;

        for (int i = 0; i < g.nE; i++)
        {
            status[i] = ' ';
        }

        for (int v = 0; v < g.nV; v++)
        {
            setTag(tr, v, "{%c}", g.v[v].label);
        }

        kruskalPanel(g, tr, ids, status, -1, uf, r);
        snap(tr, "Every district starts as its own group. Streets are sorted by cost (ties: smaller id first).");

        for (int k = 0; k < g.nE; k++)
        {
            int e = ids[k];

            if (r.n == g.nV - 1)
            {
                for (int j = k; j < g.nE; j++)
                {
                    status[ids[j]] = 'S';
                }

                kruskalPanel(g, tr, ids, status, -1, uf, r);
                snap(tr, "The tree already has V-1 = %d streets, so the rest are not needed.", g.nV - 1);
                break;
            }

            int u = g.e[e].from;
            int v = g.e[e].to;
            bool join = ufFind(uf, u) != ufFind(uf, v);
            markE(tr, e, ST_CURRENT);

            if (interactive)
            {
                kruskalPanel(g, tr, ids, status, k, uf, r);
                askOne(tr, ASK_YESNO, join ? 1 : 0, "Next cheapest: street #%d %c-%c (cost %d). ACCEPT it? Y = joins two groups, N = closes a cycle", e, g.v[u].label, g.v[v].label, g.e[e].weight);
            }

            if (join)
            {
                ufUnite(uf, u, v);
                status[e] = 'A';
                r.edges[r.n] = e;
                r.n++;
                r.total += g.e[e].weight;
                markE(tr, e, ST_ACCEPTED);
                markV(tr, u, ST_VISITED);
                markV(tr, v, ST_VISITED);

                for (int x = 0; x < g.nV; x++)
                {
                    setTag(tr, x, "{%c}", g.v[ufFind(uf, x)].label);
                }

                kruskalPanel(g, tr, ids, status, k, uf, r);
                snap(tr, "Accept #%d %c-%c: find(%c) and find(%c) were different groups, so union them. Total cost %d.", e, g.v[u].label, g.v[v].label, g.v[u].label, g.v[v].label, r.total);
            }
            else
            {
                status[e] = 'R';
                markE(tr, e, ST_REJECTED);
                kruskalPanel(g, tr, ids, status, k, uf, r);
                snap(tr, "Reject #%d %c-%c: %c and %c already have the same root, this street would close a cycle.", e, g.v[u].label, g.v[v].label, g.v[u].label, g.v[v].label);
            }
        }

        r.spanning = (r.n == g.nV - 1);

        for (int v = 0; v < g.nV; v++)
        {
            markV(tr, v, ST_ACCEPTED);
        }

        kruskalPanel(g, tr, ids, status, -1, uf, r);

        if (r.spanning)
        {
            snap(tr, "Kruskal done: %d streets, total cost %d. This is a minimum spanning tree.", r.n, r.total);
        }
        else
        {
            snap(tr, "The city is disconnected: Kruskal gives a minimum spanning FOREST (%d streets, cost %d).", r.n, r.total);
        }
    }

    void primAddVertex(const Graph& g, int v, bool* inTree, MinHeap& h)
    {
        inTree[v] = true;

        for (int i = 0; i < g.deg[v]; i++)
        {
            int e = g.adj[v][i];

            if (!inTree[other(g, e, v)])
            {
                heapPush(h, g.e[e].weight, e);
            }
        }
    }

    void prim(const Graph& g, int start, MSTResult& r, Trace* tr, bool interactive)
    {
        bool inTree[MAXV];
        MinHeap h;
        h.n = 0;
        r.n = 0;
        r.total = 0;

        setAll(inTree, g.nV, false);

        primAddVertex(g, start, inTree, h);
        markV(tr, start, ST_ACCEPTED);
        primPanel(g, tr, inTree, h, r);
        snap(tr, "Start at %c: it is powered. All its streets go into the heap as candidates.", g.v[start].label);
        int powered = 1;

        while (powered < g.nV)
        {
            while (h.n > 0 && inTree[g.e[h.val[0]].from] && inTree[g.e[h.val[0]].to])
            {
                heapPop(h);
            }

            if (h.n == 0)
            {
                int s = -1;

                for (int v = 0; v < g.nV && s < 0; v++)
                {
                    if (!inTree[v])
                    {
                        s = v;
                    }
                }

                primAddVertex(g, s, inTree, h);
                powered++;
                markV(tr, s, ST_ACCEPTED);
                primPanel(g, tr, inTree, h, r);
                snap(tr, "No crossing street left: the city is disconnected. Start a new tree at %c (spanning forest).", g.v[s].label);
                continue;
            }

            int def = h.val[0];
            int e = def;

            if (interactive)
            {
                int cand[MAXE];
                int nc = tiedCrossing(g, inTree, g.e[def].weight, cand);
                markCrossing(g, tr, inTree);
                primPanel(g, tr, inTree, h, r);
                e = ask(tr, ASK_EDGE, cand, nullptr, nc, def, "Type the number (#) of the CHEAPEST street that leaves the powered area.");
                clearFrontierEdges(g, tr);
            }

            int v = inTree[g.e[e].from] ? g.e[e].to : g.e[e].from;
            r.edges[r.n] = e;
            r.n++;
            r.total += g.e[e].weight;
            primAddVertex(g, v, inTree, h);
            powered++;
            markE(tr, e, ST_ACCEPTED);
            markV(tr, v, ST_ACCEPTED);
            primPanel(g, tr, inTree, h, r);
            snap(tr, "Take street #%d (cost %d): it powers %c. Its streets to unpowered districts go into the heap. Total %d.", e, g.e[e].weight, g.v[v].label, r.total);
        }

        r.spanning = (r.n == g.nV - 1);
        primPanel(g, tr, inTree, h, r);
        snap(tr, "Prim done: %d streets, total cost %d.", r.n, r.total);
    }

    void kahn(const Graph& g, TopoResult& r, Trace* tr, bool interactive)
    {
        int indeg[MAXV];
        bool done[MAXV];
        int ready[MAXV];
        int nr = 0;
        r.n = 0;

        setAll(indeg, g.nV, 0);
        setAll(done, g.nV, false);

        for (int i = 0; i < g.nE; i++)
        {
            indeg[g.e[i].to]++;
        }

        for (int v = 0; v < g.nV; v++)
        {
            setTag(tr, v, "in%d", indeg[v]);

            if (indeg[v] == 0)
            {
                ready[nr] = v;
                nr++;
                markV(tr, v, ST_FRONTIER);
            }
        }

        kahnPanel(g, tr, indeg, done, ready, nr, r);
        snap(tr, "Count arrows coming INTO each task (in-degree). Tasks with in-degree 0 have no unfinished prerequisite: they are ready.");

        while (nr > 0)
        {
            int u = ready[0];

            if (interactive)
            {
                kahnPanel(g, tr, indeg, done, ready, nr, r);
                u = ask(tr, ASK_VERTEX, ready, nullptr, nr, ready[0], "Pick ANY task that is ready (in-degree 0) to do next.");
            }

            int pos = 0;

            while (ready[pos] != u)
            {
                pos++;
            }

            for (int i = pos; i < nr - 1; i++)
            {
                ready[i] = ready[i + 1];
            }

            nr--;
            done[u] = true;
            r.order[r.n] = u;
            r.n++;
            markV(tr, u, ST_CURRENT);
            char freed[32];
            freed[0] = '\0';

            for (int i = 0; i < g.deg[u]; i++)
            {
                int e = g.adj[u][i];
                int v = g.e[e].to;
                indeg[v]--;
                setTag(tr, v, "in%d", indeg[v]);
                markE(tr, e, ST_VISITED);

                if (indeg[v] == 0)
                {
                    ready[nr] = v;
                    nr++;
                    markV(tr, v, ST_FRONTIER);
                    addLabel(g, freed, v);
                }
            }

            kahnPanel(g, tr, indeg, done, ready, nr, r);

            if (freed[0] != '\0')
            {
                snap(tr, "Do %c (position %d). Remove its arrows: in-degrees drop, and %snow become ready.", g.v[u].label, r.n, freed);
            }
            else
            {
                snap(tr, "Do %c (position %d). Remove its arrows; no new task becomes ready.", g.v[u].label, r.n);
            }

            markV(tr, u, ST_ACCEPTED);
        }

        for (int v = 0; v < g.nV; v++)
        {
            r.indeg[v] = indeg[v];
        }

        r.isDAG = (r.n == g.nV);
        kahnPanel(g, tr, indeg, done, ready, nr, r);

        if (r.isDAG)
        {
            snap(tr, "All %d tasks are ordered: a valid topological order exists.", g.nV);
        }
        else
        {
            markStuck(g, tr, done);
            snap(tr, "STUCK: no ready task left, but %d task(s) remain. They wait on each other in a DIRECTED CYCLE: no order is possible.", g.nV - r.n);
        }
    }

    void bipartite(const Graph& g, BipartiteResult& r, Trace* tr, bool askColours, bool askConflict)
    {
        IntQueue q;
        qInit(q);
        r.ok = true;
        r.conflictEdge = -1;

        setAll(r.color, g.nV, 0);

        for (int s = 0; s < g.nV && r.ok; s++)
        {
            if (r.color[s] != 0)
            {
                continue;
            }

            r.color[s] = 1;
            qPush(q, s);
            markV(tr, s, ST_FRONTIER);
            setTag(tr, s, "crew1");
            bipPanel(g, tr, q, r);
            snap(tr, "Start BFS at %c and put it in crew 1. Neighbours must always be in the OTHER crew.", g.v[s].label);

            while (!qEmpty(q) && r.ok)
            {
                int u = qPop(q);
                markV(tr, u, ST_CURRENT);
                bipPanel(g, tr, q, r);
                snap(tr, "Take %c (crew %d) from the queue and look at its neighbours.", g.v[u].label, r.color[u]);

                for (int i = 0; i < g.deg[u] && r.ok; i++)
                {
                    int e = g.adj[u][i];
                    int v = other(g, e, u);

                    if (r.color[v] == 0)
                    {
                        int want = 3 - r.color[u];

                        if (askColours)
                        {
                            markE(tr, e, ST_CURRENT);
                            bipPanel(g, tr, q, r);
                            askOne(tr, ASK_NUMBER, want, "%c is in crew %d and knows %c. Which crew must %c join? (1 or 2)", g.v[u].label, r.color[u], g.v[v].label, g.v[v].label);
                        }

                        r.color[v] = want;
                        qPush(q, v);
                        markE(tr, e, ST_VISITED);
                        markV(tr, v, ST_FRONTIER);
                        setTag(tr, v, "crew%d", want);
                        bipPanel(g, tr, q, r);
                        snap(tr, "%c joins crew %d (opposite of %c) and enters the queue.", g.v[v].label, want, g.v[u].label);
                    }
                    else if (r.color[v] == r.color[u])
                    {
                        r.ok = false;
                        r.conflictEdge = e;

                        if (askConflict)
                        {
                            r.conflictEdge = -1;
                            bipPanel(g, tr, q, r);
                            r.conflictEdge = e;
                            snap(tr, "CONFLICT while looking at %c's neighbours: two members of the SAME crew know each other. The graph is NOT bipartite.", g.v[u].label);
                        }
                        else
                        {
                            markE(tr, e, ST_REJECTED);
                            markV(tr, u, ST_REJECTED);
                            markV(tr, v, ST_REJECTED);
                            bipPanel(g, tr, q, r);
                            snap(tr, "CONFLICT: %c and %c know each other but are BOTH in crew %d. The graph has an odd cycle: it is NOT bipartite.", g.v[u].label, g.v[v].label, r.color[u]);
                        }
                    }
                }

                if (r.ok)
                {
                    markV(tr, u, ST_VISITED);
                }
            }
        }

        if (!r.ok && askConflict)
        {
            int cand[MAXE];
            int nc = 0;

            for (int i = 0; i < g.nE; i++)
            {
                int a = r.color[g.e[i].from];

                if (a != 0 && a == r.color[g.e[i].to])
                {
                    cand[nc] = i;
                    nc++;
                }
            }

            int saved = r.conflictEdge;
            r.conflictEdge = -1;
            bipPanel(g, tr, q, r);
            r.conflictEdge = ask(tr, ASK_EDGE, cand, nullptr, nc, saved, "Look at the crews. Type the number (#) of a street that joins two members of the SAME crew.");
            markE(tr, r.conflictEdge, ST_REJECTED);
            markV(tr, g.e[r.conflictEdge].from, ST_REJECTED);
            markV(tr, g.e[r.conflictEdge].to, ST_REJECTED);
            bipPanel(g, tr, q, r);
            snap(tr, "Correct: this street is the proof. Two-colouring is impossible, so the crew cannot be split into two teams.");
        }
        else
        {
            bipPanel(g, tr, q, r);

            if (r.ok)
            {
                snap(tr, "Every street joins crew 1 and crew 2: the graph IS bipartite.");
            }
        }
    }

    void cutDfs(const Graph& g, int u, int parentEdge, int& timer, CutResult& r, Trace* tr, bool reveal)
    {
        timer++;
        r.disc[u] = timer;
        r.low[u] = timer;
        int children = 0;
        markV(tr, u, ST_CURRENT);
        setTag(tr, u, "%d/%d", r.disc[u], r.low[u]);
        cutPanel(g, tr, r, reveal);
        snap(tr, "Visit %c: disc[%c] = low[%c] = %d.", g.v[u].label, g.v[u].label, g.v[u].label, timer);

        for (int i = 0; i < g.deg[u]; i++)
        {
            int e = g.adj[u][i];
            int v = other(g, e, u);

            if (e == parentEdge)
            {
                continue;
            }

            if (r.disc[v] == 0)
            {
                children++;
                r.parent[v] = u;
                markE(tr, e, ST_VISITED);
                markV(tr, u, ST_FRONTIER);
                cutDfs(g, v, e, timer, r, tr, reveal);

                r.low[u] = r.low[v] < r.low[u] ? r.low[v] : r.low[u];

                markV(tr, u, ST_CURRENT);
                setTag(tr, u, "%d/%d", r.disc[u], r.low[u]);

                if (r.low[v] > r.disc[u])
                {
                    r.isBridge[e] = true;
                    r.nBridge++;
                }

                if (r.parent[u] >= 0 && r.low[v] >= r.disc[u] && !r.isAP[u])
                {
                    r.isAP[u] = true;
                    r.nAP++;
                }

                cutPanel(g, tr, r, reveal);

                if (reveal && r.isBridge[e])
                {
                    markE(tr, e, ST_ACCEPTED);
                    snap(tr, "Back at %c from %c: low[%c] = %d > disc[%c] = %d, so %c-%c is a BRIDGE.", g.v[u].label, g.v[v].label, g.v[v].label, r.low[v], g.v[u].label, r.disc[u], g.v[u].label, g.v[v].label);
                }
                else
                {
                    snap(tr, "Back at %c from %c: low[%c] = %d, so low[%c] = min(low[%c], low[%c]) = %d.", g.v[u].label, g.v[v].label, g.v[v].label, r.low[v], g.v[u].label, g.v[u].label, g.v[v].label, r.low[u]);
                }
            }
            else if (r.disc[v] < r.disc[u])
            {
                r.low[u] = r.disc[v] < r.low[u] ? r.disc[v] : r.low[u];
                setTag(tr, u, "%d/%d", r.disc[u], r.low[u]);
                markE(tr, e, ST_FRONTIER);
                cutPanel(g, tr, r, reveal);
                snap(tr, "Back edge %c-%c to an ancestor: low[%c] = min(low[%c], disc[%c] = %d) = %d.", g.v[u].label, g.v[v].label, g.v[u].label, g.v[u].label, g.v[v].label, r.disc[v], r.low[u]);
            }
        }

        if (r.parent[u] < 0 && children >= 2)
        {
            r.isAP[u] = true;
            r.nAP++;
        }

        markV(tr, u, ST_VISITED);
    }

    void bridgesAndAPs(const Graph& g, CutResult& r, Trace* tr, bool reveal)
    {
        int timer = 0;
        r.nAP = 0;
        r.nBridge = 0;

        setAll(r.isAP, g.nV, false);
        setAll(r.disc, g.nV, 0);
        setAll(r.low, g.nV, 0);
        setAll(r.parent, g.nV, -1);
        setAll(r.isBridge, g.nE, false);

        cutPanel(g, tr, r, reveal);
        snap(tr, "DFS will give every district a discovery time (disc) and a low-link value (low). Tag on the map = disc/low.");

        for (int v = 0; v < g.nV; v++)
        {
            if (r.disc[v] == 0)
            {
                cutDfs(g, v, -1, timer, r, tr, reveal);
            }
        }

        cutPanel(g, tr, r, reveal);
        snap(tr, "DFS finished. Every disc and low value is known. Use the rules in the panel to find the weak points.");
    }

    bool residualBfs(const Graph& g, int s, int t, const FlowResult& r, const int inc[][MAXE], const int* nInc, int* prev, int* viaEdge, bool* viaBack, bool* seen)
    {
        IntQueue q;
        qInit(q);

        setAll(seen, g.nV, false);
        setAll(prev, g.nV, -1);

        seen[s] = true;
        qPush(q, s);

        while (!qEmpty(q))
        {
            int u = qPop(q);

            for (int i = 0; i < nInc[u]; i++)
            {
                int e = inc[u][i];
                int v;
                int res;
                bool back;

                if (g.e[e].from == u)
                {
                    v = g.e[e].to;
                    res = g.e[e].capacity - r.flow[e];
                    back = false;
                }
                else
                {
                    v = g.e[e].from;
                    res = r.flow[e];
                    back = true;
                }

                if (res > 0 && !seen[v])
                {
                    seen[v] = true;
                    prev[v] = u;
                    viaEdge[v] = e;
                    viaBack[v] = back;
                    qPush(q, v);
                }
            }
        }

        return seen[t];
    }

    void edmondsKarp(const Graph& g, int s, int t, FlowResult& r, Trace* tr, bool interactive)
    {
        int inc[MAXV][MAXE];
        int nInc[MAXV];
        int prev[MAXV];
        int viaEdge[MAXV];
        bool viaBack[MAXV];
        bool seen[MAXV];
        r.maxFlow = 0;
        r.nAug = 0;
        r.cutCap = 0;

        setAll(nInc, g.nV, 0);

        for (int i = 0; i < g.nE; i++)
        {
            r.flow[i] = 0;
            inc[g.e[i].from][nInc[g.e[i].from]] = i;
            nInc[g.e[i].from]++;
            inc[g.e[i].to][nInc[g.e[i].to]] = i;
            nInc[g.e[i].to]++;
        }

        syncFlow(tr, g, r);
        markV(tr, s, ST_CURRENT);
        markV(tr, t, ST_CURRENT);
        setTag(tr, s, "SRC");
        setTag(tr, t, "SINK");
        flowPanel(g, tr, r, "-", 0);
        snap(tr, "All flows start at 0. Labels on streets show flow/capacity. Goal: push as many getaway cars from %c to %c as possible.", g.v[s].label, g.v[t].label);

        while (residualBfs(g, s, t, r, inc, nInc, prev, viaEdge, viaBack, seen))
        {
            int path[MAXV];
            int n = 0;
            int x = t;
            int b = INF;

            while (x != s)
            {
                path[n] = x;
                n++;
                int e = viaEdge[x];
                int res = viaBack[x] ? r.flow[e] : g.e[e].capacity - r.flow[e];
                b = res < b ? res : b;
                x = prev[x];
            }

            path[n] = s;
            n++;
            char pt[64];
            bool usesBack = pathText(g, path, n, viaBack, pt);
            markAugPath(g, tr, seen, path, n, viaEdge);
            r.nAug++;
            flowPanel(g, tr, r, pt, 0);
            snap(tr, "Augmenting path %d found by BFS (fewest streets): %s%s", r.nAug, pt, usesBack ? "  (it uses a REVERSE residual edge to undo flow)" : "");

            if (interactive)
            {
                askOne(tr, ASK_NUMBER, b, "What is the BOTTLENECK of this path? (smallest residual capacity on it)");
            }

            x = t;

            while (x != s)
            {
                int e = viaEdge[x];

                if (viaBack[x])
                {
                    r.flow[e] -= b;
                }
                else
                {
                    r.flow[e] += b;
                }

                x = prev[x];
            }

            r.maxFlow += b;
            markFlowEdges(g, tr, r);
            flowPanel(g, tr, r, pt, b);
            snap(tr, "Push %d unit(s) along the path. Total flow = %d. Full streets (flow = capacity) are marked xxx.", b, r.maxFlow);
        }

        for (int v = 0; v < g.nV; v++)
        {
            r.sourceSide[v] = seen[v];
            markV(tr, v, seen[v] ? ST_VISITED : ST_UNSEEN);
            setTag(tr, v, seen[v] ? "S" : "T");
        }

        flowPanel(g, tr, r, "none left", 0);
        snap(tr, "BFS cannot reach %c any more: no augmenting path is left. Districts BFS still reaches form side S.", g.v[t].label);

        if (interactive)
        {
            askOne(tr, ASK_NUMBER, r.maxFlow, "No augmenting path is left. What is the MAXIMUM FLOW value?");
        }

        for (int i = 0; i < g.nE; i++)
        {
            if (r.sourceSide[g.e[i].from] && !r.sourceSide[g.e[i].to])
            {
                r.cutCap += g.e[i].capacity;
                markE(tr, i, ST_ACCEPTED);
            }
            else
            {
                markE(tr, i, ST_UNSEEN);
            }
        }

        flowPanel(g, tr, r, "none left", 0);
        panelAdd(tr, 'G', "Min cut (S -> T streets) capacity: %d", r.cutCap);
        snap(tr, "Minimum cut = streets from S to T (marked ===). Their capacity %d equals the max flow %d (max-flow = min-cut).", r.cutCap, r.maxFlow);
    }
}

#include "Validator.h"
