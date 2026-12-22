#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define VH_SFML3 (SFML_VERSION_MAJOR >= 3)

#if VH_SFML3
#include <optional>
#endif

namespace Gfx
{
    struct Color
    {
        unsigned char r;
        unsigned char g;
        unsigned char b;
        unsigned char a;
    };

    struct Vec2
    {
        float x;
        float y;
    };

    struct Rect
    {
        float x;
        float y;
        float w;
        float h;
    };

    const Color WHITE = {255, 255, 255, 255};
    const Color BLACK = {0, 0, 0, 255};
    const Color C_BG = {11, 13, 26, 255};
    const Color C_PANEL = {22, 26, 46, 255};
    const Color C_TXT = {236, 238, 250, 255};
    const Color C_DIM = {142, 150, 184, 255};
    const Color C_GREEN = {82, 214, 128, 255};
    const Color C_YEL = {250, 210, 80, 255};
    const Color C_RED = {240, 84, 92, 255};
    const Color C_BLUE = {92, 160, 255, 255};
    const Color C_GREY = {96, 100, 124, 255};
    const Color C_GOLD = {255, 196, 64, 255};
    const Color C_NODE = {44, 52, 94, 255};
    const Color C_BTN = {48, 58, 108, 255};
    const Color C_BTNH = {78, 98, 178, 255};
    const Color C_OFF = {32, 35, 54, 255};
    const Color C_CYAN = {70, 218, 238, 255};
    const Color C_PURPLE = {150, 110, 255, 255};
    const Color C_EDGE = {88, 100, 150, 255};
    const Color C_TEAL = {64, 200, 176, 255};
    const Color C_ORANGE = {255, 150, 50, 255};
    const Color C_INK = {40, 44, 70, 255};
    const Color C_PENCIL = {58, 58, 66, 255};
    const Color C_MARGIN = {196, 70, 84, 255};

    const int WIN_W = 1280;
    const int WIN_H = 760;

    const int FONT_UI = 0;
    const int FONT_HAND = 1;
    const int FONT_MONO = 2;

    const int KEY_NONE = 0;
    const int KEY_BACK = 8;
    const int KEY_ENTER = 13;
    const int KEY_ESC = 27;
    const int KEY_UP = 1001;
    const int KEY_DOWN = 1002;
    const int KEY_LEFT = 1003;
    const int KEY_RIGHT = 1004;
    const int KEY_PICK = 2000;
    const int KEY_EDGE = 3000;
    const int KEY_GAL = 4000;
    const int KEY_ARIA = 5000;
    const int KEY_QUIT = 9999;

    const int SKIN_PLAIN = 0;
    const int SKIN_SHIELD = 1;
    const int SKIN_WARN = 4;
    const int SKIN_CLEAR = 8;

    const int HOT_RECT = 0;
    const int HOT_CIRCLE = 1;
    const int HOT_SEGMENT = 2;
    const int MAXHOT = 96;

    struct Hot
    {
        int kind;
        float x;
        float y;
        float x2;
        float y2;
        float r;
        int key;
    };

    struct State
    {
        sf::RenderWindow win;
        sf::Font font[3];
        bool fontOk[3];
        sf::Texture skin[9];
        bool skinOk[9];
        sf::Texture video;
        sf::Image videoImg;
        int videoCount;
        int videoCur;
        bool videoOk;
        sf::Texture paper;
        bool paperOk;
        sf::Clock clock;
        Hot hot[MAXHOT];
        int nHot;
        Hot lastHot[MAXHOT];
        int nLastHot;
        float mx;
        float my;
        bool open;
        FILE* script;
        char shotDir[200];
        bool fakeMouse;
    };

    State* S = nullptr;

    float clampf(float v, float a, float b)
    {
        if (v < a)
        {
            return a;
        }

        if (v > b)
        {
            return b;
        }

        return v;
    }

    float now()
    {
        return S->clock.getElapsedTime().asSeconds();
    }

