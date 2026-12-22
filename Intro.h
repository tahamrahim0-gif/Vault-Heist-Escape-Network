#pragma once

#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "Gfx.h"
#include "Space.h"

namespace Intro
{
    using namespace Gfx;

    const float T_COUNT = 1.8f;
    const float T_LAUNCH = T_COUNT + 5.0f;
    const float T_ORBIT = T_LAUNCH + 4.8f;
    const float T_TITLE = T_ORBIT + 1.2f;
    const float T_END = T_TITLE + 3.2f;

    float startAt = 0;
    int lastBeep = -1;
    bool ignited = false;
    bool lifted = false;
    bool orbited = false;

    float h01(int n)
    {
        unsigned h = (unsigned)n * 2654435761u;
        h ^= h >> 13;
        h *= 2246822519u;
        h ^= h >> 16;
        return (h & 0xFFFF) / 65535.0f;
    }

    float smooth(float x)
    {
        x = clampf(x, 0, 1);
        return x * x * (3 - 2 * x);
    }

    float altitude(float t)
    {
        float u = t - T_LAUNCH;

        if (u <= 0)
        {
            return 0;
        }

        float a = u * u / (4.6f * 4.6f);
        return clampf(a, 0, 1);
    }

    float scrollOf(float t)
    {
        float u = t - T_LAUNCH;

        if (u <= 0)
        {
            return 0;
        }

        return u * u * 70.0f;
    }

    float rocketBaseY(float t)
    {
        float u = t - T_LAUNCH;
        float rise = u <= 0 ? 0 : clampf(u * u * 45.0f, 0, 330);
        return 600 - rise;
    }

    void drawRocket(float cx, float by, float s, float flame, float shake)
    {
        cx += shake;
        Color body = rgba(228, 233, 244, 255);
        Color shade = rgba(168, 178, 204, 255);
        Color red = rgba(226, 70, 76, 255);

        if (flame > 0.01f)
        {
            float fl = 1.0f + 0.18f * std::sin(now() * 60) + 0.1f * std::sin(now() * 37);
            float len = (50 + 120 * flame) * fl * s;
            glow({cx, by + len * 0.35f}, 40 * s * flame, rgba(255, 150, 50, 255), 5, 0.10f);
            triangle({cx - 17 * s, by - 6 * s}, {cx + 17 * s, by - 6 * s}, {cx, by + len}, rgba(255, 120, 30, 230));
            triangle({cx - 11 * s, by - 6 * s}, {cx + 11 * s, by - 6 * s}, {cx, by + len * 0.72f}, rgba(255, 200, 70, 240));
            triangle({cx - 5 * s, by - 6 * s}, {cx + 5 * s, by - 6 * s}, {cx, by + len * 0.42f}, rgba(255, 250, 220, 255));
        }

        triangle({cx - 24 * s, by - 56 * s}, {cx - 54 * s, by + 2 * s}, {cx - 24 * s, by - 14 * s}, red);
        triangle({cx + 24 * s, by - 56 * s}, {cx + 54 * s, by + 2 * s}, {cx + 24 * s, by - 14 * s}, red);
        rect({cx - 13 * s, by - 16 * s, 26 * s, 12 * s}, rgba(90, 96, 120, 255));
        rrect({cx - 24 * s, by - 132 * s, 48 * s, 118 * s}, 10 * s, body);
        rect({cx + 8 * s, by - 126 * s, 16 * s, 108 * s}, shade);
        triangle({cx - 24 * s, by - 128 * s}, {cx + 24 * s, by - 128 * s}, {cx, by - 190 * s}, red);
        rect({cx - 24 * s, by - 62 * s, 48 * s, 10 * s}, red);
        circle({cx, by - 100 * s}, 13 * s, rgba(60, 70, 100, 255));
        circle({cx, by - 100 * s}, 10 * s, rgba(90, 210, 245, 255));
        circle({cx - 3 * s, by - 103 * s}, 4 * s, rgba(220, 250, 255, 255));
    }

