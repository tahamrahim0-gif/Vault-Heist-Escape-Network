#pragma once

#include <cmath>
#include <cstdio>
#include <cstring>
#include "Gfx.h"
#include "Space.h"

namespace Aria
{
    using namespace Gfx;

    const int QN = 8;
    const float HX = 18;
    const float HY = 420;
    const float P = 2.5f;

    struct Say
    {
        char s[260];
        int kind;
        float dur;
    };

    Say cur;
    bool has = false;
    float shownAt = 0;
    float gapUntil = 0;
    Say q[QN];
    int qn = 0;

    bool assist = true;
    bool chatter = true;
    bool devTools = false;
    bool greeted = false;
    bool active = false;
    bool dirty = false;
    bool half = false;
    bool eighty = false;
    int reds = 0;
    int hintN = 0;
    float idleFrom = 0;

    float durOf(const char* s)
    {
        float d = 2.6f + strlen(s) * 0.055f;
        return d < 4 ? 4.0f : (d > 12 ? 12.0f : d);
    }

    void pop()
    {
        if (qn <= 0)
        {
            has = false;
            return;
        }

        cur = q[0];

        for (int i = 1; i < qn; i++)
        {
            q[i - 1] = q[i];
        }

        qn--;
        has = true;
        shownAt = now();
    }

    void say(const char* s, int kind = Space::SAY_TIP, int mode = 0)
    {
        if (!assist || !chatter || s == nullptr || s[0] == '\0')
        {
            return;
        }

        if (has && strcmp(cur.s, s) == 0)
        {
            return;
        }

        Say n;
        snprintf(n.s, sizeof n.s, "%s", s);
        n.kind = kind;
        n.dur = durOf(s);

        if (mode == 0)
        {
            if (!has && qn == 0)
            {
                cur = n;
                has = true;
                shownAt = now();
            }
            else if (qn < QN)
            {
                q[qn++] = n;
            }

            return;
        }

        if (mode == 1)
        {
            qn = 0;
        }

        cur = n;
        has = true;
        shownAt = now();
    }

    void skip()
    {
        has = false;
        gapUntil = now() + 0.12f;
    }

    void clear()
    {
        has = false;
        qn = 0;
    }

    void toggle()
    {
        assist = !assist;
        clear();

        if (assist)
        {
            say("Assist is ON. I will walk you through each mission, warn you about the heat and answer when you press ?.", Space::SAY_GOOD, 1);
        }
    }

    const char* KEY_IDEA[10] =
    {
        "Key idea: an adjacency list keeps only the streets that exist, a matrix keeps a cell for every pair, an edge list is just the streets one by one.",
        "Key idea: BFS uses a queue and spreads level by level; DFS uses a stack and goes deep first. A back edge to a visited district means a cycle.",
        "Key idea: Dijkstra always settles the open district with the smallest distance, then relaxes its streets. It needs costs of 0 or more.",
        "Key idea: Bellman-Ford relaxes every street V-1 times. If a street still improves after that, there is a negative cycle.",
        "Key idea: Kruskal takes the cheapest street that joins two different groups. Union-Find tells you if two districts are already joined.",
        "Key idea: Prim grows one tree. Each turn it adds the cheapest street that leaves the tree.",
        "Key idea: Kahn's topological sort takes a task with no unfinished tasks before it (in-degree 0), then lowers the in-degree of what follows.",
        "Key idea: two-colouring with BFS. Neighbours must get different colours; two neighbours with the same colour mean the graph is not bipartite.",
        "Key idea: a street is a bridge when low[child] > disc[parent]; a district is an articulation point when low[child] >= disc[it].",
        "Key idea: Edmonds-Karp finds the shortest augmenting path with BFS, pushes its bottleneck, and repeats until no path is left."
    };

    void levelStart(int idx, const char* goal)
    {
        clear();
        gapUntil = 0;
        half = false;
        eighty = false;
        reds = 0;
        hintN = 0;
        idleFrom = now();
        active = true;

        if (!assist)
        {
            return;
        }

        if (!greeted)
        {
            say("Hello, I am ARIA, your tactical hologram. I will talk you through every escape.", Space::SAY_GOOD);
            say("Controls: click a district or a street when the mission asks, or use the keys A-I, digits and Y / N. S steps, R runs, X restarts, M mutes.");
            say("The heat bar at the top fills with every mistake. Keep it low to earn 3 stars. Click me to skip a message.");
            greeted = true;
            dirty = true;
        }

        char b[300];
        snprintf(b, sizeof b, "Mission: %s", goal);
        say(b);

        if (idx >= 0 && idx < 10)
        {
            say(KEY_IDEA[idx], Space::SAY_HINT);
        }

        if (devTools)
        {
            say("Dev mode: press ? (or the Hint chip) for a hint (caps this mission at 2 stars), T switches me off.", Space::SAY_TIP);
        }
    }

    void levelEnd()
    {
        active = false;
        clear();
    }

    void feedback(const char* s, bool good)
    {
        if (!assist || !active)
        {
            return;
        }

        if (good)
        {
            say(s, Space::SAY_GOOD, 2);
            return;
        }

        say(s, Space::SAY_WARN, 1);
        reds++;

        if (reds == 2 && devTools)
        {
            say("Two slips already. Press ? for a hint. It caps this mission at 2 stars, but a clear is better than getting caught.");
        }
        else if (reds == 2)
        {
            say("Two slips already. Read the STATE PANEL on the right before you answer: it shows what the algorithm knows now.");
        }
    }

