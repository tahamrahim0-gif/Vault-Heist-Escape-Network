#pragma once

#include <cmath>
#include "Gfx.h"

#ifndef VH_NO_AUDIO
#include <SFML/Audio.hpp>
#if VH_SFML3
#include <vector>
#endif
#endif

namespace Space
{
    using namespace Gfx;

    const float PI = 3.14159265f;
    const float TAU = 6.2831853f;

    const int T_SOLID = 0;
    const int T_GLOW = 1;
    const int T_DOT = 2;
    const int T_STAR4 = 3;
    const int T_RING = 4;
    const int T_DISC = 5;
    const int T_SHADE = 6;
    const int T_RIM = 7;
    const int T_RINGB = 8;
    const int T_RINGF = 9;
    const int T_SURF0 = 10;
    const int T_CLOUD = 14;
    const int T_FLAME = 15;

    const int B_ALPHA = 0;
    const int B_ADD = 1;
    const int TILE = 256;
    const int ATLAS = 1024;
    const int MAXV = 6 * 7000;

    float sat(float x)
    {
        if (x < 0)
        {
            return 0;
        }

        if (x > 1)
        {
            return 1;
        }

        return x;
    }

    float smooth(float a, float b, float x)
    {
        float t = sat((x - a) / (b - a));
        return t * t * (3 - 2 * t);
    }

    float ease(float t)
    {
        t = sat(t);
        return t * t * (3 - 2 * t);
    }

    float hash(int n)
    {
        unsigned s = (unsigned)n * 2654435761u + 977u;
        s ^= s >> 15;
        s *= 2246822519u;
        s ^= s >> 13;
        return (float)(s & 0xFFFF) / 65535.0f;
    }

    float hash2(int x, int y, int sd)
    {
        unsigned h = (unsigned)x * 374761393u + (unsigned)y * 668265263u + (unsigned)sd * 2246822519u;
        h = (h ^ (h >> 13)) * 1274126177u;
        h ^= h >> 16;
        return (float)(h & 0xFFFFFF) / 16777215.0f;
    }

    float vnoise(float x, float y, int sd)
    {
        int ix = (int)std::floor(x);
        int iy = (int)std::floor(y);
        float fx = x - ix;
        float fy = y - iy;
        fx = fx * fx * (3 - 2 * fx);
        fy = fy * fy * (3 - 2 * fy);
        float a = hash2(ix, iy, sd);
        float b = hash2(ix + 1, iy, sd);
        float c = hash2(ix, iy + 1, sd);
        float d = hash2(ix + 1, iy + 1, sd);
        return a + (b - a) * fx + (c - a) * fy + (a - b - c + d) * fx * fy;
    }

    float fbm(float x, float y, int sd, int oct = 5)
    {
        float s = 0;
        float a = 0.5f;
        float n = 0;

        for (int i = 0; i < oct; i++)
        {
            s += a * vnoise(x, y, sd + i * 17);
            n += a;
            x = x * 2.03f + 7.3f;
            y = y * 2.03f - 3.1f;
            a *= 0.5f;
        }

        return s / n;
    }

    Color mix(Color a, Color b, float t)
    {
        return lerpC(a, b, sat(t));
    }

    Color al(Color c, float a)
    {
        c.a = (unsigned char)(255 * sat(a));
        return c;
    }

    Color grey(Color c, float t)
    {
        return mix(c, rgba(118, 128, 156, 255), t);
    }

    void texel(int tile, float u, float v, float& r, float& g, float& b, float& a)
    {
        r = 1;
        g = 1;
        b = 1;
        a = 0;
        float d = std::sqrt(u * u + v * v);
        float disc = sat((0.985f - d) / 0.014f);
        float nz = d < 1 ? std::sqrt(1 - d * d) : 0;
        const float lx = -0.55f;
        const float ly = -0.62f;
        const float lz = 0.56f;
        float ll = std::sqrt(lx * lx + ly * ly + lz * lz);
        float lam = (u * lx + v * ly + nz * lz) / ll;

        if (tile == T_SOLID)
        {
            a = 1;
        }
        else if (tile == T_GLOW)
        {
            float k = sat(1 - d);
            a = 0.9f * k * k + 0.1f * std::pow(k, 6.0f);
        }
        else if (tile == T_DOT)
        {
            a = sat((std::exp(-d * d * 14) * 0.85f + std::exp(-d * d * 3.5f) * 0.22f) * sat((1 - d) * 4));
        }
        else if (tile == T_STAR4)
        {
            float core = std::exp(-d * d * 40);
            float s1 = std::exp(-std::fabs(v) * 26) * std::pow(sat(1 - std::fabs(u)), 2.2f);
            float s2 = std::exp(-std::fabs(u) * 26) * std::pow(sat(1 - std::fabs(v)), 2.2f);
            a = sat(core * 0.95f + (s1 + s2) * 0.85f + 0.25f * std::exp(-d * d * 8));
        }
        else if (tile == T_RING)
        {
            float q = (d - 0.9f) / 0.035f;
            a = sat((std::exp(-q * q) + 0.06f * smooth(0, 0.9f, d) * (d < 0.9f ? 1.0f : 0.0f)) * sat((1 - d) * 20));
        }
        else if (tile == T_DISC)
        {
            a = disc;
        }
        else if (tile == T_SHADE)
        {
            r = 0;
            g = 0;
            b = 0;
            float t = smooth(0.30f, -0.32f, lam) * 0.93f + (1 - nz) * (1 - nz) * 0.30f;
            a = sat(t) * disc;
        }
        else if (tile == T_RIM)
        {
            float rim = std::pow(1 - nz, 3.2f);
            float lit = smooth(-0.25f, 0.65f, lam);
            float hx = u + 0.36f;
            float hy = v + 0.40f;
            a = sat(rim * lit * 1.15f + std::exp(-(hx * hx + hy * hy) * 9) * 0.16f) * disc;
        }
        else if (tile == T_RINGB || tile == T_RINGF)
        {
            float band = 0.52f + 0.48f * std::sin(d * 150 + fbm(d * 30, 3, 5, 3) * 6);
            float rg = smooth(0.60f, 0.635f, d) * smooth(0.965f, 0.93f, d);
            float gap = (d > 0.775f && d < 0.805f) ? 0.12f : 1.0f;
            float aa = rg * (0.30f + 0.70f * band) * gap;
            float w = smooth(0.035f, -0.035f, v);
            a = aa * (tile == T_RINGB ? w : 1 - w);
        }
        else if (tile == T_SURF0)
        {
            float y = v + 0.10f * (fbm(u * 3, v * 3, 11) - 0.5f) * 2;
            float band = 0.5f + 0.5f * std::sin(y * 21 + fbm(u * 2, v * 4, 13) * 4);
            float b2 = 0.5f + 0.5f * std::sin(y * 47 + 2);
            float sx = u - 0.35f;
            float sy = v - 0.22f;
            float storm = std::exp(-(sx * sx * 30 + sy * sy * 90));
            a = disc * sat(0.10f + 0.62f * band * (0.6f + 0.4f * b2) + 0.35f * storm);
        }
        else if (tile == T_SURF0 + 1)
        {
            float h = fbm(u * 4, v * 4, 21);
            float c = 0;

            for (int k = 0; k < 20; k++)
            {
                float cx = hash2(k, 1, 33) * 1.7f - 0.85f;
                float cy = hash2(k, 2, 33) * 1.7f - 0.85f;
                float cr = 0.06f + 0.14f * hash2(k, 3, 33) * hash2(k, 4, 33);
                float dx = u - cx;
                float dy = v - cy;
                float dd = std::sqrt(dx * dx + dy * dy);
                float e = (dd - cr) / (cr * 0.12f);
                c += 0.5f * smooth(cr, cr * 0.6f, dd) + 0.45f * std::exp(-e * e);
            }

            a = disc * sat(0.18f + 0.55f * h + 0.35f * sat(c));
        }
        else if (tile == T_SURF0 + 2)
        {
            float px = u * 4.2f;
            float py = v * 4.2f;
            int ix = (int)std::floor(px);
            int iy = (int)std::floor(py);
            float f1 = 9;
            float f2 = 9;

            for (int j = -1; j <= 1; j++)
            {
                for (int i = -1; i <= 1; i++)
                {
                    float cx = ix + i + hash2(ix + i, iy + j, 41);
                    float cy = iy + j + hash2(ix + i, iy + j, 42);
                    float dx = px - cx;
                    float dy = py - cy;
                    float dd = std::sqrt(dx * dx + dy * dy);

                    if (dd < f1)
                    {
                        f2 = f1;
                        f1 = dd;
                    }
                    else if (dd < f2)
                    {
                        f2 = dd;
                    }
                }
            }

            float edge = smooth(0.14f, 0.0f, f2 - f1);
            a = disc * sat(0.10f + 0.9f * edge + 0.25f * (fbm(u * 5, v * 5, 43) - 0.3f));
        }
        else if (tile == T_SURF0 + 3)
        {
            float qx = fbm(u * 2.2f, v * 2.2f, 51);
            float qy = fbm(u * 2.2f + 5, v * 2.2f + 1, 52);
            float q = fbm(u * 2.6f + qx * 2.4f, v * 2.6f + qy * 2.4f, 53);
            a = disc * sat(0.08f + 0.95f * smooth(0.30f, 0.80f, q));
        }
        else if (tile == T_CLOUD)
        {
            float k = sat(1 - d);
            a = sat(std::pow(k, 1.5f) * (0.30f + 1.10f * fbm(u * 2.6f + 5, v * 2.6f + 9, 61)));
        }
        else if (tile == T_FLAME)
        {
            float x = (u + 1) * 0.5f;
            float w = 0.50f * std::pow(sat(1 - x), 0.75f) + 0.035f;
            float q = v / w;
            a = sat(std::exp(-q * q * 2.2f) * std::pow(sat(1 - x), 1.2f) * smooth(0.0f, 0.04f, x) * 1.1f);
        }
    }

