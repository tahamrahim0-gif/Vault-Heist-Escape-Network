#pragma once

#include <cmath>
#include <cstdio>
#include <cstring>
#include "Gfx.h"
#include "Space.h"
#include "Renderer.h"
#include "LevelManager.h"
#include "ScoreManager.h"

namespace GalaxyMap
{
    using namespace Gfx;

    const int NG = 5;
    const int ROUTE_N = 48;
    const int PATH_CAP = NG * (ROUTE_N + 30);
    const int NSPARK = 260;

    const int MODE_MAP = 0;
    const int MODE_PLANETS = 1;

    const int SC_NONE = -1;
    const int SC_ENTER = 0;
    const int SC_EXIT = 1;
    const int SC_TRAVEL = 2;
    const int SC_DENIED = 3;
    const int SC_RECHARGE = 4;

    const int GO_MENU = 0;
    const int GO_MISSION = 1;
    const int GO_DEV = 2;

    const float SIZE[NG] = {1.00f, 1.10f, 1.00f, 0.94f, 1.04f};

    struct Route
    {
        float x[ROUTE_N];
        float y[ROUTE_N];
        float s[ROUTE_N];
        float len;
    };

    struct Path
    {
        float x[PATH_CAP];
        float y[PATH_CAP];
        float s[PATH_CAP];
        int n;
        float len;
        float leave[NG];
        float arrive[NG];
    };

    struct Spark
    {
        float x;
        float y;
        float vx;
        float vy;
        float life;
        float max;
        float sz;
        Color c;
    };

    struct State
    {
        int mode;
        int sel;
        int act;
        int psel;
        int shipAt;
        unsigned announced;
        bool annLoaded;
        bool scenesOn;
        int forceLock;
        float gx[NG];
        float gy[NG];
        float gr[NG];
        float hot[NG];
        float lock[NG];
        float spin[NG];
        float burst[NG];
        Route rt[NG];
        Path path;
        Spark sp[NSPARK];
        int spHead;
        int rechargeIdx;
        float rechargeT;
        int scene;
        float u;
        float uPrev;
        float dur;
        int from;
        int to;
        float shipX;
        float shipY;
        float head;
        float thrust;
        float speed;
        float shipFade;
        float shake;
        float camX;
        float camY;
        float camZ;
        float shx;
        float shy;
        float last;
        float lastMX;
        float lastMY;
        int hotPrev;
        int sceneCount;
        float px[2];
        float py[2];
        float pr[2];
        float ps[2];
        int phot;
        const int* stars;
        const bool* unlocked;
        bool dev;
        char code[LevelManager::NUM_LEVELS][6];
        char title[LevelManager::NUM_LEVELS][32];
        char algo[LevelManager::NUM_LEVELS][48];
        char goal[LevelManager::NUM_LEVELS][420];
        char name[NG][48];
        char topic[NG][48];
    };

    State* M = nullptr;
    void (*onSave)() = nullptr;

    float lerp(float a, float b, float t)
    {
        return a + (b - a) * t;
    }

    float easeOut(float t)
    {
        t = Space::sat(t);
        return 1 - (1 - t) * (1 - t) * (1 - t);
    }