    void drawTower(float x, float gy, float arm)
    {
        Color steel = rgba(70, 78, 100, 255);
        Color dark = rgba(40, 46, 64, 255);
        rect({x, gy - 300, 16, 300}, steel);
        rect({x + 40, gy - 300, 6, 300}, steel);

        for (int i = 0; i < 10; i++)
        {
            float y = gy - 20 - i * 30.0f;
            line({x + 16, y}, {x + 40, y - 30}, 3, dark);
            line({x + 40, y}, {x + 16, y - 30}, 3, dark);
        }

        rect({x - 8, gy - 308, 62, 8}, dark);
        float len = 118 * arm;

        if (len > 4)
        {
            rect({x - len + 6, gy - 190, len, 8}, steel);
            rect({x - len + 6, gy - 196, 8, 20}, dark);
        }

        float blink = 0.5f + 0.5f * std::sin(now() * 5);
        circle({x + 8, gy - 316}, 5, fade(rgba(255, 60, 60, 255), 0.4f + 0.6f * blink));
        glow({x + 8, gy - 316}, 6, rgba(255, 60, 60, 255), 3, 0.05f * blink);
    }

    void paintScene(float t)
    {
        const float W = (float)WIN_W;
        const float H = (float)WIN_H;
        float alt = altitude(t);
        float p = smooth(alt * 1.7f);
        float e = smooth(alt);
        float scroll = scrollOf(t);

        Color top = lerpC(rgba(14, 26, 74, 255), rgba(2, 3, 10, 255), p);
        Color bot = lerpC(rgba(238, 152, 96, 255), rgba(5, 8, 28, 255), p);
        gradV({0, 0, W, H}, top, bot, 6);

        float starA = 0.2f + 0.8f * p;

        for (int i = 0; i < 170; i++)
        {
            float x = h01(i * 3) * W;
            float y = h01(i * 3 + 1) * H * 0.92f;
            float tw = 0.5f + 0.5f * std::sin(t * (1 + 2 * h01(i + 40)) + i);
            float sz = (i % 8 == 0) ? 2.0f : 1.0f;
            float yy = y + std::fmod(scroll * 0.05f * (0.4f + h01(i + 7)), H);

            if (yy > H)
            {
                yy -= H;
            }

            float horizonFade = clampf(1 - yy / (H * 0.9f), 0.2f, 1.0f);
            rect({x, yy, sz, sz}, fade(WHITE, starA * horizonFade * (0.3f + 0.7f * tw)));
        }

        float sunA = 1 - p;

        if (sunA > 0.01f)
        {
            glow({640, 640}, 130, rgba(255, 190, 110, 255), 10, 0.05f * sunA);
        }

        float cloudA = 0.55f * (1 - smooth(alt * 2.2f));

        if (cloudA > 0.01f)
        {
            for (int i = 0; i < 9; i++)
            {
                float cx = h01(i * 11 + 3) * W;
                float cy = 160 + h01(i * 11 + 5) * 360 + scroll * (0.5f + h01(i) * 0.6f);
                float w = 70 + h01(i * 11 + 7) * 80;

                if (cy < H + 60)
                {
                    circle({cx, cy}, w * 0.5f, fade(rgba(255, 220, 200, 255), cloudA * 0.5f));
                    circle({cx + w * 0.4f, cy + 6}, w * 0.38f, fade(rgba(255, 220, 200, 255), cloudA * 0.5f));
                    circle({cx - w * 0.4f, cy + 8}, w * 0.34f, fade(rgba(255, 220, 200, 255), cloudA * 0.5f));
                }
            }
        }

        float R = 8000 + (520 - 8000) * e;
        float topY = 650 + 50 * e;
        float ecx = 640;
        float ecy = topY + R;

        for (int k = 8; k >= 0; k--)
        {
            ring({ecx, ecy}, R, R + 4 + k * 5, 215, 325, 100, fade(rgba(90, 180, 255, 255), 0.09f * (1 - k / 9.0f) * (0.4f + 0.6f * e)));
        }

        Color land = lerpC(rgba(14, 22, 38, 255), rgba(20, 70, 140, 255), e);
        ring({ecx, ecy}, 0, R, 215, 325, 100, land);

        if (e > 0.05f)
        {
            ring({ecx, ecy}, R - 40, R, 235, 305, 80, fade(rgba(90, 200, 255, 255), 0.25f * e));
        }

        ring({ecx, ecy}, R - 1.5f, R, 215, 325, 100, rgba(150, 220, 255, 200));

        float gy = 650 + scroll;

        if (gy < H + 340)
        {
            rect({0, gy, W, 6}, rgba(60, 68, 88, 255));
            rect({440, gy - 6, 400, 12}, rgba(54, 60, 80, 255));
            rect({600, gy - 22, 80, 18}, rgba(46, 52, 72, 255));
            float armT = clampf((T_LAUNCH - 2.0f - t) / 0.8f, 0, 1);
            float arm = t < T_LAUNCH - 2.0f ? 1.0f : armT;
            drawTower(484, gy, arm);
            drawTower(1000, gy, 0);

            for (int i = 0; i < 14; i++)
            {
                float x = 40 + i * 92.0f;
                float hh = 18 + h01(i + 70) * 46;
                rect({x, gy - hh + 6, 40, hh}, rgba(26, 30, 50, 255));
            }
        }

        float ts = T_LAUNCH - 1.6f;

        for (int j = 0; j < 46; j++)
        {
            float spawn = ts + j * 0.1f;

            if (t < spawn)
            {
                continue;
            }

            float age = t - spawn;
            float life = 3.2f;

            if (age > life)
            {
                continue;
            }

            float side = (h01(j * 5 + 1) - 0.5f) * 2;
            float px = 640 + side * (30 + age * 90);
            float py = rocketBaseY(spawn) + (scrollOf(t) - scrollOf(spawn)) + age * 12;
            float a = (1 - age / life) * 0.55f * (1 - smooth(alt * 2.5f));

            if (a > 0.01f)
            {
                circle({px, py}, 14 + age * 30, fade(rgba(236, 228, 226, 255), a));
            }
        }

        float flame = 0;

        if (t > T_LAUNCH - 1.6f)
        {
            flame = clampf((t - (T_LAUNCH - 1.6f)) / 1.6f, 0, 0.55f);
        }

        if (t > T_LAUNCH)
        {
            flame = clampf(0.55f + (t - T_LAUNCH) * 0.5f, 0.55f, 1.0f);
        }

        float shake = 0;

        if (t > T_LAUNCH - 1.6f && t < T_LAUNCH + 1.5f)
        {
            shake = (h01((int)(t * 60)) - 0.5f) * 5.0f;
        }

        float sc = 1.0f - 0.35f * smooth((t - T_LAUNCH) / 6.0f);

        if (t < T_TITLE)
        {
            drawRocket(640, rocketBaseY(t), sc, flame, shake);
        }

        float speed = clampf((t - T_LAUNCH - 1.0f) / 2.0f, 0, 1);

        if (speed > 0.01f && t < T_ORBIT)
        {
            for (int i = 0; i < 26; i++)
            {
                float x = h01(i * 9 + 2) * W;
                float y = std::fmod(h01(i * 9 + 4) * H + t * (900 + 600 * h01(i)), H + 160) - 80;
                float len = 40 + 70 * h01(i * 9 + 6);
                rect({x, y, 2, len}, fade(WHITE, 0.16f * speed));
            }
        }
    }