    struct Batch
    {
        sf::Texture atlas;
        bool ok;
        float u0[16];
        float v0[16];
        float u1[16];
        float v1[16];
        sf::Vertex v[MAXV];
        int n;
        int blend;
    };

    Batch* B = nullptr;

    sf::Vertex mk(float x, float y, sf::Color c, float tu, float tv)
    {
        sf::Vertex q;
        q.position = sf::Vector2f(x, y);
        q.color = c;
        q.texCoords = sf::Vector2f(tu, tv);
        return q;
    }

    bool ensure()
    {
        if (B != nullptr)
        {
            return B->ok;
        }

        B = new Batch;
        B->ok = false;
        B->n = 0;
        B->blend = B_ALPHA;
        sf::Image img;
#if VH_SFML3
        img.resize(sf::Vector2u(ATLAS, ATLAS), sf::Color(255, 255, 255, 0));
#else
        img.create(ATLAS, ATLAS, sf::Color(255, 255, 255, 0));
#endif

        for (int t = 0; t < 16; t++)
        {
            int ox = (t % 4) * TILE;
            int oy = (t / 4) * TILE;

            for (int y = 0; y < TILE; y++)
            {
                for (int x = 0; x < TILE; x++)
                {
                    float u = ((x + 0.5f) / TILE) * 2 - 1;
                    float v = ((y + 0.5f) / TILE) * 2 - 1;
                    float r;
                    float g;
                    float b;
                    float a;
                    texel(t, u, v, r, g, b, a);
                    sf::Color c((unsigned char)(sat(r) * 255 + 0.5f), (unsigned char)(sat(g) * 255 + 0.5f), (unsigned char)(sat(b) * 255 + 0.5f), (unsigned char)(sat(a) * 255 + 0.5f));
#if VH_SFML3
                    img.setPixel(sf::Vector2u((unsigned)(ox + x), (unsigned)(oy + y)), c);
#else
                    img.setPixel((unsigned)(ox + x), (unsigned)(oy + y), c);
#endif
                }
            }

            B->u0[t] = ox + 0.5f;
            B->v0[t] = oy + 0.5f;
            B->u1[t] = ox + TILE - 0.5f;
            B->v1[t] = oy + TILE - 0.5f;
        }

        if (!B->atlas.loadFromImage(img))
        {
            return false;
        }

        B->atlas.setSmooth(true);
        B->ok = true;
        return true;
    }

    void flush()
    {
        if (B == nullptr || B->n == 0 || !B->ok)
        {
            if (B != nullptr)
            {
                B->n = 0;
            }

            return;
        }

        sf::RenderStates rs;
        rs.texture = &B->atlas;
        rs.blendMode = B->blend == B_ADD ? sf::BlendAdd : sf::BlendAlpha;
        S->win.draw(B->v, (std::size_t)B->n, sf::PrimitiveType::Triangles, rs);
        B->n = 0;
    }

    void setBlend(int b)
    {
        if (B->blend != b)
        {
            flush();
            B->blend = b;
        }
    }

    bool room(int blend, int verts)
    {
        if (B == nullptr || !B->ok)
        {
            return false;
        }

        setBlend(blend);

        if (B->n + verts > MAXV)
        {
            flush();
        }

        return true;
    }

    void quadScr(int tile, float X, float Y, float hw, float hh, float rot, Color c, int blend, float anchorX = 0)
    {
        float rad = (hw > hh ? hw : hh) * 1.42f + std::fabs(anchorX);

        if (c.a == 0 || X + rad < 0 || X - rad > WIN_W || Y + rad < 0 || Y - rad > WIN_H)
        {
            return;
        }

        if (!room(blend, 6))
        {
            return;
        }

        float cs = std::cos(rot);
        float sn = std::sin(rot);
        X += cs * anchorX;
        Y += sn * anchorX;
        sf::Color k = col(c);
        float ax[4] = {-hw, hw, hw, -hw};
        float ay[4] = {-hh, -hh, hh, hh};
        float px[4];
        float py[4];

        for (int i = 0; i < 4; i++)
        {
            px[i] = X + ax[i] * cs - ay[i] * sn;
            py[i] = Y + ax[i] * sn + ay[i] * cs;
        }

        float u0 = B->u0[tile];
        float v0 = B->v0[tile];
        float u1 = B->u1[tile];
        float v1 = B->v1[tile];
        B->v[B->n++] = mk(px[0], py[0], k, u0, v0);
        B->v[B->n++] = mk(px[1], py[1], k, u1, v0);
        B->v[B->n++] = mk(px[2], py[2], k, u1, v1);
        B->v[B->n++] = mk(px[0], py[0], k, u0, v0);
        B->v[B->n++] = mk(px[2], py[2], k, u1, v1);
        B->v[B->n++] = mk(px[3], py[3], k, u0, v1);
    }

    void quad(int tile, float x, float y, float w, float h, float rot, Color c, int blend)
    {
        quadScr(tile, x, y, w * 0.5f, h * 0.5f, rot, c, blend);
    }

    void lineScr(float x0, float y0, float x1, float y1, float wPx, Color c0, Color c1, int blend)
    {
        float dx = x1 - x0;
        float dy = y1 - y0;
        float len = std::sqrt(dx * dx + dy * dy);

        if (len < 0.01f || !room(blend, 6))
        {
            return;
        }

        float nx = -dy / len * wPx * 0.5f;
        float ny = dx / len * wPx * 0.5f;
        float u = (B->u0[T_SOLID] + B->u1[T_SOLID]) * 0.5f;
        float v = (B->v0[T_SOLID] + B->v1[T_SOLID]) * 0.5f;
        sf::Color a = col(c0);
        sf::Color b = col(c1);
        B->v[B->n++] = mk(x0 + nx, y0 + ny, a, u, v);
        B->v[B->n++] = mk(x1 + nx, y1 + ny, b, u, v);
        B->v[B->n++] = mk(x1 - nx, y1 - ny, b, u, v);
        B->v[B->n++] = mk(x0 + nx, y0 + ny, a, u, v);
        B->v[B->n++] = mk(x1 - nx, y1 - ny, b, u, v);
        B->v[B->n++] = mk(x0 - nx, y0 - ny, a, u, v);
    }

    void triScr(float x0, float y0, float x1, float y1, float x2, float y2, Color c0, Color c1, Color c2, int blend)
    {
        if (!room(blend, 3))
        {
            return;
        }

        float u = (B->u0[T_SOLID] + B->u1[T_SOLID]) * 0.5f;
        float v = (B->v0[T_SOLID] + B->v1[T_SOLID]) * 0.5f;
        B->v[B->n++] = mk(x0, y0, col(c0), u, v);
        B->v[B->n++] = mk(x1, y1, col(c1), u, v);
        B->v[B->n++] = mk(x2, y2, col(c2), u, v);
    }

    void rectGrad(float x, float y, float w, float h, Color top, Color bot)
    {
        triScr(x, y, x + w, y, x + w, y + h, top, top, bot, B_ALPHA);
        triScr(x, y, x + w, y + h, x, y + h, top, bot, bot, B_ALPHA);
    }

    void ellipse(float cx, float cy, float rx, float ry, float rot, int segs, float wPx, Color c)
    {
        float cs = std::cos(rot);
        float sn = std::sin(rot);
        float px = 0;
        float py = 0;

        for (int i = 0; i <= segs; i++)
        {
            float t = TAU * i / segs;
            float ex = rx * std::cos(t);
            float ey = ry * std::sin(t);
            float x = cx + ex * cs - ey * sn;
            float y = cy + ex * sn + ey * cs;

            if (i > 0)
            {
                lineScr(px, py, x, y, wPx, c, c, B_ADD);
            }

            px = x;
            py = y;
        }
    }

    struct Cam
    {
        float cx;
        float cy;
        float z;
        float sx;
        float sy;
    };

    Cam CAM = {0, 0, 1, 0, 0};

    void setCam(float cx, float cy, float z, float shx, float shy)
    {
        CAM.cx = cx;
        CAM.cy = cy;
        CAM.z = z;
        CAM.sx = WIN_W / 2.0f + shx;
        CAM.sy = WIN_H / 2.0f + shy;
    }