    float easeInOut(float t)
    {
        t = Space::sat(t);
        return t < 0.5f ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3.0f) / 2;
    }

    float backOut(float t)
    {
        t = Space::sat(t);
        float c1 = 1.70158f;
        float c3 = c1 + 1;
        return 1 + c3 * std::pow(t - 1, 3.0f) + c1 * std::pow(t - 1, 2.0f);
    }

    float bump(float x, float a, float b, float fi, float fo)
    {
        return Space::ease((x - a) / fi) * (1 - Space::ease((x - (b - fo)) / fo));
    }

    bool crossed(float a)
    {
        return M->uPrev < a && M->u >= a;
    }

    bool open(int g)
    {
        return M->unlocked[g * 2] && g != M->forceLock;
    }

    int frontier()
    {
        int f = 0;

        for (int g = 0; g < NG; g++)
        {
            if (open(g))
            {
                f = g;
            }
        }

        return f;
    }

    int cleared(int g)
    {
        return (M->stars[g * 2] > 0 ? 1 : 0) + (M->stars[g * 2 + 1] > 0 ? 1 : 0);
    }

    int actStars(int g)
    {
        return M->stars[g * 2] + M->stars[g * 2 + 1];
    }

    unsigned openMask()
    {
        unsigned m = 0;

        for (int g = 0; g < NG; g++)
        {
            if (open(g))
            {
                m |= 1u << g;
            }
        }

        return m;
    }

    void actParts(int act, char* name, char* topic)
    {
        const char* full = LevelManager::actName(act);
        const char* a = strstr(full, " - ");
        a = a != nullptr ? a + 3 : full;
        const char* p = strstr(a, " (");
        int n = p != nullptr ? (int)(p - a) : (int)strlen(a);
        snprintf(name, 48, "%.*s", n, a);
        snprintf(topic, 48, "%s", p != nullptr ? p + 2 : "");
        char* close = strchr(topic, ')');

        if (close != nullptr)
        {
            *close = '\0';
        }
    }

    void buildRoute(Route& r, int a, int b)
    {
        float dx = M->gx[b] - M->gx[a];
        float px[4] = {M->gx[a], M->gx[a] + dx * 0.48f, M->gx[b] - dx * 0.48f, M->gx[b]};
        float py[4] = {M->gy[a], M->gy[a], M->gy[b], M->gy[b]};
        r.len = 0;

        for (int i = 0; i < ROUTE_N; i++)
        {
            float t = (float)i / (ROUTE_N - 1);
            float u = 1 - t;
            r.x[i] = u * u * u * px[0] + 3 * u * u * t * px[1] + 3 * u * t * t * px[2] + t * t * t * px[3];
            r.y[i] = u * u * u * py[0] + 3 * u * u * t * py[1] + 3 * u * t * t * py[2] + t * t * t * py[3];

            if (i > 0)
            {
                float ex = r.x[i] - r.x[i - 1];
                float ey = r.y[i] - r.y[i - 1];
                r.len += std::sqrt(ex * ex + ey * ey);
            }

            r.s[i] = r.len;
        }
    }

    void routeAt(const Route& r, float d, float& x, float& y, float& ang)
    {
        d = clampf(d, 0, r.len);
        int i = 1;

        while (i < ROUTE_N - 1 && r.s[i] < d)
        {
            i++;
        }

        float s0 = r.s[i - 1];
        float s1 = r.s[i];
        float f = s1 > s0 ? (d - s0) / (s1 - s0) : 0;
        x = r.x[i - 1] + (r.x[i] - r.x[i - 1]) * f;
        y = r.y[i - 1] + (r.y[i] - r.y[i - 1]) * f;
        ang = std::atan2(r.y[i] - r.y[i - 1], r.x[i] - r.x[i - 1]);
    }

    void init(const int* stars, const bool* unlocked, bool dev)
    {
        if (M == nullptr)
        {
            M = new State;
            M->mode = MODE_MAP;
            M->sel = 0;
            M->act = 0;
            M->psel = 0;
            M->shipAt = 0;
            M->announced = 0;
            M->annLoaded = false;
            M->scenesOn = true;
            M->forceLock = -1;
            M->spHead = 0;
            M->rechargeIdx = -1;
            M->rechargeT = 99;
            M->scene = SC_NONE;
            M->u = 0;
            M->uPrev = 0;
            M->dur = 1;
            M->head = 0;
            M->last = now();
            M->lastMX = -9999;
            M->lastMY = -9999;
            M->hotPrev = -1;
            M->sceneCount = 0;
            M->phot = -1;
            float R = 256 * 0.29f;

            for (int i = 0; i < NG; i++)
            {
                float zig = (i & 1) ? 1.0f : -1.0f;
                M->gx[i] = 128 + i * 256.0f;
                M->gr[i] = R * SIZE[i];
                M->gy[i] = 118 + 282 + zig * 564 * 0.07f - R * 0.30f;
                M->hot[i] = 0;
                M->spin[i] = Space::galaxy(i + 1).spin0;
                M->burst[i] = 0;
                actParts(i + 1, M->name[i], M->topic[i]);
            }

            for (int i = 0; i < NG - 1; i++)
            {
                buildRoute(M->rt[i], i, i + 1);
            }

            for (int i = 0; i < NSPARK; i++)
            {
                M->sp[i].life = 0;
            }

            LevelManager::Level* L = new LevelManager::Level;

            for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
            {
                LevelManager::loadLevel(i, *L);
                snprintf(M->code[i], 6, "%s", L->code);
                snprintf(M->title[i], 32, "%s", L->title);
                snprintf(M->algo[i], 48, "%s", L->algo);
                M->goal[i][0] = '\0';
                Renderer::joinLines(&L->goal[0][0], 104, L->nGoal, M->goal[i], 420);
            }

            delete L;
        }

        M->stars = stars;
        M->unlocked = unlocked;
        M->dev = dev;

        if (!M->annLoaded)
        {
            M->announced = openMask();
            M->annLoaded = true;
        }

        for (int i = 0; i < NG; i++)
        {
            M->lock[i] = open(i) || (M->announced & (1u << i)) == 0 ? (open(i) ? 0.0f : 1.0f) : 0.0f;
        }

        if (M->shipAt > frontier())
        {
            M->shipAt = frontier();
        }
    }

    float portR(int g)
    {
        return M->gr[g] * 1.30f;
    }

    void portPos(int g, int side, float& x, float& y, float& ang)
    {
        float a;

        if (side == 1 && g < NG - 1)
        {
            routeAt(M->rt[g], portR(g), x, y, a);
        }
        else if (side == 0 && g > 0)
        {
            routeAt(M->rt[g - 1], M->rt[g - 1].len - portR(g), x, y, a);
        }
        else
        {
            x = M->gx[g] + (side ? 1 : -1) * portR(g);
            y = M->gy[g];
        }

        ang = std::atan2(y - M->gy[g], x - M->gx[g]);
    }

    int parkSide(int g)
    {
        return g < NG - 1 ? 1 : 0;
    }

    void pAdd(Path& p, float x, float y)
    {
        if (p.n >= PATH_CAP)
        {
            return;
        }

        if (p.n > 0)
        {
            float ex = x - p.x[p.n - 1];
            float ey = y - p.y[p.n - 1];
            p.len += std::sqrt(ex * ex + ey * ey);
        }

        p.x[p.n] = x;
        p.y[p.n] = y;
        p.s[p.n] = p.len;
        p.n++;
    }

    void pArc(Path& p, int g, int s0, int s1)
    {
        float x0;
        float y0;
        float a0;
        float x1;
        float y1;
        float a1;
        portPos(g, s0, x0, y0, a0);
        portPos(g, s1, x1, y1, a1);
        float r = std::sqrt((x0 - M->gx[g]) * (x0 - M->gx[g]) + (y0 - M->gy[g]) * (y0 - M->gy[g]));
        float d = a1 - a0;

        while (d > Space::PI)
        {
            d -= Space::TAU;
        }

        while (d < -Space::PI)
        {
            d += Space::TAU;
        }

        float mid = a0 + d * 0.5f;

        if (std::sin(mid) < 0 && std::fabs(d) < 1.6f * Space::PI)
        {
            d = d > 0 ? d - Space::TAU : d + Space::TAU;
        }

        for (int i = 1; i <= 18; i++)
        {
            float a = a0 + d * i / 18;
            pAdd(p, M->gx[g] + std::cos(a) * r, M->gy[g] + std::sin(a) * r);
        }
    }

    void pRoute(Path& p, int ri, float d0, float d1)
    {
        const Route& r = M->rt[ri];
        float x;
        float y;
        float a;
        routeAt(r, d0, x, y, a);
        pAdd(p, x, y);

        if (d1 >= d0)
        {
            for (int i = 0; i < ROUTE_N; i++)
            {
                if (r.s[i] > d0 + 1 && r.s[i] < d1 - 1)
                {
                    pAdd(p, r.x[i], r.y[i]);
                }
            }
        }
        else
        {
            for (int i = ROUTE_N - 1; i >= 0; i--)
            {
                if (r.s[i] < d0 - 1 && r.s[i] > d1 + 1)
                {
                    pAdd(p, r.x[i], r.y[i]);
                }
            }
        }

        routeAt(r, d1, x, y, a);
        pAdd(p, x, y);
    }

    void buildPath(Path& p, int from, int to)
    {
        p.n = 0;
        p.len = 0;

        for (int i = 0; i < NG; i++)
        {
            p.leave[i] = 0;
            p.arrive[i] = 0;
        }

        int side = parkSide(from);
        float x;
        float y;
        float a;
        portPos(from, side, x, y, a);
        pAdd(p, x, y);

        if (from == to)
        {
            return;
        }

        int cur = from;
        int dir = to > from ? 1 : -1;

        while (cur != to)
        {
            int ex = dir > 0 ? 1 : 0;

            if (side != ex)
            {
                pArc(p, cur, side, ex);
            }

            p.leave[cur] = p.len;
            int ri = dir > 0 ? cur : cur - 1;
            int nx = cur + dir;

            if (dir > 0)
            {
                pRoute(p, ri, portR(cur), M->rt[ri].len - portR(nx));
            }
            else
            {
                pRoute(p, ri, M->rt[ri].len - portR(cur), portR(nx));
            }

            cur = nx;
            side = dir > 0 ? 0 : 1;
            p.arrive[cur] = p.len;
        }

        if (side != parkSide(to))
        {
            pArc(p, to, side, parkSide(to));
        }
    }

    void pathAt(const Path& p, float d, float& x, float& y, float& ang)
    {
        if (p.n < 2)
        {
            x = p.n > 0 ? p.x[0] : 0;
            y = p.n > 0 ? p.y[0] : 0;
            ang = 0;
            return;
        }

        d = clampf(d, 0, p.len);
        int i = 1;

        while (i < p.n - 1 && p.s[i] < d)
        {
            i++;
        }

        float s0 = p.s[i - 1];
        float s1 = p.s[i];
        float f = s1 > s0 ? (d - s0) / (s1 - s0) : 0;
        x = p.x[i - 1] + (p.x[i] - p.x[i - 1]) * f;
        y = p.y[i - 1] + (p.y[i] - p.y[i - 1]) * f;
        int j0 = i - 3 < 0 ? 0 : i - 3;
        int j1 = i + 2 >= p.n ? p.n - 1 : i + 2;
        ang = std::atan2(p.y[j1] - p.y[j0], p.x[j1] - p.x[j0]);
    }

    void emit(float x, float y, float vx, float vy, float life, float sz, Color c)
    {
        Spark& s = M->sp[M->spHead];
        M->spHead = (M->spHead + 1) % NSPARK;
        s.x = x;
        s.y = y;
        s.vx = vx;
        s.vy = vy;
        s.life = life;
        s.max = life;
        s.sz = sz;
        s.c = c;
    }

    void updateSparks(float dt)
    {
        for (int i = 0; i < NSPARK; i++)
        {
            Spark& s = M->sp[i];

            if (s.life <= 0)
            {
                continue;
            }

            s.life -= dt;
            s.x += s.vx * dt;
            s.y += s.vy * dt;
            s.vx *= 1 - 1.2f * dt;
            s.vy *= 1 - 1.2f * dt;
        }
    }

    void clearSparks()
    {
        for (int i = 0; i < NSPARK; i++)
        {
            M->sp[i].life = 0;
        }
    }

    void drawSparks()
    {
        for (int i = 0; i < NSPARK; i++)
        {
            const Spark& s = M->sp[i];

            if (s.life <= 0)
            {
                continue;
            }

            float k = s.life / s.max;
            Space::quadPx(Space::T_GLOW, s.x, s.y, s.sz * (0.5f + k) * 2.6f, s.sz * (0.5f + k) * 2.6f, 0, Space::al(s.c, k * k * 0.85f), Space::B_ADD);
        }
    }

    void triggerRecharge(int g)
    {
        M->rechargeIdx = g;
        M->rechargeT = 0;
        M->announced |= 1u << g;
        Space::play(Space::S_CHIME, 0.9f);
        Space::play(Space::S_PING, 0.6f);

        if (onSave != nullptr)
        {
            onSave();
        }
    }

    void update(float dt)
    {
        float T = now();
        float mx = S->mx;
        float my = S->my;
        bool moved = std::fabs(mx - M->lastMX) + std::fabs(my - M->lastMY) > 0.5f;
        M->lastMX = mx;
        M->lastMY = my;

        if (M->mode == MODE_MAP && M->scene == SC_NONE && moved)
        {
            for (int i = 0; i < NG; i++)
            {
                float dx = mx - M->gx[i];
                float dy = my - M->gy[i];

                if (dx * dx + dy * dy <= M->gr[i] * M->gr[i] * 1.5f)
                {
                    M->sel = i;
                }
            }
        }

        if (M->mode == MODE_MAP && M->scene == SC_NONE && M->sel != M->hotPrev)
        {
            Space::play(Space::S_HOVER, 0.45f);
            M->hotPrev = M->sel;
        }

        for (int i = 0; i < NG; i++)
        {
            float ht = (M->mode == MODE_MAP && M->scene == SC_NONE && i == M->sel) ? 1.0f : 0.0f;
            M->hot[i] += (ht - M->hot[i]) * clampf(dt * 8, 0, 1);
            float lt = open(i) ? 0.0f : 1.0f;

            if (M->rechargeIdx == i && M->rechargeT < 0.9f)
            {
                lt = 1;
            }

            M->lock[i] += (lt - M->lock[i]) * clampf(dt * (lt < M->lock[i] ? 3.0f : 6.0f), 0, 1);
            float boost = 1 + 2.5f * M->hot[i];

            if ((M->scene == SC_ENTER || M->scene == SC_EXIT) && i == M->to)
            {
                boost += 7 * Space::sat(M->u / 0.5f);
            }

            M->spin[i] += dt * Space::styleFor(i + 1).spin * boost;
            M->burst[i] = std::fmax(0, M->burst[i] - dt * 0.8f);
        }

        if (M->rechargeIdx >= 0)
        {
            M->rechargeT += dt;

            if (M->rechargeT > 4)
            {
                M->rechargeIdx = -1;
            }
        }

        if (M->mode == MODE_MAP && M->scene == SC_NONE && M->rechargeIdx < 0 && !M->dev)
        {
            for (int i = 1; i < NG; i++)
            {
                if (open(i) && (M->announced & (1u << i)) == 0)
                {
                    triggerRecharge(i);
                    break;
                }
            }
        }

        float sx0;
        float sy0;
        float pa;
        portPos(M->shipAt, parkSide(M->shipAt), sx0, sy0, pa);
        float bob = 4 * std::sin(T * 1.7f);
        M->shipX = sx0;
        M->shipY = sy0 + bob;
        M->head += (-0.12f + 0.07f * std::sin(T * 1.1f) - M->head) * clampf(dt * 5, 0, 1);
        M->thrust = 0.14f + 0.04f * std::sin(T * 3);
        M->speed = 0;
        M->shipFade = 1;
        M->shake = 0;
        float kc = 0;
        float u = M->u;
        float uu = M->mode == MODE_PLANETS && M->scene == SC_NONE ? 1.0f : ((M->scene == SC_ENTER || M->scene == SC_EXIT) ? u : 0.0f);

        if (M->scene == SC_ENTER || M->scene == SC_EXIT || (M->mode == MODE_PLANETS && M->scene == SC_NONE))
        {
            M->shipFade = 1 - Space::ease(uu / (M->shipAt == M->to ? 0.2f : 0.28f));
        }

        if (M->scene == SC_TRAVEL || M->scene == SC_DENIED)
        {
            int to = M->to;

            if (M->scene == SC_DENIED)
            {
                to = frontier() + 1;

                if (to >= NG)
                {
                    to = NG - 1;
                }
            }

            buildPath(M->path, M->shipAt, to);
            const Path& P = M->path;
            float d = 0;
            float tf = 0;
            float x;
            float y;
            float a;
            float want = M->head;

            if (M->scene == SC_TRAVEL)
            {
                float ph = Space::sat((u - 0.14f) / 0.72f);
                d = P.len * Space::ease(ph);
                M->speed = 6 * ph * (1 - ph) / 1.5f;
                kc = bump(u, 0.0f, 1.0f, 0.14f, 0.14f);
                tf = u < 0.14f ? Space::ease(u / 0.14f) * 0.5f : 0.5f + 0.5f * M->speed;

                if (u > 0.86f)
                {
                    tf = lerp(0.5f, 0.15f, Space::ease((u - 0.86f) / 0.14f)) * (0.3f + M->speed);
                }

                pathAt(P, d, x, y, a);
                want = a;
                M->shipX = x;
                M->shipY = y + (u < 0.14f ? bob * (1 - u / 0.14f) : 0);
            }
            else
            {
                int f = frontier();
                float D = lerp(P.leave[f], P.arrive[f + 1 < NG ? f + 1 : f], 0.5f);

                if (D < 1)
                {
                    D = P.len * 0.4f;
                }

                kc = bump(u, 0.0f, 1.0f, 0.12f, 0.12f);

                if (u < 0.56f)
                {
                    float q = Space::sat((u - 0.07f) / 0.33f);
                    d = D * Space::ease(q);
                    M->speed = u < 0.07f ? 0 : 6 * q * (1 - q) / 1.5f;
                }
                else
                {
                    float q = Space::sat((u - 0.56f) / 0.36f);
                    d = D * (1 - Space::ease(q));
                    M->speed = 0.5f * 6 * q * (1 - q) / 1.5f;
                }

                pathAt(P, d, x, y, a);
                float turn = Space::ease((u - 0.46f) / 0.12f);
                want = a + Space::PI * turn;
                M->shipX = x;
                M->shipY = y + bob * (u < 0.07f || u > 0.9f ? 1.0f : 0.3f);

                if (u < 0.07f)
                {
                    tf = Space::ease(u / 0.07f) * 0.6f;
                }
                else if (u < 0.25f)
                {
                    tf = 0.7f;
                }
                else if (u < 0.46f)
                {
                    tf = 0.75f * (1 - Space::ease((u - 0.25f) / 0.21f)) * (Space::hash((int)(T * 16)) < 0.4f ? 0.15f : 1.0f);
                }
                else
                {
                    tf = u < 0.56f ? 0.08f : 0.35f;
                }

                M->shake = bump(u, 0.25f, 0.50f, 0.04f, 0.10f);

                if (u > 0.5f && u < 0.54f)
                {
                    M->shake = 0.4f;
                }
            }

            float dh = want - M->head;

            while (dh > Space::PI)
            {
                dh -= Space::TAU;
            }

            while (dh < -Space::PI)
            {
                dh += Space::TAU;
            }

            M->head += dh * clampf(dt * (M->scene == SC_DENIED ? 6.0f : 9.0f), 0, 1);
            M->thrust = tf;
            M->shipFade = 1;
            Space::engine(M->scene == SC_TRAVEL ? 0.25f + 0.75f * M->thrust : 0.2f + 0.5f * M->thrust);
        }
        else
        {
            Space::engine(0);
        }

        M->camX = WIN_W / 2.0f;
        M->camY = WIN_H / 2.0f;
        M->camZ = 1;
        M->shx = 0;
        M->shy = 0;
        int n = (int)(T * 50);

        if (M->scene == SC_TRAVEL || M->scene == SC_DENIED)
        {
            M->camZ = lerp(1.0f, 1.9f, Space::ease(kc));
            M->camX = lerp(WIN_W / 2.0f, M->shipX, Space::ease(kc));
            M->camY = lerp(WIN_H / 2.0f, M->shipY, Space::ease(kc));
            float amp = (M->scene == SC_TRAVEL ? 3.5f * M->speed : 2.5f * M->shake) * Space::ease(kc);
            M->shx = (Space::hash(n) - 0.5f) * 2 * amp;
            M->shy = (Space::hash(n + 17) - 0.5f) * 2 * amp;
        }
        else if (M->scene == SC_ENTER || M->scene == SC_EXIT)
        {
            float w = Space::ease((u - 0.06f) / 0.30f) * (1 - Space::ease((u - 0.60f) / 0.30f));
            M->camZ = std::pow(16.0f, easeInOut(Space::sat(u / 0.62f)));
            float kk = Space::ease(u / 0.35f);
            M->camX = lerp(WIN_W / 2.0f, M->gx[M->to], kk);
            M->camY = lerp(WIN_H / 2.0f, M->gy[M->to], kk);
            M->shx = (Space::hash(n) - 0.5f) * 10 * w;
            M->shy = (Space::hash(n + 5) - 0.5f) * 10 * w;
        }
        else if (M->mode == MODE_PLANETS)
        {
            M->camZ = 16;
            M->camX = M->gx[M->act];
            M->camY = M->gy[M->act];
        }

        if (M->shipFade > 0.2f && M->thrust > 0.12f)
        {
            float zz = M->camZ;
            int cnt = (int)(M->thrust * dt * 160 + Space::hash((int)(T * 60)));
            float cs = std::cos(M->head);
            float sn = std::sin(M->head);
            float len = 44;

            for (int k = 0; k < cnt; k++)
            {
                float e = (k & 1) ? 1.0f : -1.0f;
                float bx = M->shipX - cs * len * 0.46f / zz - sn * e * len * 0.085f / zz;
                float by = M->shipY - sn * len * 0.46f / zz + cs * e * len * 0.085f / zz;
                float spd = 30 + 70 * M->thrust;
                emit(bx, by, -cs * spd + (Space::hash((int)(T * 91) + k) - 0.5f) * 30, -sn * spd + (Space::hash((int)(T * 73) + k * 3) - 0.5f) * 30, 0.45f + 0.5f * Space::hash((int)(T * 57) + k), 5 + 5 * M->thrust, k % 3 ? rgba(255, 170, 80, 255) : rgba(120, 220, 255, 255));
            }
        }

        updateSparks(dt);
    }

    void drawRoutes(float alpha)
    {
        float T = now();

        for (int i = 0; i < NG - 1; i++)
        {
            bool op = open(i + 1);
            const Route& r = M->rt[i];
            Color ca = op ? Space::styleFor(i + 1).a : Space::grey(Space::styleFor(i + 1).a, 0.85f);
            Color cb = op ? Space::styleFor(i + 2).a : Space::grey(Space::styleFor(i + 2).a, 0.85f);

            if (op)
            {
                for (int k = 0; k < ROUTE_N - 1; k++)
                {
                    Space::lineW(r.x[k], r.y[k], r.x[k + 1], r.y[k + 1], 5, Space::al(Space::mix(ca, cb, (float)k / ROUTE_N), 0.09f * alpha), Space::al(Space::mix(ca, cb, (float)(k + 1) / ROUTE_N), 0.09f * alpha), Space::B_ADD);
                }
            }

            float sp = 16;
            float off = std::fmod(T * (op ? 16.0f : 5.0f), sp);

            for (float d = off; d < r.len; d += sp)
            {
                float x;
                float y;
                float a;
                routeAt(r, d, x, y, a);
                float e = Space::ease(d / 46) * Space::ease((r.len - d) / 46);
                Color c = Space::mix(ca, cb, d / r.len);
                Space::quadPx(Space::T_DOT, x, y, op ? 5.0f : 3.4f, op ? 5.0f : 3.4f, 0, Space::al(c, (op ? 0.85f : 0.38f) * e * alpha), Space::B_ADD);

                if (op)
                {
                    Space::quadPx(Space::T_GLOW, x, y, 15, 15, 0, Space::al(c, 0.20f * e * alpha), Space::B_ADD);
                }
            }

            if (op)
            {
                for (int j = 0; j < 2; j++)
                {
                    float d = std::fmod(T * 55.0f + j * r.len * 0.5f, r.len);
                    float x;
                    float y;
                    float a;
                    routeAt(r, d, x, y, a);
                    Space::quadPx(Space::T_GLOW, x, y, 26, 26, 0, Space::al(WHITE, 0.55f * alpha), Space::B_ADD);
                }
            }
        }

        Space::flush();
    }

    void planetLayout(float t)
    {
        float maxRy = (WIN_H - 300) * 0.5f;
        float asp = (float)WIN_W / WIN_H * 0.95f;
        float cx = WIN_W / 2.0f;
        float cy = 118 + (WIN_H - 118 - 70) * 0.5f;

        for (int k = 0; k < 2; k++)
        {
            float ry = maxRy * (0.40f + 0.60f * k);
            float rx = ry * asp;
            float th = -1.2f + k * 2.399f + t * 0.05f;
            M->px[k] = cx + rx * std::cos(th);
            M->py[k] = cy + ry * std::sin(th);
            M->pr[k] = 31;
        }
    }

    void drawPlanets(int g, float uu)
    {
        float T = now();
        float appear = Space::ease((uu - 0.50f) / 0.5f);

        if (appear <= 0)
        {
            M->ps[0] = 0;
            M->ps[1] = 0;
            return;
        }

        planetLayout(T);
        Space::Style st = Space::styleFor(g + 1);
        float maxRy = (WIN_H - 300) * 0.5f;
        float asp = (float)WIN_W / WIN_H * 0.95f;
        float cx = WIN_W / 2.0f;
        float cy = 118 + (WIN_H - 118 - 70) * 0.5f;
        Space::camScreen();

        for (int k = 0; k < 2; k++)
        {
            float ry = maxRy * (0.40f + 0.60f * k);
            Space::ellipse(cx, cy, ry * asp * appear, ry * appear, 0, 72, 1.2f, Space::al(st.a, 0.16f * appear));
        }

        float sunK = backOut(Space::sat((uu - 0.50f) / 0.22f));
        float sr = 40 * sunK;
        Space::quadScr(Space::T_GLOW, cx, cy, sr * 4.6f, sr * 4.6f, 0, Space::al(st.b, 0.30f * appear), Space::B_ADD);
        Space::quadScr(Space::T_GLOW, cx, cy, sr * 2.4f, sr * 2.4f, 0, Space::al(st.a, 0.55f * appear), Space::B_ADD);
        Space::quadScr(Space::T_GLOW, cx, cy, sr, sr, 0, Space::al(WHITE, 0.85f * appear), Space::B_ADD);
        Space::quadScr(Space::T_STAR4, cx, cy, sr * 2.2f, sr * 2.2f, T * 0.2f, Space::al(st.c, 0.6f * appear), Space::B_ADD);
        Space::flush();
        int nextK = -1;

        for (int k = 0; k < 2; k++)
        {
            int i = g * 2 + k;

            if (M->unlocked[i] && M->stars[i] == 0)
            {
                nextK = k;
                break;
            }
        }

        for (int k = 0; k < 2; k++)
        {
            float tk = backOut(Space::sat(((uu - 0.55f) / 0.45f) * 1.08f - k * 0.04f));
            M->ps[k] = tk;

            if (tk <= 0.001f)
            {
                continue;
            }

            float fx0 = lerp(cx, M->px[k], easeOut(Space::sat(tk)));
            float fy0 = lerp(cy, M->py[k], easeOut(Space::sat(tk)));
            M->px[k] = fx0;
            M->py[k] = fy0;
            int i = g * 2 + k;
            bool op = M->unlocked[i];
            bool hot = k == M->phot;
            float r = M->pr[k] * tk * (1 + (hot ? 0.12f : 0.0f));

            if (k == nextK)
            {
                for (int j = 0; j < 2; j++)
                {
                    float ph = std::fmod(T * 0.6f + j * 0.5f, 1.0f);
                    Space::ellipse(fx0, fy0, r * (1.5f + ph * 1.1f), r * (1.5f + ph * 1.1f), 0, 40, 1.6f, Space::al(st.a, 0.6f * (1 - ph) * appear));
                }

                Space::flush();
            }

            Color mark = M->stars[i] >= 3 ? rgba(255, 210, 90, 255) : rgba(90, 235, 150, 255);
            Space::drawPlanet(fx0, fy0, r, Space::planetLook(g + 1, k + 1), !op ? 0 : (M->stars[i] > 0 ? 2 : 1), mark, hot ? 1.0f : 0.4f + 0.3f * std::sin(T * 2 + k), appear);

            if (hot)
            {
                Space::ellipse(fx0, fy0, r * 1.55f, r * 1.55f, 0, 40, 1.6f, Space::al(WHITE, 0.8f * appear));
                Space::flush();
            }

            if (!op)
            {
                Space::drawLock(fx0, fy0, r * 0.95f, rgba(236, 138, 84, 255), 0.95f * appear);
            }
        }
    }

    void drawScene(float uu, int A)
    {
        float T = now();
        float oA = 1 - Space::ease(uu / 0.28f);
        float aA = 1 - Space::ease((uu - 0.50f) / 0.12f);
        float tk = Space::ease((uu - 0.4f) / 0.4f);
        Color nA = rgba(60, 110, 255, 255);
        Color nB = rgba(170, 60, 220, 255);

        if (A >= 0)
        {
            nA = Space::mix(nA, Space::styleFor(A + 1).a, tk);
            nB = Space::mix(nB, Space::styleFor(A + 1).b, tk);
        }

        float warp = 0;
        float dx = 0;
        float dy = 0;
        bool zoomScene = M->scene == SC_ENTER || M->scene == SC_EXIT;
        bool fly = M->scene == SC_TRAVEL || M->scene == SC_DENIED;

        if (zoomScene)
        {
            warp = Space::ease((uu - 0.06f) / 0.30f) * (1 - Space::ease((uu - 0.60f) / 0.30f));
        }

        if (fly)
        {
            warp = M->speed * (M->scene == SC_TRAVEL ? 0.55f : 0.40f);
            dx = std::cos(M->head);
            dy = std::sin(M->head);
        }

        Space::backdrop(nA, nB, M->camX, M->camY, M->camZ, warp, WIN_W / 2.0f, WIN_H / 2.0f, dx, dy);
        Space::setCam(M->camX, M->camY, M->camZ, M->shx, M->shy);
        bool inside = zoomScene || (M->mode == MODE_PLANETS && M->scene == SC_NONE);

        if (oA > 0.01f)
        {
            drawRoutes(oA);
        }

        for (int i = 0; i < NG; i++)
        {
            float a = (i == A && inside) ? aA : oA;
            Space::drawGalaxy(i + 1, M->gx[i], M->gy[i], M->gr[i], M->hot[i], M->lock[i], a, M->spin[i], M->burst[i]);
        }

        if (M->rechargeIdx >= 0 && M->rechargeT < 3.0f)
        {
            int g = M->rechargeIdx;

            for (int j = 0; j < 3; j++)
            {
                float ph = Space::sat((M->rechargeT - 0.9f - j * 0.28f) / 1.4f);

                if (ph > 0 && ph < 1)
                {
                    Space::ellipseW(M->gx[g], M->gy[g], M->gr[g] * (1.1f + ph * 1.6f), M->gr[g] * (1.1f + ph * 1.6f), 0, 0, Space::TAU, 56, 3.0f, Space::al(rgba(90, 255, 150, 255), 0.8f * (1 - ph) * oA));
                }
            }

            Space::quadW(Space::T_GLOW, M->gx[g], M->gy[g], M->gr[g] * 3.4f, M->gr[g] * 3.4f, 0, Space::al(rgba(90, 255, 150, 255), 0.28f * bump(M->rechargeT, 0.8f, 2.6f, 0.3f, 1.2f) * oA), Space::B_ADD);
            Space::flush();
        }

        if (M->mode == MODE_MAP && M->scene == SC_NONE)
        {
            int g = M->sel;
            Color c = M->lock[g] > 0.5f ? rgba(255, 150, 100, 255) : rgba(200, 240, 255, 255);
            float pr = 0.5f + 0.5f * std::sin(T * 4);

            for (int k = 0; k < 4; k++)
            {
                float a0 = k * Space::PI / 2 + T * 0.4f;
                Space::ellipseW(M->gx[g], M->gy[g], M->gr[g] * 1.42f, M->gr[g] * 1.42f, 0, a0, a0 + 0.9f, 12, 2.2f, Space::al(c, 0.55f + 0.35f * pr));
            }

            Space::flush();
        }

        for (int i = 0; i < NG; i++)
        {
            if (M->lock[i] > 0.02f && oA > 0.01f)
            {
                float X;
                float Y;
                Space::toScreen(M->gx[i], M->gy[i], X, Y);
                float rs = M->gr[i] * M->camZ;
                Space::staticNoise(X, Y, rs * 0.95f, 70, M->lock[i] * oA * 0.9f);
                Space::drawLock(X, Y - rs * 0.08f + 3 * std::sin(T * 1.6f + i), rs * 0.46f, rgba(236, 138, 84, 255), M->lock[i] * oA * (0.8f + 0.2f * std::sin(T * 5 + i)));
            }
        }

        drawSparks();
        Space::flush();

        if (M->shipFade > 0.01f)
        {
            float X;
            float Y;
            Space::toScreen(M->shipX, M->shipY, X, Y);
            float k = fly ? 1.0f + 0.45f * Space::ease(Space::sat(M->camZ - 1)) : 1.0f;
            float jx = 0;
            float jy = 0;

            if (M->scene == SC_DENIED && M->shake > 0)
            {
                int n = (int)(T * 45);
                jx = (Space::hash(n) - 0.5f) * 7 * M->shake;
                jy = (Space::hash(n + 99) - 0.5f) * 7 * M->shake;
            }

            float flick = M->shake > 0.05f ? (Space::hash((int)(T * 22)) < 0.5f ? 0.25f : 1.0f) : 0.85f + 0.15f * std::sin(T * 47);
            Space::camScreen();
            Space::drawShip(X + jx, Y + jy, M->head, 44 * k, M->thrust, flick, M->shipFade);
        }

        if (A >= 0 && inside)
        {
            drawPlanets(A, uu);
        }

        Space::camScreen();

        if (zoomScene && A >= 0)
        {
            float f = Space::sat(1 - std::fabs(uu - 0.52f) / 0.13f);
            f = f * f * (3 - 2 * f);
            Color fc = Space::mix(WHITE, Space::styleFor(A + 1).c, 0.28f);
            rect({0, 0, (float)WIN_W, (float)WIN_H}, Space::al(fc, f * 0.95f));
        }

        if (M->scene == SC_DENIED)
        {
            float u = M->u;
            float w = bump(u, 0.28f, 0.64f, 0.03f, 0.05f);
            float pulse = 0.5f + 0.5f * std::sin((u - 0.28f) * M->dur * 8.8f);
            Color rc = rgba(255, 30, 30, 255);
            float a = w * (0.05f + 0.13f * pulse);
            rect({0, 0, (float)WIN_W, (float)WIN_H}, Space::al(rc, a));
            float e = 170;

            for (int k = 0; k < 17; k++)
            {
                float f = 1 - k / 17.0f;
                Color c = Space::al(rc, a * 3 * f * f / 6);
                rect({k * 10.0f, 0, 10, (float)WIN_H}, c);
                rect({WIN_W - (k + 1) * 10.0f, 0, 10, (float)WIN_H}, c);
                rect({0, k * 10.0f, (float)WIN_W, 10}, c);
                rect({0, WIN_H - (k + 1) * 10.0f, (float)WIN_W, 10}, c);
            }

            (void)e;
        }
    }

    void pill(float cx, float cy, const char* s, Color c, float a)
    {
        float w = textW(s, 10) + 18;
        Rect r = {cx - w / 2, cy - 9, w, 18};
        rrect(r, 9, fade(c, 0.16f * a));
        rrectLines(r, 9, 1, fade(c, 0.85f * a));
        textC(s, cx, cy, 10, fade(c, a));
    }

    void panel(Rect hp, float a)
    {
        rrect({hp.x + 2, hp.y + 4, hp.w, hp.h}, 14, fade(rgba(0, 0, 0, 90), a));
        rrect(hp, 14, fade(rgba(10, 16, 34, 150), a));
        gradV({hp.x + 8, hp.y + 2, hp.w - 16, 26}, fade(rgba(80, 100, 170, 60), a), fade(rgba(80, 100, 170, 0), a), 2);
        rrectLines(hp, 14, 1, fade(rgba(60, 215, 245, 170), a));
    }

    float fuelOf(int hop)
    {
        if (M->dev || open(hop + 1))
        {
            return 1;
        }

        return cleared(hop) / 2.0f;
    }

    void fuelGauge(float x, float y, float w, float a)
    {
        int hops = NG - 1;
        float tot = 0;

        for (int i = 0; i < hops; i++)
        {
            tot += fuelOf(i);
        }

        int pct = (int)(100.0f * tot / hops + 0.5f);
        bool rech = M->rechargeIdx >= 0 && M->rechargeT < 2.8f;
        float rf = rech ? bump(M->rechargeT, 0.8f, 2.8f, 0.2f, 0.8f) : 0;
        float alarm = M->scene == SC_DENIED ? bump(M->u, 0.28f, 0.7f, 0.03f, 0.05f) * (std::sin(M->u * M->dur * 9) > 0 ? 1.0f : 0.25f) : 0;
        char b[40];
        text("SHIP FUEL", x, y, 11, fade(rf > 0.1f ? rgba(120, 255, 170, 255) : rgba(150, 200, 230, 255), a));
        snprintf(b, sizeof b, "%d%%", pct);
        text(b, x + w - textW(b, 11), y, 11, fade(rgba(200, 225, 245, 255), a));
        float sw = (w - (hops - 1) * 4) / hops;
        int fr = frontier();

        for (int i = 0; i < hops; i++)
        {
            float f = fuelOf(i);
            Rect s = {x + i * (sw + 4), y + 17, sw, 12};
            rrect(s, 3, fade(rgba(255, 255, 255, 30), a));
            bool full = f >= 0.999f;
            Color c = full ? rgba(90, 235, 150, 255) : rgba(70, 200, 255, 255);

            if (rech && i + 1 == M->rechargeIdx)
            {
                c = Space::mix(c, rgba(200, 255, 220, 255), rf);
            }

            if (f > 0.01f)
            {
                rrect({s.x, s.y, s.w * f, s.h}, 3, fade(c, a));
            }

            bool warn = i == fr && !full && alarm > 0;
            rrectLines(s, 3, 1, fade(warn ? rgba(255, 70, 60, 255) : rgba(110, 130, 170, 255), a * (warn ? 0.4f + 0.6f * alarm : 0.6f)));

            if (rech && i + 1 == M->rechargeIdx)
            {
                rrect({s.x - 2, s.y - 2, s.w + 4, s.h + 4}, 5, fade(rgba(90, 255, 150, 255), 0.28f * rf * a));
            }
        }
    }

    int totalStars()
    {
        int t = 0;

        for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
        {
            t += M->stars[i];
        }

        return t;
    }

    void headerMap(float a, bool buttons)
    {
        Rect hp = {36, 14, (float)WIN_W - 72, 72};
        panel(hp, a);
        const float X = hp.x + 20;
        textSp("GALAXY MAP", X, 26, 30, 6, fade(C_TXT, a));
        rect({X, 64, 48, 2}, fade(C_GOLD, a));
        text("choose a galaxy to enter", X + 300, 44, 12, fade(rgba(150, 160, 200, 160), a));
        Rect mb = {hp.x + hp.w - 126, 30, 106, 40};

        if (buttons)
        {
            Renderer::button(mb, "< MENU", KEY_ESC, true, C_BTN, 14);
        }

        int ts = totalStars();
        float fr = clampf(ts / 30.0f, 0, 1);
        float rx = mb.x - 300;
        text(ScoreManager::rankName(ts), rx, 24, 16, fade(C_GOLD, a));
        rect({rx, 54, 190, 5}, fade(rgba(255, 255, 255, 36), a));
        rect({rx, 54, 190 * fr, 5}, fade(C_GOLD, a));
        char b[40];
        snprintf(b, sizeof b, "%d / 30 stars", ts);
        text(b, rx + 200, 49, 12, fade(C_DIM, a));
        fuelGauge(X + 560, 32, rx - 40 - (X + 560), a);
    }

    void tooltip(bool vert, float ax, float ay, float ar, const char* head, Color hc, const char* sub, const char* body, const char* l1, const char* l2, const char* l3, Color c3)
    {
        float w = 300;
        float bh = body != nullptr && body[0] != '\0' ? wrap(body, 0, 0, w - 28, 11, C_TXT, FONT_UI, false) : 0;
        int lines = (l1 != nullptr ? 1 : 0) + (l2 != nullptr ? 1 : 0) + (l3 != nullptr ? 1 : 0);
        float h = 58 + (bh > 0 ? bh + 6 : 0) + 20 * lines + 8;
        float x = ax + ar + 22;

        if (x + w > WIN_W - 12)
        {
            x = ax - ar - 22 - w;
        }

        float y = ay - h / 2;

        if (vert)
        {
            float vx = clampf(ax - w / 2, 12, WIN_W - 12 - w);
            float up = ay - ar * 1.45f - h - 8;
            float dn = ay + ar * 1.07f + 72;

            if (up >= 98)
            {
                x = vx;
                y = up;
            }
            else if (dn + h <= WIN_H - 48)
            {
                x = vx;
                y = dn;
            }
        }

        y = clampf(y, 98, WIN_H - 48 - h);
        Rect r = {x, y, w, h};
        rrect({r.x + 3, r.y + 5, r.w, r.h}, 12, rgba(0, 0, 0, 120));
        rrect(r, 12, rgba(8, 12, 28, 236));
        rrectLines(r, 12, 1.5f, fade(hc, 0.85f));
        rrect({r.x, r.y, 4, r.h}, 2, hc);
        text(head, r.x + 16, r.y + 12, 15, hc);
        text(sub, r.x + 16, r.y + 34, 11, C_DIM);
        float yy = r.y + 56;

        if (bh > 0)
        {
            wrap(body, r.x + 14, yy, w - 28, 11, C_TXT);
            yy += bh + 6;
        }

        if (l1 != nullptr)
        {
            text(l1, r.x + 16, yy, 12, C_TXT);
            yy += 20;
        }

        if (l2 != nullptr)
        {
            text(l2, r.x + 16, yy, 12, C_GOLD);
            yy += 20;
        }

        if (l3 != nullptr)
        {
            text(l3, r.x + 16, yy, 12, c3);
        }
    }

    void warningSign(float cx, float cy, float s, float a)
    {
        Color c = fade(rgba(255, 70, 55, 255), a);
        triangle({cx, cy - s}, {cx - s * 1.1f, cy + s * 0.8f}, {cx + s * 1.1f, cy + s * 0.8f}, c);
        triangle({cx, cy - s * 0.62f}, {cx - s * 0.72f, cy + s * 0.62f}, {cx + s * 0.72f, cy + s * 0.62f}, fade(rgba(30, 8, 8, 255), a));
        rect({cx - s * 0.09f, cy - s * 0.25f, s * 0.18f, s * 0.5f}, c);
        rect({cx - s * 0.09f, cy + s * 0.36f, s * 0.18f, s * 0.14f}, c);
    }

    void statusBar(float a, bool cine)
    {
        if (a <= 0.01f)
        {
            return;
        }

        float T = now();
        Rect sb = {0, (float)WIN_H - 36, (float)WIN_W, 36};
        rect(sb, fade(rgba(6, 8, 18, 215), a));
        rect({0, sb.y, sb.w, 1}, fade(C_CYAN, 0.85f * a));
        char b[96];
        snprintf(b, sizeof b, "> VAULT NETWORK // GALAXY MAP%s", std::fmod(T, 1.0f) < 0.5f ? "_" : " ");
        text(b, 20, sb.y + 11, 11, fade(C_CYAN, 0.85f * a));
        const char* hint = cine ? "Space / Esc: skip" : (M->mode == MODE_PLANETS ? "click a planet to start the mission  -  arrows + Enter  -  1-9 0: jump  -  Esc: back to the galaxy map" : "click a galaxy or use the arrow keys + Enter  -  1-9 0: jump  -  M: sound on/off  -  Esc: menu");
        textC(hint, sb.w / 2 + 40, sb.y + 18, 11, fade(rgba(150, 158, 190, 230), a));
        snprintf(b, sizeof b, "%sSOUND %s", M->dev ? "DEV MODE   " : "", Space::muted ? "OFF" : "ON");
        text(b, sb.w - 20 - textW(b, 11), sb.y + 11, 11, fade(M->dev ? C_RED : C_DIM, a));
    }

    void paint()
    {
        float T = now();
        float dt = clampf(T - M->last, 0, 0.1f);

        if (scripted() && M->scene != SC_NONE)
        {
            dt = M->dur / 8;
        }

        M->last = T;
        Space::music(Space::MUSIC_MENU);
        update(dt);
        bool cine = M->scene != SC_NONE;
        bool zoomScene = M->scene == SC_ENTER || M->scene == SC_EXIT;
        float uu = zoomScene ? M->u : (M->mode == MODE_PLANETS && !cine ? 1.0f : 0.0f);
        int A = zoomScene ? M->to : (M->mode == MODE_PLANETS && !cine ? M->act : -1);
        drawScene(uu, A);
        bool mapIdle = M->mode == MODE_MAP && !cine;
        bool fly = M->scene == SC_TRAVEL || M->scene == SC_DENIED;
        char b[200];

        float labA = mapIdle || fly ? 1.0f : 1 - Space::ease(uu / 0.2f);

        if (labA > 0.01f && (mapIdle || cine))
        {
            for (int i = 0; i < NG; i++)
            {
                float X;
                float Y;
                Space::setCam(M->camX, M->camY, M->camZ, M->shx, M->shy);
                Space::toScreen(M->gx[i], M->gy[i], X, Y);
                Space::camScreen();
                float R = M->gr[i] * M->camZ * (1 + 0.09f * M->hot[i]);
                float ly = Y + R * 1.28f + 4 * std::sin(T * 1.2f + i);

                if (X < -80 || X > WIN_W + 80 || ly > WIN_H + 80 || ly < -80)
                {
                    continue;
                }

                bool un = open(i);
                bool comp = cleared(i) == 2;
                Color ac = un ? Space::styleFor(i + 1).a : rgba(150, 156, 184, 255);
                snprintf(b, sizeof b, "ACT %d", i + 1);
                textSp(b, X - textSpW(b, 13, 3) / 2, ly, 13, 3, fade(ac, labA));
                textC(M->name[i], X, ly + 30, 14, fade(un ? C_TXT : rgba(130, 136, 164, 255), labA));
                pill(X, ly + 52, comp ? "COMPLETED" : (un ? "UNLOCKED" : "LOCKED"), comp ? rgba(255, 210, 90, 255) : (un ? rgba(80, 220, 255, 255) : rgba(236, 138, 84, 255)), labA);

                if (mapIdle)
                {
                    hotCircle({M->gx[i], M->gy[i]}, M->gr[i] * 1.22f, KEY_GAL + i);
                }
            }
        }

        float hudA = mapIdle ? 1.0f : (zoomScene ? 1 - Space::ease(uu / 0.2f) : (fly ? 0.6f : 0.0f));

        if (hudA > 0.01f)
        {
            headerMap(hudA, mapIdle);
        }

        if (mapIdle)
        {
            int g = M->sel;
            bool un = open(g);
            bool comp = cleared(g) == 2;
            char hd[80];
            char l1[80];
            char l3[96];
            snprintf(hd, sizeof hd, "ACT %d: %s", g + 1, M->name[g]);
            snprintf(l1, sizeof l1, "Missions cleared: %d / 2      Stars: %d / 6", cleared(g), actStars(g));

            if (un)
            {
                snprintf(l3, sizeof l3, comp ? "COMPLETED - click to revisit" : (M->shipAt == g ? "UNLOCKED - click to enter" : "UNLOCKED - click to fly there"));
            }
            else
            {
                snprintf(l3, sizeof l3, "LOCKED - clear Act %d to refuel (%d / 2)", g, g > 0 ? cleared(g - 1) : 0);
            }

            snprintf(b, sizeof b, "%s: %s and %s.", M->topic[g], M->algo[g * 2], M->algo[g * 2 + 1]);
            tooltip(true, M->gx[g], M->gy[g], M->gr[g] * 1.2f, hd, un ? Space::styleFor(g + 1).a : rgba(236, 138, 84, 255), M->topic[g], b, l1, nullptr, l3, un ? rgba(80, 220, 255, 255) : rgba(236, 138, 84, 255));
        }

        if (M->scene == SC_DENIED)
        {
            float a = bump(M->u, 0.34f, 0.88f, 0.05f, 0.08f);

            if (a > 0.01f)
            {
                float w = 660;
                float h = 168;
                float cx = WIN_W / 2.0f;
                float cy = WIN_H * 0.78f;
                Rect r = {cx - w / 2, cy - h / 2, w, h};
                float pl = Space::warnFx ? 0.5f + 0.5f * std::sin(T * 9) : 1.0f;
                float blink = (!Space::warnFx || std::sin(T * 9) > 0) ? 1.0f : 0.3f;
                float lv = M->to > 0 ? cleared(M->to - 1) / 2.0f : 0.0f;
                lv = lv > 0.5f ? 0.5f : lv;
                rrect({r.x + 3, r.y + 6, r.w, r.h}, 14, fade(rgba(0, 0, 0, 140), a));
                rrect(r, 14, fade(rgba(40, 8, 10, 235), a));
                rrectLines(r, 14, 2, fade(rgba(255, 70, 60, 255), a * (0.6f + 0.4f * pl)));
                warningSign(r.x + 56, r.y + 50, 24, a);
                text("FUEL INSUFFICIENT.", r.x + 108, r.y + 16, 28, fade(rgba(255, 110, 95, 255), a));
                text("Complete the previous act to refuel your ship.", r.x + 108, r.y + 58, 17, fade(rgba(255, 225, 215, 255), a));
                rect({r.x + 20, r.y + 96, r.w - 40, 1}, fade(rgba(255, 120, 100, 255), a * 0.25f));
                text("LOW FUEL", r.x + 24, r.y + 112, 15, fade(rgba(255, 90, 80, 255), a * blink));
                Rect mt = {r.x + 130, r.y + 108, 390, 26};
                rrect(mt, 6, fade(rgba(20, 4, 6, 255), a));
                int cells = 10;
                float cw = (mt.w - 8 - (cells - 1) * 3) / cells;

                for (int c = 0; c < cells; c++)
                {
                    Rect cr = {mt.x + 4 + c * (cw + 3), mt.y + 4, cw, mt.h - 8};
                    bool lit = (c + 0.5f) / cells <= lv;
                    Color cc = lit ? rgba(255, 150, 60, 255) : rgba(90, 30, 30, 255);

                    if (c == 0 && lv < 0.1f)
                    {
                        cc = rgba(255, 70, 60, 255);
                        rrect(cr, 3, fade(cc, a * blink));
                    }
                    else
                    {
                        rrect(cr, 3, fade(cc, a * (lit ? 1.0f : 0.8f)));
                    }
                }

                rrectLines(mt, 6, 1.5f, fade(rgba(255, 90, 80, 255), a * (0.5f + 0.5f * blink)));
                text("E", mt.x - 14, mt.y + 4, 13, fade(rgba(255, 130, 110, 255), a));
                text("F", mt.x + mt.w + 8, mt.y + 4, 13, fade(rgba(190, 220, 200, 255), a));
                char fb[64];
                snprintf(fb, sizeof fb, "%d%%", (int)(lv * 100 + 0.5f));
                text(fb, mt.x + mt.w + 30, mt.y + 4, 14, fade(rgba(255, 190, 170, 255), a));
                snprintf(fb, sizeof fb, "Needs %d / 2 missions cleared in Act %d to fill the tank.", M->to > 0 ? cleared(M->to - 1) : 0, M->to > 0 ? M->to : 1);
                text(fb, r.x + 130, r.y + 142, 12, fade(rgba(255, 205, 190, 255), a));
            }
        }

        if (M->rechargeIdx >= 0 && M->rechargeT > 0.8f && M->rechargeT < 3.6f)
        {
            float a = bump(M->rechargeT, 0.8f, 3.6f, 0.3f, 0.6f);
            pill(WIN_W / 2.0f, 112, "FUEL RECHARGED", rgba(110, 255, 170, 255), a);
            snprintf(b, sizeof b, "ACT %d  %s  UNLOCKED", M->rechargeIdx + 1, M->name[M->rechargeIdx]);
            textC(b, WIN_W / 2.0f, 136, 12, fade(rgba(190, 255, 215, 255), a));
        }

        bool planetsIdle = M->mode == MODE_PLANETS && !cine;

        if (planetsIdle || (zoomScene && uu > 0.8f))
        {
            float pa = planetsIdle ? 1.0f : Space::ease((uu - 0.8f) / 0.2f);
            int g = A;
            Rect hp = {36, 14, (float)WIN_W - 72, 72};
            panel(hp, pa);
            Rect back = {hp.x + 14, 28, 300, 44};

            if (planetsIdle)
            {
                Renderer::button(back, "< BACK TO GALAXY MAP", KEY_ESC, true, C_BTN, 14);
            }

            snprintf(b, sizeof b, "ACT %d", g + 1);
            textSp(b, back.x + 330, 22, 28, 6, fade(Space::styleFor(g + 1).a, pa));
            snprintf(b, sizeof b, "%s  -  %s  (%d/2 cleared, %d stars)", M->name[g], M->topic[g], cleared(g), actStars(g));
            text(b, back.x + 330, 60, 11, fade(C_DIM, pa));

            if (planetsIdle)
            {
                Renderer::button({hp.x + hp.w - 126, 30, 106, 40}, "MENU", 'q', true, C_BTN, 14);
            }

            int hov = -1;

            for (int k = 0; k < 2; k++)
            {
                float dx = S->mx - M->px[k];
                float dy = S->my - M->py[k];

                if (dx * dx + dy * dy <= M->pr[k] * M->pr[k] * 2.2f)
                {
                    hov = k;
                }
            }

            M->phot = hov >= 0 ? hov : M->psel;

            for (int k = 0; k < 2; k++)
            {
                if (M->ps[k] < 0.5f)
                {
                    continue;
                }

                int i = g * 2 + k;
                bool op = M->unlocked[i];
                snprintf(b, sizeof b, "MISSION %s", M->code[i]);
                textC(b, M->px[k], M->py[k] + M->pr[k] * 1.55f + 8, 12, fade(op ? C_TXT : rgba(130, 136, 164, 255), pa));

                if (op)
                {
                    for (int q = 0; q < 3; q++)
                    {
                        Renderer::starFx(M->px[k] + (q - 1) * 17, M->py[k] + M->pr[k] * 1.55f + 28, 5.5f, q < M->stars[i]);
                    }
                }

                if (planetsIdle)
                {
                    hotCircle({M->px[k], M->py[k]}, M->pr[k] * 1.5f, KEY_PICK + i);
                }
            }

            if (planetsIdle && M->phot >= 0)
            {
                int k = M->phot;
                int i = g * 2 + k;
                bool op = M->unlocked[i];
                char h2[96];
                char s2[80];
                char l1[40];
                char l3[64];
                snprintf(h2, sizeof h2, "MISSION %s: %s", M->code[i], M->title[i]);
                snprintf(s2, sizeof s2, "ACT %d  -  %s", g + 1, M->algo[i]);
                snprintf(l1, sizeof l1, "Stars: %d / 3", M->stars[i]);
                snprintf(l3, sizeof l3, "%s", !op ? "LOCKED - clear the mission before it" : (M->stars[i] > 0 ? "CLEARED - click to play again" : "READY - click to play"));
                tooltip(false, M->px[k], M->py[k], M->pr[k] * 1.4f, h2, Space::styleFor(g + 1).a, s2, M->goal[i], l1, nullptr, l3, op ? rgba(80, 235, 150, 255) : rgba(236, 138, 84, 255));
            }
        }

        statusBar(hudA > 0.01f ? hudA : (planetsIdle ? 1.0f : 0.0f), cine);
    }

    void playScene(int kind, int to)
    {
        M->scene = kind;
        M->to = to;
        M->from = M->shipAt;
        M->u = kind == SC_EXIT ? 1.0f : 0.0f;
        M->uPrev = M->u;
        clearSparks();

        if (kind == SC_ENTER)
        {
            M->dur = 3.6f;
            Space::play(Space::S_WHOOSH, 0.8f);
            Space::play(Space::S_WARP, 0.7f);
        }
        else if (kind == SC_EXIT)
        {
            M->dur = 3.0f;
            Space::play(Space::S_WHOOSH, 0.8f);
        }
        else if (kind == SC_TRAVEL)
        {
            int hops = to > M->shipAt ? to - M->shipAt : M->shipAt - to;
            M->dur = std::fmin(8.0f, 4.4f + 1.3f * (hops - 1));
            Space::play(Space::S_IGNITE, 0.9f);

            if (!M->dev && (M->announced & (1u << to)) == 0)
            {
                triggerRecharge(to);
            }
        }
        else if (kind == SC_DENIED)
        {
            M->dur = 6.2f;
            Space::play(Space::S_IGNITE, 0.9f);
        }
        else
        {
            M->dur = 3.8f;
        }

        bool skipping = !M->scenesOn;
        float skipK = skipping ? 1000.0f : 1.0f;
        M->last = now();
        bool shotTaken = false;
        M->sceneCount++;

        while (true)
        {
            char shotName[64];
            const char* want = nullptr;

            if (scripted() && getenv("VH_SCENE_SHOTS") != nullptr && !shotTaken && (kind == SC_EXIT ? M->u <= 0.5f : M->u >= 0.5f))
            {
                const char* nm[5] = {"zoom_in", "zoom_out", "flight", "fuel_insufficient", "fuel_recharged"};
                snprintf(shotName, sizeof shotName, "scene_%02d_%s", M->sceneCount, nm[kind]);
                want = shotName;
                shotTaken = true;
            }

            int k = sceneFrame(paint, want);

            if (k == ' ' || k == KEY_ESC)
            {
                skipping = true;
            }

            float dt = scripted() ? M->dur / 8 : clampf(now() - M->last, 0, 0.1f);
            skipK = skipping ? std::fmin(skipK + dt * 36, 1000.0f) : 1.0f;
            M->uPrev = M->u;
            M->u += (kind == SC_EXIT ? -1 : 1) * dt * skipK / M->dur;

            if (kind == SC_ENTER && crossed(0.50f))
            {
                Space::play(Space::S_BOOM, 0.8f);
            }

            if (kind == SC_EXIT && M->uPrev > 0.52f && M->u <= 0.52f)
            {
                Space::play(Space::S_BOOM, 0.7f);
            }

            if (kind == SC_TRAVEL)
            {
                if (crossed(0.14f))
                {
                    Space::play(Space::S_WHOOSH, 0.9f);
                }

                if (crossed(0.90f))
                {
                    Space::play(Space::S_CHIME, 0.8f);
                }
            }

            if (kind == SC_DENIED)
            {
                if (crossed(0.25f))
                {
                    Space::play(Space::S_SPUTTER, 1.0f);
                }

                if (crossed(0.38f))
                {
                    Space::play(Space::S_SPUTTER, 0.8f, 0.85f);
                }

                if (crossed(0.28f))
                {
                    Space::play(Space::S_ALARM, 0.9f);
                }

                if (crossed(0.34f))
                {
                    Space::play(Space::S_DENIED, 0.9f);
                }
            }

            if (kind == SC_EXIT ? M->u <= 0 : M->u >= 1)
            {
                break;
            }
        }

        M->scene = SC_NONE;
        Space::engine(0);

        if (kind == SC_ENTER)
        {
            M->mode = MODE_PLANETS;
            M->act = to;
            M->psel = (M->unlocked[to * 2 + 1] && M->stars[to * 2] > 0 && M->stars[to * 2 + 1] == 0) ? 1 : 0;
            Space::play(Space::S_PING, 0.5f);
        }
        else if (kind == SC_EXIT)
        {
            M->mode = MODE_MAP;
            M->sel = M->act;
        }
        else if (kind == SC_TRAVEL)
        {
            M->shipAt = to;
            M->burst[to] = 1;

            if (onSave != nullptr)
            {
                onSave();
            }
        }
        else if (kind == SC_RECHARGE)
        {
            M->rechargeIdx = -1;
        }

        M->last = now();
    }

    void selectGalaxy(int g)
    {
        Space::play(Space::S_CLICK, 0.8f);
        M->sel = g;

        if (!open(g))
        {
            playScene(SC_DENIED, g);
            return;
        }

        if (g != M->shipAt)
        {
            playScene(SC_TRAVEL, g);
        }

        playScene(SC_ENTER, g);
    }

    void jump(int i)
    {
        M->mode = MODE_PLANETS;
        M->act = i / 2;
        M->psel = i % 2;
        M->shipAt = i / 2 <= frontier() ? i / 2 : M->shipAt;
    }

    int run(const int* stars, const bool* unlocked, bool dev, int& mission)
    {
        init(stars, unlocked, dev);
        M->last = now();

        while (true)
        {
            int k = waitKey(paint);

            if (k >= '1' && k <= '9')
            {
                jump(k - '1');
                continue;
            }

            if (k == '0')
            {
                jump(9);
                continue;
            }

            if (k == '!')
            {
                return GO_DEV;
            }

            if (M->mode == MODE_MAP)
            {
                if (k >= KEY_GAL && k < KEY_GAL + NG)
                {
                    selectGalaxy(k - KEY_GAL);
                }
                else if (k == KEY_LEFT || k == KEY_UP || k == 'a' || k == 'A' || k == 'w' || k == 'W')
                {
                    M->sel = (M->sel + NG - 1) % NG;
                }
                else if (k == KEY_RIGHT || k == KEY_DOWN || k == 'd' || k == 'D' || k == 's' || k == 'S')
                {
                    M->sel = (M->sel + 1) % NG;
                }
                else if (k == KEY_ENTER || k == ' ')
                {
                    selectGalaxy(M->sel);
                }
                else if (k == KEY_ESC || k == 'q' || k == 'Q')
                {
                    return GO_MENU;
                }

                continue;
            }

            if (k >= KEY_PICK && k < KEY_PICK + LevelManager::NUM_LEVELS)
            {
                int i = k - KEY_PICK;

                if (unlocked[i])
                {
                    Space::play(Space::S_CLICK, 0.8f);
                    M->psel = i % 2;
                    mission = i;
                    return GO_MISSION;
                }

                Space::play(Space::S_DENIED, 0.7f);
            }
            else if (k == KEY_LEFT || k == KEY_RIGHT || k == KEY_UP || k == KEY_DOWN || k == 'a' || k == 'A' || k == 'd' || k == 'D' || k == 'w' || k == 'W' || k == 's' || k == 'S')
            {
                M->psel = 1 - M->psel;
                Space::play(Space::S_HOVER, 0.45f);
            }
            else if (k == KEY_ENTER || k == ' ')
            {
                int i = M->act * 2 + M->psel;

                if (unlocked[i])
                {
                    Space::play(Space::S_CLICK, 0.8f);
                    mission = i;
                    return GO_MISSION;
                }

                Space::play(Space::S_DENIED, 0.7f);
            }
            else if (k == KEY_ESC)
            {
                playScene(SC_EXIT, M->act);
            }
            else if (k == 'q' || k == 'Q')
            {
                M->mode = MODE_MAP;
                return GO_MENU;
            }
        }
    }

    void flyNext(int act, const int* stars, const bool* unlocked, bool dev)
    {
        init(stars, unlocked, dev);

        if (act + 1 >= NG || !open(act + 1))
        {
            return;
        }

        M->shipAt = act;
        M->mode = MODE_MAP;
        M->sel = act + 1;
        playScene(SC_TRAVEL, act + 1);
        playScene(SC_ENTER, act + 1);
    }

    void preview(int kind, const int* stars, const bool* unlocked, bool dev)
    {
        init(stars, unlocked, dev);
        int keepMode = M->mode;
        int keepShip = M->shipAt;
        M->mode = MODE_MAP;

        if (kind == SC_ENTER)
        {
            playScene(SC_ENTER, M->shipAt);
            M->mode = MODE_PLANETS;
            sceneFrame(paint, nullptr);
            playScene(SC_EXIT, M->act);
        }
        else if (kind == SC_TRAVEL)
        {
            int to = M->shipAt < NG - 1 ? NG - 1 : 0;
            playScene(SC_TRAVEL, to);
            playScene(SC_TRAVEL, keepShip);
        }
        else if (kind == SC_DENIED)
        {
            M->forceLock = NG - 1;
            M->shipAt = NG - 2;
            playScene(SC_DENIED, NG - 1);
            M->forceLock = -1;
        }
        else
        {
            M->rechargeIdx = (M->shipAt + 1) % NG;
            M->rechargeT = 0;
            Space::play(Space::S_CHIME, 0.9f);
            Space::play(Space::S_PING, 0.6f);
            playScene(SC_RECHARGE, M->shipAt);
        }

        M->shipAt = keepShip;
        M->mode = keepMode;
    }
}