    Color rgba(int r, int g, int b, int a)
    {
        Color c = {(unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a};
        return c;
    }

    Color fade(Color c, float a)
    {
        a = clampf(a, 0, 1);
        c.a = (unsigned char)(c.a * a);
        return c;
    }

    Color lerpC(Color a, Color b, float t)
    {
        Color c;
        c.r = (unsigned char)(a.r + (b.r - a.r) * t);
        c.g = (unsigned char)(a.g + (b.g - a.g) * t);
        c.b = (unsigned char)(a.b + (b.b - a.b) * t);
        c.a = (unsigned char)(a.a + (b.a - a.a) * t);
        return c;
    }

    sf::Color col(Color c)
    {
        return sf::Color(c.r, c.g, c.b, c.a);
    }

    sf::Vector2f vf(float x, float y)
    {
        return sf::Vector2f(x, y);
    }

    bool inRect(float px, float py, Rect r)
    {
        return px >= r.x && px < r.x + r.w && py >= r.y && py < r.y + r.h;
    }

    void boxOf(float& ox, float& oy, float& sc)
    {
        sf::Vector2u ws = S->win.getSize();
        float w = (float)(ws.x ? ws.x : 1);
        float h = (float)(ws.y ? ws.y : 1);
        sc = std::fmin(w / WIN_W, h / WIN_H);
        ox = (w - WIN_W * sc) / 2;
        oy = (h - WIN_H * sc) / 2;
    }

    void applyView()
    {
        float ox;
        float oy;
        float sc;
        boxOf(ox, oy, sc);
        sf::Vector2u ws = S->win.getSize();
        float fw = (float)(ws.x ? ws.x : 1);
        float fh = (float)(ws.y ? ws.y : 1);
        sf::View v(vf(WIN_W / 2.0f, WIN_H / 2.0f), vf((float)WIN_W, (float)WIN_H));
#if VH_SFML3
        v.setViewport(sf::FloatRect({ox / fw, oy / fh}, {WIN_W * sc / fw, WIN_H * sc / fh}));
#else
        v.setViewport(sf::FloatRect(ox / fw, oy / fh, WIN_W * sc / fw, WIN_H * sc / fh));
#endif
        S->win.setView(v);
    }

    bool openFont(sf::Font& f, const char* path)
    {
#if VH_SFML3
        return f.openFromFile(path);
#else
        return f.loadFromFile(path);
#endif
    }

    void loadFonts()
    {
        const char* ui[4] = {"assets/font.ttf", "C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"};
        const char* hand[1] = {"assets/hand.ttf"};
        const char* mono[3] = {"assets/mono.ttf", "C:/Windows/Fonts/consola.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"};
        S->fontOk[FONT_UI] = false;

        for (int i = 0; i < 4 && !S->fontOk[FONT_UI]; i++)
        {
            S->fontOk[FONT_UI] = openFont(S->font[FONT_UI], ui[i]);
        }

        S->fontOk[FONT_HAND] = openFont(S->font[FONT_HAND], hand[0]);
        S->fontOk[FONT_MONO] = false;

        for (int i = 0; i < 3 && !S->fontOk[FONT_MONO]; i++)
        {
            S->fontOk[FONT_MONO] = openFont(S->font[FONT_MONO], mono[i]);
        }

        if (!S->fontOk[FONT_UI])
        {
            fprintf(stderr, "No font found: put a .ttf file at assets/font.ttf\n");
        }
    }

    void loadSkins()
    {
        const char* f[9] = {"assets/orb_plain.png", "assets/orb_shield1.png", "assets/orb_shield2.png", "assets/orb_shield3.png", "assets/orb_warn1.png", "assets/orb_warn2.png", "assets/orb_warn3.png", "assets/orb_warn4.png", "assets/orb_clear.png"};

        for (int i = 0; i < 9; i++)
        {
            S->skinOk[i] = S->skin[i].loadFromFile(f[i]);

            if (S->skinOk[i])
            {
                S->skin[i].setSmooth(true);
            }
        }
    }

    void videoPath(char* out, int i)
    {
        snprintf(out, 64, "assets/menu/f%04d.jpg", i + 1);
    }

    void videoOpen()
    {
        S->videoOk = false;
        S->videoCount = 0;
        S->videoCur = -1;
        char p[64];

        while (S->videoCount < 5000)
        {
            videoPath(p, S->videoCount);
            FILE* f = fopen(p, "rb");

            if (f == nullptr)
            {
                break;
            }

            fclose(f);
            S->videoCount++;
        }

        if (S->videoCount == 0)
        {
            return;
        }

        videoPath(p, 0);

        if (S->videoImg.loadFromFile(p) && S->video.loadFromImage(S->videoImg))
        {
            S->video.setSmooth(true);
            S->videoCur = 0;
            S->videoOk = true;
        }
    }

    void makePaper(Color (*fn)(int, int))
    {
        sf::Image img;
#if VH_SFML3
        img.resize(sf::Vector2u((unsigned)WIN_W, (unsigned)WIN_H));
#else
        img.create((unsigned)WIN_W, (unsigned)WIN_H);
#endif

        for (int y = 0; y < WIN_H; y++)
        {
            for (int x = 0; x < WIN_W; x++)
            {
#if VH_SFML3
                img.setPixel(sf::Vector2u((unsigned)x, (unsigned)y), col(fn(x, y)));
#else
                img.setPixel((unsigned)x, (unsigned)y, col(fn(x, y)));
#endif
            }
        }

        S->paperOk = S->paper.loadFromImage(img);
        S->paper.setSmooth(true);
    }

    void rect(Rect r, Color c)
    {
        sf::RectangleShape sh(vf(r.w, r.h));
        sh.setPosition(vf(r.x, r.y));
        sh.setFillColor(col(c));
        S->win.draw(sh);
    }

    void rectLines(Rect r, float t, Color c)
    {
        rect({r.x, r.y, r.w, t}, c);
        rect({r.x, r.y + r.h - t, r.w, t}, c);
        rect({r.x, r.y + t, t, r.h - 2 * t}, c);
        rect({r.x + r.w - t, r.y + t, t, r.h - 2 * t}, c);
    }

    void line(Vec2 a, Vec2 b, float th, Color c)
    {
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        float len = std::sqrt(dx * dx + dy * dy);

        if (len < 0.001f)
        {
            return;
        }

        sf::RectangleShape sh(vf(len, th));
        sh.setOrigin(vf(0, th / 2));
        sh.setPosition(vf(a.x, a.y));
#if VH_SFML3
        sh.setRotation(sf::degrees(std::atan2(dy, dx) * 180.0f / 3.14159265f));
#else
        sh.setRotation(std::atan2(dy, dx) * 180.0f / 3.14159265f);
#endif
        sh.setFillColor(col(c));
        S->win.draw(sh);
    }

    void circle(Vec2 p, float r, Color c)
    {
        sf::CircleShape sh(r, 48);
        sh.setOrigin(vf(r, r));
        sh.setPosition(vf(p.x, p.y));
        sh.setFillColor(col(c));
        S->win.draw(sh);
    }

    void ring(Vec2 p, float inner, float outer, float a0, float a1, int seg, Color c)
    {
        if (seg < 3)
        {
            seg = 3;
        }

        sf::VertexArray va(sf::PrimitiveType::TriangleStrip, (size_t)(seg + 1) * 2);
        sf::Color k = col(c);

        for (int i = 0; i <= seg; i++)
        {
            float a = (a0 + (a1 - a0) * i / seg) * 3.14159265f / 180.0f;
            float cs = std::cos(a);
            float sn = std::sin(a);
            va[i * 2].position = vf(p.x + cs * inner, p.y + sn * inner);
            va[i * 2].color = k;
            va[i * 2 + 1].position = vf(p.x + cs * outer, p.y + sn * outer);
            va[i * 2 + 1].color = k;
        }

        S->win.draw(va);
    }

    void triangle(Vec2 a, Vec2 b, Vec2 c, Color cl)
    {
        sf::VertexArray va(sf::PrimitiveType::Triangles, 3);
        va[0].position = vf(a.x, a.y);
        va[1].position = vf(b.x, b.y);
        va[2].position = vf(c.x, c.y);
        va[0].color = col(cl);
        va[1].color = col(cl);
        va[2].color = col(cl);
        S->win.draw(va);
    }

    void gradV(Rect r, Color top, Color bot, int step)
    {
        for (float y = 0; y < r.h; y += step)
        {
            float h = (y + step > r.h) ? r.h - y : (float)step;
            rect({r.x, r.y + y, r.w, h}, lerpC(top, bot, (y + h / 2) / r.h));
        }
    }

    void rrect(Rect r, float rad, Color c)
    {
        if (rad > r.h / 2)
        {
            rad = r.h / 2;
        }

        if (rad > r.w / 2)
        {
            rad = r.w / 2;
        }

        if (rad < 1)
        {
            rect(r, c);
            return;
        }

        rect({r.x + rad, r.y, r.w - 2 * rad, r.h}, c);
        rect({r.x, r.y + rad, rad, r.h - 2 * rad}, c);
        rect({r.x + r.w - rad, r.y + rad, rad, r.h - 2 * rad}, c);
        ring({r.x + rad, r.y + rad}, 0, rad, 180, 270, 10, c);
        ring({r.x + r.w - rad, r.y + rad}, 0, rad, 270, 360, 10, c);
        ring({r.x + r.w - rad, r.y + r.h - rad}, 0, rad, 0, 90, 10, c);
        ring({r.x + rad, r.y + r.h - rad}, 0, rad, 90, 180, 10, c);
    }

    void rrectLines(Rect r, float rad, float t, Color c)
    {
        if (rad > r.h / 2)
        {
            rad = r.h / 2;
        }

        if (rad > r.w / 2)
        {
            rad = r.w / 2;
        }

        rect({r.x + rad, r.y, r.w - 2 * rad, t}, c);
        rect({r.x + rad, r.y + r.h - t, r.w - 2 * rad, t}, c);
        rect({r.x, r.y + rad, t, r.h - 2 * rad}, c);
        rect({r.x + r.w - t, r.y + rad, t, r.h - 2 * rad}, c);
        ring({r.x + rad, r.y + rad}, rad - t, rad, 180, 270, 10, c);
        ring({r.x + r.w - rad, r.y + rad}, rad - t, rad, 270, 360, 10, c);
        ring({r.x + r.w - rad, r.y + r.h - rad}, rad - t, rad, 0, 90, 10, c);
        ring({r.x + rad, r.y + r.h - rad}, rad - t, rad, 90, 180, 10, c);
    }

    void glow(Vec2 p, float r, Color c, int layers, float strength)
    {
        for (int i = layers; i >= 1; i--)
        {
            circle(p, r + i * 3.0f, fade(c, strength * (layers - i + 1) / layers));
        }
    }

    unsigned charSize(int font, int size)
    {
        float k = (font == FONT_HAND) ? 1.0f : 0.92f;
        return (unsigned)(size * k + 0.5f);
    }

    float textW(const char* s, int size, int font = FONT_UI)
    {
        if (!S->fontOk[font])
        {
            font = FONT_UI;
        }

        if (!S->fontOk[font])
        {
            return strlen(s) * size * 0.55f;
        }

#if VH_SFML3
        sf::Text t(S->font[font], sf::String::fromUtf8(s, s + strlen(s)), charSize(font, size));
        return t.getLocalBounds().size.x;
#else
        sf::Text t(sf::String::fromUtf8(s, s + strlen(s)), S->font[font], charSize(font, size));
        return t.getLocalBounds().width;
#endif
    }

    void text(const char* s, float x, float y, int size, Color c, int font = FONT_UI)
    {
        if (!S->fontOk[font])
        {
            font = FONT_UI;
        }

        if (!S->fontOk[font])
        {
            return;
        }

        unsigned cs = charSize(font, size);
#if VH_SFML3
        sf::Text t(S->font[font], sf::String::fromUtf8(s, s + strlen(s)), cs);
#else
        sf::Text t(sf::String::fromUtf8(s, s + strlen(s)), S->font[font], cs);
#endif
        t.setFillColor(col(c));
        t.setPosition(vf(std::floor(x), std::floor(y - cs * 0.12f)));
        S->win.draw(t);
    }

    void textC(const char* s, float cx, float cy, int size, Color c, int font = FONT_UI)
    {
        text(s, cx - textW(s, size, font) / 2, cy - size / 2.0f, size, c, font);
    }

    float textSpW(const char* s, int size, float sp)
    {
        int n = (int)strlen(s);
        return n ? textW(s, size) + (n - 1) * sp : 0;
    }

    void textSp(const char* s, float x, float y, int size, float sp, Color c)
    {
        char pre[128];
        int n = (int)strlen(s);

        for (int i = 0; i < n && i < 120; i++)
        {
            pre[i] = s[i];
            pre[i + 1] = '\0';
            char one[2] = {s[i], '\0'};

            if (s[i] != ' ')
            {
                text(one, x + textW(pre, size) - textW(one, size) + i * sp, y, size, c);
            }
        }
    }

    float wrap(const char* s, float x, float y, float w, int size, Color c, int font = FONT_UI, bool draw = true, float pitch = 0)
    {
        if (pitch <= 0)
        {
            pitch = size + 4.0f;
        }

        char lineBuf[512];
        char tryBuf[512];
        lineBuf[0] = '\0';
        int n = (int)strlen(s);
        int i = 0;

        while (i <= n)
        {
            int j = i;

            while (j < n && s[j] != ' ' && s[j] != '\n')
            {
                j++;
            }

            char word[256];
            int wl = j - i;

            if (wl > 255)
            {
                wl = 255;
            }

            strncpy(word, s + i, wl);
            word[wl] = '\0';

            if (lineBuf[0] == '\0')
            {
                snprintf(tryBuf, sizeof tryBuf, "%s", word);
            }
            else
            {
                snprintf(tryBuf, sizeof tryBuf, "%s %s", lineBuf, word);
            }

            if (lineBuf[0] != '\0' && textW(tryBuf, size, font) > w)
            {
                if (draw)
                {
                    text(lineBuf, x, y, size, c, font);
                }

                y += pitch;
                snprintf(lineBuf, sizeof lineBuf, "%s", word);
            }
            else
            {
                snprintf(lineBuf, sizeof lineBuf, "%s", tryBuf);
            }

            if (j < n && s[j] == '\n')
            {
                if (draw)
                {
                    text(lineBuf, x, y, size, c, font);
                }

                y += pitch;
                lineBuf[0] = '\0';
            }

            i = j + 1;
        }

        if (lineBuf[0] != '\0')
        {
            if (draw)
            {
                text(lineBuf, x, y, size, c, font);
            }

            y += pitch;
        }

        return y;
    }

    void sprite(const sf::Texture& tex, float cx, float cy, float size, Color tint)
    {
        sf::Vector2u sz = tex.getSize();
        float k = size / (float)(sz.x > sz.y ? sz.x : sz.y);
#if VH_SFML3
        sf::Sprite sp(tex);
#else
        sf::Sprite sp;
        sp.setTexture(tex);
#endif
        sp.setOrigin(vf(sz.x / 2.0f, sz.y / 2.0f));
        sp.setPosition(vf(cx, cy));
        sp.setScale(vf(k, k));
        sp.setColor(col(tint));
        S->win.draw(sp);
    }

    bool skinReady(int i)
    {
        return i >= 0 && i < 9 && S->skinOk[i];
    }

    void skin(int i, float cx, float cy, float size, Color tint)
    {
        if (skinReady(i))
        {
            sprite(S->skin[i], cx, cy, size, tint);
        }
    }

    bool videoReady()
    {
        return S->videoOk;
    }

    void videoDraw(float t, Color tint)
    {
        if (!S->videoOk)
        {
            return;
        }

        int n = S->videoCount;
        int k = (int)(t * 24.0f);
        int idx = k % n;

        if (n > 1)
        {
            int period = 2 * (n - 1);
            int m = k % period;
            idx = m < n ? m : period - m;
        }

        if (idx != S->videoCur)
        {
            char p[64];
            videoPath(p, idx);

            if (S->videoImg.loadFromFile(p))
            {
                if (S->videoImg.getSize() == S->video.getSize())
                {
                    S->video.update(S->videoImg);
                }
                else
                {
                    bool ok = S->video.loadFromImage(S->videoImg);
                    (void)ok;
                }
            }

            S->videoCur = idx;
        }

        sf::Vector2u sz = S->video.getSize();
        float sc = std::fmax((float)WIN_W / sz.x, (float)WIN_H / sz.y);
#if VH_SFML3
        sf::Sprite sp(S->video);
#else
        sf::Sprite sp;
        sp.setTexture(S->video);
#endif
        sp.setOrigin(vf(sz.x / 2.0f, sz.y / 2.0f));
        sp.setPosition(vf(WIN_W / 2.0f, WIN_H / 2.0f));
        sp.setScale(vf(sc, sc));
        sp.setColor(col(tint));
        S->win.draw(sp);
    }

    void paperDraw()
    {
        if (!S->paperOk)
        {
            return;
        }

#if VH_SFML3
        sf::Sprite sp(S->paper);
#else
        sf::Sprite sp;
        sp.setTexture(S->paper);
#endif
        S->win.draw(sp);
    }

    void addHot(int kind, float x, float y, float x2, float y2, float r, int key)
    {
        if (S->nHot >= MAXHOT)
        {
            return;
        }

        Hot& t = S->hot[S->nHot];
        t.kind = kind;
        t.x = x;
        t.y = y;
        t.x2 = x2;
        t.y2 = y2;
        t.r = r;
        t.key = key;
        S->nHot++;
    }

    void clearHot()
    {
        S->nHot = 0;
    }

    void hotRect(Rect r, int key)
    {
        addHot(HOT_RECT, r.x, r.y, r.x + r.w, r.y + r.h, 0, key);
    }

    void hotCircle(Vec2 c, float r, int key)
    {
        addHot(HOT_CIRCLE, c.x, c.y, c.x, c.y, r, key);
    }

    void hotSegment(Vec2 a, Vec2 b, float reach, int key)
    {
        addHot(HOT_SEGMENT, a.x, a.y, b.x, b.y, reach, key);
    }

    float segDist(const Hot& t, float px, float py)
    {
        float dx = t.x2 - t.x;
        float dy = t.y2 - t.y;
        float len2 = dx * dx + dy * dy;
        float u = 0;

        if (len2 > 0)
        {
            u = clampf(((px - t.x) * dx + (py - t.y) * dy) / len2, 0, 1);
        }

        float qx = t.x + u * dx - px;
        float qy = t.y + u * dy - py;
        return std::sqrt(qx * qx + qy * qy);
    }

    int hitTest(float px, float py)
    {
        for (int i = S->nLastHot - 1; i >= 0; i--)
        {
            const Hot& t = S->lastHot[i];

            if (t.kind == HOT_RECT && px >= t.x && px < t.x2 && py >= t.y && py < t.y2)
            {
                return t.key;
            }

            if (t.kind == HOT_CIRCLE)
            {
                float dx = px - t.x;
                float dy = py - t.y;

                if (dx * dx + dy * dy <= t.r * t.r)
                {
                    return t.key;
                }
            }
        }

        int best = KEY_NONE;
        float bestD = 1e9f;

        for (int i = 0; i < S->nLastHot; i++)
        {
            const Hot& t = S->lastHot[i];

            if (t.kind == HOT_SEGMENT)
            {
                float d = segDist(t, px, py);

                if (d <= t.r && d < bestD)
                {
                    bestD = d;
                    best = t.key;
                }
            }
        }

        return best;
    }

    bool hoverRect(Rect r)
    {
        return inRect(S->mx, S->my, r);
    }

    bool hoverCircle(Vec2 c, float r)
    {
        float dx = S->mx - c.x;
        float dy = S->my - c.y;
        return dx * dx + dy * dy <= r * r;
    }

    int hoverKey()
    {
        return hitTest(S->mx, S->my);
    }

    void makeWindow(bool scripted)
    {
        unsigned w = WIN_W;
        unsigned h = WIN_H;

        if (!scripted)
        {
            sf::VideoMode dm = sf::VideoMode::getDesktopMode();
#if VH_SFML3
            float dw = (float)dm.size.x;
            float dh = (float)dm.size.y;
#else
            float dw = (float)dm.width;
            float dh = (float)dm.height;
#endif
            float k = std::fmin(dw * 0.96f / WIN_W, (dh - 100.0f) / WIN_H);
            k = clampf(k, 0.6f, 2.0f);
            w = (unsigned)(WIN_W * k);
            h = (unsigned)(WIN_H * k);
        }

        sf::ContextSettings cs;
#if VH_SFML3
        cs.antiAliasingLevel = 4;
        S->win.create(sf::VideoMode({w, h}), "Vault Heist: The Escape Network", sf::Style::Titlebar | sf::Style::Resize | sf::Style::Close, sf::State::Windowed, cs);
#else
        cs.antialiasingLevel = 4;
        S->win.create(sf::VideoMode(w, h), "Vault Heist: The Escape Network", sf::Style::Titlebar | sf::Style::Resize | sf::Style::Close, cs);
#endif
        S->win.setKeyRepeatEnabled(true);
        S->win.setFramerateLimit(scripted ? 0 : 60);
    }

    void init()
    {
        S = new State;
        S->nHot = 0;
        S->nLastHot = 0;
        S->mx = -100;
        S->my = -100;
        S->paperOk = false;
        S->fakeMouse = false;
        S->script = nullptr;
        S->shotDir[0] = '\0';
        const char* sc = getenv("VH_SCRIPT");

        if (sc != nullptr && sc[0] != '\0')
        {
            S->script = fopen(sc, "r");
        }

        const char* sd = getenv("VH_SHOTS");

        if (sd != nullptr)
        {
            snprintf(S->shotDir, sizeof S->shotDir, "%s", sd);
        }

        makeWindow(S->script != nullptr);
        loadFonts();
        loadSkins();
        videoOpen();
        S->open = true;
    }

    void shutdown()
    {
        if (S->script != nullptr)
        {
            fclose(S->script);
        }

        S->win.close();
        delete S;
        S = nullptr;
    }

    bool scripted()
    {
        return S->script != nullptr;
    }

    void beginFrame()
    {
        S->nHot = 0;
        S->win.clear(sf::Color::Black);
        applyView();
        rect({0, 0, (float)WIN_W, (float)WIN_H}, C_BG);
    }

    void saveShot(const char* name)
    {
        char path[300];
        snprintf(path, sizeof path, "%s/%s.png", S->shotDir[0] ? S->shotDir : ".", name);
        sf::Vector2u ws = S->win.getSize();
        sf::Texture t;
#if VH_SFML3
        if (!t.resize(ws))
        {
            return;
        }
#else
        t.create(ws.x, ws.y);
#endif
        t.update(S->win);

        if (!t.copyToImage().saveToFile(path))
        {
            fprintf(stderr, "could not save %s\n", path);
        }
    }

    void endFrame()
    {
        for (int i = 0; i < S->nHot; i++)
        {
            S->lastHot[i] = S->hot[i];
        }

        S->nLastHot = S->nHot;
    }

    void updateMouse()
    {
        if (S->fakeMouse)
        {
            return;
        }

        sf::Vector2i pm = sf::Mouse::getPosition(S->win);
        float ox;
        float oy;
        float sc;
        boxOf(ox, oy, sc);
        S->mx = (pm.x - ox) / sc;
        S->my = (pm.y - oy) / sc;
    }

    int keyByName(const char* w)
    {
        if (strcmp(w, "ENTER") == 0)
        {
            return KEY_ENTER;
        }

        if (strcmp(w, "ESC") == 0)
        {
            return KEY_ESC;
        }

        if (strcmp(w, "BACK") == 0)
        {
            return KEY_BACK;
        }

        if (strcmp(w, "SPACE") == 0)
        {
            return ' ';
        }

        if (strcmp(w, "UP") == 0)
        {
            return KEY_UP;
        }

        if (strcmp(w, "DOWN") == 0)
        {
            return KEY_DOWN;
        }

        if (strcmp(w, "LEFT") == 0)
        {
            return KEY_LEFT;
        }

        if (strcmp(w, "RIGHT") == 0)
        {
            return KEY_RIGHT;
        }

        if (strncmp(w, "EDGE", 4) == 0)
        {
            return KEY_EDGE + atoi(w + 4);
        }

        if (strncmp(w, "PICK", 4) == 0)
        {
            return KEY_PICK + atoi(w + 4);
        }

        if (strncmp(w, "GAL", 3) == 0)
        {
            return KEY_GAL + atoi(w + 3);
        }

        if (strcmp(w, "ARIA") == 0)
        {
            return KEY_ARIA;
        }

        if (strcmp(w, "SPACE") == 0)
        {
            return ' ';
        }

        return (unsigned char)w[0];
    }

    int tapErrors = 0;
    int taps = 0;

    int tap(int key)
    {
        for (int i = 0; i < S->nLastHot; i++)
        {
            const Hot& t = S->lastHot[i];

            if (t.key != key)
            {
                continue;
            }

            float px = (t.x + t.x2) / 2;
            float py = (t.y + t.y2) / 2;
            int got = hitTest(px, py);
            taps++;

            if (got != key)
            {
                fprintf(stderr, "TAP MISMATCH: wanted key %d, the click at (%.0f, %.0f) gave %d\n", key, px, py, got);
                tapErrors++;
            }

            return got;
        }

        fprintf(stderr, "TAP MISSING: no clickable item with key %d on screen\n", key);
        tapErrors++;
        return KEY_NONE;
    }

    int scriptStep(bool& shot, char* shotName)
    {
        char cmd[32];
        char arg[64];
        shot = false;

        while (true)
        {
            if (fscanf(S->script, "%31s", cmd) != 1)
            {
                fprintf(stderr, "SCRIPT ENDED (taps %d, tap errors %d)\n", taps, tapErrors);
                exit(tapErrors == 0 ? 3 : 4);
            }

            if (cmd[0] == '#')
            {
                int c = fgetc(S->script);

                while (c != '\n' && c != EOF)
                {
                    c = fgetc(S->script);
                }

                continue;
            }

            if (fscanf(S->script, "%63s", arg) != 1)
            {
                arg[0] = '\0';
            }

            if (strcmp(cmd, "key") == 0)
            {
                return keyByName(arg);
            }

            if (strcmp(cmd, "tap") == 0)
            {
                int k = tap(keyByName(arg));
                return k == KEY_NONE ? -1 : k;
            }

            if (strcmp(cmd, "shot") == 0)
            {
                shot = true;
                snprintf(shotName, 64, "%s", arg);
                return KEY_NONE;
            }

            if (strcmp(cmd, "mouse") == 0)
            {
                char arg2[32];

                if (fscanf(S->script, "%31s", arg2) == 1)
                {
                    S->fakeMouse = true;
                    S->mx = (float)atof(arg);
                    S->my = (float)atof(arg2);
                }

                return KEY_NONE;
            }
        }
    }

    int specialKey(int code)
    {
#if VH_SFML3
        sf::Keyboard::Key k = (sf::Keyboard::Key)code;
#else
        sf::Keyboard::Key k = (sf::Keyboard::Key)code;
#endif

        if (k == sf::Keyboard::Key::Enter)
        {
            return KEY_ENTER;
        }

        if (k == sf::Keyboard::Key::Escape)
        {
            return KEY_ESC;
        }

        if (k == sf::Keyboard::Key::Backspace)
        {
            return KEY_BACK;
        }

        if (k == sf::Keyboard::Key::Up)
        {
            return KEY_UP;
        }

        if (k == sf::Keyboard::Key::Down)
        {
            return KEY_DOWN;
        }

        if (k == sf::Keyboard::Key::Left)
        {
            return KEY_LEFT;
        }

        if (k == sf::Keyboard::Key::Right)
        {
            return KEY_RIGHT;
        }

        return KEY_NONE;
    }

    int pollInput()
    {
        int got = KEY_NONE;
#if VH_SFML3
        while (const std::optional<sf::Event> ev = S->win.pollEvent())
        {
            if (ev->is<sf::Event::Closed>())
            {
                got = KEY_QUIT;
            }
            else if (const sf::Event::KeyPressed* kp = ev->getIf<sf::Event::KeyPressed>())
            {
                int k = specialKey((int)kp->code);

                if (k != KEY_NONE && got == KEY_NONE)
                {
                    got = k;
                }
            }
            else if (const sf::Event::TextEntered* te = ev->getIf<sf::Event::TextEntered>())
            {
                if (te->unicode >= 32 && te->unicode < 127 && got == KEY_NONE)
                {
                    got = (int)te->unicode;
                }
            }
            else if (const sf::Event::MouseButtonPressed* mb = ev->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mb->button == sf::Mouse::Button::Left && got == KEY_NONE)
                {
                    S->fakeMouse = false;
                    updateMouse();
                    got = hitTest(S->mx, S->my);
                }
            }
            else if (ev->is<sf::Event::MouseMoved>())
            {
                S->fakeMouse = false;
            }
        }
#else
        sf::Event e;

        while (S->win.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
            {
                got = KEY_QUIT;
            }
            else if (e.type == sf::Event::KeyPressed)
            {
                int k = specialKey((int)e.key.code);

                if (k != KEY_NONE && got == KEY_NONE)
                {
                    got = k;
                }
            }
            else if (e.type == sf::Event::TextEntered)
            {
                if (e.text.unicode >= 32 && e.text.unicode < 127 && got == KEY_NONE)
                {
                    got = (int)e.text.unicode;
                }
            }
            else if (e.type == sf::Event::MouseButtonPressed)
            {
                if (e.mouseButton.button == sf::Mouse::Button::Left && got == KEY_NONE)
                {
                    S->fakeMouse = false;
                    updateMouse();
                    got = hitTest(S->mx, S->my);
                }
            }
            else if (e.type == sf::Event::MouseMoved)
            {
                S->fakeMouse = false;
            }
        }
#endif

        if (got == KEY_QUIT)
        {
            shutdown();
            exit(0);
        }

        return got;
    }

