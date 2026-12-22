#pragma once

#include <cmath>
#include <cstdio>
#include <cstring>
#include "Gfx.h"
#include "Space.h"
#include "Aria.h"
#include "Renderer.h"
#include "StatePanel.h"

namespace Screens
{
    using namespace Gfx;

    struct ScreenState
    {
        char typed[8];
        float deniedAt;
        float startAt;
        int armedReset;
        int lastSound;
        bool scenesOn;
        bool dev;
    };

    ScreenState W = {"", -10, 0, 0, -1, true, false};

    const char* SOUND_NAME[Space::S_COUNT] =
    {
        "hover", "click", "whoosh", "warp", "alarm", "chime", "sputter", "denied", "boom", "ignite", "ping", "dev sting"
    };

    void panelBg(const char* title, Color ac)
    {
        Space::music(Space::MUSIC_MENU);
        Renderer::spaceBackdrop();
        text(title, 40, 22, 26, ac);
        rect({40, 56, 64, 2}, ac);
    }

    void paintPassword()
    {
        panelBg("DEV MODE", rgba(255, 158, 196, 255));
        float t = now();
        Rect r = {440, 150, 400, 420};
        float shake = 0;

        if (t - W.deniedAt < 0.45f)
        {
            shake = std::sin((t - W.deniedAt) * 70) * 10 * (1 - (t - W.deniedAt) / 0.45f);
        }

        r.x += shake;
        Renderer::glassPanel(r, rgba(255, 158, 196, 255));
        textC("ENTER THE DEV PASSWORD", r.x + r.w / 2, r.y + 34, 16, C_TXT);
        textC("unlocks every mission and the test tools", r.x + r.w / 2, r.y + 58, 12, C_DIM);

        for (int i = 0; i < 4; i++)
        {
            Rect c = {r.x + 80 + i * 62.0f, r.y + 86, 48, 56};
            bool filled = i < (int)strlen(W.typed);
            rrect(c, 8, rgba(6, 8, 20, 255));
            rrectLines(c, 8, 1.5f, filled ? rgba(255, 158, 196, 255) : rgba(80, 90, 140, 255));

            if (filled)
            {
                circle({c.x + c.w / 2, c.y + c.h / 2}, 8, rgba(255, 158, 196, 255));
            }
        }

        if (t - W.deniedAt < 1.6f)
        {
            textC("ACCESS DENIED", r.x + r.w / 2, r.y + 164, 15, C_RED);
        }

        for (int d = 1; d <= 9; d++)
        {
            char l[2] = {(char)('0' + d), '\0'};
            int col = (d - 1) % 3;
            int row = (d - 1) / 3;
            Renderer::button({r.x + 95 + col * 72.0f, r.y + 188 + row * 50.0f, 64, 42}, l, '0' + d, true, C_BTN, 18);
        }

        Renderer::button({r.x + 95, r.y + 338, 64, 42}, "Del", KEY_BACK, true, C_BTN, 14);
        Renderer::button({r.x + 167, r.y + 338, 64, 42}, "0", '0', true, C_BTN, 18);
        Renderer::button({r.x + 239, r.y + 338, 64, 42}, "OK", KEY_ENTER, true, rgba(40, 110, 80, 255), 16);
        Renderer::button({40, 708, 160, 38}, "< Back  (Esc)", KEY_ESC);
    }

    bool password(const char* secret)
    {
        W.typed[0] = '\0';
        W.deniedAt = -10;

        while (true)
        {
            int k = waitKey(paintPassword);
            int n = (int)strlen(W.typed);

            if (k == KEY_ESC)
            {
                return false;
            }

            if (k >= '0' && k <= '9' && n < 4)
            {
                W.typed[n] = (char)k;
                W.typed[n + 1] = '\0';
                Space::play(Space::S_CLICK, 0.6f);
            }
            else if (k == KEY_BACK && n > 0)
            {
                W.typed[n - 1] = '\0';
            }

            n = (int)strlen(W.typed);

            if (n == 4 || (k == KEY_ENTER && n > 0))
            {
                if (strcmp(W.typed, secret) == 0)
                {
                    return true;
                }

                W.typed[0] = '\0';
                W.deniedAt = now();
                Space::play(Space::S_DENIED, 1.0f);
            }
        }
    }

    float hash01(int n)
    {
        unsigned h = (unsigned)n * 2654435761u;
        h ^= h >> 13;
        h *= 2246822519u;
        h ^= h >> 16;
        return (h & 0xFFFF) / 65535.0f;
    }