    void panelBox(Rect r, Color accent)
    {
        rrect(r, 10, rgba(6, 10, 26, 205));
        rrectLines(r, 10, 1.5f, fade(accent, 0.7f));
    }

    void paintHud(float t)
    {
        Color cyan = rgba(79, 232, 255, 255);
        Color gold = rgba(255, 196, 64, 255);
        float alt = altitude(t);

        panelBox({24, 22, 270, 92}, cyan);
        text("MISSION CONTROL", 40, 32, 13, cyan);
        char b[64];

        if (t < T_LAUNCH)
        {
            float rem = T_LAUNCH - t;
            snprintf(b, sizeof b, "T-MINUS  00:%02d", (int)std::ceil(rem));
            text(b, 40, 58, 22, rem < 3.2f ? rgba(255, 110, 95, 255) : WHITE);
        }
        else
        {
            snprintf(b, sizeof b, "T-PLUS  00:%02d", (int)(t - T_LAUNCH));
            text(b, 40, 58, 22, rgba(120, 255, 170, 255));
        }

        text(t < T_LAUNCH - 1.6f ? "STATUS: HOLD FOR LAUNCH" : (t < T_LAUNCH ? "STATUS: IGNITION" : "STATUS: LIFTOFF"), 40, 90, 11, C_DIM);

        panelBox({WIN_W - 294.0f, 22, 270, 132}, gold);
        text("TELEMETRY", WIN_W - 278.0f, 32, 13, gold);
        float km = alt * alt * 410.0f;
        float spd = clampf((t - T_LAUNCH) / 4.8f, 0, 1);
        snprintf(b, sizeof b, "ALTITUDE   %3d km", (int)km);
        text(b, WIN_W - 278.0f, 58, 14, C_TXT, FONT_MONO);
        snprintf(b, sizeof b, "SPEED   %5d km/h", (int)(spd * spd * 27600));
        text(b, WIN_W - 278.0f, 82, 14, C_TXT, FONT_MONO);
        float fuel = t < T_LAUNCH - 3.0f ? clampf((t - 0.5f) / 2.0f, 0, 1) : 1.0f - 0.35f * clampf((t - T_LAUNCH) / 6.0f, 0, 1);
        snprintf(b, sizeof b, "FUEL       %3d %%", (int)(fuel * 100));
        text(b, WIN_W - 278.0f, 106, 14, C_TXT, FONT_MONO);
        rrect({WIN_W - 278.0f, 132, 238, 8}, 4, C_OFF);
        rrect({WIN_W - 278.0f, 132, 238 * fuel, 8}, 4, rgba(90, 235, 150, 255));

        const char* say = "Good morning, thief. Launch systems online.";

        if (t >= T_ORBIT)
        {
            say = "Orbit reached. Welcome to space. The network awaits.";
        }
        else if (t >= T_LAUNCH + 1.5f)
        {
            say = "Altitude climbing. Leaving the atmosphere.";
        }
        else if (t >= T_LAUNCH - 1.6f)
        {
            say = "Main engines ignition! We have liftoff in seconds.";
        }
        else if (t >= T_COUNT)
        {
            say = "Fuel loaded. All systems nominal. Counting down.";
        }

        float w = textW(say, 15) + 96;
        Rect r = {24, WIN_H - 78.0f, w, 48};
        panelBox(r, rgba(255, 158, 196, 255));
        circle({r.x + 26, r.y + 24}, 15, rgba(255, 158, 196, 120));
        circle({r.x + 26, r.y + 24}, 9, rgba(255, 220, 236, 255));
        text("ARIA", r.x + 52, r.y + 6, 10, rgba(255, 158, 196, 255));
        text(say, r.x + 52, r.y + 22, 15, C_TXT);
        text("Space / Esc / click: skip", WIN_W - 190.0f, WIN_H - 28.0f, 11, C_DIM);
    }