    void camScreen()
    {
        CAM.cx = 0;
        CAM.cy = 0;
        CAM.z = 1;
        CAM.sx = 0;
        CAM.sy = 0;
    }

    void toScreen(float x, float y, float& X, float& Y)
    {
        X = (x - CAM.cx) * CAM.z + CAM.sx;
        Y = (y - CAM.cy) * CAM.z + CAM.sy;
    }

    void quadW(int tile, float x, float y, float w, float h, float rot, Color c, int blend)
    {
        float X;
        float Y;
        toScreen(x, y, X, Y);
        quadScr(tile, X, Y, w * 0.5f * CAM.z, h * 0.5f * CAM.z, rot, c, blend);
    }

    void quadPx(int tile, float x, float y, float wPx, float hPx, float rot, Color c, int blend)
    {
        float X;
        float Y;
        toScreen(x, y, X, Y);
        quadScr(tile, X, Y, wPx * 0.5f, hPx * 0.5f, rot, c, blend);
    }

    void lineW(float x0, float y0, float x1, float y1, float wPx, Color c0, Color c1, int blend)
    {
        float X0;
        float Y0;
        float X1;
        float Y1;
        toScreen(x0, y0, X0, Y0);
        toScreen(x1, y1, X1, Y1);
        lineScr(X0, Y0, X1, Y1, wPx, c0, c1, blend);
    }

    void ellipseW(float cx, float cy, float rx, float ry, float rot, float a0, float a1, int segs, float wPx, Color c)
    {
        float cs = std::cos(rot);
        float sn = std::sin(rot);
        float px = 0;
        float py = 0;

        for (int i = 0; i <= segs; i++)
        {
            float t = a0 + (a1 - a0) * i / segs;
            float ex = rx * std::cos(t);
            float ey = ry * std::sin(t);
            float x = cx + ex * cs - ey * sn;
            float y = cy + ex * sn + ey * cs;

            if (i > 0)
            {
                lineW(px, py, x, y, wPx, c, c, B_ADD);
            }

            px = x;
            py = y;
        }
    }

    const int NSL = 3;
    const int NSLAY = 150;
    float SX[NSL][NSLAY];
    float SY[NSL][NSLAY];
    float SB[NSL][NSLAY];
    bool starsReady = false;

    void initStars()
    {
        int k = 0;

        for (int l = 0; l < NSL; l++)
        {
            for (int i = 0; i < NSLAY; i++)
            {
                SX[l][i] = hash(31337 + k * 3);
                SY[l][i] = hash(31337 + k * 3 + 1);
                SB[l][i] = hash(31337 + k * 3 + 2);
                k++;
            }
        }

        starsReady = true;
    }

    void backdrop(Color tintA, Color tintB, float camX = 640, float camY = 380, float zoom = 1, float warp = 0, float wx = 640, float wy = 380, float dirX = 0, float dirY = 0)
    {
        if (!ensure())
        {
            rect({0, 0, (float)WIN_W, (float)WIN_H}, rgba(3, 5, 16, 255));
            return;
        }

        if (!starsReady)
        {
            initStars();
        }

        Cam keep = CAM;
        camScreen();
        float T = now();
        const float W = (float)WIN_W;
        const float H = (float)WIN_H;
        float mx = (S->mx - W / 2) / (W / 2);
        float my = (S->my - H / 2) / (H / 2);

        if (S->mx < 0)
        {
            mx = 0;
            my = 0;
        }

        rectGrad(0, 0, W, H, rgba(3, 5, 16, 255), rgba(9, 6, 26, 255));
        float par = 1.0f + (zoom - 1) * 0.06f;
        float offx = -(camX - W / 2) * 0.03f - mx * 14;
        float offy = -(camY - H / 2) * 0.03f - my * 9;
        const float nx[7] = {0.12f, 0.80f, 0.45f, 0.92f, 0.22f, 0.62f, 0.05f};
        const float ny[7] = {0.30f, 0.22f, 0.78f, 0.70f, 0.85f, 0.30f, 0.62f};
        const float ns[7] = {0.85f, 0.75f, 0.95f, 0.7f, 0.65f, 0.55f, 0.6f};

        for (int i = 0; i < 7; i++)
        {
            Color c = i % 2 ? tintA : tintB;
            float dx = 28 * std::sin(T * 0.05f + i * 1.7f) + offx * (1 + i % 3);
            float dy = 18 * std::cos(T * 0.04f + i) + offy * (1 + i % 3);
            quadScr(T_CLOUD, nx[i] * W + dx, ny[i] * H + dy, W * ns[i] * 0.62f * par, W * ns[i] * 0.50f * par, i * 0.9f + T * 0.004f, al(c, 0.075f + 0.02f * (i % 3)), B_ADD);
        }

        for (int l = 0; l < NSL; l++)
        {
            float depth = 0.25f + 0.5f * l;
            float drift = 1.5f + 3.0f * l;
            float sz = 1.2f + 0.9f * l;
            float pk = 0.012f + 0.03f * l;

            for (int i = 0; i < NSLAY; i++)
            {
                if (l == 2 && i >= 70)
                {
                    continue;
                }

                float fx0 = SX[l][i] + T * drift / W - (camX - W / 2) * pk / W * 2.0f * par - mx * 0.01f * depth;
                float fy0 = SY[l][i] - (camY - H / 2) * pk / H * 2.0f - my * 0.008f * depth;
                fx0 -= std::floor(fx0);
                fy0 -= std::floor(fy0);
                float X = fx0 * W;
                float Y = fy0 * H;
                float tw = 0.55f + 0.45f * std::sin(T * (0.8f + 1.4f * SB[l][i]) + i * 1.3f);
                Color c = (i % 9 == 0) ? rgba(255, 225, 170, 255) : ((i % 5 == 0) ? rgba(170, 215, 255, 255) : rgba(235, 240, 255, 255));
                float br = (0.28f + 0.55f * SB[l][i]) * tw * (0.6f + 0.4f * l);

                if (warp > 0.02f)
                {
                    float ddx;
                    float ddy;

                    if (dirX != 0 || dirY != 0)
                    {
                        ddx = -dirX;
                        ddy = -dirY;
                    }
                    else
                    {
                        ddx = X - wx;
                        ddy = Y - wy;
                        float dl = std::sqrt(ddx * ddx + ddy * ddy) + 0.001f;
                        ddx /= dl;
                        ddy /= dl;
                    }

                    float lenS = warp * (60 + 520 * (0.2f + SB[l][i]) * (0.4f + 0.6f * l));
                    Color head = al(c, sat(br * 1.8f + warp * 0.5f));
                    lineScr(X, Y, X - ddx * lenS, Y - ddy * lenS, sz * 0.8f + warp * 1.2f, head, al(c, 0), B_ADD);

                    if (dirX == 0 && dirY == 0)
                    {
                        lineScr(X, Y, X + ddx * lenS * 0.15f, Y + ddy * lenS * 0.15f, sz * 0.6f, head, al(c, 0), B_ADD);
                    }
                }
                else if (l == 2 && i % 11 == 0)
                {
                    quadScr(T_STAR4, X, Y, 14 + 8 * tw, 14 + 8 * tw, 0, al(c, br * 0.9f), B_ADD);
                }
                else
                {
                    quadScr(T_DOT, X, Y, sz * 2.6f, sz * 2.6f, 0, al(c, br), B_ADD);
                }
            }
        }

        for (int k = 0; k < 2; k++)
        {
            float per = 5.5f + k * 2.3f;
            float ph = std::fmod(T + k * 3.1f, per);
            float dur = 0.7f;
            int ep = (int)((T + k * 3.1f) / per);

            if (ph > dur)
            {
                continue;
            }

            float p = ph / dur;
            float ang = 0.35f + hash(ep * 7 + k) * 0.5f;
            float sx = W * (0.1f + 0.7f * hash(ep * 3 + k + 11));
            float sy = H * (0.05f + 0.45f * hash(ep * 5 + k + 21));
            float sp = 700 * (0.8f + hash(ep + 9 * k));
            float hx = sx + std::cos(ang) * sp * ph;
            float hy = sy + std::sin(ang) * sp * ph;
            float tl = 170 * std::sin(p * PI);
            lineScr(hx - std::cos(ang) * tl, hy - std::sin(ang) * tl, hx, hy, 2.2f, al(rgba(200, 225, 255, 255), 0), al(WHITE, 0.95f * std::sin(p * PI)), B_ADD);
            quadScr(T_GLOW, hx, hy, 18, 18, 0, al(rgba(220, 235, 255, 255), 0.8f * std::sin(p * PI)), B_ADD);
        }

        flush();
        CAM = keep;
    }

    const int K_SPIRAL = 0;
    const int K_NEBULA = 1;
    const int K_RING = 2;
    const int K_PINWHEEL = 3;
    const int K_GLOBULAR = 4;
    const int K_BARRED = 5;
    const int NSTAR = 440;
    const int NDUST = 80;
    const int NMOTE = 56;

