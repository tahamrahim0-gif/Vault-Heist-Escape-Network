#pragma once

#include <cmath>
#include "Gfx.h"

namespace Notebook
{
    using Gfx::Color;

    const float RULE0 = 70;
    const float PITCH = 28;
    const int NRULES = 20;
    const float GUTTER = 640;

    float cl(float v, float a, float b)
    {
        return v < a ? a : (v > b ? b : v);
    }

    float sstep(float a, float b, float x)
    {
        float t = cl((x - a) / (b - a), 0, 1);
        return t * t * (3 - 2 * t);
    }

    float lerpf(float a, float b, float t)
    {
        return a + (b - a) * t;
    }

    unsigned hu(int x, int y, int s)
    {
        unsigned h = (unsigned)x * 374761393u + (unsigned)y * 668265263u + (unsigned)s * 2246822519u + 1013904223u;
        h = (h ^ (h >> 13)) * 1274126177u;
        return h ^ (h >> 16);
    }

    float h01(int x, int y, int s)
    {
        return (float)(hu(x, y, s) & 0xFFFFFF) / 16777215.0f;
    }

    float vnoise(float x, float y, int s)
    {
        int xi = (int)std::floor(x);
        int yi = (int)std::floor(y);
        float fx = x - xi;
        float fy = y - yi;
        fx = fx * fx * (3 - 2 * fx);
        fy = fy * fy * (3 - 2 * fy);
        float a = h01(xi, yi, s);
        float b = h01(xi + 1, yi, s);
        float c = h01(xi, yi + 1, s);
        float d = h01(xi + 1, yi + 1, s);
        return lerpf(lerpf(a, b, fx), lerpf(c, d, fx), fy);
    }

    float fbm(float x, float y, int s, int oct)
    {
        float v = 0;
        float a = 0.5f;
        float n = 0;

        for (int i = 0; i < oct; i++)
        {
            v += a * vnoise(x, y, s + i * 17);
            n += a;
            x *= 2.03f;
            y *= 2.03f;
            a *= 0.5f;
        }

        return v / n;
    }

    unsigned char u8c(float v)
    {
        return (unsigned char)(v < 0 ? 0 : (v > 255 ? 255 : v));
    }

    float sdBox(float x, float y, float cx, float cy, float hw, float hh, float r)
    {
        float qx = std::fabs(x - cx) - hw + r;
        float qy = std::fabs(y - cy) - hh + r;
        float ox = std::fmax(qx, 0.0f);
        float oy = std::fmax(qy, 0.0f);
        return std::sqrt(ox * ox + oy * oy) + std::fmin(std::fmax(qx, qy), 0.0f) - r;
    }

    void deskPx(float x, float y, float& r, float& g, float& b)
    {
        const float PH = 190;
        int p = (int)std::floor(y / PH);
        float py = y - p * PH;
        float tint = h01(p, 3, 5);
        float br = lerpf(88, 124, tint);
        float bg = lerpf(55, 84, tint);
        float bb = lerpf(31, 51, tint);
        float kx = 330.0f + p * 410;
        float ky = p * PH + 95;
        float kd = std::sqrt(((x - kx) / 1.7f) * ((x - kx) / 1.7f) + (y - ky) * (y - ky));
        float warp = 24.0f * std::exp(-(kd / 44.0f) * (kd / 44.0f)) + 10.0f * std::exp(-(kd / 120.0f) * (kd / 120.0f));
        float q = fbm(x * 0.0035f + p * 7.3f, (py + warp) * 0.03f + p * 3.1f, 11, 3);
        float rings = 0.5f + 0.5f * std::sin((py + warp) * 0.21f + q * 26.0f);
        float fibre = vnoise(x * 0.010f + p * 31, py * 0.55f + p * 17, 13);
        float tone = 0.78f + 0.22f * rings * (0.55f + 0.45f * fibre) + 0.12f * (fibre - 0.5f) + 0.05f * (h01((int)x, (int)y, 3) - 0.5f);
        tone *= 1.0f - 0.35f * std::exp(-(kd / 13.0f) * (kd / 13.0f));
        float seam = 1.0f;

        if (py < 2.2f)
        {
            seam = 0.32f;
        }
        else if (py < 3.4f)
        {
            seam = 1.18f;
        }

        float jx = std::fabs(std::fmod(x + p * 233.0f, 760.0f));

        if (jx < 2.0f)
        {
            seam = std::fmin(seam, 0.45f);
        }

        r = br * tone * seam;
        g = bg * tone * seam;
        b = bb * tone * seam;
    }

