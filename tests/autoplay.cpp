#include <iostream>
#include <cstdio>
#include <cstring>
#include <string>

using namespace std;

#include "../StepController.h"

using namespace GraphAlgorithms;
using namespace StepController;

namespace AutoPlay
{
    string keys;
    bool clicks = false;
    bool shots = false;
    int viewAct = -1;

    void in(const char* name, bool clickable)
    {
        keys += (clicks && clickable) ? "tap " : "key ";
        keys += name;
        keys += "\n";
    }

    void inChar(char c, bool clickable)
    {
        char b[2] = {c, '\0'};
        in(b, clickable);
    }

    void shot(const char* name, int idx)
    {
        if (shots)
        {
            char b[64];
            sprintf(b, "shot %02d_%s\n", idx + 1, name);
            keys += b;
        }
    }

    void answerKeys(int kind, int value)
    {
        char b[16];

        if (kind == ASK_VERTEX || kind == ASK_MOVE)
        {
            inChar((char)('A' + value), true);
        }
        else if (kind == ASK_YESNO)
        {
            inChar(value ? 'y' : 'n', true);
        }
        else if (kind == ASK_EDGE && clicks)
        {
            sprintf(b, "EDGE%d", value);
            in(b, true);
        }
        else
        {
            sprintf(b, "%d", value);

            for (int i = 0; b[i] != '\0'; i++)
            {
                inChar(b[i], true);
            }

            in("ENTER", true);
        }
    }

    int wrongValue(const Step& st, int nV)
    {
        if (st.ask == ASK_YESNO)
        {
            return 1 - st.cand[0];
        }

        for (int x = 0; x < 40; x++)
        {
            if ((st.ask == ASK_VERTEX || st.ask == ASK_MOVE) && x >= nV)
            {
                break;
            }

            if (!inList(x, st.cand, st.nCand))
            {
                return x;
            }
        }

        return st.cand[0] + 1;
    }

    struct Plan
    {
        int wrongAtStart;
        bool lastChoice;
        int runAfter;
        int restartAfter;
        int quitAfter;
    };

    int play(int idx, Plan p)
    {
        Session* s = new Session;
        open(*s, idx);
        int decisions = 0;
        int nV = s->L.g[0].nV;
        bool restarted = false;

        while (!s->finished && !s->sc.failed)
        {
            if (p.quitAfter >= 0 && decisions == p.quitAfter)
            {
                inChar('q', true);
                close(*s);
                delete s;
                return -1;
            }

            if (p.runAfter >= 0 && decisions == p.runAfter)
            {
                inChar('r', true);
                runToEnd(*s, nullptr);
                break;
            }

            if (!restarted && p.restartAfter >= 0 && decisions == p.restartAfter)
            {
                inChar('x', true);
                restart(*s);
                restarted = true;
                decisions = 0;
                p.wrongAtStart = 0;
                p.lastChoice = false;
                continue;
            }

            const Step& st = current(*s);

            if (st.ask == ASK_NONE)
            {
                inChar('s', true);
                stepForward(*s);
                continue;
            }

            if (decisions == 0)
            {
                shot("decision", idx);
            }

            if (decisions < p.wrongAtStart)
            {
                int w = wrongValue(st, nV);
                answerKeys(st.ask, w);
                answer(*s, w);
                decisions++;

                if (decisions == 1)
                {
                    shot("wrong", idx);
                }

                continue;
            }

            int v = st.chosen;

            if (p.lastChoice && st.nCand > 1)
            {
                v = st.cand[st.nCand - 1];
            }

            int kind = st.ask;
            answerKeys(kind, v);
            answer(*s, v);
            decisions++;
        }

        if (!s->finished && !s->sc.failed)
        {
            inChar('s', true);
        }

        bool valid = resultValid(*s) && !s->sc.failed;
        int stars = ScoreManager::stars(s->sc, valid);
        shot(stars > 0 ? "result" : "caught", idx);

        if (clicks && stars > 0 && idx % 2 == 1 && idx < 9)
        {
            in("f", true);
            viewAct = idx / 2 + 1;
        }
        else
        {
            in("ENTER", true);
        }

        close(*s);
        delete s;
        return stars;
    }