    void paintUnlock()
    {
        float u = now() - W.startAt;
        Color pink = rgba(255, 158, 196, 255);
        Color cyan = rgba(79, 232, 255, 255);
        Renderer::spaceBackdrop();
        rect({0, 0, (float)WIN_W, (float)WIN_H}, rgba(0, 0, 0, 140));
        float flash = clampf(1 - u / 0.35f, 0, 1);

        if (flash > 0)
        {
            rect({0, 0, (float)WIN_W, (float)WIN_H}, fade(pink, 0.55f * flash));
        }

        if (u < 1.1f)
        {
            int frame = (int)(u * 24);

            for (int i = 0; i < 14; i++)
            {
                float y = hash01(frame * 31 + i) * WIN_H;
                float h = 2 + hash01(frame * 17 + i) * 18;
                float x = (hash01(frame * 7 + i) - 0.5f) * 80;
                rect({x, y, (float)WIN_W, h}, fade(i % 2 ? cyan : pink, 0.18f * (1 - u / 1.1f)));
            }
        }

        float cx = 640;
        float cy = 360;

        for (int i = 0; i < 90; i++)
        {
            float a = hash01(i) * 6.2832f;
            float sp = 160 + hash01(i + 500) * 420;
            float d = sp * u * (1.2f - 0.25f * u);
            float life = clampf(1 - u / 2.4f, 0, 1);
            circle({cx + std::cos(a) * d, cy + std::sin(a) * d}, 2 + 3 * hash01(i + 900), fade(i % 3 ? pink : cyan, life));
        }

        for (int k = 0; k < 3; k++)
        {
            float rr = (u - k * 0.18f) * 520;

            if (rr > 0 && rr < 900)
            {
                glow({cx, cy}, rr, k == 1 ? cyan : pink, 2, 0.05f * clampf(1 - rr / 900, 0, 1));
            }
        }

        float pop = clampf(u / 0.4f, 0, 1);
        float sc = pop < 1 ? 0.6f + 0.55f * pop : 1.15f - 0.15f * clampf((u - 0.4f) / 0.3f, 0, 1);
        int size = (int)(46 * sc);
        float jx = u < 0.9f ? (hash01((int)(u * 30)) - 0.5f) * 8 : 0;
        textC("DEV MODE UNLOCKED", cx + jx + 3, cy, size, fade(cyan, 0.6f));
        textC("DEV MODE UNLOCKED", cx + jx - 3, cy, size, fade(pink, 0.6f));
        textC("DEV MODE UNLOCKED", cx, cy, size, WHITE);
        float sub = clampf((u - 0.7f) / 0.4f, 0, 1);
        textC("all 10 missions open  -  hints and assist toggle on", cx, cy + 50, 15, fade(C_TXT, sub));
    }

    void unlockFx()
    {
        Space::play(Space::S_STING, 1.0f);
        W.startAt = now();
        float dur = 2.6f;
        int frames = 0;

        while (true)
        {
            const char* shot = nullptr;
            frames++;

            if (scripted())
            {
                W.startAt = now() - frames * 0.35f;
                shot = (frames == 3 && getenv("VH_SCENE_SHOTS") != nullptr) ? "scene_dev_unlock" : nullptr;
            }

            int k = sceneFrame(paintUnlock, shot);

            if (now() - W.startAt > dur || k == ' ' || k == KEY_ESC || k == KEY_ENTER)
            {
                return;
            }
        }
    }

    void paintDev()
    {
        Color pink = rgba(255, 158, 196, 255);
        panelBg("DEV MODE", pink);
        text("All 10 missions are open. Stars you earn here are not saved.", 40, 72, 14, C_TXT);
        float x = 40;
        float y = 112;
        Renderer::glassPanel({x, y, 580, 300}, pink);
        text("ASSIST AND HINTS  (from the SpaceHeist ARIA game)", x + 18, y + 14, 12, pink);
        wrap("These two features change how stars work, so they are only in dev mode. In a mission: ? (or the Hint chip under ARIA) gives a hint and caps that mission at 2 stars. T switches ARIA's assist on or off.", x + 18, y + 38, 544, 13, C_DIM);
        char b[64];
        snprintf(b, sizeof b, "ARIA assist: %s  (T)", Aria::assist ? "ON" : "OFF");
        Renderer::button({x + 18, y + 130, 260, 42}, b, 't', true, Aria::assist ? rgba(40, 110, 80, 255) : C_BTN);
        Renderer::button({x + 18, y + 236, 260, 42}, "Play unlock animation  (U)", 'u');
        Renderer::button({x + 296, y + 236, 266, 42}, "Leave dev mode  (L)", 'l', true, rgba(120, 44, 60, 255));
        float gx = 660;
        Renderer::glassPanel({gx, y, 580, 300}, C_CYAN);
        text("GALAXY SCENE PREVIEWS", gx + 18, y + 14, 12, C_CYAN);
        const char* sc[4] = {"Zoom in and out  (1)", "Ship flight + warp  (2)", "FUEL INSUFFICIENT  (3)", "FUEL RECHARGED  (4)"};

        for (int i = 0; i < 4; i++)
        {
            Renderer::button({gx + 18 + (i % 2) * 280.0f, y + 44 + (i / 2) * 56.0f, 264, 44}, sc[i], '1' + i);
        }

        Renderer::glassPanel({40, 430, 1200, 250}, C_GOLD);
        text("SOUND TEST  (all sounds are made in code)", 58, 444, 12, C_GOLD);

        for (int i = 0; i < Space::S_COUNT; i++)
        {
            Rect r = {58 + (i % 6) * 194.0f, 474 + (i / 6) * 56.0f, 180, 44};
            Renderer::button(r, SOUND_NAME[i], KEY_PICK + i, true, i == W.lastSound ? rgba(70, 60, 140, 255) : C_BTN);
        }

        wrap("Music, sound effects and galaxy scenes can be switched in Settings. M mutes everything on any screen.", 58, 600, 1160, 13, C_DIM);
        Renderer::button({40, 708, 160, 38}, "< Back  (Esc)", KEY_ESC);
    }

