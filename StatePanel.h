#pragma once

#include "Gfx.h"
#include "StepAlgorithms.h"

namespace StatePanel
{
    using namespace Gfx;

    Color lineColor(char c)
    {
        if (c == 'h')
        {
            return C_CYAN;
        }

        if (c == 'g')
        {
            return C_GOLD;
        }

        if (c == 'G')
        {
            return C_GREEN;
        }

        if (c == 'r')
        {
            return C_RED;
        }

        if (c == 'b')
        {
            return C_BLUE;
        }

        if (c == 't')
        {
            return C_TEAL;
        }

        if (c == 'd')
        {
            return C_DIM;
        }

        return C_TXT;
    }

    void card(Rect r, const char* title, Color accent)
    {
        rrect({r.x + 2, r.y + 4, r.w, r.h}, 12, rgba(0, 0, 0, 80));
        rrect(r, 12, rgba(14, 19, 40, 228));
        gradV({r.x + 10, r.y + 2, r.w - 20, 26}, rgba(50, 68, 118, 110), rgba(50, 68, 118, 0), 2);
        rect({r.x + 12, r.y + 27, 34, 2}, accent);
        rrectLines({r.x - 2, r.y - 2, r.w + 4, r.h + 4}, 14, 2, fade(accent, 0.10f));
        rrectLines(r, 12, 1, fade(accent, 0.55f));

        if (title != nullptr && title[0] != '\0')
        {
            text(title, r.x + 12, r.y + 8, 13, accent);
        }
    }

    void draw(Rect r, const GraphAlgorithms::Step& st)
    {
        card(r, "STATE PANEL", C_CYAN);
        float y = r.y + 38;
        float lh = (r.h - 46) / (float)GraphAlgorithms::PANEL_LINES;

        if (lh > 16)
        {
            lh = 16;
        }

        for (int i = 0; i < st.nPanel && i < GraphAlgorithms::PANEL_LINES; i++)
        {
            Color c = lineColor(st.pcol[i]);

            if (st.pcol[i] == 'h')
            {
                rect({r.x + 8, y - 1, r.w - 16, lh}, rgba(50, 68, 118, 60));
            }

            text(st.panel[i], r.x + 12, y, 12, c, FONT_MONO);
            y += lh;
        }
    }
}
