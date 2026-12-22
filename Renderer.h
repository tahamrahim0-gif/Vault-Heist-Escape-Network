#pragma once

#include <cstdio>
#include <cstring>
#include <cmath>
#include "Gfx.h"
#include "Notebook.h"
#include "Space.h"
#include "Aria.h"
#include "StatePanel.h"
#include "StepAlgorithms.h"
#include "LevelManager.h"
#include "ScoreManager.h"
#include "StepController.h"

namespace Renderer
{
    using namespace Gfx;
    using namespace GraphModel;
    using namespace GraphAlgorithms;

    const float NR = 22;

    struct View
    {
        int sel;
        int totalStars;
        const int* stars;
        const bool* unlocked;
        bool dev;
        const LevelManager::Level* level;
        int refCost;
        const StepController::Session* s;
        const char* typed;
        int resultStars;
        bool resultValid;
        float openedAt;
        int lastWrongSeen;
        float wrongAt;
        bool canFly;
        float panelPos;
        float panelGoal;
        float panelLast;
        int helpPage;
        float closedAmt;
    };

    View V = {0, 0, nullptr, nullptr, false, nullptr, 0, nullptr, "", 0, false, 0, 0, -10, false, 1, 1, 0, 0, 0};

    float sh01(int n)
    {
        unsigned s = (unsigned)n * 2654435761u + 977u;
        s ^= s >> 15;
        s *= 2246822519u;
        s ^= s >> 13;
        return (float)(s & 0xFFFF) / 65535.0f;
    }

    void spaceBackdrop()
    {
        const float W = (float)WIN_W;
        const float H = (float)WIN_H;
        float t = now();
        gradV({0, 0, W, H}, rgba(3, 4, 14, 255), rgba(10, 7, 28, 255), 8);
        Color nc[5] = {rgba(110, 40, 190, 255), rgba(20, 150, 180, 255), rgba(190, 50, 150, 255), rgba(50, 90, 210, 255), rgba(90, 40, 170, 255)};

        for (int k = 0; k < 5; k++)
        {
            float bx = W * (0.10f + 0.2f * k) + 60 * std::sin(t * 0.05f + k * 1.7f);
            float by = H * (0.22f + 0.5f * sh01(k + 3)) + 40 * std::cos(t * 0.04f + k);

            for (int j = 14; j >= 0; j--)
            {
                circle({bx + 30 * std::sin(j * 0.5f + k), by + 20 * std::cos(j * 0.37f + k * 2)}, 24.0f + j * 20, fade(nc[k], 0.018f));
            }
        }

        for (int i = 0; i < 200; i++)
        {
            float x = sh01(i * 2) * W;
            float y = sh01(i * 2 + 1) * H;
            float tw = 0.5f + 0.5f * std::sin(t * (0.8f + 2 * sh01(i + 9)) + i);
            Color sc = (i % 9 == 0) ? C_GOLD : ((i % 5 == 0) ? C_CYAN : WHITE);
            float sz = (i % 7 == 0) ? 2.0f : 1.0f;
            rect({x, y, sz, sz}, fade(sc, 0.25f + 0.6f * tw));
        }

        const float R = 1250;
        const float pcx = 640;
        const float pcy = H + R - 70;

        for (int k = 10; k >= 0; k--)
        {
            ring({pcx, pcy}, R + k * 5, R + k * 5 + 5, 238, 302, 80, fade(rgba(70, 170, 255, 255), 0.10f * std::pow(1 - k / 11.0f, 1.5f)));
        }

        ring({pcx, pcy}, 0, R, 238, 302, 80, rgba(5, 8, 22, 255));
        ring({pcx, pcy}, R - 1.5f, R, 238, 302, 80, rgba(150, 220, 255, 210));

        for (int i = 0; i < 12; i++)
        {
            float a = 0.6f * std::pow(1 - i / 12.0f, 2.2f);
            float in = i * 8.0f;
            rect({in, in, W - 2 * in, 8}, fade(BLACK, a));
            rect({in, H - in - 8, W - 2 * in, 8}, fade(BLACK, a));
            rect({in, in, 8, H - 2 * in}, fade(BLACK, a));
            rect({W - in - 8, in, 8, H - 2 * in}, fade(BLACK, a));
        }
    }

    void menuShade()
    {
        for (int x = 0; x < WIN_W; x += 8)
        {
            float f = 1.0f - clampf(x / 960.0f, 0, 1);
            f *= f;
            rect({(float)x, 0, 8, (float)WIN_H}, rgba(5, 7, 16, (int)(35 + 195 * f)));
        }

        gradV({0, WIN_H - 180.0f, (float)WIN_W, 180}, rgba(5, 7, 16, 0), rgba(5, 7, 16, 175), 4);
    }

    void button(Rect r, const char* label, int key, bool enabled = true, Color base = C_BTN, int size = 14)
    {
        bool hot = enabled && hoverRect(r);
        Color top = !enabled ? C_OFF : (hot ? lerpC(C_BTNH, WHITE, 0.10f) : lerpC(base, WHITE, 0.08f));
        Color bot = !enabled ? rgba(26, 28, 44, 255) : (hot ? C_BTNH : lerpC(base, BLACK, 0.18f));

        if (enabled)
        {
            rrect({r.x, r.y + 3, r.w, r.h}, 7, rgba(0, 0, 0, 90));
        }

        rrect(r, 7, bot);
        rrect({r.x, r.y, r.w, r.h * 0.55f}, 7, top);
        rrectLines(r, 7, hot ? 2.0f : 1.0f, !enabled ? rgba(58, 60, 80, 255) : (hot ? C_CYAN : rgba(110, 122, 180, 255)));
        textC(label, r.x + r.w / 2, r.y + r.h / 2, size, enabled ? C_TXT : C_GREY);

        if (enabled)
        {
            hotRect(r, key);
        }
    }

    float keycap(float x, float y, const char* k)
    {
        float w = textW(k, 10) + 12;

        if (w < 20)
        {
            w = 20;
        }

        float h = 20;
        rrect({x, y + 2, w, h}, 5, rgba(0, 0, 0, 110));
        rrect({x, y, w, h}, 5, rgba(52, 64, 112, 255));
        rrect({x, y, w, h * 0.55f}, 5, rgba(82, 98, 156, 255));
        rrectLines({x, y, w, h}, 5, 1, rgba(150, 170, 230, 255));
        textC(k, x + w / 2, y + h / 2, 10, C_TXT);
        return w;
    }

    float hint(float x, float y, const char* k, const char* label)
    {
        x += keycap(x, y, k);
        text(label, x + 5, y + 4, 11, C_DIM);
        return x + 5 + textW(label, 11) + 16;
    }

    void starFx(float cx, float cy, float r, bool earned)
    {
        Vec2 v[10];

        for (int i = 0; i < 10; i++)
        {
            float a = (-90 + i * 36) * 3.14159265f / 180;
            float rr = (i % 2 == 0) ? r : r * 0.45f;
            v[i] = {cx + std::cos(a) * rr, cy + std::sin(a) * rr};
        }

        if (earned)
        {
            glow({cx, cy}, r * 0.8f, C_GOLD, 3, 0.10f);
        }

        for (int i = 0; i < 10; i++)
        {
            Color f = rgba(40, 44, 66, 255);

            if (earned)
            {
                f = (i % 2) ? lerpC(C_GOLD, BLACK, 0.18f) : lerpC(C_GOLD, WHITE, 0.45f);
            }

            triangle({cx, cy}, v[i], v[(i + 1) % 10], f);
        }

        for (int i = 0; i < 10; i++)
        {
            line(v[i], v[(i + 1) % 10], 1.0f, earned ? rgba(255, 240, 170, 230) : rgba(84, 92, 126, 210));
        }
    }

    void confetti(float t)
    {
        for (int i = 0; i < 90; i++)
        {
            float seed = (float)((i * 7919) % 1000) / 1000.0f;
            float x = seed * WIN_W + std::sin(t * 2 + i) * 24;
            float y = -20 + std::fmod(t * (110 + (i % 7) * 26) + seed * 900, 820.0f);
            Color c = (i % 4 == 0) ? C_GOLD : ((i % 4 == 1) ? C_CYAN : ((i % 4 == 2) ? C_GREEN : C_PURPLE));
            rect({x, y, 6, 10}, fade(c, 0.85f));
        }
    }

    void bigTitle(float x, float y, int size, float sp)
    {
        float gap = textSpW("VAULT", size, sp) + size * 0.4f;
        textSp("VAULT", x + 3, y + 3, size, sp, rgba(0, 0, 0, 120));
        textSp("HEIST", x + 3 + gap, y + 3, size, sp, rgba(0, 0, 0, 120));
        textSp("VAULT", x, y, size, sp, C_TXT);
        textSp("HEIST", x + gap, y, size, sp, C_GOLD);
    }

