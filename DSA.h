#pragma once

#include <iostream>
#include <cstdlib>

namespace GraphModel
{
    const int MAXV = 12;
    const int MAXE = 24;
    const int INF = 1000000000;

    struct Vertex
    {
        int id;
        char label;
        char name[12];
        int x;
        int y;
    };

    struct Edge
    {
        int id;
        int from;
        int to;
        int weight;
        int capacity;
        bool directed;
    };

    struct Graph
    {
        int nV;
        int nE;
        bool directed;
        Vertex v[MAXV];
        Edge e[MAXE];
        int adj[MAXV][MAXE];
        int deg[MAXV];
    };

    void initGraph(Graph& g, bool directed)
    {
        g.nV = 0;
        g.nE = 0;
        g.directed = directed;

        for (int i = 0; i < MAXV; i++)
        {
            g.deg[i] = 0;
        }
    }

    int addVertex(Graph& g, const char* name, int x, int y)
    {
        int id = g.nV;
        g.v[id].id = id;
        g.v[id].label = (char)('A' + id);
        bool ended = false;

        for (int i = 0; i < 12; i++)
        {
            ended = ended || i == 11 || name[i] == '\0';
            g.v[id].name[i] = ended ? '\0' : name[i];
        }
        g.v[id].x = x;
        g.v[id].y = y;
        g.nV++;
        return id;
    }

    int other(const Graph& g, int eid, int u)
    {
        if (g.e[eid].from == u)
        {
            return g.e[eid].to;
        }

        return g.e[eid].from;
    }

    void insertSorted(Graph& g, int u, int eid)
    {
        int nb = other(g, eid, u);
        int pos = g.deg[u];

        while (pos > 0 && other(g, g.adj[u][pos - 1], u) > nb)
        {
            g.adj[u][pos] = g.adj[u][pos - 1];
            pos--;
        }

        g.adj[u][pos] = eid;
        g.deg[u]++;
    }

    int addEdge(Graph& g, int from, int to, int weight, int capacity)
    {
        int id = g.nE;
        g.e[id].id = id;
        g.e[id].from = from;
        g.e[id].to = to;
        g.e[id].weight = weight;
        g.e[id].capacity = capacity;
        g.e[id].directed = g.directed;
        g.nE++;

        insertSorted(g, from, id);

        if (!g.directed)
        {
            insertSorted(g, to, id);
        }

        return id;
    }

    int findEdge(const Graph& g, int u, int v)
    {
        for (int i = 0; i < g.deg[u]; i++)
        {
            int eid = g.adj[u][i];

            if (other(g, eid, u) == v)
            {
                return eid;
            }
        }

        return -1;
    }

    void copyGraph(const Graph& src, Graph& dst)
    {
        initGraph(dst, src.directed);

        for (int i = 0; i < src.nV; i++)
        {
            addVertex(dst, src.v[i].name, src.v[i].x, src.v[i].y);
        }

        for (int i = 0; i < src.nE; i++)
        {
            addEdge(dst, src.e[i].from, src.e[i].to, src.e[i].weight, src.e[i].capacity);
        }
    }

    bool hasNegativeWeight(const Graph& g)
    {
        for (int i = 0; i < g.nE; i++)
        {
            if (g.e[i].weight < 0)
            {
                return true;
            }
        }

        return false;
    }
}

namespace DSA
{
    using namespace std;
    using namespace GraphModel;

    int minOf(int a, int b)
    {
        return a < b ? a : b;
    }

    int bfs(const Graph& g, int src, int order[], int dist[])
    {
        bool visited[MAXV] = {false};
        int queue[MAXV];
        int head = 0;
        int tail = 0;
        int n = 0;

        for (int i = 0; i < g.nV; i++)
        {
            dist[i] = INF;
        }

        visited[src] = true;
        dist[src] = 0;
        queue[tail++] = src;

        while (head < tail)
        {
            int u = queue[head++];
            order[n++] = u;

            for (int i = 0; i < g.deg[u]; i++)
            {
                int v = other(g, g.adj[u][i], u);

                if (!visited[v])
                {
                    visited[v] = true;
                    dist[v] = dist[u] + 1;
                    queue[tail++] = v;
                }
            }
        }

        return n;
    }

    void dfs(const Graph& g, int u, int c, int comp[], int order[], int& n)
    {
        comp[u] = c;
        order[n++] = u;

        for (int i = 0; i < g.deg[u]; i++)
        {
            int v = other(g, g.adj[u][i], u);

            if (comp[v] == -1)
            {
                dfs(g, v, c, comp, order, n);
            }
        }
    }