    struct Style
    {
        int kind;
        Color a;
        Color b;
        Color c;
        float tilt;
        float spin;
    };

    Style styleFor(int act)
    {
        static const Style T5[5] =
        {
            {K_SPIRAL, {80, 215, 255, 255}, {50, 110, 255, 255}, {200, 240, 255, 255}, 0.60f, 0.16f},
            {K_NEBULA, {255, 90, 225, 255}, {140, 60, 255, 255}, {255, 190, 250, 255}, 0.80f, 0.11f},
            {K_RING, {255, 150, 55, 255}, {255, 62, 40, 255}, {255, 220, 160, 255}, 0.56f, -0.13f},
            {K_PINWHEEL, {255, 214, 80, 255}, {255, 160, 30, 255}, {255, 245, 200, 255}, 0.92f, 0.20f},
            {K_BARRED, {90, 255, 150, 255}, {30, 190, 110, 255}, {210, 255, 225, 255}, 0.66f, 0.14f}};
        int i = act - 1;

        if (i < 0 || i > 4)
        {
            i = 0;
        }

        return T5[i];
    }

    struct Star
    {
        float r;
        float th;
        float sz;
        float br;
        float ph;
        unsigned char ck;
    };

    struct Galaxy
    {
        int act;
        Style st;
        float x;
        float y;
        float R;
        float rot0;
        float spin0;
        float lock;
        Star s[NSTAR];
        Star d[NDUST];
        float orb[3][4];
        bool built;
    };

    Galaxy* G = nullptr;

    struct Rn
    {
        unsigned s;

        float f()
        {
            s = s * 1664525u + 1013904223u;
            return ((s >> 8) & 0xFFFF) / 65535.0f;
        }

        float g()
        {
            return (f() + f() + f() - 1.5f) / 1.5f;
        }
    };

    void buildGalaxy(Galaxy& g, int act)
    {
        g.act = act;
        g.st = styleFor(act);
        Rn rn = {(unsigned)(act * 7919 + 13) * 2654435761u + 12345u};
        g.rot0 = (rn.f() - 0.5f) * 1.2f;
        g.spin0 = rn.f() * TAU;
        int k = g.st.kind;
        float clump[7][2];

        for (int i = 0; i < 7; i++)
        {
            clump[i][0] = 0.25f + rn.f() * 0.7f;
            clump[i][1] = rn.f() * TAU;
        }

        for (int i = 0; i < NSTAR; i++)
        {
            Star& s = g.s[i];
            float r;
            float th;
            float u = rn.f();

            if (k == K_SPIRAL || k == K_PINWHEEL)
            {
                int arms = k == K_SPIRAL ? 2 : 5;
                float wind = k == K_SPIRAL ? 5.6f : 2.7f;
                float sc = k == K_SPIRAL ? 0.30f : 0.12f;

                if (u < 0.15f)
                {
                    r = 0.02f + std::pow(rn.f(), 2.0f) * 0.22f;
                    th = rn.f() * TAU;
                }
                else
                {
                    r = 0.10f + std::pow(rn.f(), 0.85f) * 0.90f;
                    th = (i % arms) * TAU / arms + r * wind + rn.g() * sc * (0.35f + 0.65f * r);
                }
            }
            else if (k == K_NEBULA)
            {
                if (u < 0.20f)
                {
                    r = rn.f() * 0.40f;
                    th = 0.35f + (rn.f() < 0.5f ? 0.0f : PI) + rn.g() * 0.10f;
                }
                else if (u < 0.60f)
                {
                    int c = i % 7;
                    r = clump[c][0] + rn.g() * 0.10f;
                    th = clump[c][1] + rn.g() * 0.30f;
                }
                else
                {
                    r = 0.12f + std::pow(rn.f(), 0.9f) * 0.88f;
                    th = (i % 2) * PI + r * 3.6f + rn.g() * 0.55f;
                }
            }
            else if (k == K_RING)
            {
                if (u < 0.52f)
                {
                    r = 0.60f + rn.g() * 0.075f;
                    th = rn.f() * TAU;
                }
                else if (u < 0.74f)
                {
                    r = std::pow(rn.f(), 2.0f) * 0.22f;
                    th = rn.f() * TAU;
                }
                else if (u < 0.90f)
                {
                    r = rn.f() * 0.62f;
                    th = (i % 4) * PI / 2 + rn.g() * 0.06f;
                }
                else
                {
                    r = 0.78f + rn.f() * 0.22f;
                    th = rn.f() * TAU;
                }
            }
            else if (k == K_GLOBULAR)
            {
                r = std::pow(rn.f(), 0.85f) * 0.95f;
                th = rn.f() * TAU;
            }
            else
            {
                if (u < 0.30f)
                {
                    r = rn.f() * 0.46f;
                    th = 0.5f + (rn.f() < 0.5f ? 0.0f : PI) + rn.g() * 0.07f;
                }
                else
                {
                    r = 0.44f + std::pow(rn.f(), 0.9f) * 0.56f;
                    th = 0.5f + (i % 2) * PI + (r - 0.44f) * 4.4f + rn.g() * 0.22f;
                }
            }

            s.r = r;
            s.th = th;
            s.sz = 1.0f + rn.f() * rn.f() * 2.6f;
            s.br = 0.35f + rn.f() * 0.65f;
            s.ph = rn.f() * 6.28f;
            s.ck = r < 0.24f ? 2 : (rn.f() < 0.22f ? 0 : 1);

            if (rn.f() < 0.10f)
            {
                s.ck = 0;
            }
        }

        for (int i = 0; i < NDUST; i++)
        {
            Star& d = g.d[i];
            const Star& src = g.s[(i * 5 + 2) % NSTAR];
            d.r = src.r * (0.9f + rn.f() * 0.2f);
            d.th = src.th + rn.g() * 0.25f;
            d.sz = 12 + rn.f() * 30;
            d.br = 0.06f + rn.f() * 0.10f;
            d.ph = rn.f() * 6.28f;
            d.ck = (unsigned char)(rn.f() < 0.5f ? 1 : 2);
        }

        for (int i = 0; i < 3; i++)
        {
            g.orb[i][0] = 0.34f + 0.24f * i + rn.f() * 0.08f;
            g.orb[i][1] = rn.f() * TAU;
            g.orb[i][2] = (0.22f + 0.16f * rn.f()) * (rn.f() < 0.5f ? -1.0f : 1.0f);
            g.orb[i][3] = 2.0f + rn.f() * 1.8f;
        }

        g.built = true;
    }

    Color pal(const Galaxy& g, int ck)
    {
        Color c = ck == 2 ? g.st.a : (ck == 1 ? g.st.b : g.st.c);
        return grey(c, g.lock * 0.88f);
    }

    Galaxy& galaxy(int act)
    {
        if (G == nullptr)
        {
            G = new Galaxy[5];

            for (int i = 0; i < 5; i++)
            {
                G[i].built = false;
            }
        }

        Galaxy& g = G[act - 1];

        if (!g.built)
        {
            buildGalaxy(g, act);
        }

        return g;
    }