    void glassPanel(Rect z, Color ac)
    {
        rrect(z, 14, rgba(12, 18, 40, 170));
        gradV({z.x + 8, z.y + 2, z.w - 16, 20}, rgba(120, 160, 255, 26), rgba(120, 160, 255, 0), 2);
        rrectLines(z, 14, 1, fade(ac, 0.35f));
    }

    Vec2 pos(const Vertex& v)
    {
        float k = 1.0f + 0.30f * V.closedAmt;
        float x0 = 160 + (v.x - 3) * 12.0f;
        Vec2 p = {460 + (x0 - 460) * k + 129.0f * V.closedAmt, 112 + (v.y - 1) * 30.0f};
        return p;
    }

    Color stateColor(int st)
    {
        if (st == ST_CURRENT)
        {
            return C_GOLD;
        }

        if (st == ST_FRONTIER)
        {
            return C_BLUE;
        }

        if (st == ST_VISITED)
        {
            return C_TEAL;
        }

        if (st == ST_ACCEPTED)
        {
            return C_GREEN;
        }

        if (st == ST_REJECTED)
        {
            return C_RED;
        }

        return C_GREY;
    }

    const char* stateName(int st)
    {
        const char* n[6] = {"unseen", "current", "frontier", "visited", "accepted", "rejected"};
        return n[st];
    }

    const char* stateBadge(int st)
    {
        const char* b[6] = {"", ">", "+", "v", "*", "x"};
        return b[st];
    }

    void plasma(float x, float y, int seed, float k, Color bolt, Color core)
    {
        unsigned tick = (unsigned)(now() * 10.0f);
        unsigned slow = tick / 3;
        float R = NR - 3.0f;
        circle({x, y}, NR * 0.78f, fade(bolt, 0.16f * k));

        for (int f = 0; f < 3; f++)
        {
            float a = sh01(seed * 7 + f + (int)slow * 131) * 6.2832f;
            float px = x;
            float py = y;

            for (int s = 1; s <= 5; s++)
            {
                float rr = R * s / 5.0f;
                float aa = a + (sh01(seed * 13 + f * 5 + s + (int)tick * 71) - 0.5f) * 1.3f;
                float nx = x + std::cos(aa) * rr;
                float ny = y + std::sin(aa) * rr;
                line({px, py}, {nx, ny}, 3.5f, fade(bolt, 0.13f * k));
                line({px, py}, {nx, ny}, 1.4f, fade(core, 0.8f * k));
                px = nx;
                py = ny;
            }
        }
    }

    void badge(float x, float y, const char* s, Color c)
    {
        circle({x, y + 1.5f}, 9, rgba(0, 0, 0, 120));
        circle({x, y}, 9, rgba(12, 16, 34, 255));
        ring({x, y}, 7.5f, 9, 0, 360, 24, c);
        textC(s, x, y - 1, 12, c);
    }

    void drawDistrict(const Vertex& vx, int st, const char* tag, bool hover, float wrongT)
    {
        Vec2 p = pos(vx);
        float x = p.x;
        float y = p.y;
        bool wrong = wrongT >= 0 && wrongT < 0.6f;

        if (wrong)
        {
            x += std::sin(wrongT * 75.0f) * 4.0f * (1 - wrongT / 0.6f);
        }

        Color rc = stateColor(st);
        int skinId = SKIN_PLAIN;
        Color tint = WHITE;
        Color bolt = rgba(60, 200, 255, 255);
        Color core = rgba(215, 250, 255, 255);
        float fx = 1.0f;

        if (st == ST_UNSEEN)
        {
            tint = rgba(150, 156, 180, 255);
            fx = 0.35f;
        }
        else if (st == ST_FRONTIER)
        {
            tint = rgba(170, 210, 255, 255);
        }
        else if (st == ST_VISITED)
        {
            tint = rgba(190, 240, 228, 255);
            fx = 0.6f;
        }
        else if (st == ST_ACCEPTED)
        {
            skinId = SKIN_CLEAR;
            tint = rgba(215, 238, 224, 255);
            bolt = rgba(70, 255, 160, 255);
            core = rgba(215, 255, 230, 255);
        }
        else if (st == ST_REJECTED)
        {
            skinId = SKIN_WARN;
            bolt = rgba(255, 120, 90, 255);
            core = rgba(255, 220, 200, 255);
        }

        if (wrong)
        {
            skinId = SKIN_WARN + (int)(wrongT * 16.0f) % 4;
            bolt = rgba(255, 170, 60, 255);
            core = rgba(255, 240, 200, 255);
        }

        circle({x + 2, y + 5}, NR, rgba(0, 0, 0, 90));
        bool lit = st == ST_CURRENT || st == ST_ACCEPTED || st == ST_REJECTED || wrong;
        glow({x, y}, NR, lit ? rc : C_CYAN, 4, lit ? 0.22f : 0.06f * fx);

        if (st == ST_CURRENT)
        {
            float pulse = 0.5f + 0.5f * std::sin(now() * 5.0f);
            ring({x, y}, NR + 5 + pulse * 3, NR + 6.5f + pulse * 3, 0, 360, 36, fade(C_GOLD, 0.65f - 0.3f * pulse));
        }

        if (skinReady(skinId))
        {
            skin(skinId, x, y, NR * 2 + 16, tint);
            plasma(x, y, (int)(x * 3.1f + y * 7.7f), fx, bolt, core);
            ring({x, y}, NR - 6, NR - 4, 200, 262, 16, rgba(255, 255, 255, (int)(70 * fx)));
        }
        else
        {
            circle({x, y}, NR, lerpC(C_NODE, BLACK, 0.25f));
            circle({x, y - 1.5f}, NR - 2, C_NODE);
        }

        if (st == ST_FRONTIER)
        {
            for (int k = 0; k < 12; k++)
            {
                ring({x, y}, NR + 2, NR + 5, k * 30.0f, k * 30.0f + 18, 6, rc);
            }
        }
        else if (st != ST_UNSEEN)
        {
            ring({x, y}, NR + 2, NR + 5, 0, 360, 40, rc);
        }

        if (wrong)
        {
            ring({x, y}, NR + 2, NR + 5, 0, 360, 40, C_ORANGE);
        }

        if (hover)
        {
            ring({x, y}, NR + 7, NR + 9, 0, 360, 40, C_CYAN);
        }

        char l[2] = {vx.label, '\0'};
        Color ol = rgba(2, 8, 22, 240);
        circle({x, y + 0.5f}, NR * 0.56f, rgba(3, 10, 28, 70));
        textC(l, x - 1, y, 18, ol);
        textC(l, x + 2, y, 18, ol);
        textC(l, x, y - 1, 18, ol);
        textC(l, x + 1, y + 1, 18, ol);
        Color fg = st == ST_UNSEEN ? rgba(190, 194, 214, 255) : WHITE;
        textC(l, x, y, 18, fg);
        textC(l, x + 1, y, 18, fg);

        if (st != ST_UNSEEN)
        {
            badge(x + NR * 0.85f, y - NR * 0.85f, stateBadge(st), rc);
        }

        if (wrong)
        {
            badge(x - NR * 0.85f, y - NR * 0.85f, "!", C_ORANGE);
        }

        float nw = textW(vx.name, 12) + 10;
        rrect({x - nw / 2, y + NR + 5, nw, 16}, 8, rgba(8, 10, 24, 190));
        textC(vx.name, x, y + NR + 13, 12, st == ST_UNSEEN ? C_DIM : C_TXT);

        if (tag != nullptr && tag[0] != '\0')
        {
            float w = textW(tag, 11) + 12;
            Rect r = {x - w / 2, y + NR + 22, w, 16};
            rrect(r, 8, rgba(10, 30, 44, 230));
            rrectLines(r, 8, 1, fade(C_CYAN, 0.8f));
            textC(tag, x, r.y + 8, 11, C_CYAN);
        }
    }

    void streetEnds(const Graph& g, int e, Vec2& a, Vec2& b)
    {
        a = pos(g.v[g.e[e].from]);
        b = pos(g.v[g.e[e].to]);
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        float len = std::sqrt(dx * dx + dy * dy);

        if (len < 1)
        {
            return;
        }

        float ux = dx / len;
        float uy = dy / len;
        float shift = 0;

        for (int f = 0; f < g.nE; f++)
        {
            bool same = (g.e[f].from == g.e[e].from && g.e[f].to == g.e[e].to) || (g.e[f].from == g.e[e].to && g.e[f].to == g.e[e].from);

            if (f != e && same)
            {
                shift = 7.0f;
            }
        }

        float nx = -uy;
        float ny = ux;
        float trim = NR + 4;
        a = {a.x + ux * trim + nx * shift, a.y + uy * trim + ny * shift};
        b = {b.x - ux * trim + nx * shift, b.y - uy * trim + ny * shift};
    }