    int components(const Graph& g, int src, int comp[], int order[])
    {
        int count = 0;
        int n = 0;

        for (int i = 0; i < g.nV; i++)
        {
            comp[i] = -1;
        }

        dfs(g, src, count++, comp, order, n);

        for (int v = 0; v < g.nV; v++)
        {
            if (comp[v] == -1)
            {
                dfs(g, v, count++, comp, order, n);
            }
        }

        return count;
    }

    bool hasCycle(const Graph& g, int count)
    {
        return g.nE > g.nV - count;
    }

    void dijkstra(const Graph& g, int src, int dist[])
    {
        bool done[MAXV] = {false};

        for (int i = 0; i < g.nV; i++)
        {
            dist[i] = INF;
        }

        dist[src] = 0;

        for (int k = 0; k < g.nV; k++)
        {
            int u = -1;

            for (int v = 0; v < g.nV; v++)
            {
                if (!done[v] && dist[v] < INF && (u == -1 || dist[v] < dist[u]))
                {
                    u = v;
                }
            }

            if (u == -1)
            {
                break;
            }

            done[u] = true;

            for (int i = 0; i < g.deg[u]; i++)
            {
                int e = g.adj[u][i];
                int v = other(g, e, u);

                if (dist[u] + g.e[e].weight < dist[v])
                {
                    dist[v] = dist[u] + g.e[e].weight;
                }
            }
        }
    }

    bool relax(const Graph& g, int u, int v, int w, int dist[])
    {
        if (dist[u] != INF && dist[u] + w < dist[v])
        {
            dist[v] = dist[u] + w;
            return true;
        }

        return false;
    }

    bool bellmanFord(const Graph& g, int src, int dist[])
    {
        for (int i = 0; i < g.nV; i++)
        {
            dist[i] = INF;
        }

        dist[src] = 0;

        for (int pass = 1; pass < g.nV; pass++)
        {
            for (int i = 0; i < g.nE; i++)
            {
                relax(g, g.e[i].from, g.e[i].to, g.e[i].weight, dist);

                if (!g.directed)
                {
                    relax(g, g.e[i].to, g.e[i].from, g.e[i].weight, dist);
                }
            }
        }

        for (int i = 0; i < g.nE; i++)
        {
            int u = g.e[i].from;
            int v = g.e[i].to;
            int w = g.e[i].weight;

            if (dist[u] != INF && dist[u] + w < dist[v])
            {
                return false;
            }

            if (!g.directed && dist[v] != INF && dist[v] + w < dist[u])
            {
                return false;
            }
        }

        return true;
    }

    int findRoot(int parent[], int x)
    {
        while (parent[x] != x)
        {
            x = parent[x];
        }

        return x;
    }

    int kruskal(const Graph& g, int& count)
    {
        int ids[MAXE];
        int parent[MAXV];
        int total = 0;
        count = 0;

        for (int i = 0; i < g.nE; i++)
        {
            ids[i] = i;
        }

        for (int i = 0; i < g.nE; i++)
        {
            for (int j = 0; j + 1 < g.nE - i; j++)
            {
                if (g.e[ids[j]].weight > g.e[ids[j + 1]].weight)
                {
                    int t = ids[j];
                    ids[j] = ids[j + 1];
                    ids[j + 1] = t;
                }
            }
        }

        for (int v = 0; v < g.nV; v++)
        {
            parent[v] = v;
        }

        for (int k = 0; k < g.nE; k++)
        {
            int e = ids[k];
            int a = findRoot(parent, g.e[e].from);
            int b = findRoot(parent, g.e[e].to);

            if (a != b)
            {
                parent[a] = b;
                total += g.e[e].weight;
                count++;
            }
        }

        return total;
    }

    int prim(const Graph& g, int start)
    {
        bool inTree[MAXV] = {false};
        int key[MAXV];
        int total = 0;

        for (int v = 0; v < g.nV; v++)
        {
            key[v] = INF;
        }

        key[start] = 0;

        for (int k = 0; k < g.nV; k++)
        {
            int u = -1;

            for (int v = 0; v < g.nV; v++)
            {
                if (!inTree[v] && (u == -1 || key[v] < key[u]))
                {
                    u = v;
                }
            }

            inTree[u] = true;

            if (key[u] != INF)
            {
                total += key[u];
            }

            for (int i = 0; i < g.deg[u]; i++)
            {
                int e = g.adj[u][i];
                int v = other(g, e, u);

                if (!inTree[v] && g.e[e].weight < key[v])
                {
                    key[v] = g.e[e].weight;
                }
            }
        }

        return total;
    }