    void paintCountdown(float t)
    {
        if (t < T_COUNT || t >= T_LAUNCH + 1.4f)
        {
            return;
        }

        float c = t - T_COUNT;
        int n = 5 - (int)c;
        float f = c - (int)c;
        char b[8];

        if (t < T_LAUNCH)
        {
            snprintf(b, sizeof b, "%d", n);
            float size = 150 + 70 * (1 - smooth(f * 3));
            float a = 1 - smooth((f - 0.75f) / 0.25f);
            Color col = n <= 3 ? rgba(255, 110, 95, 255) : WHITE;
            glow({640, 250}, 80, col, 4, 0.03f * a);
            textC(b, 640 + 3, 250 + 3, (int)size, fade(BLACK, 0.5f * a));
            textC(b, 640, 250, (int)size, fade(col, a));
            float ring = smooth(f);
            circle({640, 250}, 8 + ring * 180, fade(col, 0.05f * (1 - ring) * a));
        }
        else
        {
            float u = t - T_LAUNCH;
            float a = 1 - smooth((u - 0.7f) / 0.7f);
            float size = 76 + 26 * smooth(u * 4);
            textC("LIFTOFF!", 643, 223, (int)size, fade(BLACK, 0.5f * a));
            textC("LIFTOFF!", 640, 220, (int)size, fade(rgba(255, 210, 90, 255), a));
        }
    }