    void drawGalaxy(int act, float x, float y, float R0, float hot, float lock, float alpha, float spin, float burst)
    {
        if (!ensure() || alpha <= 0.01f)
        {
            return;
        }

        Galaxy& g = galaxy(act);
        float T = now();
        g.x = x;
        g.y = y;
        g.lock = lock;
        float spriteK = std::pow(CAM.z < 1 ? 1.0f : CAM.z, 0.45f);
        float R = R0 * (1 + 0.09f * hot);
        float lockDim = 1 - 0.50f * lock;
        float boost = (1 + 0.55f * hot) * lockDim * alpha;
        float tilt = g.st.tilt;
        float cr = std::cos(g.rot0);
        float sr = std::sin(g.rot0);
        float pulse = 0.86f + 0.14f * std::sin(T * 1.3f + act * 1.7f) + 0.5f * burst;
        float k95 = R / 95.0f;
        quadW(T_GLOW, x, y, R * 3.0f, R * 3.0f, 0, al(pal(g, 1), 0.13f * boost * pulse), B_ADD);
        quadW(T_GLOW, x, y, R * 2.15f, R * 2.15f * tilt, g.rot0, al(pal(g, 1), 0.20f * boost * pulse), B_ADD);

        for (int i = 0; i < NDUST; i++)
        {
            const Star& d = g.d[i];
            float ang = d.th + spin / (0.35f + d.r * 0.9f);
            float lx = d.r * std::cos(ang);
            float ly = d.r * std::sin(ang) * tilt;
            float wx = x + R * (lx * cr - ly * sr);
            float wy = y + R * (lx * sr + ly * cr);
            float sz = d.sz * k95 * (0.9f + 0.1f * std::sin(T * 0.4f + d.ph));
            quadW(T_CLOUD, wx, wy, sz * 2.0f, sz * 2.0f, d.ph + spin * 0.2f, al(pal(g, d.ck), d.br * boost * 1.3f), B_ADD);
        }

        for (int i = 0; i < NSTAR - NMOTE; i++)
        {
            const Star& s = g.s[i];
            float ang = s.th + spin / (0.35f + s.r * 0.9f);
            float lx = s.r * std::cos(ang);
            float ly = s.r * std::sin(ang) * tilt;
            float wx = x + R * (lx * cr - ly * sr);
            float wy = y + R * (lx * sr + ly * cr);
            float tw = 0.72f + 0.28f * std::sin(T * (1.2f + s.ph * 0.3f) + s.ph * 6);
            float px = s.sz * k95 * spriteK * 3.2f;
            Color c = mix(pal(g, s.ck), WHITE, 0.35f * s.br * (1 - lock));
            quadPx(T_DOT, wx, wy, px, px, 0, al(c, s.br * tw * boost), B_ADD);
        }

        for (int i = NSTAR - NMOTE; i < NSTAR; i++)
        {
            const Star& s = g.s[i];
            float rr = std::fmod(s.r * 0.6f + T * (0.012f + 0.01f * s.br), 1.0f);
            float fa = ease(rr / 0.15f) * ease((1 - rr) / 0.25f);
            float ang = s.th + spin / (0.35f + rr * 0.9f) + rr * 2.0f;
            float lx = rr * std::cos(ang);
            float ly = rr * std::sin(ang) * tilt;
            float wx = x + R * (lx * cr - ly * sr);
            float wy = y + R * (lx * sr + ly * cr);
            float px = (1.2f + s.sz * 0.7f) * spriteK * 2.4f;
            quadPx(T_DOT, wx, wy, px, px, 0, al(pal(g, 0), 0.55f * fa * boost), B_ADD);
        }

        for (int o = 0; o < 3; o++)
        {
            float orR = g.orb[o][0] * R;
            float a = g.orb[o][1] + T * g.orb[o][2] * (1 + 1.6f * hot);
            ellipseW(x, y, orR, orR * tilt, g.rot0, 0, TAU, 40, 1.0f, al(pal(g, 0), 0.10f * boost));
            float ex = orR * std::cos(a);
            float ey = orR * tilt * std::sin(a);
            float wx = x + ex * cr - ey * sr;
            float wy = y + ex * sr + ey * cr;
            float pz = g.orb[o][3] * k95 * spriteK;
            quadPx(T_GLOW, wx, wy, pz * 4.2f, pz * 4.2f, 0, al(pal(g, 0), 0.55f * boost), B_ADD);
            quadPx(T_DOT, wx, wy, pz * 2.0f, pz * 2.0f, 0, al(WHITE, 0.95f * lockDim * alpha), B_ADD);
        }

        quadW(T_GLOW, x, y, R * 0.95f, R * 0.95f, 0, al(pal(g, 2), 0.55f * boost * pulse), B_ADD);
        quadW(T_GLOW, x, y, R * 0.40f, R * 0.40f, 0, al(mix(pal(g, 0), WHITE, 0.6f), 0.80f * boost * pulse), B_ADD);
        quadW(T_STAR4, x, y, R * 0.62f, R * 0.62f, T * 0.15f * (act % 2 ? 1.0f : -1.0f), al(pal(g, 0), 0.55f * boost), B_ADD);
        flush();
    }

    struct PlanetLook
    {
        int surf;
        Color base;
        Color lite;
        Color atmo;
        bool ring;
        float ringTilt;
    };

    PlanetLook planetLook(int act, int num)
    {
        Style st = styleFor(act);
        PlanetLook p;
        p.surf = (act * 3 + num * 5 + (int)(hash(act * 31 + num) * 7)) % 4;
        p.lite = mix(st.a, WHITE, 0.28f);
        p.base = mix(st.b, rgba(10, 14, 30, 255), 0.45f);
        p.atmo = mix(st.a, WHITE, 0.15f);
        p.ring = hash(act * 17 + num * 3) < 0.78f;
        p.ringTilt = -0.55f + 1.1f * hash(act * 5 + num * 11);
        return p;
    }

    void drawPlanet(float X, float Y, float r, const PlanetLook& L, int state, Color mark, float glowK, float alpha = 1)
    {
        if (!ensure())
        {
            return;
        }

        float spin = now() * 0.12f + X * 0.01f;
        Color base = L.base;
        Color lite = L.lite;
        Color atmo = L.atmo;

        if (state == 0)
        {
            base = rgba(14, 18, 34, 255);
            lite = rgba(64, 76, 112, 255);
            atmo = rgba(90, 130, 220, 255);
        }
        else if (state == 2)
        {
            base = mix(base, mark, 0.30f);
            lite = mix(lite, mark, 0.45f);
            atmo = mix(atmo, mark, 0.6f);
        }

        float rt = L.ringTilt;
        Color ringC = mix(atmo, WHITE, 0.3f);
        float ringA = state == 0 ? 0.30f : (state == 1 ? 0.80f : 0.65f);
        quadScr(T_GLOW, X, Y, r * 3.8f, r * 3.8f, 0, al(atmo, (state == 0 ? 0.05f : 0.20f + 0.22f * glowK) * alpha), B_ADD);

        if (L.ring)
        {
            quadScr(T_RINGB, X, Y, r * 2.15f, r * 2.15f * 0.30f, rt, al(ringC, ringA * alpha), B_ADD);
        }

        quadScr(T_DISC, X, Y, r, r, 0, al(base, alpha), B_ALPHA);
        quadScr(T_SURF0 + L.surf, X, Y, r, r, spin, al(lite, (state == 0 ? 0.30f : 0.95f) * alpha), B_ALPHA);
        quadScr(T_SHADE, X, Y, r, r, 0, al(BLACK, alpha), B_ALPHA);
        quadScr(T_RIM, X, Y, r * 1.04f, r * 1.04f, 0, al(atmo, (state == 0 ? 0.55f : 0.95f) * alpha), B_ADD);

        if (L.ring)
        {
            quadScr(T_RINGF, X, Y, r * 2.15f, r * 2.15f * 0.30f, rt, al(ringC, ringA * 1.15f * alpha), B_ADD);
        }

        flush();
    }

    void staticNoise(float X, float Y, float r, int count, float alpha)
    {
        if (!ensure())
        {
            return;
        }

        int seed = (int)(now() * 14);

        for (int i = 0; i < count; i++)
        {
            float a = hash(seed * 131 + i * 7) * TAU;
            float d = std::sqrt(hash(seed * 71 + i * 13 + 5)) * r;
            float k = hash(seed * 17 + i * 3 + 2);
            float sz = 1.5f + hash(i + 400) * 2.5f;
            quadScr(T_SOLID, X + std::cos(a) * d, Y + std::sin(a) * d * 0.95f, sz * 0.5f, sz * 0.35f, 0, al(rgba(190, 205, 235, 255), (0.10f + 0.40f * k * k) * alpha), B_ADD);
        }

        flush();
    }

    void drawLock(float X, float Y, float s, Color c0, float alpha = 1)
    {
        Color c = al(c0, alpha);
        if (!ensure())
        {
            return;
        }

        float bw = s * 0.74f;
        float bh = s * 0.52f;
        float by = Y + s * 0.04f;
        Color dk = al(rgba(40, 14, 8, 255), alpha);
        float sr = bw * 0.30f;
        float sy = by - s * 0.04f;
        quadScr(T_GLOW, X, Y, s * 2.0f, s * 2.0f, 0, al(c0, 0.18f * alpha), B_ADD);

        for (int i = 0; i < 12; i++)
        {
            float a0 = PI + PI * i / 12;
            float a1 = PI + PI * (i + 1) / 12;
            lineScr(X + std::cos(a0) * sr, sy + std::sin(a0) * sr * 1.15f, X + std::cos(a1) * sr, sy + std::sin(a1) * sr * 1.15f, s * 0.11f, c, c, B_ALPHA);
        }

        lineScr(X - sr, sy, X - sr, by + 2, s * 0.11f, c, c, B_ALPHA);
        lineScr(X + sr, sy, X + sr, by + 2, s * 0.11f, c, c, B_ALPHA);
        rectGrad(X - bw / 2, by, bw, bh, c, c);
        quadScr(T_DISC, X, by + bh * 0.38f, s * 0.07f, s * 0.07f, 0, dk, B_ALPHA);
        rectGrad(X - s * 0.025f, by + bh * 0.38f, s * 0.05f, bh * 0.38f, dk, dk);
        flush();
    }

    void shipPoint(float X, float Y, float cs, float sn, float h, float lx, float ly, float& ox, float& oy)
    {
        ox = X + (lx * cs - ly * sn) * h;
        oy = Y + (lx * sn + ly * cs) * h;
    }

    float shipFade = 1;

    void shipTri(float X, float Y, float cs, float sn, float h, const float* p, Color ca, Color cb, Color cc)
    {
        ca = fade(ca, shipFade);
        cb = fade(cb, shipFade);
        cc = fade(cc, shipFade);
        float x0;
        float y0;
        float x1;
        float y1;
        float x2;
        float y2;
        shipPoint(X, Y, cs, sn, h, p[0], p[1], x0, y0);
        shipPoint(X, Y, cs, sn, h, p[2], p[3], x1, y1);
        shipPoint(X, Y, cs, sn, h, p[4], p[5], x2, y2);
        triScr(x0, y0, x1, y1, x2, y2, ca, cb, cc, B_ALPHA);
    }