    void dashed(Vec2 a, Vec2 b, float on, float off, float th, Color c)
    {
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        float len = std::sqrt(dx * dx + dy * dy);

        if (len < 1)
        {
            return;
        }

        float ux = dx / len;
        float uy = dy / len;

        for (float t = 0; t < len; t += on + off)
        {
            float t2 = t + on > len ? len : t + on;
            line({a.x + ux * t, a.y + uy * t}, {a.x + ux * t2, a.y + uy * t2}, th, c);
        }
    }

    void drawStreet(const Graph& g, int e, int st, bool hover)
    {
        Vec2 a;
        Vec2 b;
        streetEnds(g, e, a, b);
        Color c = stateColor(st);
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        float len = std::sqrt(dx * dx + dy * dy);

        if (len < 1)
        {
            return;
        }

        float ux = dx / len;
        float uy = dy / len;

        if (hover)
        {
            line(a, b, 14, fade(C_CYAN, 0.30f));
        }

        if (st == ST_UNSEEN)
        {
            line(a, b, 8, rgba(92, 160, 255, 18));

            for (float t = 4; t < len; t += 10)
            {
                circle({a.x + ux * t, a.y + uy * t}, 1.6f, rgba(150, 156, 190, 200));
            }
        }
        else if (st == ST_CURRENT)
        {
            line(a, b, 12, fade(C_GOLD, 0.18f));
            line(a, b, 4.5f, C_GOLD);
            float k = std::fmod(now() * 0.8f, 1.0f);
            circle({a.x + dx * k, a.y + dy * k}, 4.5f, WHITE);
        }
        else if (st == ST_FRONTIER)
        {
            line(a, b, 9, fade(C_BLUE, 0.14f));
            dashed(a, b, 12, 7, 3.5f, C_BLUE);
        }
        else if (st == ST_VISITED)
        {
            line(a, b, 3, C_TEAL);
        }
        else if (st == ST_ACCEPTED)
        {
            line(a, b, 12, fade(C_GREEN, 0.16f));
            line({a.x - uy * 3, a.y + ux * 3}, {b.x - uy * 3, b.y + ux * 3}, 2.2f, C_GREEN);
            line({a.x + uy * 3, a.y - ux * 3}, {b.x + uy * 3, b.y - ux * 3}, 2.2f, C_GREEN);
        }
        else
        {
            line(a, b, 2, fade(C_RED, 0.8f));

            for (float t = 14; t < len - 6; t += 26)
            {
                float cx = a.x + ux * t;
                float cy = a.y + uy * t;
                line({cx - 4, cy - 4}, {cx + 4, cy + 4}, 2, C_RED);
                line({cx - 4, cy + 4}, {cx + 4, cy - 4}, 2, C_RED);
            }
        }

        if (g.e[e].directed)
        {
            Color ac = st == ST_UNSEEN ? rgba(170, 180, 220, 255) : c;
            Vec2 l = {b.x - ux * 13 - uy * 7, b.y - uy * 13 + ux * 7};
            Vec2 r = {b.x - ux * 13 + uy * 7, b.y - uy * 13 - ux * 7};
            triangle(b, l, r, ac);
        }
    }

    void streetLabel(const Graph& g, int e, int st, int labelMode, const Step& step, bool clickable, bool hover)
    {
        char lab[16];
        lab[0] = '\0';

        if (labelMode == LevelManager::LABEL_WEIGHT)
        {
            snprintf(lab, sizeof lab, "%d", g.e[e].weight);
        }
        else if (labelMode == LevelManager::LABEL_ID)
        {
            snprintf(lab, sizeof lab, "#%d", e);
        }
        else if (labelMode == LevelManager::LABEL_FLOW)
        {
            snprintf(lab, sizeof lab, "%d/%d", step.showFlow ? step.flow[e] : 0, g.e[e].capacity);
        }

        if (lab[0] == '\0')
        {
            return;
        }

        Vec2 a;
        Vec2 b;
        streetEnds(g, e, a, b);
        float t = g.e[e].directed ? 0.42f : 0.5f;
        float cx = a.x + (b.x - a.x) * t;
        float cy = a.y + (b.y - a.y) * t;
        float w = textW(lab, 12) + 12;

        if (w < 24)
        {
            w = 24;
        }

        Rect r = {cx - w / 2, cy - 9, w, 18};
        Color c = st == ST_UNSEEN ? rgba(120, 130, 180, 255) : stateColor(st);
        rrect(r, 9, hover ? rgba(30, 60, 90, 250) : rgba(10, 13, 30, 235));
        rrectLines(r, 9, hover ? 2.0f : 1.0f, hover ? C_CYAN : c);
        textC(lab, cx, cy, 12, st == ST_UNSEEN ? rgba(200, 204, 226, 255) : WHITE);

        if (clickable)
        {
            hotRect({r.x - 2, r.y - 2, r.w + 4, r.h + 4}, KEY_EDGE + e);
        }
    }

    float sinceWrong(const StepController::Session& s, int v)
    {
        if (s.lastWrong != v || s.fbKind != StepController::FB_BAD)
        {
            return -1;
        }

        return now() - V.wrongAt;
    }

    void drawCity(const StepController::Session& s)
    {
        const Step& st = s.tr.steps[s.pos];
        const Graph& g = s.L.g[st.graphIndex];
        bool askV = st.ask == ASK_VERTEX || st.ask == ASK_MOVE;
        bool askE = st.ask == ASK_EDGE;
        int hk = hoverKey();

        if (askE)
        {
            for (int e = 0; e < g.nE; e++)
            {
                Vec2 a;
                Vec2 b;
                streetEnds(g, e, a, b);
                hotSegment(a, b, 9, KEY_EDGE + e);
            }
        }

        for (int pass = 0; pass < 2; pass++)
        {
            for (int e = 0; e < g.nE; e++)
            {
                bool unseen = st.es[e] == ST_UNSEEN;

                if ((pass == 0) == unseen)
                {
                    drawStreet(g, e, st.es[e], askE && hk == KEY_EDGE + e);
                }
            }
        }

        for (int e = 0; e < g.nE; e++)
        {
            streetLabel(g, e, st.es[e], s.L.labelMode, st, askE, askE && hk == KEY_EDGE + e);
        }

        for (int v = 0; v < g.nV; v++)
        {
            int key = 'A' + v;
            bool hover = askV && hk == key;
            drawDistrict(g.v[v], st.vs[v], st.tag[v], hover, askV ? sinceWrong(s, v) : -1);

            if (askV)
            {
                hotCircle(pos(g.v[v]), NR + 6, key);
            }
        }
    }

    void legendItem(float x, float y, int st)
    {
        Color c = stateColor(st);
        Vec2 a = {x, y};
        Vec2 b = {x + 34, y};

        if (st == ST_UNSEEN)
        {
            for (float t = 0; t < 34; t += 8)
            {
                circle({x + t, y}, 1.5f, rgba(150, 156, 190, 220));
            }
        }
        else if (st == ST_CURRENT)
        {
            line(a, b, 4, C_GOLD);
        }
        else if (st == ST_FRONTIER)
        {
            dashed(a, b, 8, 5, 3, C_BLUE);
        }
        else if (st == ST_VISITED)
        {
            line(a, b, 2.5f, C_TEAL);
        }
        else if (st == ST_ACCEPTED)
        {
            line({x, y - 3}, {x + 34, y - 3}, 2, C_GREEN);
            line({x, y + 3}, {x + 34, y + 3}, 2, C_GREEN);
        }
        else
        {
            line(a, b, 2, C_RED);
            line({x + 13, y - 4}, {x + 21, y + 4}, 2, C_RED);
            line({x + 13, y + 4}, {x + 21, y - 4}, 2, C_RED);
        }

        int sk = st == ST_ACCEPTED ? SKIN_CLEAR : (st == ST_REJECTED ? SKIN_WARN : SKIN_PLAIN);
        skin(sk, x + 52, y, 26, st == ST_UNSEEN ? rgba(150, 156, 180, 255) : WHITE);

        if (st != ST_UNSEEN)
        {
            ring({x + 52, y}, 10, 12, 0, 360, 24, c);
            badge(x + 64, y - 9, stateBadge(st), c);
        }

        text(stateName(st), x + 78, y - 7, 12, st == ST_UNSEEN ? C_DIM : c);
    }

    void legend(float x, float y)
    {
        for (int i = 0; i < 6; i++)
        {
            legendItem(x + i * 136, y, i);
        }
    }

