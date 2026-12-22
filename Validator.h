#pragma once

#include <cstdio>
#include <cstdarg>

namespace Validator
{
    using namespace GraphModel;
    using namespace GraphAlgorithms;

    const int MAXCHECK = 16;

    struct Report
    {
        char line[MAXCHECK][100];
        bool pass[MAXCHECK];
        int n;
    };

    void reportInit(Report& rep)
    {
        rep.n = 0;
    }

    bool add(Report& rep, bool ok, const char* fmt, ...)
    {
        if (rep.n < MAXCHECK)
        {
            va_list args;
            va_start(args, fmt);
            vsnprintf(rep.line[rep.n], 100, fmt, args);
            va_end(args);
            rep.pass[rep.n] = ok;
            rep.n++;
        }

        return ok;
    }

    bool allPass(const Report& rep)
    {
        for (int i = 0; i < rep.n; i++)
        {
            if (!rep.pass[i])
            {
                return false;
            }
        }

        return true;
    }

    void flood(const Graph& g, int src, int removedV, int removedE, bool* seen)
    {
        int stack[64];
        int n = 0;

        for (int v = 0; v < g.nV; v++)
        {
            seen[v] = false;
        }

        if (src == removedV)
        {
            return;
        }

        seen[src] = true;
        stack[n] = src;
        n++;

        while (n > 0)
        {
            n--;
            int u = stack[n];

            for (int i = 0; i < g.nE; i++)
            {
                if (i == removedE)
                {
                    continue;
                }

                int v = -1;

                if (g.e[i].from == u)
                {
                    v = g.e[i].to;
                }
                else if (!g.directed && g.e[i].to == u)
                {
                    v = g.e[i].from;
                }

                if (v >= 0 && v != removedV && !seen[v])
                {
                    seen[v] = true;
                    stack[n] = v;
                    n++;
                }
            }
        }
    }

    int countComponents(const Graph& g, int removedV, int removedE)
    {
        bool done[MAXV];
        bool seen[MAXV];
        int count = 0;

        for (int v = 0; v < g.nV; v++)
        {
            done[v] = false;
        }

        for (int s = 0; s < g.nV; s++)
        {
            if (s == removedV || done[s])
            {
                continue;
            }

            count++;
            flood(g, s, removedV, removedE, seen);

            for (int v = 0; v < g.nV; v++)
            {
                if (seen[v])
                {
                    done[v] = true;
                }
            }
        }

        return count;
    }

    bool checkTraversal(const Graph& g, int src, const TraversalResult& r, Report& rep, const char* name)
    {
        bool seen[MAXV];
        flood(g, src, -1, -1, seen);
        int count[MAXV];
        bool once = true;
        bool all = true;
        bool links = true;
        bool hops = true;

        for (int v = 0; v < g.nV; v++)
        {
            count[v] = 0;
        }

        for (int i = 0; i < r.n; i++)
        {
            count[r.order[i]]++;
        }

        for (int v = 0; v < g.nV; v++)
        {
            if (count[v] > 1)
            {
                once = false;
            }

            if (seen[v] != (count[v] == 1))
            {
                all = false;
            }

            if (v != src && count[v] == 1)
            {
                int p = r.parent[v];

                if (p < 0 || findEdge(g, p, v) < 0)
                {
                    links = false;
                }
                else if (r.dist[v] != r.dist[p] + 1)
                {
                    hops = false;
                }
            }
        }

        add(rep, once, "%s: every vertex visited at most once", name);
        add(rep, all, "%s: exactly the reachable vertices were visited (own flood fill)", name);
        add(rep, links, "%s: every parent link is a real street", name);
        return add(rep, hops, "%s: hops[v] = hops[parent] + 1 on every link", name) && once && all && links;
    }

    bool checkComponents(const Graph& g, const ComponentResult& r, Report& rep)
    {
        bool sameComp = true;

        for (int i = 0; i < g.nE; i++)
        {
            if (r.comp[g.e[i].from] != r.comp[g.e[i].to])
            {
                sameComp = false;
            }
        }

        int own = countComponents(g, -1, -1);

        bool cycleTruth = g.nE > g.nV - own;
        add(rep, sameComp, "Components: both ends of every street share a component");
        add(rep, own == r.nComp, "Components: DFS found %d, independent recount found %d", r.nComp, own);
        return add(rep, cycleTruth == r.hasCycle, "Cycle: DFS says %s; E > V - C rule says %s", r.hasCycle ? "yes" : "no", cycleTruth ? "yes" : "no") && sameComp && own == r.nComp;
    }