    void drawShip(float X, float Y, float ang, float len, float thrust, float flick0 = -1, float fade = 1)
    {
        if (!ensure())
        {
            return;
        }

        float T = now();
        shipFade = fade;
        float cs = std::cos(ang);
        float sn = std::sin(ang);
        float h = len * 0.5f;
        float flick = flick0 >= 0 ? flick0 : 0.85f + 0.15f * std::sin(T * 31) * std::sin(T * 17);
        float fl = (0.45f + 1.25f * thrust) * flick;
        Color hot = rgba(255, 190, 90, 255);
        Color core = rgba(170, 235, 255, 255);

        for (int e = -1; e <= 1; e += 2)
        {
            float nx;
            float ny;
            shipPoint(X, Y, cs, sn, h, -0.84f, 0.085f * e, nx, ny);
            quadScr(T_GLOW, nx, ny, len * 0.34f * (0.5f + thrust), len * 0.34f * (0.5f + thrust), 0, al(hot, 0.45f * flick * fade), B_ADD);
            quadScr(T_FLAME, nx, ny, len * 0.5f * fl, len * 0.20f, ang + PI, al(hot, 0.95f * fade), B_ADD, len * 0.5f * fl);
            quadScr(T_FLAME, nx, ny, len * 0.30f * fl, len * 0.10f, ang + PI, al(core, 0.95f * fade), B_ADD, len * 0.30f * fl);
        }

        Color top = rgba(214, 228, 248, 255);
        Color bot = rgba(128, 150, 190, 255);
        Color mid = rgba(238, 245, 255, 255);
        Color wing = rgba(96, 116, 160, 255);
        Color wingT = rgba(70, 200, 240, 255);
        Color dark = rgba(52, 62, 90, 255);
        const float w1[6] = {0.12f, -0.20f, -0.72f, -1.00f, -0.62f, -0.27f};
        const float w2[6] = {0.12f, 0.20f, -0.72f, 1.00f, -0.62f, 0.27f};
        const float w3[6] = {0.30f, -0.19f, -0.42f, -0.55f, -0.50f, -0.26f};
        const float w4[6] = {0.30f, 0.19f, -0.42f, 0.55f, -0.50f, 0.26f};
        shipTri(X, Y, cs, sn, h, w1, wing, wingT, wing);
        shipTri(X, Y, cs, sn, h, w2, bot, wingT, wing);
        shipTri(X, Y, cs, sn, h, w3, top, wing, wing);
        shipTri(X, Y, cs, sn, h, w4, bot, wing, wing);

        const float px[7] = {1.0f, 0.35f, -0.55f, -0.82f, -0.82f, -0.55f, 0.35f};
        const float py[7] = {0, -0.20f, -0.27f, -0.13f, 0.13f, 0.27f, 0.20f};

        for (int i = 0; i < 7; i++)
        {
            int j = (i + 1) % 7;
            Color ca = py[i] <= 0 ? top : bot;
            Color cb = py[j] <= 0 ? top : bot;

            if (i == 0)
            {
                ca = mid;
            }

            if (j == 0)
            {
                cb = mid;
            }

            const float f[6] = {0.0f, 0.0f, px[i], py[i], px[j], py[j]};
            shipTri(X, Y, cs, sn, h, f, mid, ca, cb);
        }

        const float n1[6] = {-0.82f, -0.17f, -0.95f, -0.12f, -0.82f, -0.03f};
        const float n2[6] = {-0.82f, 0.17f, -0.95f, 0.12f, -0.82f, 0.03f};
        shipTri(X, Y, cs, sn, h, n1, dark, dark, dark);
        shipTri(X, Y, cs, sn, h, n2, dark, dark, dark);

        float cx2;
        float cy2;
        shipPoint(X, Y, cs, sn, h, 0.34f, 0, cx2, cy2);
        quadScr(T_GLOW, cx2, cy2, len * 0.20f, len * 0.20f, 0, al(core, 0.9f * fade), B_ADD);
        quadScr(T_DOT, cx2, cy2, len * 0.09f, len * 0.09f, 0, al(WHITE, fade), B_ADD);
        float wx;
        float wy;
        shipPoint(X, Y, cs, sn, h, -0.72f, -1.0f, wx, wy);
        quadScr(T_DOT, wx, wy, len * 0.07f, len * 0.07f, 0, al(rgba(255, 80, 80, 255), (std::sin(T * 6) > 0 ? 1.0f : 0.4f) * fade), B_ADD);
        shipPoint(X, Y, cs, sn, h, -0.72f, 1.0f, wx, wy);
        quadScr(T_DOT, wx, wy, len * 0.07f, len * 0.07f, 0, al(rgba(80, 255, 120, 255), (std::sin(T * 6 + 3) > 0 ? 1.0f : 0.4f) * fade), B_ADD);
        flush();
    }