    void heatBar(Rect r, const ScoreManager::Score& sc)
    {
        float frac = sc.cap > 0 ? clampf((float)sc.heat / sc.cap, 0, 1) : 0;
        bool danger = frac >= 0.75f;
        Color c0 = danger ? C_ORANGE : C_PURPLE;
        Color c1 = danger ? C_RED : C_CYAN;
        rrect({r.x, r.y + 2, r.w, r.h}, 11, rgba(0, 0, 0, 90));
        rrect(r, 11, rgba(16, 20, 40, 255));
        float fw = r.w * frac;

        if (fw >= 24)
        {
            rrect({r.x, r.y, fw, r.h}, 11, c0);
            rrect({r.x + fw - 24, r.y, 24, r.h}, 11, c1);

            for (float sx = r.x + 12; sx < r.x + fw - 12; sx += 3)
            {
                float w = (sx + 3 > r.x + fw - 12) ? r.x + fw - 12 - sx : 3.0f;
                rect({sx, r.y, w, r.h}, lerpC(c0, c1, (sx - r.x) / fw));
            }

            rrect({r.x + 3, r.y + 2, fw - 6, r.h * 0.38f}, 8, rgba(255, 255, 255, 40));
        }
        else if (fw > 0)
        {
            rect({r.x, r.y + 4, fw, r.h - 8}, c0);
        }

        for (int i = 1; i < 10; i++)
        {
            rect({r.x + r.w * i / 10.0f, r.y + r.h - 5, 1, 5}, rgba(255, 255, 255, 60));
        }

        rrectLines({r.x - 2, r.y - 2, r.w + 4, r.h + 4}, 13, 2, fade(danger ? C_RED : C_CYAN, 0.14f));
        rrectLines(r, 11, 1.5f, danger ? C_RED : rgba(120, 160, 230, 255));
        char b[64];
        snprintf(b, sizeof b, "HEAT  %d / %d%s", sc.heat, sc.cap, danger ? "  !" : "");
        textC(b, r.x + r.w / 2 + 1, r.y + r.h / 2 + 1, 13, rgba(0, 0, 0, 190));
        textC(b, r.x + r.w / 2, r.y + r.h / 2, 13, WHITE);

        if (sc.route && sc.cap > 0 && sc.refCost > 0)
        {
            float px = r.x + r.w * clampf((float)sc.refCost / sc.cap, 0, 1);
            rect({px - 1, r.y - 4, 2, r.h + 8}, rgba(255, 255, 255, 230));
            snprintf(b, sizeof b, "best %d", sc.refCost);
            textC(b, px, r.y + r.h + 10, 10, C_TXT);
        }
    }

    void hud(const StepController::Session& s)
    {
        const LevelManager::Level& L = s.L;
        gradV({0, 0, (float)WIN_W, 60}, rgba(30, 38, 76, 255), rgba(14, 18, 38, 255), 3);
        rect({0, 58, (float)WIN_W, 2}, rgba(70, 90, 150, 255));
        text("VAULT", 16, 7, 18, C_TXT);
        text("HEIST", 16 + textW("VAULT", 18) + 6, 7, 18, C_GOLD);
        char b[160];
        snprintf(b, sizeof b, "Act %d  -  Level %s: %s", L.act, L.code, L.title);
        text(b, 150, 7, 18, C_GOLD);
        text(L.algo, 16, 35, 12, C_DIM);
        heatBar({640, 11, 300, 24}, s.sc);
        snprintf(b, sizeof b, "Mistakes %d", s.sc.mistakes);
        text(b, 968, 8, 14, s.sc.mistakes > 0 ? rgba(255, 130, 130, 255) : C_DIM);

        if (s.sc.route)
        {
            snprintf(b, sizeof b, "Route cost %d", s.sc.pathCost);
            text(b, 968, 30, 12, s.sc.pathCost > s.sc.refCost ? C_YEL : C_DIM);
        }
        else
        {
            snprintf(b, sizeof b, "+%d heat per mistake", s.L.penalty);
            text(b, 968, 30, 12, C_DIM);
        }

        int live = ScoreManager::stars(s.sc, true);

        for (int i = 0; i < 3; i++)
        {
            starFx(1190 + i * 30.0f, 26, 11, i < live);
        }
    }

    void keypad(float x, float y, bool minus)
    {
        for (int d = 0; d < 10; d++)
        {
            char l[2] = {(char)('0' + d), '\0'};
            button({x + d * 39.0f, y, 35, 28}, l, '0' + d);
        }

        button({x, y + 34, 48, 28}, "-", '-', minus);
        button({x + 54, y + 34, 64, 28}, "Delete", KEY_BACK);
        button({x + 290, y + 34, 92, 28}, "OK", KEY_ENTER, true, rgba(40, 110, 80, 255));
    }

    void missionLog(Rect r, const StepController::Session& s, const char* typed)
    {
        const Step& st = s.tr.steps[s.pos];
        const Graph& g = s.L.g[st.graphIndex];
        StatePanel::card(r, "MISSION LOG", C_GOLD);
        float x = r.x + 14;
        float w = r.w - 28;
        float y = r.y + 38;

        const char* story = st.text;

        if (st.ask != ASK_NONE && s.pos > 0)
        {
            story = s.tr.steps[s.pos - 1].text;
        }

        y = wrap(story, x, y, w, 13, st.ask != ASK_NONE ? C_DIM : C_TXT);

        if (s.feedback[0] != '\0')
        {
            Color fc = s.fbKind == StepController::FB_GOOD ? C_GREEN : (s.fbKind == StepController::FB_BAD ? C_RED : C_YEL);
            y = wrap(s.feedback, x, y + 6, w, 13, fc) + 2;
        }

        float ay = r.y + r.h - 72;

        if (st.ask == ASK_NONE)
        {
            wrap("Press Step (S, SPACE or ENTER) to see the next algorithm state.", x, ay + 34, w, 12, C_DIM);
            return;
        }

        rect({x, y + 4, w, 1}, rgba(255, 196, 64, 70));
        text("DECISION", x, y + 10, 12, C_GOLD);
        wrap(st.prompt, x, y + 28, w, 14, C_YEL);

        if (st.ask == ASK_VERTEX || st.ask == ASK_MOVE)
        {
            char b[96];
            snprintf(b, sizeof b, "Click a district on the map (or press its letter A-%c).", 'A' + g.nV - 1);
            wrap(b, x, ay + 30, w, 13, C_CYAN);
        }
        else if (st.ask == ASK_YESNO)
        {
            button({x, ay + 18, w / 2 - 6, 42}, "YES  (Y)", 'y', true, rgba(40, 110, 80, 255), 16);
            button({x + w / 2 + 6, ay + 18, w / 2 - 6, 42}, "NO  (N)", 'n', true, rgba(120, 44, 60, 255), 16);
        }
        else
        {
            keypad(x, ay, st.ask == ASK_NUMBER);
            Rect f = {x + 124, ay + 34, 160, 28};
            rrect(f, 6, rgba(6, 8, 20, 255));
            rrectLines(f, 6, 1.5f, C_CYAN);
            char shown[24];
            snprintf(shown, sizeof shown, "%s%s", typed, std::fmod(now(), 1.0f) < 0.5f ? "_" : " ");
            textC(shown, f.x + f.w / 2, f.y + f.h / 2, 16, WHITE);

            if (st.ask == ASK_EDGE)
            {
                text("or click the street on the map", x + 200, ay - 18, 12, C_CYAN);
            }
        }
    }

    void bottomBar(const StepController::Session& s)
    {
        gradV({0, 704, (float)WIN_W, 56}, rgba(26, 32, 64, 255), rgba(14, 17, 34, 255), 4);
        rect({0, 704, (float)WIN_W, 2}, rgba(70, 90, 150, 255));
        bool deciding = s.tr.steps[s.pos].ask != ASK_NONE;
        button({16, 714, 96, 34}, "Step  (S)", 's', !deciding, rgba(40, 110, 80, 255));
        button({120, 714, 90, 34}, "Run  (R)", 'r');
        button({218, 714, 110, 34}, "Restart  (X)", 'x');
        button({336, 714, 90, 34}, "Map  (Q)", 'q');

        Rect sc = {446, 734, 360, 10};
        rrect(sc, 5, C_OFF);
        float fw = sc.w * (s.pos + 1) / (float)(s.tr.n > 0 ? s.tr.n : 1);

        if (fw > 8)
        {
            rrect({sc.x, sc.y, fw, sc.h}, 5, C_BLUE);
        }

        circle({sc.x + fw, sc.y + 5}, 6, C_TXT);
        char b[48];
        snprintf(b, sizeof b, "state %d / %d", s.pos + 1, s.tr.n);
        text(b, 446, 712, 11, C_DIM);
        float x = 822;
        x = hint(x, 722, "A-I", "district");
        x = hint(x, 722, "0-9", "number");
        x = hint(x, 722, "Y/N", "yes/no");
        x = hint(x, 722, "M", "mute");
        hint(x, 722, "Esc", "map");
    }