    int (*keyHook)(int) = nullptr;
    float lastInput = 0;

    int filterKey(int k)
    {
        if (k != KEY_NONE)
        {
            lastInput = now();
        }

        if (k != KEY_NONE && keyHook != nullptr)
        {
            return keyHook(k);
        }

        return k;
    }

    int sceneFrame(void (*paint)(), const char* shotName)
    {
        updateMouse();
        beginFrame();
        paint();
        endFrame();

        if (shotName != nullptr)
        {
            saveShot(shotName);
        }

        S->win.display();

        if (S->script != nullptr)
        {
            return KEY_NONE;
        }

        return filterKey(pollInput());
    }

    int waitKey(void (*paint)())
    {
        while (true)
        {
            updateMouse();
            beginFrame();
            paint();
            endFrame();

            if (S->script != nullptr)
            {
                bool shot = false;
                char name[64];
                int k = scriptStep(shot, name);

                if (shot)
                {
                    saveShot(name);
                }

                S->win.display();

                if (k > 0)
                {
                    k = filterKey(k);
                }

                if (k > 0)
                {
                    return k;
                }

                continue;
            }

            S->win.display();
            int k = filterKey(pollInput());

            if (k != KEY_NONE)
            {
                return k;
            }
        }
    }

    void showFor(void (*paint)(), int ms)
    {
        float end = now() + ms / 1000.0f;

        do
        {
            updateMouse();
            beginFrame();
            paint();
            endFrame();
            S->win.display();

            if (S->script != nullptr)
            {
                return;
            }

            pollInput();
        }
        while (now() < end);
    }
}