    const unsigned char ART[15][22] =
    {
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0xC4, 0x00, 0x00, 0x00, 0x00, 0x00},
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x47, 0x00, 0x00, 0x00, 0x00},
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xE4, 0xF4, 0xF6, 0xF6, 0xF6, 0xF6, 0xF6, 0xE6, 0xE4, 0x44, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00},
        {0x00, 0x26, 0xE4, 0xF6, 0xFE, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF7, 0xC4, 0x00, 0x00, 0x00, 0x00},
        {0x00, 0x00, 0xFC, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF7, 0x40, 0x00, 0x00},
        {0x00, 0xF8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xE7, 0x00, 0x00},
        {0xE0, 0xFF, 0xFF, 0xFF, 0x7F, 0xBB, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xBF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x67, 0x00},
        {0x09, 0xB9, 0xFF, 0xFF, 0x93, 0xFA, 0x7F, 0x1F, 0x1B, 0x1B, 0xBB, 0xFF, 0xFC, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xC7, 0x00},
        {0x00, 0xB8, 0xFF, 0xFF, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x80, 0xFF, 0x7F, 0x3F, 0xBF, 0xFF, 0xFF, 0xFF, 0x00},
        {0x40, 0x08, 0xFF, 0xFF, 0x40, 0x00, 0x00, 0x20, 0x04, 0x00, 0x00, 0x00, 0x00, 0xB8, 0xFF, 0xD7, 0x0F, 0xAA, 0xFF, 0xFF, 0xFF, 0x47},
        {0x00, 0x80, 0x48, 0xFF, 0xF7, 0xE4, 0xC4, 0xC0, 0x00, 0x00, 0x00, 0x80, 0xE4, 0xFF, 0xFF, 0xF7, 0xFE, 0xFF, 0xFF, 0xFF, 0xFF, 0xE7},
        {0x00, 0x18, 0x09, 0xB9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x47, 0x00, 0xB8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
        {0x00, 0x00, 0x00, 0xFE, 0xFF, 0xFF, 0x1F, 0x7F, 0x1F, 0x41, 0x04, 0x1A, 0x09, 0x00, 0x18, 0xBF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x47},
        {0x00, 0x00, 0x00, 0xFF, 0x1F, 0x01, 0x08, 0x09, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x19, 0x7F, 0x3F, 0x0F, 0x3F, 0x03},
        {0x00, 0x00, 0x00, 0x5C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x44, 0x00, 0x00, 0x00}};

    const unsigned char MOUTH[4][2] = {{0x20, 0x04}, {0xB0, 0x46}, {0x30, 0x06}, {0x20, 0x04}};
    const signed char DC[8] = {0, 0, 0, 1, 1, 1, 0, 1};
    const signed char DR[8] = {0, 1, 2, 0, 1, 2, 3, 3};

    const int SAY_TIP = 0;
    const int SAY_HINT = 1;
    const int SAY_WARN = 2;
    const int SAY_GOOD = 3;

    Color kindColor(int k)
    {
        if (k == SAY_HINT)
        {
            return rgba(255, 216, 107, 255);
        }

        if (k == SAY_WARN)
        {
            return rgba(255, 150, 90, 255);
        }

        if (k == SAY_GOOD)
        {
            return rgba(255, 158, 196, 255);
        }

        return rgba(79, 232, 255, 255);
    }

    const char* kindLabel(int k)
    {
        if (k == SAY_HINT)
        {
            return "ARIA - hint";
        }

        if (k == SAY_WARN)
        {
            return "ARIA - careful";
        }

        if (k == SAY_GOOD)
        {
            return "ARIA - nice";
        }

        return "ARIA - tip";
    }

    void aria(float X, float Y, float P, int kind, bool talking)
    {
        float T = now();
        Color c = rgba(143, 244, 255, 255);

        if (kind == SAY_GOOD)
        {
            c = rgba(255, 194, 220, 255);
        }
        else if (kind == SAY_WARN)
        {
            c = rgba(255, 154, 168, 255);
        }

        float W = 44 * P;
        float Hh = 60 * P;
        float bob = talking ? std::sin(T * 11) * 1.4f * P / 2.5f : std::sin(T * 2.1f) * 3.0f * P / 2.5f;
        float ph = std::fmod(T, 4.0f) / 4.0f;
        float fa = (ph > 0.92f && ph < 0.995f) ? 0.45f + 0.4f * std::sin(T * 70) : 1.0f;

        if (fa < 0.3f)
        {
            fa = 0.3f;
        }

        float cx = X + W / 2;
        float cy = Y + Hh / 2 + bob;
        glow({cx, cy}, 78 * P / 2.5f, c, 4, 0.035f * fa);
        int mi = (int)(T * 7.5f) % 4;

        for (int r = 0; r < 15; r++)
        {
            for (int k = 0; k < 22; k++)
            {
                unsigned char m = ART[r][k];

                if (talking && r == 9 && (k == 7 || k == 8))
                {
                    m = MOUTH[mi][k - 7];
                }

                for (int b = 0; b < 8; b++)
                {
                    if (m & (1 << b))
                    {
                        rect({X + (k * 2 + DC[b]) * P, Y + bob + (r * 4 + DR[b]) * P, P * 0.82f, P * 0.82f}, fade(c, 0.88f * fa));
                    }
                }
            }
        }

        for (float yy = Y + bob; yy < Y + bob + Hh; yy += 3.5f)
        {
            rect({X, yy, W, 1}, fade(BLACK, 0.08f));
        }

        float b0 = Y + Hh + 4;
        float s = P / 2.5f;
        rect({cx - 48 * s, b0, 96 * s, 2}, fade(c, 0.5f * fa));
        rect({cx - 32 * s, b0 + 4, 64 * s, 2}, fade(c, 0.32f * fa));
        rect({cx - 18 * s, b0 + 8, 36 * s, 2}, fade(c, 0.18f * fa));
    }

    const int MUSIC_NONE = -1;
    const int MUSIC_MENU = 0;
    const int MUSIC_MISSION = 1;

    const int S_HOVER = 0;
    const int S_CLICK = 1;
    const int S_WHOOSH = 2;
    const int S_WARP = 3;
    const int S_ALARM = 4;
    const int S_CHIME = 5;
    const int S_SPUTTER = 6;
    const int S_DENIED = 7;
    const int S_BOOM = 8;
    const int S_IGNITE = 9;
    const int S_PING = 10;
    const int S_STING = 11;
    const int S_COUNT = 12;

    bool musicOn = true;
    bool sfxOn = true;
    bool muted = false;
    float musicVol = 1.0f;
    float sfxVol = 1.0f;
    bool introOn = true;
    bool panelAuto = true;
    bool warnFx = true;

    bool audioOff()
    {
        if (scripted() || getenv("VH_NO_MUSIC") != nullptr)
        {
            return true;
        }

#if VH_SFML3 && !defined(VH_NO_AUDIO)
        static int devices = -1;

        if (devices < 0)
        {
            devices = (int)sf::PlaybackDevice::getAvailableDevices().size();
        }

        return devices == 0;
#else
        return false;
#endif
    }

    struct Noise
    {
        unsigned s;

        float next()
        {
            s = s * 1664525u + 1013904223u;
            return ((s >> 8) & 0xFFFF) / 32767.5f - 1.0f;
        }
    };

    const unsigned SR = 44100;

    float env(float t, float att, float dur, float rel)
    {
        if (t < 0 || t > dur)
        {
            return 0;
        }

        float a = att > 0 ? (t / att < 1 ? t / att : 1.0f) : 1.0f;
        float r = rel > 0 ? ((dur - t) / rel < 1 ? (dur - t) / rel : 1.0f) : 1.0f;
        return a * a * (3 - 2 * a) * r * r * (3 - 2 * r);
    }

    void normalize(float* d, int n, float peak)
    {
        float m = 1e-6f;

        for (int i = 0; i < n; i++)
        {
            if (std::fabs(d[i]) > m)
            {
                m = std::fabs(d[i]);
            }
        }

        float k = peak / m;

        for (int i = 0; i < n; i++)
        {
            d[i] *= k;
        }
    }

    void bell(float* d, int n, float t0, float f, float amp, float decay)
    {
        const float ratio[3] = {1.0f, 2.76f, 5.40f};
        const float gain[3] = {1.0f, 0.34f, 0.12f};
        const float dk[3] = {1.0f, 1.9f, 3.4f};
        int start = (int)(t0 * SR);
        int len = (int)(decay * 2.6f * SR);
        float e[3];
        float k[3];

        for (int p = 0; p < 3; p++)
        {
            e[p] = gain[p];
            k[p] = std::exp(-dk[p] / decay / SR);
        }

        for (int i = 0; i < len; i++)
        {
            int idx = start + i;

            if (idx >= n)
            {
                break;
            }

            double t = (double)i / SR;
            float s = 0;

            for (int p = 0; p < 3; p++)
            {
                s += e[p] * (float)std::sin(TAU * f * ratio[p] * t);
                e[p] *= k[p];
            }

            float a = (i < (int)(0.004f * SR) ? (float)i / (0.004f * SR) : 1.0f) * amp * s;
            d[idx] += a;
        }
    }

    float sfxDuration(int id)
    {
        const float d[S_COUNT] = {0.08f, 0.14f, 1.6f, 2.4f, 2.6f, 2.4f, 1.5f, 0.5f, 1.8f, 1.1f, 0.6f, 2.6f};
        return d[id];
    }

    void synth(int id, float*& out, int& n)
    {
        Noise rn = {1234u + id * 77u};
        float lp = 0;
        float lp2 = 0;
        float dur = sfxDuration(id);
        n = (int)(dur * SR);
        out = new float[n];
        float ph = 0;
        float ph2 = 0;

        for (int i = 0; i < n; i++)
        {
            float t = (float)i / SR;
            float u = t / dur;
            float x = 0;

            if (id == S_HOVER)
            {
                x = (std::sin(TAU * 1480 * t) + 0.3f * std::sin(TAU * 2960 * t)) * std::exp(-t * 55) * 0.5f;
            }
            else if (id == S_CLICK)
            {
                float f = 520 + 360 * (1 - std::exp(-t * 40));
                ph += TAU * f / SR;
                x = std::sin(ph) * std::exp(-t * 26) * 0.8f + rn.next() * std::exp(-t * 400) * 0.25f;
            }
            else if (id == S_PING)
            {
                x = (std::sin(TAU * 880 * t) + 0.3f * std::sin(TAU * 1760 * t) + 0.1f * std::sin(TAU * 2640 * t)) * std::exp(-t * 7) * 0.6f;
            }
            else if (id == S_WHOOSH)
            {
                float cut = 0.02f + 0.38f * std::sin(u * PI) * std::sin(u * PI);
                lp += cut * (rn.next() - lp);
                lp2 += cut * (lp - lp2);
                float sub = std::sin(TAU * (70 - 30 * u) * t) * 0.25f;
                x = (lp2 * 2.6f + sub) * env(t, 0.5f, dur, 0.8f);
            }
            else if (id == S_WARP)
            {
                float f = 70 * std::pow(16.0f, u * u * 0.8f + u * 0.2f);
                ph += TAU * f / SR;
                ph2 += TAU * f * 1.503f / SR;
                float saw = (std::fmod(ph, TAU) / TAU) * 2 - 1;
                float saw2 = (std::fmod(ph2, TAU) / TAU) * 2 - 1;
                float cut = 0.03f + 0.5f * u;
                lp += cut * (saw * 0.6f + saw2 * 0.4f + rn.next() * 0.35f * u - lp);
                x = lp * 1.6f * env(t, 0.9f, dur, 0.7f);
            }
            else if (id == S_ALARM)
            {
                int seg = (int)(t / 0.32f);
                float tt = std::fmod(t, 0.32f);
                float f = (seg & 1) ? 980.0f : 740.0f;
                float s = 0;

                for (int h = 1; h <= 5; h += 2)
                {
                    s += std::sin(TAU * f * h * t) / h;
                }

                x = s * 0.55f * env(tt, 0.012f, 0.32f, 0.03f) * env(t, 0.02f, dur, 0.4f);
            }
            else if (id == S_SPUTTER)
            {
                float gateRate = 5.0f + 16.0f * u * u;
                float g = std::sin(TAU * gateRate * t) > (-0.2f + 0.9f * u) ? 1.0f : 0.0f;
                float f = 95 - 38 * u;
                ph += TAU * f / SR;
                float saw = (std::fmod(ph, TAU) / TAU) * 2 - 1;
                lp += 0.12f * (saw + rn.next() * 0.5f - lp);
                x = lp * g * 1.5f * (1 - 0.8f * u) * env(t, 0.01f, dur, 0.3f);
            }
            else if (id == S_DENIED)
            {
                float tt = t < 0.22f ? t : t - 0.26f;
                bool on = (t < 0.2f) || (t > 0.26f && t < 0.46f);
                float sq = std::sin(TAU * 150 * t) > 0 ? 1.0f : -1.0f;
                lp += 0.2f * (sq - lp);
                x = on ? lp * 0.7f * env(tt, 0.005f, 0.2f, 0.04f) : 0.0f;
            }
            else if (id == S_BOOM)
            {
                float f = 140 * std::exp(-t * 2.6f) + 28;
                ph += TAU * f / SR;
                lp += 0.08f * (rn.next() - lp);
                x = std::sin(ph) * std::exp(-t * 2.2f) * 1.1f + lp * std::exp(-t * 7) * 1.5f;
            }
            else if (id == S_IGNITE)
            {
                float cut = 0.015f + 0.32f * u;
                lp += cut * (rn.next() - lp);
                float thump = std::sin(TAU * 58 * t) * std::exp(-std::fabs(t - 0.32f) * 9) * 0.9f;
                x = lp * 2.2f * env(t, 0.35f, dur, 0.6f) + thump;
            }
            else if (id == S_STING)
            {
                const float notes[8] = {261.6f, 329.6f, 392.0f, 523.3f, 659.3f, 784.0f, 1046.5f, 1318.5f};
                int k = (int)(t / 0.075f);

                if (k < 8)
                {
                    float tt = t - k * 0.075f;
                    ph += TAU * notes[k] / SR;
                    float sq = std::sin(ph) > 0 ? 1.0f : -1.0f;
                    lp += 0.25f * (sq - lp);
                    x = lp * 0.45f * env(tt, 0.004f, 0.075f, 0.02f);
                }

                float f = 110 * std::exp(-t * 1.5f) + 30;
                ph2 += TAU * f / SR;
                x += std::sin(ph2) * 0.5f * env(t, 0.6f, dur, 1.2f);
            }

            out[i] = x;
        }

        if (id == S_CHIME)
        {
            const float f[5] = {659.3f, 830.6f, 987.8f, 1318.5f, 1661.2f};

            for (int k = 0; k < 5; k++)
            {
                bell(out, n, 0.11f * k, f[k], 0.55f, 0.55f);
            }
        }

        if (id == S_STING)
        {
            const float f[3] = {1046.5f, 1318.5f, 1568.0f};

            for (int k = 0; k < 3; k++)
            {
                bell(out, n, 0.62f, f[k], 0.5f, 0.7f);
            }
        }

        int fadeN = (int)(0.02f * SR);

        if (fadeN > n)
        {
            fadeN = n;
        }

        for (int i = 0; i < fadeN; i++)
        {
            out[n - 1 - i] *= (float)i / fadeN;
        }

        normalize(out, n, id == S_HOVER ? 0.30f : (id == S_CLICK ? 0.45f : (id == S_ALARM ? 0.55f : 0.80f)));
    }

    void buildEngine(float*& out, int& n)
    {
        n = (int)(2.0f * SR);
        int xf = (int)(0.25f * SR);
        float* nz = new float[n + xf];
        Noise rn = {99u};
        float lp = 0;
        float br = 0;

        for (int i = 0; i < n + xf; i++)
        {
            br += 0.02f * (rn.next() - br);
            lp += 0.05f * (br * 9.0f - lp);
            nz[i] = lp;
        }

        out = new float[n];

        for (int i = 0; i < n; i++)
        {
            float t = (float)i / SR;
            float w = i < xf ? (float)i / xf : 1.0f;
            float noise = i < xf ? nz[i] * w + nz[n + i] * (1 - w) : nz[i];
            float am = 0.8f + 0.2f * std::sin(TAU * 4 * t);
            out[i] = noise * 1.6f + (std::sin(TAU * 55 * t) * 0.5f + std::sin(TAU * 110 * t) * 0.3f + std::sin(TAU * 165 * t) * 0.12f) * am;
        }

        delete[] nz;
        normalize(out, n, 0.7f);
    }