    void joinLines(const char* lines, int stride, int n, char* out, int cap)
    {
        out[0] = '\0';

        for (int i = 0; i < n; i++)
        {
            const char* ln = lines + i * stride;
            bool cont = i > 0 && ln[0] >= 'a' && ln[0] <= 'z';

            if (i > 0)
            {
                strncat(out, cont ? " " : "\n", cap - strlen(out) - 1);
            }

            strncat(out, ln, cap - strlen(out) - 1);
        }
    }

    void panelStart(bool open)
    {
        V.panelPos = 0;
        V.panelGoal = open ? 1.0f : 0.0f;
        V.panelLast = now();
    }

    void panelToggle()
    {
        V.panelGoal = V.panelGoal > 0.5f ? 0.0f : 1.0f;
        Space::play(Space::S_WHOOSH, 0.35f, 1.5f);
    }

    bool panelIsOpen()
    {
        return V.panelGoal > 0.5f;
    }

    void panelStep()
    {
        float t = now();
        float dt = clampf(t - V.panelLast, 0, 0.1f);
        V.panelLast = t;

        if (V.panelPos < V.panelGoal)
        {
            V.panelPos = clampf(V.panelPos + dt / 0.6f, 0, V.panelGoal);
        }
        else if (V.panelPos > V.panelGoal)
        {
            V.panelPos = clampf(V.panelPos - dt / 0.45f, V.panelGoal, 1);
        }

        float p = V.panelPos;
        V.closedAmt = 1 - p * p * (3 - 2 * p);
    }

    void meterRow(float x, float y, float w, const char* label, const char* val, float frac, Color c, float a)
    {
        text(label, x, y, 10, fade(C_DIM, a));
        text(val, x + w - textW(val, 11), y - 1, 11, fade(C_TXT, a));
        Rect bar = {x, y + 16, w, 8};
        rrect(bar, 4, fade(C_OFF, a));
        float f = clampf(frac, 0, 1);

        if (f > 0.02f)
        {
            rrect({bar.x, bar.y, bar.w * f, bar.h}, 4, fade(c, a));
        }

        rrectLines(bar, 4, 1, fade(rgba(120, 160, 230, 255), a * 0.5f));
    }

    int countDone(const char* stt, int n)
    {
        int d = 0;

        for (int i = 0; i < n; i++)
        {
            if (stt[i] == ST_VISITED || stt[i] == ST_ACCEPTED)
            {
                d++;
            }
        }

        return d;
    }

    void missionMeters(Rect r, const StepController::Session& s, const Step& st, float a)
    {
        const Graph& g = s.L.g[st.graphIndex];
        rrect({r.x + 2, r.y + 4, r.w, r.h}, 12, fade(rgba(0, 0, 0, 80), a));
        rrect(r, 12, fade(rgba(14, 19, 40, 228), a));
        rrectLines(r, 12, 1, fade(C_GOLD, 0.55f * a));
        text("MISSION", r.x + 14, r.y + 8, 13, fade(C_GOLD, a));
        text("METERS", r.x + 14, r.y + 24, 13, fade(C_GOLD, a));
        rect({r.x + 14, r.y + 44, 34, 2}, fade(C_GOLD, a));
        float x = r.x + 14;
        float w = r.w - 28;
        float y = r.y + 58;
        float pitch = 50;
        char b[40];
        int n = s.tr.n > 0 ? s.tr.n : 1;
        snprintf(b, sizeof b, "%d / %d", s.pos + 1, n);
        meterRow(x, y, w, "STATES SEEN", b, (s.pos + 1) / (float)n, C_BLUE, a);
        y += pitch;
        snprintf(b, sizeof b, "%d / %d", s.sc.heat, s.sc.cap);
        float hf = s.sc.cap > 0 ? (float)s.sc.heat / s.sc.cap : 0;
        meterRow(x, y, w, "HEAT", b, hf, hf >= 0.75f ? C_RED : C_PURPLE, a);
        y += pitch;
        int dv = countDone(st.vs, g.nV);
        snprintf(b, sizeof b, "%d / %d", dv, g.nV);
        meterRow(x, y, w, "DISTRICTS DONE", b, g.nV > 0 ? dv / (float)g.nV : 0, C_TEAL, a);
        y += pitch;
        int de = countDone(st.es, g.nE);
        snprintf(b, sizeof b, "%d / %d", de, g.nE);
        meterRow(x, y, w, "STREETS DONE", b, g.nE > 0 ? de / (float)g.nE : 0, C_GREEN, a);
        y += pitch;
        int pen = s.L.penalty > 0 ? s.L.penalty : 1;
        int maxMis = s.sc.cap > 0 ? (s.sc.cap + pen - 1) / pen : 5;
        snprintf(b, sizeof b, "%d", s.sc.mistakes);
        meterRow(x, y, w, "MISTAKES", b, maxMis > 0 ? s.sc.mistakes / (float)maxMis : 0, C_ORANGE, a);
        y += pitch;

        if (s.sc.route)
        {
            snprintf(b, sizeof b, "%d (best %d)", s.sc.pathCost, s.sc.refCost);
            meterRow(x, y, w, "ROUTE COST", b, s.sc.cap > 0 ? (float)s.sc.pathCost / s.sc.cap : 0, C_YEL, a);
            y += pitch;
        }

        text("STARS NOW", x, y, 10, fade(C_DIM, a));
        int live = ScoreManager::stars(s.sc, true);

        for (int i = 0; i < 3; i++)
        {
            starFx(x + 12 + i * 30.0f, y + 26, 10, i < live);
        }

        y += 50;
        bool wait = st.ask != ASK_NONE;
        const char* msg = wait ? "YOUR TURN: decide" : "press S for next";
        textC(msg, r.x + r.w / 2, y, 11, fade(wait ? C_GOLD : C_GREEN, a));
        textC("P: open panel", r.x + r.w / 2, y + 22, 10, fade(C_DIM, a));
    }

    void slidePanel(const StepController::Session& s, const Step& st)
    {
        float p = V.panelPos;
        float e = p * p * (3 - 2 * p);
        float ox = (1 - e) * 420.0f;

        if (e < 0.5f)
        {
            missionMeters({1122, 68, 150, 470}, s, st, 1 - e / 0.5f);
        }

        if (e > 0.02f)
        {
            StatePanel::draw({862 + ox, 68, 410, 318}, st);
            missionLog({862 + ox, 394, 410, 304}, s, V.typed);
        }

        float tx = 862 + ox - 28;

        if (tx > 1094)
        {
            tx = 1094;
        }

        Rect tab = {tx, 290, 28, 104};
        bool hv = hoverRect(tab);
        rrect(tab, 8, hv ? rgba(60, 80, 150, 240) : rgba(24, 30, 62, 235));
        rrectLines(tab, 8, 1.5f, hv ? C_CYAN : fade(C_CYAN, 0.6f));
        float cx = tab.x + 14;
        float cy = tab.y + 34;

        if (V.panelGoal > 0.5f)
        {
            triangle({cx - 5, cy - 8}, {cx - 5, cy + 8}, {cx + 6, cy}, C_CYAN);
        }
        else
        {
            triangle({cx + 5, cy - 8}, {cx + 5, cy + 8}, {cx - 6, cy}, C_CYAN);
        }

        textC("P", cx, tab.y + 66, 15, C_TXT);
        textC("tab", cx, tab.y + 86, 10, C_DIM);
        hotRect(tab, 'p');
    }

    void paintLevel()
    {
        Space::music(Space::MUSIC_MISSION);
        const StepController::Session& s = *V.s;
        const Step& st = s.tr.steps[s.pos];

        if (s.wrongCount != V.lastWrongSeen)
        {
            V.lastWrongSeen = s.wrongCount;
            V.wrongAt = now();
        }

        panelStep();
        spaceBackdrop();
        Rect canvas = {12, 70, 840 + 236 * V.closedAmt, 560};
        rrect(canvas, 12, rgba(8, 10, 24, 200));
        rrectLines(canvas, 12, 1, rgba(88, 100, 150, 120));
        text("CITY MAP", 26, 78, 13, C_CYAN);
        rect({26, 97, 34, 2}, C_CYAN);

        if (s.L.nGraphs > 1)
        {
            const char* m = st.graphIndex == 0 ? "Map 1 (original)" : "Map 2 (changed)";
            Color mc = st.graphIndex == 0 ? C_TEAL : C_RED;
            float w = textW(m, 12) + 18;
            rrect({canvas.w - w, 78, w, 22}, 11, fade(mc, 0.18f));
            rrectLines({canvas.w - w, 78, w, 22}, 11, 1, mc);
            textC(m, canvas.w - w / 2, 89, 12, mc);
        }

        drawCity(s);
        Aria::draw();
        rrect({12, 638, canvas.w, 60}, 10, rgba(8, 10, 24, 200));
        legend(30, 668);
        hud(s);
        slidePanel(s, st);
        bottomBar(s);
        V.closedAmt = 0;
    }