    void paintTitle(float t)
    {
        if (t < T_ORBIT)
        {
            return;
        }

        float u = t - T_ORBIT;
        float fadeIn = smooth(u / 1.0f);
        rect({0, 0, (float)WIN_W, (float)WIN_H}, fade(rgba(2, 3, 12, 255), 0.62f * fadeIn));

        if (t < T_TITLE)
        {
            textC("ORBIT REACHED", 640, 330, 40, fade(rgba(120, 255, 170, 255), fadeIn));
            return;
        }

        float v = clampf((t - T_TITLE) / 0.9f, 0, 1);
        float sc = 0.8f + 0.2f * smooth(v);
        textC("VAULT HEIST", 640 + 3, 300 + 3, (int)(76 * sc), fade(BLACK, 0.5f * v));
        textC("VAULT HEIST", 640, 300, (int)(76 * sc), fade(rgba(255, 196, 64, 255), v));
        textC("THE ESCAPE NETWORK", 640, 372, 24, fade(rgba(200, 170, 100, 255), v));
        rect({560, 400, 160, 2}, fade(rgba(255, 196, 64, 255), 0.6f * v));
        float blink = 0.5f + 0.5f * std::sin(t * 5);
        textC("press any key", 640, 450, 15, fade(C_DIM, v * (0.4f + 0.6f * blink)));
    }

    void paintIntro()
    {
        float t = now() - startAt;
        paintScene(t);
        paintCountdown(t);
        paintHud(t);
        paintTitle(t);
        float f = clampf(1 - t / 0.6f, 0, 1);

        if (f > 0)
        {
            rect({0, 0, (float)WIN_W, (float)WIN_H}, fade(BLACK, f));
        }

        hotRect({0, 0, (float)WIN_W, (float)WIN_H}, KEY_ENTER);
    }

    void sounds(float t)
    {
        if (t >= T_COUNT && t < T_LAUNCH)
        {
            int n = (int)(t - T_COUNT);

            if (n != lastBeep)
            {
                lastBeep = n;
                Space::play(Space::S_PING, 0.9f, n == 4 ? 1.5f : 1.0f);
            }
        }

        if (!ignited && t >= T_LAUNCH - 1.6f)
        {
            ignited = true;
            Space::play(Space::S_IGNITE, 1.0f);
            Space::engine(0.6f);
        }

        if (!lifted && t >= T_LAUNCH)
        {
            lifted = true;
            Space::play(Space::S_WHOOSH, 1.0f);
            Space::play(Space::S_BOOM, 0.5f, 0.7f);
            Space::engine(1.0f);
        }

        if (!orbited && t >= T_ORBIT)
        {
            orbited = true;
            Space::play(Space::S_CHIME, 0.8f);
            Space::engine(0.0f);
        }
    }

    void playCode()
    {
        startAt = now();
        lastBeep = -1;
        ignited = false;
        lifted = false;
        orbited = false;
        int frames = 0;

        while (true)
        {
            frames++;
            const char* shot = nullptr;

            if (scripted())
            {
                startAt = now() - frames * 0.5f;
                shot = nullptr;
            }

            float t = now() - startAt;
            sounds(t);
            Space::music(Space::MUSIC_MENU);
            int k = sceneFrame(paintIntro, shot);

            if (t >= T_END || k == ' ' || k == KEY_ESC || k == KEY_ENTER)
            {
                Space::engine(0.0f);
                return;
            }

            if (k != KEY_NONE && t >= T_TITLE)
            {
                Space::engine(0.0f);
                return;
            }
        }
    }

    const float VIDEO_FPS = 24.0f;

    struct VideoState
    {
        sf::Image img;
        sf::Texture tex;
        int count;
        int cur;
        bool ok;
#ifndef VH_NO_AUDIO
        sf::Music mus;
        bool audio;
#endif
    };

    void framePath(char* out, int i)
    {
        snprintf(out, 64, "assets/intro/f%04d.jpg", i + 1);
    }

    bool fileThere(const char* p)
    {
        FILE* f = fopen(p, "rb");

        if (f == nullptr)
        {
            return false;
        }

        fclose(f);
        return true;
    }

    int countFrames()
    {
        char p[64];
        int n = 0;

        while (n < 6000)
        {
            framePath(p, n);

            if (!fileThere(p))
            {
                break;
            }

            n++;
        }

        return n;
    }