    bool checkShortestPaths(const Graph& g, int src, const PathResult& r, Report& rep, const char* name)
    {
        bool tri = true;
        bool links = true;

        for (int i = 0; i < g.nE; i++)
        {
            for (int dir = 0; dir < (g.directed ? 1 : 2); dir++)
            {
                int u = (dir == 0) ? g.e[i].from : g.e[i].to;
                int v = (dir == 0) ? g.e[i].to : g.e[i].from;

                if (r.dist[u] != INF && r.dist[u] + g.e[i].weight < r.dist[v])
                {
                    tri = false;
                }
            }
        }

        for (int v = 0; v < g.nV; v++)
        {
            if (v == src || r.dist[v] == INF)
            {
                continue;
            }

            int e = r.parentEdge[v];

            if (e < 0 || r.dist[v] != r.dist[r.parent[v]] + g.e[e].weight)
            {
                links = false;
            }
        }

        bool seen[MAXV];
        flood(g, src, -1, -1, seen);
        bool reach = true;

        for (int v = 0; v < g.nV; v++)
        {
            if (seen[v] != (r.dist[v] != INF))
            {
                reach = false;
            }
        }

        add(rep, reach, "%s: finite distance exactly for reachable districts", name);
        add(rep, links, "%s: dist[v] = dist[prev] + cost for every link", name);
        return add(rep, tri, "%s: no street can still lower a distance (optimal)", name) && links && reach;
    }

    bool checkRoute(const Graph& g, int src, int dst, const int* path, int n, int reported, Report& rep, const char* name)
    {
        bool ok = n > 0 && path[0] == src && path[n - 1] == dst;
        int sum = 0;

        for (int i = 0; i + 1 < n && ok; i++)
        {
            int e = findEdge(g, path[i], path[i + 1]);

            if (e < 0)
            {
                ok = false;
            }
            else
            {
                sum += g.e[e].weight;
            }
        }

        add(rep, ok, "%s: route starts at %c, ends at %c, uses real streets", name, g.v[src].label, g.v[dst].label);
        return add(rep, ok && sum == reported, "%s: route cost %d equals the reported cost %d", name, sum, reported) && ok;
    }

    bool checkBellmanFord(const Graph& g, int src, const PathResult& r, Report& rep, const char* name)
    {
        if (!r.negCycle)
        {
            return checkShortestPaths(g, src, r, rep, name);
        }

        int x = g.e[r.negEdge].to;

        for (int i = 0; i < g.nV && x >= 0; i++)
        {
            x = r.parent[x];
        }

        if (x < 0)
        {
            return add(rep, false, "%s: parent links do not lead into a cycle", name);
        }

        int start = x;
        int sum = 0;
        int len = 0;
        bool ok = true;

        do
        {
            int e = (x >= 0) ? r.parentEdge[x] : -1;

            if (e < 0 || len > g.nV)
            {
                ok = false;
                break;
            }

            sum += g.e[e].weight;
            x = r.parent[x];
            len++;
        }
        while (x != start);

        bool seen[MAXV];
        flood(g, src, -1, -1, seen);
        add(rep, ok && sum < 0, "%s: the cycle found has total weight %d (< 0)", name, sum);
        return add(rep, ok && seen[start], "%s: that cycle is reachable from %c", name, g.v[src].label) && sum < 0;
    }

    bool checkMST(const Graph& g, const MSTResult& r, Report& rep, const char* name)
    {
        UnionFind uf;
        ufInit(uf, g.nV);
        bool acyclic = true;
        int sum = 0;

        for (int i = 0; i < r.n; i++)
        {
            int e = r.edges[i];
            sum += g.e[e].weight;

            if (!ufUnite(uf, g.e[e].from, g.e[e].to))
            {
                acyclic = false;
            }
        }

        bool connected = true;

        for (int v = 1; v < g.nV; v++)
        {
            if (ufFind(uf, v) != ufFind(uf, 0))
            {
                connected = false;
            }
        }

        add(rep, r.n == g.nV - 1, "%s: %d streets = V - 1 = %d", name, r.n, g.nV - 1);
        add(rep, connected, "%s: the tree connects every district", name);
        add(rep, acyclic, "%s: no cycle (union-find re-check)", name);
        return add(rep, sum == r.total, "%s: total weight %d matches the sum of its streets", name, r.total) && acyclic && connected && r.n == g.nV - 1;
    }

    bool dfsCycle(const Graph& g, int u, int* colour)
    {
        colour[u] = 1;

        for (int i = 0; i < g.deg[u]; i++)
        {
            int v = g.e[g.adj[u][i]].to;

            if (colour[v] == 1)
            {
                return true;
            }

            if (colour[v] == 0 && dfsCycle(g, v, colour))
            {
                return true;
            }
        }

        colour[u] = 2;
        return false;
    }

    bool checkTopo(const Graph& g, const TopoResult& r, Report& rep)
    {
        int colour[MAXV];

        for (int v = 0; v < g.nV; v++)
        {
            colour[v] = 0;
        }

        bool cycle = false;

        for (int v = 0; v < g.nV && !cycle; v++)
        {
            if (colour[v] == 0)
            {
                cycle = dfsCycle(g, v, colour);
            }
        }

        if (!r.isDAG)
        {
            return add(rep, cycle, "Topological sort: 'impossible' confirmed, an independent DFS finds a directed cycle");
        }

        int pos[MAXV];

        for (int v = 0; v < g.nV; v++)
        {
            pos[v] = -1;
        }

        for (int i = 0; i < r.n; i++)
        {
            pos[r.order[i]] = i;
        }

        bool perm = (r.n == g.nV);

        for (int v = 0; v < g.nV; v++)
        {
            if (pos[v] < 0)
            {
                perm = false;
            }
        }

        bool before = true;

        for (int i = 0; i < g.nE && perm; i++)
        {
            if (pos[g.e[i].from] > pos[g.e[i].to])
            {
                before = false;
            }
        }

        add(rep, perm, "Topological sort: every task appears exactly once");
        return add(rep, before, "Topological sort: for every arrow (u,v), u comes before v") && perm;
    }