    void paintResult()
    {
        Space::music(Space::MUSIC_MISSION);
        const StepController::Session& s = *V.s;
        float tt = now() - V.openedAt;
        paintLevel();
        clearHot();
        rect({0, 0, (float)WIN_W, (float)WIN_H}, rgba(0, 0, 0, 175));
        bool won = V.resultStars > 0;

        if (won)
        {
            confetti(tt);
        }

        Color ac = won ? C_GOLD : C_RED;
        float slide = clampf(tt / 0.35f, 0, 1);
        slide = 1 - (1 - slide) * (1 - slide);
        Rect r = {160, 40 + (1 - slide) * 40, 960, 680};
        rrect({r.x + 3, r.y + 5, r.w, r.h}, 16, rgba(0, 0, 0, 120));
        rrect(r, 16, C_PANEL);
        gradV({r.x + 1, r.y + 1, r.w - 2, 110}, rgba(44, 48, 86, 255), C_PANEL, 3);
        rrectLines(r, 16, 2, ac);
        float cx = r.x + r.w / 2;
        char b[200];
        snprintf(b, sizeof b, "ACT %d  -  LEVEL %s  -  %s", s.L.act, s.L.code, s.L.title);
        textC(b, cx, r.y + 22, 12, C_CYAN);
        const char* head = won ? "MISSION CLEARED" : (s.sc.failed ? "CAUGHT!" : "MISSION FAILED");
        textC(head, cx, r.y + 58, 38, ac);

        for (int i = 0; i < 3; i++)
        {
            float k = clampf((tt - 0.35f - i * 0.3f) / 0.3f, 0, 1);
            float scl = k < 1 ? k * 1.35f : 1.0f;
            bool lit = i < V.resultStars && k > 0;
            starFx(cx - 70 + i * 70.0f, r.y + 118, lit ? 26 * scl : 26, lit);
        }

        const char* lab[4] = {"HEAT", "MISTAKES", s.sc.route ? "ROUTE COST" : "PENALTY", "MODE"};
        char val[4][40];
        snprintf(val[0], 40, "%d / %d", s.sc.heat, s.sc.cap);
        snprintf(val[1], 40, "%d", s.sc.mistakes);

        if (s.sc.route)
        {
            snprintf(val[2], 40, "%d  (best %d)", s.sc.pathCost, s.sc.refCost);
        }
        else
        {
            snprintf(val[2], 40, "+%d per mistake", s.L.penalty);
        }

        snprintf(val[3], 40, "%s", s.sc.assisted ? "Run (assisted)" : "played");
        float tw = 210;

        for (int i = 0; i < 4; i++)
        {
            Rect c = {r.x + 30 + i * (tw + 13), r.y + 160, tw, 54};
            rrect(c, 10, rgba(14, 18, 38, 255));
            rrectLines(c, 10, 1, rgba(60, 70, 112, 255));
            textC(lab[i], c.x + tw / 2, c.y + 14, 10, C_DIM);
            textC(val[i], c.x + tw / 2, c.y + 36, 15, C_TXT);
        }

        float y = r.y + 230;

        if (s.sc.hinted && !s.sc.assisted)
        {
            textC("A dev-mode hint was used: the mission counts for at most 2 stars.", cx, y, 13, C_GOLD);
        }
        else if (s.sc.assisted)
        {
            textC("Run (autopilot) was used: the mission counts for at most 1 star.", cx, y, 13, C_CYAN);
        }
        else if (s.sc.failed)
        {
            textC("The heat meter reached its limit before the mission ended. Play again with X.", cx, y, 13, C_RED);
        }
        else if (!V.resultValid)
        {
            textC("The validator rejected the result.", cx, y, 13, C_RED);
        }

        Rect lc = {r.x + 30, r.y + 250, 440, 350};
        Rect rc = {r.x + 490, r.y + 250, 440, 350};
        StatePanel::card(lc, "REFERENCE ANSWER", C_CYAN);
        float ly = lc.y + 38;

        for (int i = 0; i < s.out.nRef; i++)
        {
            ly = wrap(s.out.reference[i], lc.x + 14, ly, lc.w - 28, 13, C_TXT);
        }

        ly += 8;
        text("WHY", lc.x + 14, ly, 12, C_GOLD);
        ly += 20;

        char why[400];
        joinLines(s.out.explain[0], sizeof s.out.explain[0], s.out.nExplain, why, sizeof why);
        wrap(why, lc.x + 14, ly, lc.w - 28, 12, C_DIM);

        StatePanel::card(rc, "VALIDATOR  (independent checks)", C_GREEN);
        float vy = rc.y + 38;

        for (int i = 0; i < s.out.checks.n && i < 12; i++)
        {
            bool ok = s.out.checks.pass[i];
            Rect pill = {rc.x + 14, vy, 46, 18};
            rrect(pill, 9, ok ? rgba(12, 56, 38, 255) : rgba(70, 16, 22, 255));
            rrectLines(pill, 9, 1, ok ? C_GREEN : C_RED);
            textC(ok ? "PASS" : "FAIL", pill.x + 23, pill.y + 9, 10, ok ? C_GREEN : C_RED);
            vy = wrap(s.out.checks.line[i], rc.x + 68, vy + 1, rc.w - 82, 12, ok ? C_TXT : C_RED) + 3;
        }

        button({r.x + 30, r.y + r.h - 62, 220, 44}, "Play again  (X)", 'x');
        if (V.canFly)
        {
            button({r.x + r.w / 2 - 130, r.y + r.h - 62, 260, 44}, "Fly to next galaxy >  (F)", 'f', true, rgba(70, 60, 140, 255));
        }

        button({r.x + r.w - 270, r.y + r.h - 62, 240, 44}, "Campaign map  (Enter)", KEY_ENTER, true, rgba(40, 110, 80, 255));
    }

    void paintMenu()
    {
        Space::music(Space::MUSIC_MENU);
        float t = now();

        if (videoReady())
        {
            videoDraw(t, WHITE);
            menuShade();
        }
        else
        {
            spaceBackdrop();
        }

        const float X = 96;
        textSp("A GRAPH ALGORITHMS GAME", X, 112, 12, 4, C_DIM);
        bigTitle(X, 133, 66, 7);
        float pulse = 0.5f + 0.5f * std::sin(t * 2.0f);
        rect({X, 224, 64, 2}, fade(C_GOLD, 0.55f + 0.35f * pulse));
        textSp("THE ESCAPE NETWORK", X, 240, 15, 7, rgba(200, 170, 100, 255));
        const char* nm[5] = {"Campaign", "Instructions", "Settings", "Dev mode", "Quit"};
        const char* sb[5] = {"5 galaxies, 10 missions", "controls, heat and stars", "music, sound, scenes, progress", V.dev ? "dev mode is ON" : "password needed", ""};

        for (int i = 0; i < 5; i++)
        {
            Rect hit = {X - 18, 300.0f + i * 52, 470, 44};
            bool hot = hoverRect(hit) || i == V.sel;
            float h = hot ? 1.0f : 0.0f;

            if (hot)
            {
                rrect(hit, 8, fade(C_GOLD, 0.10f));
                rect({hit.x, hit.y + 8, 3, 28}, C_GOLD);
            }

            Color base = i == 4 ? rgba(150, 156, 184, 255) : (i == 3 && V.dev ? rgba(255, 158, 196, 255) : rgba(214, 218, 238, 255));
            text(nm[i], X + 12 * h, hit.y + 8, 23, lerpC(base, C_GOLD, h));

            if (hot && sb[i][0] != '\0')
            {
                text(sb[i], X + 270, hit.y + 16, 12, C_DIM);
            }

            hotRect(hit, KEY_PICK + i);
        }

        char b[64];
        float rx = WIN_W - 96.0f;
        const char* rn = ScoreManager::rankName(V.totalStars);
        text(rn, rx - textW(rn, 15), 656, 15, C_GOLD);
        rect({rx - 220, 684, 220, 3}, rgba(255, 255, 255, 40));
        rect({rx - 220, 684, 220 * clampf(V.totalStars / 30.0f, 0, 1), 3}, C_GOLD);
        snprintf(b, sizeof b, "%d / 30 stars", V.totalStars);
        text(b, rx - textW(b, 12), 694, 12, C_DIM);
        textSp("BFS  /  DFS  /  Dijkstra  /  Bellman-Ford  /  MST  /  Topo sort  /  Max flow", X, 714, 11, 2, rgba(150, 156, 184, 200));
        float hx = X;
        hx = hint(hx, 572, "Up / Down", "choose");
        hx = hint(hx, 572, "Enter", "select");
        hint(hx, 572, "M", Space::muted ? "sound off" : "mute");
    }