#ifndef VH_NO_AUDIO
    struct Audio
    {
        sf::Music m[2];
        bool loaded[2];
        float vol[2];
        sf::SoundBuffer buf[S_COUNT];
        sf::SoundBuffer engBuf;
        sf::Sound* voice[10];
        sf::Sound* eng;
        float engLevel;
        float engTarget;
        float last;
    };

    Audio* AU = nullptr;

    bool loadMono(sf::SoundBuffer& b, const float* d, int n)
    {
        short* pcm = new short[n];

        for (int i = 0; i < n; i++)
        {
            float v = d[i] < -1 ? -1 : (d[i] > 1 ? 1 : d[i]);
            pcm[i] = (short)(v * 32000.0f);
        }

#if VH_SFML3
        std::vector<sf::SoundChannel> ch;
        ch.push_back(sf::SoundChannel::Mono);
        bool ok = b.loadFromSamples(pcm, (std::uint64_t)n, 1, SR, ch);
#else
        bool ok = b.loadFromSamples(pcm, (sf::Uint64)n, 1, SR);
#endif
        delete[] pcm;
        return ok;
    }

    sf::Sound* newSound(sf::SoundBuffer& b)
    {
#if VH_SFML3
        return new sf::Sound(b);
#else
        sf::Sound* s = new sf::Sound();
        s->setBuffer(b);
        return s;
#endif
    }

    template <class T>
    void loopOn(T& m)
    {
#if VH_SFML3
        m.setLooping(true);
#else
        m.setLoop(true);
#endif
    }

    bool isPlaying(sf::SoundSource& s)
    {
        return s.getStatus() == sf::SoundSource::Status::Playing;
    }

    bool audioReady()
    {
        if (audioOff())
        {
            return false;
        }

        if (AU != nullptr)
        {
            return true;
        }

        AU = new Audio;
        const char* names[2] = {"assets/music/menu_theme.ogg", "assets/music/mission_theme.ogg"};

        for (int i = 0; i < 2; i++)
        {
            AU->loaded[i] = AU->m[i].openFromFile(names[i]);
            AU->vol[i] = 0;

            if (AU->loaded[i])
            {
                loopOn(AU->m[i]);
            }
        }

        for (int id = 0; id < S_COUNT; id++)
        {
            float* d;
            int n;
            synth(id, d, n);
            loadMono(AU->buf[id], d, n);
            delete[] d;
        }

        float* e;
        int en;
        buildEngine(e, en);
        loadMono(AU->engBuf, e, en);
        delete[] e;

        for (int i = 0; i < 10; i++)
        {
            AU->voice[i] = newSound(AU->buf[0]);
        }

        AU->eng = newSound(AU->engBuf);
        loopOn(*AU->eng);
        AU->engLevel = 0;
        AU->engTarget = 0;
        AU->last = now();
        return true;
    }

    void play(int id, float vol = 1, float pitch = 1)
    {
        if (!sfxOn || muted || id < 0 || id >= S_COUNT || !audioReady())
        {
            return;
        }

        sf::Sound* s = AU->voice[0];

        for (int i = 0; i < 10; i++)
        {
            if (!isPlaying(*AU->voice[i]))
            {
                s = AU->voice[i];
                break;
            }
        }

        s->setBuffer(AU->buf[id]);
        s->setVolume(vol * 80.0f * sfxVol);
        s->setPitch(pitch);
        s->play();
    }

    void engine(float level)
    {
        if (AU != nullptr)
        {
            AU->engTarget = sat(level);
        }
    }

    void music(int want)
    {
        if (!audioReady())
        {
            return;
        }

        float t = now();
        float dt = clampf(t - AU->last, 0, 0.25f);
        AU->last = t;

        for (int i = 0; i < 2; i++)
        {
            if (!AU->loaded[i])
            {
                continue;
            }

            float target = (i == want && musicOn && !muted) ? 1.0f : 0.0f;
            float step = dt / 1.5f;

            if (AU->vol[i] < target)
            {
                AU->vol[i] = std::fmin(target, AU->vol[i] + step);
            }
            else if (AU->vol[i] > target)
            {
                AU->vol[i] = std::fmax(target, AU->vol[i] - step);
            }

            bool playing = isPlaying(AU->m[i]);

            if (AU->vol[i] > 0.001f)
            {
                AU->m[i].setVolume(AU->vol[i] * 55.0f * musicVol);

                if (!playing)
                {
                    AU->m[i].play();
                }
            }
            else if (playing)
            {
                AU->m[i].pause();
            }
        }

        float et = (sfxOn && !muted) ? AU->engTarget : 0.0f;
        AU->engLevel += (et - AU->engLevel) * (1 - std::exp(-dt * 6.0f));

        if (AU->engLevel > 0.01f)
        {
            AU->eng->setVolume(AU->engLevel * 52.0f * sfxVol);
            AU->eng->setPitch(0.85f + 0.5f * AU->engLevel);

            if (!isPlaying(*AU->eng))
            {
                AU->eng->play();
            }
        }
        else if (isPlaying(*AU->eng))
        {
            AU->eng->stop();
        }
    }
#else
    void play(int id, float vol = 1, float pitch = 1)
    {
        (void)id;
        (void)vol;
        (void)pitch;
    }

    void engine(float level)
    {
        (void)level;
    }

    void music(int want)
    {
        (void)want;
    }
#endif
}