    void drawFrame(VideoState& v, int idx, float alpha)
    {
        if (idx != v.cur)
        {
            char p[64];
            framePath(p, idx);

            if (v.img.loadFromFile(p))
            {
                if (v.img.getSize() == v.tex.getSize())
                {
                    v.tex.update(v.img);
                }
                else
                {
                    bool ok = v.tex.loadFromImage(v.img);
                    (void)ok;
                }
            }

            v.cur = idx;
        }

        sf::Vector2u sz = v.tex.getSize();
        float sc = std::fmax((float)WIN_W / sz.x, (float)WIN_H / sz.y);
#if VH_SFML3
        sf::Sprite sp(v.tex);
#else
        sf::Sprite sp;
        sp.setTexture(v.tex);
#endif
        sp.setOrigin(vf(sz.x / 2.0f, sz.y / 2.0f));
        sp.setPosition(vf(WIN_W / 2.0f, WIN_H / 2.0f));
        sp.setScale(vf(sc, sc));
        sp.setColor(col(fade(WHITE, alpha)));
        S->win.draw(sp);
    }

    VideoState* VS = nullptr;
    float videoLen = 0;

    void paintVideo()
    {
        float t = now() - startAt;
        rect({0, 0, (float)WIN_W, (float)WIN_H}, BLACK);
        int idx = (int)(t * VIDEO_FPS);

        if (idx >= VS->count)
        {
            idx = VS->count - 1;
        }

        if (idx < 0)
        {
            idx = 0;
        }

        float a = clampf(t / 0.5f, 0, 1) * clampf((videoLen - t) / 0.7f, 0, 1);
        drawFrame(*VS, idx, a < 0.02f ? 0.02f : a);
        float hintA = clampf((t - 1.0f) / 0.6f, 0, 1) * clampf((videoLen - t) / 0.7f, 0, 1);
        text("Space / Esc / click: skip", WIN_W - 190.0f, WIN_H - 28.0f, 11, fade(C_TXT, 0.6f * hintA));
        hotRect({0, 0, (float)WIN_W, (float)WIN_H}, KEY_ENTER);
    }

    bool playVideo()
    {
        int n = countFrames();

        if (n < 2)
        {
            return false;
        }

        VS = new VideoState;
        VS->count = n;
        VS->cur = -1;
        VS->ok = false;
        char p[64];
        framePath(p, 0);

        if (!VS->img.loadFromFile(p) || !VS->tex.loadFromImage(VS->img))
        {
            delete VS;
            VS = nullptr;
            return false;
        }

        VS->tex.setSmooth(true);
        VS->cur = 0;
        VS->ok = true;
        videoLen = n / VIDEO_FPS;

#ifndef VH_NO_AUDIO
        VS->audio = false;

        if (fileThere("assets/intro/intro.ogg") && VS->mus.openFromFile("assets/intro/intro.ogg"))
        {
            VS->audio = true;
            VS->mus.setLoop(false);
        }
#endif

        startAt = now();
        bool audioStarted = false;
        int frames = 0;

        while (true)
        {
            frames++;
            const char* shot = nullptr;

            if (scripted())
            {
                startAt = now() - frames * 1.0f;
            }

            float t = now() - startAt;

#ifndef VH_NO_AUDIO
            if (VS->audio)
            {
                bool loud = !Space::muted && (Space::sfxOn || Space::musicOn) && !scripted();
                VS->mus.setVolume(loud ? 100.0f * (Space::sfxVol > Space::musicVol ? Space::sfxVol : Space::musicVol) : 0.0f);

                if (!audioStarted)
                {
                    audioStarted = true;
                    VS->mus.play();
                }
            }
#endif
            int k = sceneFrame(paintVideo, shot);

            if (t >= videoLen || k == ' ' || k == KEY_ESC || k == KEY_ENTER)
            {
                break;
            }
        }

#ifndef VH_NO_AUDIO
        if (VS->audio)
        {
            VS->mus.stop();
        }
#endif
        delete VS;
        VS = nullptr;
        return true;
    }

    void play()
    {
        if (!playVideo())
        {
            playCode();
        }
    }
}