    void heat(int heat, int cap)
    {
        if (!active || cap <= 0)
        {
            return;
        }

        if (!half && heat * 2 >= cap)
        {
            half = true;

            if (assist)
            {
                Space::play(Space::S_ALARM, 0.6f);
                say("Heat is at half. Slow down and check the state panel before each answer.", Space::SAY_WARN, 2);
            }
        }

        if (!eighty && heat * 10 >= cap * 8)
        {
            eighty = true;

            if (assist)
            {
                Space::play(Space::S_ALARM, 0.9f);
                say("Heat at 80 percent! One or two more mistakes and the police catch you.", Space::SAY_WARN, 1);
            }
        }
    }

    void resetHeat()
    {
        half = false;
        eighty = false;
        reds = 0;
        hintN = 0;
    }

    void tick()
    {
        float t = now();

        if (has && t - shownAt > cur.dur)
        {
            has = false;
            gapUntil = t + 0.25f;
        }

        if (!has && qn > 0 && t >= gapUntil)
        {
            pop();
        }

        if (!active || !assist || scripted())
        {
            return;
        }

        float idle = t - (lastInput > idleFrom ? lastInput : idleFrom);

        if (idle > 30)
        {
            idleFrom = t;
            lastInput = t;

            if (devTools)
            {
                say("Stuck? Press ? for a hint (it caps this mission at 2 stars), or R to let the algorithm run.");
            }
            else
            {
                say("Stuck? Read the DECISION in the Mission Log, then look at the STATE PANEL. R lets the algorithm run (1 star).");
            }
        }
    }

    void holo()
    {
        float T = now();
        int kind = has ? cur.kind : Space::SAY_TIP;
        Space::aria(HX, HY, P, kind, has);

        if (has)
        {
            Color col = kind == Space::SAY_GOOD ? rgba(255, 194, 220, 255) : (kind == Space::SAY_WARN ? rgba(255, 154, 168, 255) : rgba(143, 244, 255, 255));
            float bob = std::sin(T * 11) * 1.4f;
            float a = -0.5f * std::fabs(std::sin(T * 4.5f));
            Vec2 p0 = {HX + 44 * P - 2, HY + 30 * P + bob};
            Vec2 p1 = {p0.x + 13 * std::cos(a - 0.9f), p0.y + 13 * std::sin(a - 0.9f)};
            line(p0, p1, 2.5f, fade(col, 0.9f));
            circle(p1, 3.5f, fade(col, 0.9f));
        }

        hotRect({HX, HY, 44 * P, 60 * P}, KEY_ARIA);
    }

    void bubble()
    {
        if (!has)
        {
            return;
        }

        float t = now() - shownAt;
        float a = clampf(t / 0.2f, 0, 1) * clampf((cur.dur - t) / 0.3f, 0, 1);

        if (scripted())
        {
            a = 1;
        }

        if (a <= 0.01f)
        {
            return;
        }

        Color kc = Space::kindColor(cur.kind);
        float bw = textW(cur.s, 13) + 26;

        if (bw > 520)
        {
            bw = 520;
        }

        if (bw < 180)
        {
            bw = 180;
        }

        float th = wrap(cur.s, 0, 0, bw - 26, 13, C_TXT, FONT_UI, false);
        float bh = th + 30 + (qn > 0 ? 16 : 0);
        float bx = HX + 44 * P + 16;
        float by = 624 - bh;
        float ty = clampf(HY + 92, by + 14, by + bh - 14);
        rrect({bx + 2, by + 3, bw, bh}, 12, fade(BLACK, 0.35f * a));
        rrect({bx, by, bw, bh}, 12, rgba(5, 15, 35, (unsigned char)(235 * a)));
        triangle({bx + 1, ty - 7}, {bx - 10, ty}, {bx + 1, ty + 7}, fade(kc, 0.9f * a));
        triangle({bx + 2, ty - 5}, {bx - 7, ty}, {bx + 2, ty + 5}, rgba(5, 15, 35, (unsigned char)(255 * a)));
        rrectLines({bx - 1, by - 1, bw + 2, bh + 2}, 13, 3, fade(kc, 0.16f * a));
        rrectLines({bx, by, bw, bh}, 12, 1.5f, fade(kc, a));
        text(Space::kindLabel(cur.kind), bx + 13, by + 7, 10, fade(kc, 0.85f * a));
        wrap(cur.s, bx + 13, by + 22, bw - 26, 13, fade(C_TXT, a));

        if (qn > 0)
        {
            char b[48];
            snprintf(b, sizeof b, "click ARIA: next  (%d more)", qn);
            text(b, bx + 13, by + bh - 18, 10, fade(C_DIM, a));
        }

        hotRect({bx, by, bw, bh}, KEY_ARIA);
    }

    void chip()
    {
        if (!devTools)
        {
            return;
        }

        for (int i = 0; i < 2; i++)
        {
            Rect r = {HX, 588.0f + i * 21, 110, 19};
            bool hot = hoverRect(r);
            Color c = i == 1 ? C_GOLD : (assist ? C_CYAN : C_DIM);
            rrect(r, 9, hot ? rgba(34, 48, 92, 240) : rgba(14, 20, 44, 225));
            rrectLines(r, 9, 1.3f, fade(c, hot ? 1.0f : 0.8f));
            const char* lab = i == 1 ? "Hint  (?)" : (assist ? "Assist ON  (T)" : "Assist OFF  (T)");
            textC(lab, r.x + r.w / 2, r.y + r.h / 2, 11, c);
            hotRect(r, i == 1 ? '?' : 't');
        }
    }

    void draw()
    {
        tick();

        if (assist)
        {
            holo();
            bubble();
        }

        chip();
    }

    void clicked()
    {
        if (has)
        {
            skip();
        }
        else if (assist)
        {
            say(devTools ? "I am here. Press ? and I will help. Click my bubble to skip a message." : "I am here. Read the DECISION, then check the STATE PANEL. Click my bubble to skip a message.");
        }
    }
}