    int dev()
    {
        return waitKey(paintDev);
    }

    void soundTest(int i)
    {
        W.lastSound = i;
        Space::play(i, 1.0f);
    }

    const int SET_N = 10;

    void paintSettings()
    {
        panelBg("SETTINGS", C_CYAN);
        Renderer::glassPanel({40, 84, 1200, 600}, C_CYAN);
        text("SOUND", 70, 98, 12, C_GOLD);
        text("GAME", 660, 98, 12, C_GOLD);
        rect({70, 116, 40, 2}, C_GOLD);
        rect({660, 116, 40, 2}, C_GOLD);
        const char* lab[SET_N] = {"Music", "Music volume", "Sound effects", "Sound volume", "Galaxy scenes (zoom, flight, fuel)", "Intro animation (rocket launch)", "ARIA speech bubbles", "Open state panel on mission start", "Heat and fuel warning flashes", "Reset progress"};
        const char* des[SET_N] = {"Background music on the menus and in missions.", "Click to step: 0, 25, 50, 75, 100 percent.", "Clicks, alarms, chimes and the ship engine.", "Click to step: 0, 25, 50, 75, 100 percent.", "Cutscenes when you fly between galaxies.", "The countdown and launch when the game starts.", "ARIA's messages and tips (she stays on screen).", "The right-hand panel slides in when a mission begins.", "Red flashes when heat is high or fuel is low.", ""};
        bool on[SET_N] = {Space::musicOn, true, Space::sfxOn, true, W.scenesOn, Space::introOn, Aria::chatter, Space::panelAuto, Space::warnFx, true};

        for (int i = 0; i < SET_N; i++)
        {
            float cx = i < 5 ? 70.0f : 660.0f;
            float y = 134 + (i % 5) * 108.0f;
            text(lab[i], cx, y + 8, 17, C_TXT);
            text(des[i], cx, y + 36, 12, C_DIM);
            char k[4];
            snprintf(k, sizeof k, "%d", (i + 1) % 10);
            Renderer::keycap(cx + 410, y + 10, k);
            Rect b = {cx + 446, y, 130, 44};
            char v[24];

            if (i == 1 || i == 3)
            {
                float vol = i == 1 ? Space::musicVol : Space::sfxVol;
                snprintf(v, sizeof v, "%d%%", (int)(vol * 100 + 0.5f));
                Renderer::button(b, v, '1' + i, true, C_BTN, 16);
                rrect({cx, y + 58, 400, 8}, 4, C_OFF);

                if (vol > 0.01f)
                {
                    rrect({cx, y + 58, 400 * vol, 8}, 4, C_CYAN);
                }
            }
            else if (i == 9)
            {
                Renderer::button(b, W.armedReset ? "Sure? click" : "Reset", '0', true, rgba(120, 44, 60, 255), 15);

                if (W.armedReset)
                {
                    text("All stars and the ship position will be deleted.", cx, y + 36, 12, C_RED);
                }
            }
            else
            {
                Renderer::button(b, on[i] ? "ON" : "OFF", '1' + i, true, on[i] ? rgba(40, 110, 80, 255) : rgba(120, 44, 60, 255), 16);
            }
        }

        if (W.dev)
        {
            textC("Dev mode is on: stars from dev mode are never saved.", 640, 650, 13, rgba(255, 158, 196, 255));
        }

        textC("M mutes all sound on any screen (it is remembered). P opens or closes the right-hand panel in a mission.", 640, 670, 12, C_DIM);
        Renderer::button({40, 708, 160, 38}, "< Back  (Esc)", KEY_ESC);
    }

    int settings(bool scenesOn, bool dev)
    {
        W.scenesOn = scenesOn;
        W.dev = dev;
        return waitKey(paintSettings);
    }
}