    Color scenePx(int xi, int yi)
    {
        float x = xi + 0.5f;
        float y = yi + 0.5f;
        float r;
        float g;
        float b;
        float dc = sdBox(x, y, 640, 329, 600, 313, 16);

        if (dc > 0)
        {
            deskPx(x, y, r, g, b);
            float ds = sdBox(x - 10, y - 15, 640, 329, 600, 313, 16);
            float sh = 0.66f * (1.0f - sstep(-6, 32, ds));
            r *= 1 - sh;
            g *= 1 - sh;
            b *= 1 - sh;
        }
        else
        {
            float m = fbm(x * 0.05f, y * 0.05f, 21, 4);
            float w = sstep(0.57f, 0.70f, m);
            float sp = (h01(xi / 2, yi / 2, 8) > 0.93f && m > 0.42f) ? 1.0f : 0.0f;
            float cv = 22 + 205 * std::fmax(w * 0.85f, sp * 0.7f);
            r = cv;
            g = cv;
            b = cv + 2;

            if (dc > -2.5f)
            {
                float e = (dc + 2.5f) / 2.5f;
                r += 24 * e;
                g += 24 * e;
                b += 24 * e;
            }

            bool inL = x >= 56 && x < GUTTER && y >= 28 && y < 628;
            bool inR = x >= GUTTER && x < 1224 && y >= 28 && y < 628;

            if (inL || inR)
            {
                float side = inL ? (x - 56.0f) : (1224.0f - x);
                float big = fbm(x * 0.010f, y * 0.010f, 31, 3);
                float fib = vnoise(x * 0.9f, y * 0.06f, 5);
                float fib2 = vnoise(x * 0.05f, y * 0.8f, 6);
                float gr = h01(xi, yi, 9);
                float edge = 1.0f - sstep(0, 70, std::fmin(std::fmin(side, y - 28.0f), 628.0f - y));
                r = 236 + 12 * (big - 0.5f);
                g = 223 + 12 * (big - 0.5f);
                b = 176 + 14 * (big - 0.5f);
                r = lerpf(r, 222, edge * 0.8f);
                g = lerpf(g, 197, edge * 0.8f);
                b = lerpf(b, 138, edge * 0.8f);
                float fi = (fib - 0.5f) * 8 + (fib2 - 0.5f) * 5 + (gr - 0.5f) * 6;
                r += fi;
                g += fi;
                b += fi * 1.2f;
                float dg = std::fabs(x - GUTTER);
                float gut = std::exp(-(dg / 24.0f) * (dg / 24.0f));
                float curve = 0.05f * std::exp(-((dg - 80.0f) / 50.0f) * ((dg - 80.0f) / 50.0f));
                float k = 1.0f - 0.46f * gut + curve;
                r *= k;
                g *= k;
                b *= k;

                if (y > RULE0 - 2 && y < RULE0 + PITCH * (NRULES - 1) + 2)
                {
                    float ry = std::fmod(y - RULE0 + PITCH * 40, PITCH);
                    float d = std::fmin(ry, PITCH - ry);
                    float la = cl(1.25f - d, 0, 1) * (0.62f + 0.3f * vnoise(x * 0.03f, y * 0.1f, 4)) * sstep(4, 18, side) * sstep(0, 14, std::fmin(x - 56.0f, 1224.0f - x) + 6);
                    r = lerpf(r, 92, la * 0.72f);
                    g = lerpf(g, 128, la * 0.72f);
                    b = lerpf(b, 198, la * 0.72f);
                }

                float mx = inL ? 104.0f : 692.0f;
                float dm = std::fmin(std::fabs(x - mx), std::fabs(x - mx - 3.5f));
                float ma = cl(1.1f - dm, 0, 1) * 0.5f;
                r = lerpf(r, 214, ma);
                g = lerpf(g, 104, ma);
                b = lerpf(b, 112, ma);

                if (side < 7.0f)
                {
                    float band = (std::fmod(side * 1.15f, 2.0f) < 1.0f) ? 0.90f : 1.0f;
                    float k2 = lerpf(0.82f, band, sstep(0, 6.5f, side));
                    r *= k2;
                    g *= k2;
                    b *= k2;
                }

                if (y > 620.0f)
                {
                    float band = (std::fmod((y - 620.0f) * 1.15f, 2.0f) < 1.0f) ? 0.9f : 1.0f;
                    float k2 = lerpf(1.0f, band * 0.86f, sstep(620, 622, y));
                    r *= k2;
                    g *= k2;
                    b *= k2;
                }

                float cr = std::sqrt((x - 1190) * (x - 1190) + (y - 592) * (y - 592));
                float wv = 0.7f + 0.6f * vnoise(std::atan2(y - 592, x - 1190) * 4.0f, 1.0f, 12);
                float ringA = std::exp(-((cr - 38) / 2.2f) * ((cr - 38) / 2.2f)) * wv * 0.24f + (cr < 38 ? 0.045f : 0.0f);
                r = lerpf(r, 150, ringA);
                g = lerpf(g, 98, ringA);
                b = lerpf(b, 46, ringA);
            }
            else
            {
                r *= 0.9f;
                g *= 0.9f;
                b *= 0.9f;
            }
        }

        float lx = (x - 470) / 900.0f;
        float ly = (y - 210) / 700.0f;
        float lt = cl(1.13f - 0.52f * (lx * lx + ly * ly), 0.5f, 1.15f);
        Color c = {u8c(r * lt), u8c(g * lt), u8c(b * lt), 255};
        return c;
    }

    float rule(int k)
    {
        return RULE0 + PITCH * k - 4;
    }

    bool ready = false;

    void ensure()
    {
        if (!ready)
        {
            Gfx::makePaper(scenePx);
            ready = true;
        }
    }
}