    void helpCard(Rect r, const char* title, const char** lines, int n)
    {
        StatePanel::card(r, title, C_CYAN);
        float y = r.y + 38;

        for (int i = 0; i < n; i++)
        {
            y = wrap(lines[i], r.x + 14, y, r.w - 28, 13, C_TXT) + 4;
        }
    }

    const int HELP_PAGES = 4;

    float bigKey(float x, float y, const char* k)
    {
        float w = textW(k, 16) + 22;

        if (w < 40)
        {
            w = 40;
        }

        rrect({x, y + 3, w, 36}, 8, rgba(0, 0, 0, 110));
        rrect({x, y, w, 36}, 8, rgba(52, 64, 112, 255));
        rrect({x, y, w, 20}, 8, rgba(82, 98, 156, 255));
        rrectLines({x, y, w, 36}, 8, 1.5f, rgba(150, 170, 230, 255));
        textC(k, x + w / 2, y + 18, 16, C_TXT);
        return w;
    }

    void helpRow(float y, const char* k1, const char* k2, const char* what)
    {
        float x = 80;
        x += bigKey(x, y, k1) + 8;

        if (k2 != nullptr)
        {
            text("or", x, y + 9, 14, C_DIM);
            x += 26;
            x += bigKey(x, y, k2) + 8;
        }

        text(what, 360, y + 8, 19, C_TXT);
    }

    void helpPageGame()
    {
        const char* t[3] = {"The thief escaped the vault and must cross the city to the Airfield. Districts are vertices and streets are edges.", "Weights are travel costs, arrows are one-way streets, and capacities limit how many cars a street can carry.", "There are 10 missions in 5 acts, one real algorithm each. You watch it work and YOU make its decisions."};
        float y = 112;

        for (int i = 0; i < 3; i++)
        {
            y = wrap(t[i], 80, y, 1080, 21, C_TXT) + 14;
        }

        text("HOW A MISSION WORKS", 80, 360, 14, C_GOLD);
        rect({80, 380, 60, 2}, C_GOLD);
        const char* hd[3] = {"READ", "DECIDE", "STEP"};
        const char* bd[3] = {"Look at the STATE PANEL on the right. It shows what the algorithm knows right now.", "When a decision appears, click a district or street, type a number, or press Y or N.", "Press Step (S) to see the algorithm's next state. Then repeat until the end."};

        for (int i = 0; i < 3; i++)
        {
            Rect r = {80 + i * 378.0f, 404, 356, 190};
            rrect(r, 14, rgba(14, 19, 40, 235));
            rrectLines(r, 14, 1.5f, fade(C_CYAN, 0.6f));
            circle({r.x + 40, r.y + 44}, 24, C_BTN);
            char n[2] = {(char)('1' + i), '\0'};
            textC(n, r.x + 40, r.y + 44, 26, C_GOLD);
            text(hd[i], r.x + 84, r.y + 30, 26, C_CYAN);
            wrap(bd[i], r.x + 20, r.y + 88, r.w - 40, 17, C_TXT);
        }

        text("Tie-break rule: when several answers are equally good, the default is the smallest letter or street number.", 80, 618, 16, C_DIM);
        text("But ANY correct answer is accepted, and the algorithm carries on from YOUR choice.", 80, 644, 16, C_DIM);
    }

    void helpPageControls()
    {
        helpRow(110, "Click", nullptr, "a district (orb) or a street (or its #label) when asked");
        helpRow(160, "S", "Space", "Step: show the next algorithm state");
        helpRow(210, "R", nullptr, "Run: the algorithm finishes alone (1 star at most)");
        helpRow(260, "X", nullptr, "Restart: back to the first state, heat and mistakes reset");
        helpRow(310, "Q", "Esc", "Map: back to the campaign map");
        helpRow(360, "P", nullptr, "Slide the right-hand STATE PANEL out and in");
        helpRow(410, "M", nullptr, "Mute or unmute all sound, on any screen");
        helpRow(460, "A-I", nullptr, "Pick a district by its letter");
        helpRow(510, "0-9", "Enter", "Type a number or a street #, then press Enter");
        helpRow(560, "Y", "N", "Answer yes or no questions");
        text("The mouse works for everything too: use the keypad and the YES / NO buttons.", 80, 626, 16, C_DIM);
    }

    void helpPageHeat()
    {
        text("HEAT", 80, 106, 14, C_GOLD);
        rect({80, 126, 40, 2}, C_GOLD);
        Rect bar = {80, 146, 520, 30};
        rrect(bar, 11, rgba(16, 20, 40, 255));
        rrect({bar.x, bar.y, bar.w * 0.45f, bar.h}, 11, C_PURPLE);
        rrectLines(bar, 11, 1.5f, rgba(120, 160, 230, 255));
        textC("HEAT  4 / 10", bar.x + bar.w / 2, bar.y + bar.h / 2, 14, WHITE);
        wrap("A wrong answer adds heat. If the bar gets full, you are CAUGHT: 0 stars, play again.", 80, 194, 520, 18, C_TXT);
        wrap("Route mission (2.1): every street you drive adds its cost to heat. Capacity = 1.5 x best cost + 2.", 80, 260, 520, 16, C_DIM);
        wrap("All other missions: each wrong answer adds 2 heat. Capacity is 10. Bellman-Ford never turns its negative weights into heat.", 80, 330, 520, 16, C_DIM);
        text("STARS", 660, 106, 14, C_GOLD);
        rect({660, 126, 40, 2}, C_GOLD);
        const char* sd[3] = {"No mistakes (and the best cost on the route)", "One mistake (route: cost up to 1.25 x best)", "Finished the mission, or you used Run"};

        for (int i = 0; i < 3; i++)
        {
            float y = 164 + i * 84.0f;
            Rect r = {660, y, 540, 68};
            rrect(r, 12, rgba(14, 19, 40, 235));
            rrectLines(r, 12, 1, fade(C_GOLD, 0.5f));

            for (int k = 0; k < 3; k++)
            {
                starFx(690 + k * 34.0f, y + 34, 13, k < 3 - i);
            }

            wrap(sd[i], 806, y + 16, 380, 15, C_TXT);
        }

        Rect unlock = {80, 440, 1120, 90};
        rrect(unlock, 12, rgba(14, 19, 40, 235));
        rrectLines(unlock, 12, 1, fade(C_CYAN, 0.5f));
        text("UNLOCKING", unlock.x + 20, unlock.y + 14, 13, C_CYAN);
        text("A mission opens when the one before it has at least 1 star.", unlock.x + 20, unlock.y + 42, 18, C_TXT);
        Rect fuel = {80, 548, 1120, 100};
        rrect(fuel, 12, rgba(40, 8, 10, 235));
        rrectLines(fuel, 12, 1.5f, fade(C_RED, 0.7f));
        text("SHIP FUEL", fuel.x + 20, fuel.y + 14, 13, C_RED);
        text("Clear both missions of an act to refuel the ship for the next galaxy.", fuel.x + 20, fuel.y + 42, 18, C_TXT);
        text("A locked galaxy shows FUEL INSUFFICIENT and a LOW FUEL meter.", fuel.x + 20, fuel.y + 68, 15, C_DIM);
    }

    void helpPageMap()
    {
        text("Every district and street shows its state by colour, shape and badge.", 80, 104, 18, C_TXT);
        const char* why[6] = {"not reached yet: dim orb, dotted street", "worked on now: pulsing ring, thick street", "waiting (queue, heap, candidate): dashed", "done with: thin solid street", "in the answer (path, tree, cut): double street", "refused (cycle, conflict): x marks"};

        for (int i = 0; i < 6; i++)
        {
            float y = 144 + i * 88.0f;
            Rect r = {80, y, 1120, 74};
            rrect(r, 12, rgba(14, 19, 40, 235));
            rrectLines(r, 12, 1, fade(C_CYAN, 0.35f));
            legendItem(110, y + 37, i);
            text(why[i], 420, y + 24, 21, C_TXT);
        }
    }

    void paintHelp()
    {
        Space::music(Space::MUSIC_MENU);
        spaceBackdrop();
        const char* title[HELP_PAGES] = {"THE GAME", "CONTROLS", "HEAT, STARS AND FUEL", "WHAT THE MAP SHOWS"};
        int pg = V.helpPage;
        text("INSTRUCTIONS", 40, 18, 28, C_GOLD);
        rect({40, 54, 64, 2}, C_GOLD);
        char b[48];
        snprintf(b, sizeof b, "Page %d of %d:  %s", pg + 1, HELP_PAGES, title[pg]);
        text(b, 340, 28, 18, C_CYAN);
        glassPanel({40, 74, 1200, 616}, C_CYAN);

        if (pg == 0)
        {
            helpPageGame();
        }
        else if (pg == 1)
        {
            helpPageControls();
        }
        else if (pg == 2)
        {
            helpPageHeat();
        }
        else
        {
            helpPageMap();
        }

        button({40, 704, 160, 44}, "< Back  (Esc)", KEY_ESC);
        button({330, 704, 170, 44}, "< Previous", KEY_LEFT, pg > 0, C_BTN, 16);
        button({780, 704, 170, 44}, "Next >", KEY_RIGHT, pg < HELP_PAGES - 1, rgba(40, 110, 80, 255), 16);

        for (int i = 0; i < HELP_PAGES; i++)
        {
            Rect d = {590 + i * 40.0f, 714, 28, 24};
            bool cur = i == pg;
            rrect(d, 12, cur ? C_GOLD : (hoverRect(d) ? C_BTNH : C_BTN));
            char n[2] = {(char)('1' + i), '\0'};
            textC(n, d.x + 14, d.y + 12, 13, cur ? BLACK : C_TXT);
            hotRect(d, '1' + i);
        }
    }