    Plan plan(int wrong, bool last, int run, int restartAt, int quit)
    {
        Plan p;
        p.wrongAtStart = wrong;
        p.lastChoice = last;
        p.runAfter = run;
        p.restartAfter = restartAt;
        p.quitAfter = quit;
        return p;
    }

    void openMission(int i)
    {
        if (clicks)
        {
            char b[16];

            if (viewAct >= 0 && viewAct != i / 2)
            {
                in("ESC", true);
                viewAct = -1;
            }

            if (viewAct < 0)
            {
                sprintf(b, "GAL%d", i / 2);
                in(b, true);
                viewAct = i / 2;
            }

            sprintf(b, "PICK%d", i);
            in(b, true);
        }
        else
        {
            inChar(i == 9 ? '0' : (char)('1' + i), false);
            in("ENTER", false);
        }

        shot("briefing", i);
        in("ENTER", true);
    }
}

int main(int argc, char** argv)
{
    bool mixed = (argc > 1 && strcmp(argv[1], "mixed") == 0);
    AutoPlay::clicks = (argc > 2 && strcmp(argv[2], "clicks") == 0);
    AutoPlay::shots = (argc > 3 && strcmp(argv[3], "shots") == 0);
    int expect[10];

    if (AutoPlay::shots)
    {
        AutoPlay::keys += "shot 00_menu\nkey DOWN\nkey ENTER\nshot 00_help\nkey ESC\nkey UP\n";
    }

    AutoPlay::in(AutoPlay::clicks ? "PICK0" : "1", true);

    if (AutoPlay::shots)
    {
        AutoPlay::keys += "shot 00_map_start\n";
    }

    for (int i = 0; i < 10; i++)
    {
        AutoPlay::Plan p = AutoPlay::plan(0, false, -1, -1, -1);

        if (mixed)
        {
            if (i == 0)
            {
                p = AutoPlay::plan(3, false, -1, -1, -1);
            }
            else if (i == 1 || i == 6 || i == 7)
            {
                p = AutoPlay::plan(0, true, -1, -1, -1);
            }
            else if (i == 2)
            {
                p = AutoPlay::plan(1, true, -1, -1, -1);
            }
            else if (i == 3)
            {
                AutoPlay::openMission(i);
                AutoPlay::play(i, AutoPlay::plan(0, false, -1, -1, 2));
                p = AutoPlay::plan(1, false, -1, -1, -1);
            }
            else if (i == 4)
            {
                p = AutoPlay::plan(2, false, -1, 4, -1);
            }
            else if (i == 5)
            {
                p = AutoPlay::plan(0, false, 2, -1, -1);
            }
            else if (i == 8)
            {
                p = AutoPlay::plan(0, true, -1, -1, -1);
            }
            else if (i == 9)
            {
                AutoPlay::openMission(i);
                int caught = AutoPlay::play(i, AutoPlay::plan(5, false, -1, -1, -1));

                size_t cut = AutoPlay::keys.rfind("ENTER");
                AutoPlay::keys.erase(cut);
                AutoPlay::keys += "x\n";
                fprintf(stderr, "NOTE 5.2 first attempt stars %d (expected 0)\n", caught);
                expect[i] = AutoPlay::play(i, p);
                continue;
            }
        }

        AutoPlay::openMission(i);
        expect[i] = AutoPlay::play(i, p);
    }

    if (AutoPlay::shots)
    {
        AutoPlay::keys += "shot 99_map_end\nkey q\nshot 99_menu_end\n";
        AutoPlay::keys += "key 5\n";
    }
    else
    {
        AutoPlay::keys += "key q\nkey 5\n";
    }

    fputs(AutoPlay::keys.c_str(), stdout);
    fprintf(stderr, "EXPECT");

    for (int i = 0; i < 10; i++)
    {
        fprintf(stderr, " %d", expect[i]);
    }

    fprintf(stderr, "\n");
    return 0;
}