    bool checkBipartite(const Graph& g, const BipartiteResult& r, Report& rep)
    {
        if (r.ok)
        {
            bool good = true;

            for (int i = 0; i < g.nE; i++)
            {
                int a = r.color[g.e[i].from];
                int b = r.color[g.e[i].to];

                if (a == 0 || a == b)
                {
                    good = false;
                }
            }

            return add(rep, good, "Bipartite: no street joins two members of the same crew");
        }

        bool any = false;

        for (int mask = 0; mask < (1 << g.nV) && !any; mask++)
        {
            bool good = true;

            for (int i = 0; i < g.nE && good; i++)
            {
                if (((mask >> g.e[i].from) & 1) == ((mask >> g.e[i].to) & 1))
                {
                    good = false;
                }
            }

            any = good;
        }

        int e = r.conflictEdge;
        bool proof = e >= 0 && r.color[g.e[e].from] == r.color[g.e[e].to];
        add(rep, proof, "Not bipartite: the conflict street really joins one crew");
        return add(rep, !any, "Not bipartite: brute force over all %d splits finds none valid", 1 << g.nV) && proof;
    }

    bool checkCuts(const Graph& g, const CutResult& r, Report& rep)
    {
        int base = countComponents(g, -1, -1);
        bool apOk = true;
        bool brOk = true;

        for (int v = 0; v < g.nV; v++)
        {
            bool truth = countComponents(g, v, -1) > base;

            if (truth != r.isAP[v])
            {
                apOk = false;
            }
        }

        for (int i = 0; i < g.nE; i++)
        {
            bool truth = countComponents(g, -1, i) > base;

            if (truth != r.isBridge[i])
            {
                brOk = false;
            }
        }

        add(rep, apOk, "Articulation points: removing each vertex and recounting agrees (%d found)", r.nAP);
        return add(rep, brOk, "Bridges: removing each street and recounting agrees (%d found)", r.nBridge) && apOk;
    }

    bool checkFlow(const Graph& g, int s, int t, const FlowResult& r, Report& rep)
    {
        bool cap = true;
        bool cons = true;
        int bal[MAXV];

        for (int v = 0; v < g.nV; v++)
        {
            bal[v] = 0;
        }

        for (int i = 0; i < g.nE; i++)
        {
            if (r.flow[i] < 0 || r.flow[i] > g.e[i].capacity)
            {
                cap = false;
            }

            bal[g.e[i].from] -= r.flow[i];
            bal[g.e[i].to] += r.flow[i];
        }

        for (int v = 0; v < g.nV; v++)
        {
            if (v != s && v != t && bal[v] != 0)
            {
                cons = false;
            }
        }

        int cut = 0;

        for (int i = 0; i < g.nE; i++)
        {
            if (r.sourceSide[g.e[i].from] && !r.sourceSide[g.e[i].to])
            {
                cut += g.e[i].capacity;
            }
        }

        bool sides = r.sourceSide[s] && !r.sourceSide[t];
        add(rep, cap, "Max flow: 0 <= flow <= capacity on every street");
        add(rep, cons, "Max flow: flow in = flow out at every middle district");
        add(rep, -bal[s] == r.maxFlow, "Max flow: %d leaves the source, reported %d", -bal[s], r.maxFlow);
        add(rep, sides, "Min cut: source on side S, sink on side T");
        return add(rep, cut == r.maxFlow, "Min cut capacity %d equals max flow %d", cut, r.maxFlow) && cap && cons && sides && -bal[s] == r.maxFlow;
    }

    bool checkRepresentations(const Graph& g, Report& rep)
    {
        int degSum = 0;
        int ones = 0;
        bool sym = true;

        for (int u = 0; u < g.nV; u++)
        {
            degSum += g.deg[u];

            for (int v = 0; v < g.nV; v++)
            {
                bool a = findEdge(g, u, v) >= 0;

                if (a)
                {
                    ones++;
                }

                if (a != (findEdge(g, v, u) >= 0))
                {
                    sym = false;
                }
            }
        }

        add(rep, degSum == 2 * g.nE, "Adjacency list: sum of degrees %d = 2E = %d", degSum, 2 * g.nE);
        add(rep, ones == 2 * g.nE, "Adjacency matrix: %d ones = 2E", ones);
        return add(rep, sym, "Adjacency matrix is symmetric (undirected city)") && degSum == 2 * g.nE && ones == 2 * g.nE;
    }
}