    void sketchGraph(const Graph& g, Rect box, int labelMode)
    {
        Color pen = rgba(58, 58, 70, 210);

        for (int e = 0; e < g.nE; e++)
        {
            const Vertex& a = g.v[g.e[e].from];
            const Vertex& b = g.v[g.e[e].to];
            Vec2 pa = {box.x + (a.x - 3) / 55.0f * box.w, box.y + (a.y - 1) / 12.0f * box.h};
            Vec2 pb = {box.x + (b.x - 3) / 55.0f * box.w, box.y + (b.y - 1) / 12.0f * box.h};
            float dx = pb.x - pa.x;
            float dy = pb.y - pa.y;
            float len = std::sqrt(dx * dx + dy * dy);

            if (len < 1)
            {
                continue;
            }

            float ux = dx / len;
            float uy = dy / len;
            Vec2 s = {pa.x + ux * 13, pa.y + uy * 13};
            Vec2 t = {pb.x - ux * 13, pb.y - uy * 13};
            line(s, t, 1.6f, pen);
            line({s.x + 0.8f, s.y + 0.6f}, {t.x + 0.6f, t.y + 0.8f}, 0.8f, fade(pen, 0.5f));

            if (g.e[e].directed)
            {
                line(t, {t.x - ux * 9 - uy * 5, t.y - uy * 9 + ux * 5}, 1.6f, pen);
                line(t, {t.x - ux * 9 + uy * 5, t.y - uy * 9 - ux * 5}, 1.6f, pen);
            }

            if (labelMode == LevelManager::LABEL_WEIGHT || labelMode == LevelManager::LABEL_FLOW)
            {
                char l[12];
                snprintf(l, sizeof l, "%d", labelMode == LevelManager::LABEL_WEIGHT ? g.e[e].weight : g.e[e].capacity);
                float k = g.e[e].directed ? 0.42f : 0.5f;
                textC(l, s.x + (t.x - s.x) * k - uy * 9, s.y + (t.y - s.y) * k + ux * 9, 15, rgba(150, 40, 50, 255), FONT_HAND);
            }
        }

        for (int v = 0; v < g.nV; v++)
        {
            Vec2 p = {box.x + (g.v[v].x - 3) / 55.0f * box.w, box.y + (g.v[v].y - 1) / 12.0f * box.h};
            ring(p, 11, 12.6f, 15, 370, 30, pen);
            char l[2] = {g.v[v].label, '\0'};
            textC(l, p.x, p.y - 1, 17, C_INK, FONT_HAND);
        }
    }

    int ruleAfter(float y)
    {
        return (int)((y - Notebook::RULE0) / Notebook::PITCH + 0.999f);
    }

    void paintBriefing()
    {
        Space::music(Space::MUSIC_MENU);
        const LevelManager::Level& L = *V.level;
        Notebook::ensure();
        paperDraw();
        char t[400];
        float lx = 112;
        float lw = 500;
        float up = 19;
        snprintf(t, sizeof t, "SEC_BRIEFING // ACT [%d] : MISSION [%s]", L.act, L.code);
        text(t, lx, Notebook::rule(0) - up, 17, C_PENCIL, FONT_HAND);
        text(L.title, lx, Notebook::rule(1) - 28, 30, C_INK, FONT_HAND);
        text(L.title, lx + 1, Notebook::rule(1) - 28, 30, C_INK, FONT_HAND);
        char story[600];
        story[0] = '\0';

        for (int i = 0; i < L.nStory; i++)
        {
            strcat(story, L.story[i]);
            strcat(story, " ");
        }

        char goals[480];
        joinLines(L.goal[0], sizeof L.goal[0], L.nGoal, goals, sizeof goals);

        float y = wrap(story, lx, Notebook::rule(2) - up, lw, 17, C_INK, FONT_HAND, true, Notebook::PITCH);
        int k = ruleAfter(y + up) ;
        text("YOUR JOB", lx, Notebook::rule(k) - 21, 20, C_MARGIN, FONT_HAND);
        k++;

        char* g = goals;

        while (g != nullptr && *g != '\0')
        {
            char* nl = strchr(g, '\n');

            if (nl != nullptr)
            {
                *nl = '\0';
            }

            text("-", lx, Notebook::rule(k) - up, 17, C_INK, FONT_HAND);
            y = wrap(g, lx + 16, Notebook::rule(k) - up, lw - 16, 17, C_INK, FONT_HAND, true, Notebook::PITCH);
            k = ruleAfter(y + up);
            g = nl != nullptr ? nl + 1 : nullptr;
        }

        float rx = 700;
        float rw = 500;
        snprintf(t, sizeof t, "ALGORITHM:  %s", L.algo);
        text(t, rx, Notebook::rule(0) - 21, 20, C_MARGIN, FONT_HAND);
        text("the city, as the scouts drew it:", rx, Notebook::rule(1) - up, 16, C_PENCIL, FONT_HAND);
        sketchGraph(L.g[0], {rx + 24, Notebook::rule(2) + 10, rw - 60, 200}, L.labelMode);
        text("HEAT AND STARS", rx, Notebook::rule(11) - 21, 20, C_MARGIN, FONT_HAND);

        if (L.route)
        {
            snprintf(t, sizeof t, "Route mission, all costs >= 0. Heat capacity = ceil(1.5 x %d) + 2 = %d. Every street you drive adds its cost to heat; a wrong answer adds %d. 3 stars: cost %d, no mistakes. 2 stars: cost <= %d and at most 1 mistake.", V.refCost, ScoreManager::routeCapacity(V.refCost), L.penalty, V.refCost, V.refCost * 5 / 4);
        }
        else
        {
            snprintf(t, sizeof t, "Heat capacity %d. Each wrong answer adds %d heat. Street weights never become heat. 3 stars: no mistakes. 2 stars: one mistake. 1 star: finished before the heat runs out.", L.fixedCap, L.penalty);
        }

        y = wrap(t, rx, Notebook::rule(12) - up, rw, 17, C_INK, FONT_HAND, true, Notebook::PITCH);
        k = ruleAfter(y + up);
        wrap("Heat full = caught (0 stars). Run finishes for 1 star. Ties: smallest letter first, but any correct answer counts.", rx, Notebook::rule(k) - up, rw, 16, C_PENCIL, FONT_HAND, true, Notebook::PITCH);

        gradV({0, 636, (float)WIN_W, 124}, rgba(12, 9, 6, 0), rgba(12, 9, 6, 226), 4);
        rect({0, 642, (float)WIN_W, 1}, rgba(255, 238, 200, 46));
        button({490, 660, 300, 48}, "START MISSION  (Enter)", KEY_ENTER, true, rgba(40, 110, 80, 255), 18);
        button({20, 662, 140, 44}, "< Back  (Esc)", KEY_ESC, true, C_BTN, 14);
        textC("Districts are orbs and streets are glowing lines: click them when the mission asks.", 640, 732, 16, rgba(240, 226, 190, 150), FONT_HAND);
    }

    int menu(int sel, int totalStars, bool dev)
    {
        V.dev = dev;
        V.sel = sel;
        V.totalStars = totalStars;
        return waitKey(paintMenu);
    }

    int help(int page)
    {
        V.helpPage = page;
        return waitKey(paintHelp);
    }

    int briefing(const LevelManager::Level& L, int refCost)
    {
        V.level = &L;
        V.refCost = refCost;
        return waitKey(paintBriefing);
    }

    int level(const StepController::Session& s, const char* typed)
    {
        V.s = &s;
        V.typed = typed;
        return waitKey(paintLevel);
    }

    void levelFrame(const StepController::Session& s)
    {
        V.s = &s;
        V.typed = "";
        showFor(paintLevel, 90);
    }

    int result(const StepController::Session& s, int stars, bool valid, bool canFly)
    {
        V.canFly = canFly;
        V.s = &s;
        V.typed = "";
        V.resultStars = stars;
        V.resultValid = valid;

        V.openedAt = scripted() ? now() - 5 : now();
        return waitKey(paintResult);
    }
}