    int topoSort(const Graph& g, int order[])
    {
        int indeg[MAXV] = {0};
        int queue[MAXV];
        int head = 0;
        int tail = 0;
        int n = 0;

        for (int i = 0; i < g.nE; i++)
        {
            indeg[g.e[i].to]++;
        }

        for (int v = 0; v < g.nV; v++)
        {
            if (indeg[v] == 0)
            {
                queue[tail++] = v;
            }
        }

        while (head < tail)
        {
            int u = queue[head++];
            order[n++] = u;

            for (int i = 0; i < g.deg[u]; i++)
            {
                int v = g.e[g.adj[u][i]].to;
                indeg[v]--;

                if (indeg[v] == 0)
                {
                    queue[tail++] = v;
                }
            }
        }

        return n;
    }

    bool isBipartite(const Graph& g, int color[])
    {
        int queue[MAXV];

        for (int v = 0; v < g.nV; v++)
        {
            color[v] = 0;
        }

        for (int s = 0; s < g.nV; s++)
        {
            if (color[s] != 0)
            {
                continue;
            }

            int head = 0;
            int tail = 0;
            color[s] = 1;
            queue[tail++] = s;

            while (head < tail)
            {
                int u = queue[head++];

                for (int i = 0; i < g.deg[u]; i++)
                {
                    int v = other(g, g.adj[u][i], u);

                    if (color[v] == 0)
                    {
                        color[v] = 3 - color[u];
                        queue[tail++] = v;
                    }
                    else if (color[v] == color[u])
                    {
                        return false;
                    }
                }
            }
        }

        return true;
    }

    void cutDfs(const Graph& g, int u, int parent, int& timer, int disc[], int low[], bool isAP[], bool isBridge[])
    {
        disc[u] = low[u] = ++timer;
        int children = 0;

        for (int i = 0; i < g.deg[u]; i++)
        {
            int e = g.adj[u][i];
            int v = other(g, e, u);

            if (v == parent)
            {
                continue;
            }

            if (disc[v] == 0)
            {
                children++;
                cutDfs(g, v, u, timer, disc, low, isAP, isBridge);
                low[u] = minOf(low[u], low[v]);

                if (low[v] > disc[u])
                {
                    isBridge[e] = true;
                }

                if (parent != -1 && low[v] >= disc[u])
                {
                    isAP[u] = true;
                }
            }
            else
            {
                low[u] = minOf(low[u], disc[v]);
            }
        }

        if (parent == -1 && children >= 2)
        {
            isAP[u] = true;
        }
    }

    void bridgesAndAPs(const Graph& g, bool isAP[], bool isBridge[])
    {
        int disc[MAXV] = {0};
        int low[MAXV] = {0};
        int timer = 0;

        for (int v = 0; v < g.nV; v++)
        {
            isAP[v] = false;
        }

        for (int i = 0; i < g.nE; i++)
        {
            isBridge[i] = false;
        }

        for (int v = 0; v < g.nV; v++)
        {
            if (disc[v] == 0)
            {
                cutDfs(g, v, -1, timer, disc, low, isAP, isBridge);
            }
        }
    }

    int maxFlow(const Graph& g, int s, int t)
    {
        int cap[MAXV][MAXV] = {{0}};
        int flow = 0;

        for (int i = 0; i < g.nE; i++)
        {
            cap[g.e[i].from][g.e[i].to] += g.e[i].capacity;
        }

        while (true)
        {
            int prev[MAXV];
            int queue[MAXV];
            int head = 0;
            int tail = 0;

            for (int v = 0; v < g.nV; v++)
            {
                prev[v] = -1;
            }

            prev[s] = s;
            queue[tail++] = s;

            while (head < tail && prev[t] == -1)
            {
                int u = queue[head++];

                for (int v = 0; v < g.nV; v++)
                {
                    if (prev[v] == -1 && cap[u][v] > 0)
                    {
                        prev[v] = u;
                        queue[tail++] = v;
                    }
                }
            }

            if (prev[t] == -1)
            {
                return flow;
            }

            int b = INF;

            for (int v = t; v != s; v = prev[v])
            {
                b = minOf(b, cap[prev[v]][v]);
            }

            for (int v = t; v != s; v = prev[v])
            {
                cap[prev[v]][v] -= b;
                cap[v][prev[v]] += b;
            }

            flow += b;
        }
    }
}
