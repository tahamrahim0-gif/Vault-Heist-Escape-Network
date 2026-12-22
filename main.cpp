#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

#include "StepAlgorithms.h"
#include "LevelManager.h"
#include "ScoreManager.h"
#include "StepController.h"
#include "Gfx.h"
#include "StatePanel.h"
#include "Renderer.h"
#include "Galaxy.h"
#include "Screens.h"
#include "Aria.h"
#include "Intro.h"

using namespace Gfx;
using namespace GraphAlgorithms;
using namespace StepController;

namespace Game
{
    const char* SAVE_FILE = "vh2_save.txt";
    const char* DEV_PASSWORD = "8086";

    int stars[LevelManager::NUM_LEVELS];
    int saved[LevelManager::NUM_LEVELS];
    bool devMode = false;
    bool flyRequest = false;
    int shipAt = 0;
    unsigned announced = 0;
    bool haveExtra = false;
    bool scenesOn = true;

    void loadSave()
    {
        for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
        {
            stars[i] = 0;
            saved[i] = 0;
        }

        FILE* f = fopen(SAVE_FILE, "r");

        if (f == nullptr)
        {
            return;
        }

        char head[32];

        if (fscanf(f, "%31s", head) == 1 && strcmp(head, "VH2_SAVE") == 0)
        {
            for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
            {
                int s = 0;

                if (fscanf(f, "%d", &s) == 1 && s >= 0 && s <= 3)
                {
                    stars[i] = s;
                    saved[i] = s;
                }
            }
        }

        int v[7];

        if (fscanf(f, "%31s", head) == 1 && strcmp(head, "VH2_EXTRA") == 0 && fscanf(f, "%d %d %d %d %d %d %d", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]) == 7)
        {
            haveExtra = true;
            shipAt = v[0];
            announced = (unsigned)v[1];
            Space::musicOn = v[2] != 0;
            Space::sfxOn = v[3] != 0;
            scenesOn = v[4] != 0;
            Space::muted = v[5] != 0;
            Aria::greeted = v[6] != 0;
        }

        int o[8];

        if (fscanf(f, "%31s", head) == 1 && strcmp(head, "VH2_OPT") == 0 && fscanf(f, "%d %d %d %d %d %d", &o[0], &o[1], &o[2], &o[3], &o[4], &o[5]) == 6)
        {
            Space::musicVol = o[0] / 100.0f;
            Space::sfxVol = o[1] / 100.0f;
            Space::introOn = o[2] != 0;
            Aria::chatter = o[3] != 0;
            Space::panelAuto = o[4] != 0;
            Space::warnFx = o[5] != 0;
        }

        fclose(f);
    }

    void saveGame()
    {
        FILE* f = fopen(SAVE_FILE, "w");

        if (f == nullptr)
        {
            return;
        }

        fprintf(f, "VH2_SAVE");

        for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
        {
            fprintf(f, " %d", saved[i]);
        }

        fprintf(f, "\n");

        if (GalaxyMap::M != nullptr)
        {
            shipAt = devMode ? shipAt : GalaxyMap::M->shipAt;
            announced = devMode ? announced : GalaxyMap::M->announced;
            scenesOn = GalaxyMap::M->scenesOn;
        }

        fprintf(f, "VH2_EXTRA %d %u %d %d %d %d %d\n", shipAt, announced, Space::musicOn ? 1 : 0, Space::sfxOn ? 1 : 0, scenesOn ? 1 : 0, Space::muted ? 1 : 0, Aria::greeted ? 1 : 0);
        fprintf(f, "VH2_OPT %d %d %d %d %d %d\n", (int)(Space::musicVol * 100 + 0.5f), (int)(Space::sfxVol * 100 + 0.5f), Space::introOn ? 1 : 0, Aria::chatter ? 1 : 0, Space::panelAuto ? 1 : 0, Space::warnFx ? 1 : 0);
        fclose(f);
    }

    int totalStars()
    {
        int t = 0;

        for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
        {
            t += stars[i];
        }

        return t;
    }

    bool isUnlocked(int i)
    {
        return devMode || i == 0 || stars[i - 1] > 0;
    }

    void fillUnlocked(bool* unlocked)
    {
        for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
        {
            unlocked[i] = isUnlocked(i);
        }
    }

    void prepareMap()
    {
        bool unlocked[LevelManager::NUM_LEVELS];
        fillUnlocked(unlocked);
        bool fresh = GalaxyMap::M == nullptr;
        GalaxyMap::init(stars, unlocked, devMode);

        if (fresh)
        {
            GalaxyMap::onSave = saveGame;
            GalaxyMap::M->scenesOn = scenesOn;

            if (haveExtra)
            {
                GalaxyMap::M->announced = announced | GalaxyMap::openMask();
                GalaxyMap::M->annLoaded = true;
                GalaxyMap::M->shipAt = shipAt;
                GalaxyMap::init(stars, unlocked, devMode);
            }
        }
    }

    int keyHook(int k)
    {
        if (k == 'm' || k == 'M')
        {
            Space::muted = !Space::muted;
            saveGame();
            return KEY_NONE;
        }

        if (k == KEY_ARIA)
        {
            Aria::clicked();
            return KEY_NONE;
        }

        if (k >= KEY_PICK && k < KEY_GAL)
        {
            Space::play(Space::S_CLICK, 0.5f);
        }

        return k;
    }

    void showFrame(Session& s)
    {
        Renderer::levelFrame(s);
    }

    bool isLetter(int k)
    {
        return (k >= 'a' && k <= 'z') || (k >= 'A' && k <= 'Z');
    }

    void hint(Session& s)
    {
        const Step& st = current(s);

        if (st.ask == ASK_NONE)
        {
            Aria::say("No decision right now. Press S to see the next state.", Space::SAY_HINT, 1);
            return;
        }

        s.sc.hinted = true;
        Aria::hintN++;
        char b[260];

        if (Aria::hintN == 1)
        {
            const char* key = "";

            for (int i = 0; i < st.nPanel; i++)
            {
                if (st.pcol[i] == 'h')
                {
                    key = st.panel[i];
                    break;
                }
            }

            if (key[0] != '\0')
            {
                snprintf(b, sizeof b, "Look at the highlighted line of the STATE PANEL: %s", key);
            }
            else
            {
                snprintf(b, sizeof b, "Read the STATE PANEL top to bottom: the answer follows from what the algorithm keeps there.");
            }

            snprintf(s.feedback, 160, "%s", b);
            s.fbKind = FB_NONE;
            Aria::say(b, Space::SAY_HINT, 1);
            Aria::say("Hints cap this mission at 2 stars. Press ? again for the answer itself.", Space::SAY_TIP);
            return;
        }

        const Graph& g = s.L.g[st.graphIndex];
        int c = st.chosen;

        if (st.ask == ASK_VERTEX || st.ask == ASK_MOVE)
        {
            snprintf(b, sizeof b, "The algorithm's own choice is district %c (%s). Press %c.", g.v[c].label, g.v[c].name, g.v[c].label);
        }
        else if (st.ask == ASK_EDGE)
        {
            snprintf(b, sizeof b, "The algorithm's own choice is street #%d (%c-%c). Type %d, then Enter.", c, g.v[g.e[c].from].label, g.v[g.e[c].to].label, c);
        }
        else if (st.ask == ASK_YESNO)
        {
            snprintf(b, sizeof b, "The answer is %s. Press %c.", c ? "YES" : "NO", c ? 'Y' : 'N');
        }
        else
        {
            snprintf(b, sizeof b, "The answer is %d. Type it, then Enter.", c);
        }

        snprintf(s.feedback, 160, "%s", b);
        s.fbKind = FB_NONE;
        Aria::say(b, Space::SAY_HINT, 1);
    }

    void afterAnswer(Session& s, int ok)
    {
        if (ok)
        {
            Space::play(Space::S_PING, 0.6f);
        }
        else
        {
            Space::play(Space::S_DENIED, 0.8f);
        }

        Aria::feedback(s.feedback, ok != 0);
        Aria::heat(s.sc.heat, s.sc.cap);
    }

    int playLevel(int idx)
    {
        Session* s = new Session;
        open(*s, idx);
        char goal[420];
        Renderer::joinLines(&s->L.goal[0][0], 104, s->L.nGoal, goal, sizeof goal);
        Aria::devTools = devMode;
        Aria::levelStart(idx, goal);
        Renderer::panelStart(Space::panelAuto);

        if (Aria::dirty)
        {
            Aria::dirty = false;
            saveGame();
        }

        char typed[16];
        typed[0] = '\0';
        int result = -1;
        flyRequest = false;

        while (true)
        {
            if (s->finished || s->sc.failed)
            {
                bool valid = resultValid(*s) && !s->sc.failed;
                int earned = ScoreManager::stars(s->sc, valid);
                int best = earned > stars[idx] ? earned : stars[idx];
                bool canFly = idx % 2 == 1 && idx < LevelManager::NUM_LEVELS - 1 && (devMode || best > 0);
                Aria::levelEnd();
                Space::play(earned > 0 ? Space::S_CHIME : Space::S_BOOM, 0.9f);
                int k = Renderer::result(*s, earned, valid, canFly);

                while (k != KEY_ENTER && k != 'x' && k != 'X' && k != KEY_ESC && !(canFly && (k == 'f' || k == 'F')))
                {
                    k = Renderer::result(*s, earned, valid, canFly);
                }

                if (earned > result)
                {
                    result = earned;
                }

                if (k == 'x' || k == 'X')
                {
                    restart(*s);
                    Aria::levelStart(idx, goal);
                    typed[0] = '\0';
                    continue;
                }

                flyRequest = k == 'f' || k == 'F';
                break;
            }

            int k = Renderer::level(*s, typed);
            const Step& st = current(*s);

            if (k == 'q' || k == 'Q' || k == KEY_ESC)
            {
                break;
            }

            if (k == 'p' || k == 'P')
            {
                Renderer::panelToggle();
                continue;
            }

            if (k == 'x' || k == 'X')
            {
                restart(*s);
                Aria::resetHeat();
                typed[0] = '\0';
                continue;
            }

            if (k == 'r' || k == 'R')
            {
                typed[0] = '\0';
                runToEnd(*s, showFrame);
                continue;
            }

            if (devMode && k == '?')
            {
                hint(*s);
                continue;
            }

            if (devMode && (k == 't' || k == 'T'))
            {
                Aria::toggle();
                continue;
            }

            if (st.ask == ASK_NONE)
            {
                if (k == 's' || k == 'S' || k == ' ' || k == KEY_ENTER)
                {
                    stepForward(*s);
                    Aria::hintN = 0;
                }

                continue;
            }

            int before = s->pos;
            int ok = -1;

            if (k == 's' || k == 'S' || k == ' ')
            {
                snprintf(s->feedback, 160, "Answer the decision first (or press R to let the algorithm run).");
                s->fbKind = FB_NONE;
                continue;
            }

            if (st.ask == ASK_VERTEX || st.ask == ASK_MOVE)
            {
                if (isLetter(k))
                {
                    int v = (k >= 'a') ? k - 'a' : k - 'A';

                    if (v < s->L.g[st.graphIndex].nV)
                    {
                        ok = answer(*s, v);
                    }
                }
            }
            else if (k >= KEY_EDGE && k < KEY_EDGE + GraphModel::MAXE)
            {
                if (st.ask == ASK_EDGE)
                {
                    ok = answer(*s, k - KEY_EDGE);
                    typed[0] = '\0';
                }
            }
            else if (st.ask == ASK_YESNO)
            {
                if (k == 'y' || k == 'Y')
                {
                    ok = answer(*s, 1);
                }
                else if (k == 'n' || k == 'N')
                {
                    ok = answer(*s, 0);
                }
            }
            else
            {
                int len = (int)strlen(typed);

                if (k >= '0' && k <= '9' && len < 6)
                {
                    typed[len] = (char)k;
                    typed[len + 1] = '\0';
                }
                else if (k == '-' && len == 0)
                {
                    strcpy(typed, "-");
                }
                else if (k == KEY_BACK && len > 0)
                {
                    typed[len - 1] = '\0';
                }
                else if (k == KEY_ENTER && len > 0 && strcmp(typed, "-") != 0)
                {
                    ok = answer(*s, atoi(typed));
                    typed[0] = '\0';
                }
            }

            if (ok >= 0)
            {
                afterAnswer(*s, ok);

                if (s->pos != before)
                {
                    Aria::hintN = 0;
                }
            }
        }

        Aria::levelEnd();
        close(*s);
        delete s;
        return result;
    }

    bool briefing(int idx)
    {
        LevelManager::Level* L = new LevelManager::Level;
        LevelManager::loadLevel(idx, *L);
        int refCost = 0;

        if (L->route)
        {
            PathResult pr;
            dijkstra(L->g[0], L->src, pr, nullptr, false);
            refCost = pr.dist[L->dst];
        }

        while (true)
        {
            int k = Renderer::briefing(*L, refCost);

            if (k == KEY_ENTER || k == ' ')
            {
                delete L;
                return true;
            }

            if (k == KEY_ESC || k == 'q' || k == 'Q')
            {
                delete L;
                return false;
            }
        }
    }

    void leaveDev()
    {
        devMode = false;
        Aria::devTools = false;
        Aria::assist = true;

        for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
        {
            stars[i] = saved[i];
        }
    }

    void devScreen()
    {
        if (!devMode)
        {
            if (!Screens::password(DEV_PASSWORD))
            {
                return;
            }

            devMode = true;
            Aria::devTools = true;
            Screens::unlockFx();
        }

        while (true)
        {
            int k = Screens::dev();
            bool unlocked[LevelManager::NUM_LEVELS];
            fillUnlocked(unlocked);

            if (k == KEY_ESC || k == 'q' || k == 'Q')
            {
                return;
            }

            if (k == 't' || k == 'T')
            {
                Aria::assist = !Aria::assist;
            }
            else if (k == 'u' || k == 'U')
            {
                Screens::unlockFx();
            }
            else if (k == 'l' || k == 'L')
            {
                leaveDev();
                return;
            }
            else if (k >= '1' && k <= '4')
            {
                const int kinds[4] = {GalaxyMap::SC_ENTER, GalaxyMap::SC_TRAVEL, GalaxyMap::SC_DENIED, GalaxyMap::SC_RECHARGE};
                prepareMap();
                bool keep = GalaxyMap::M->scenesOn;
                GalaxyMap::M->scenesOn = true;
                GalaxyMap::preview(kinds[k - '1'], stars, unlocked, devMode);
                GalaxyMap::M->scenesOn = keep;
            }
            else if (k >= KEY_PICK && k < KEY_PICK + Space::S_COUNT)
            {
                Screens::soundTest(k - KEY_PICK);
            }
        }
    }

    float stepVol(float v)
    {
        int p = (int)(v * 100 + 0.5f);
        p = p >= 100 ? 0 : (p / 25) * 25 + 25;
        return p / 100.0f;
    }

    void settings()
    {
        Screens::W.armedReset = 0;

        while (true)
        {
            prepareMap();
            int k = Screens::settings(GalaxyMap::M->scenesOn, devMode);

            if (k == KEY_ESC || k == 'q' || k == 'Q')
            {
                return;
            }

            if (k != '0')
            {
                Screens::W.armedReset = 0;
            }

            if (k == '1')
            {
                Space::musicOn = !Space::musicOn;
            }
            else if (k == '2')
            {
                Space::musicVol = stepVol(Space::musicVol);
            }
            else if (k == '3')
            {
                Space::sfxOn = !Space::sfxOn;
            }
            else if (k == '4')
            {
                Space::sfxVol = stepVol(Space::sfxVol);
                Space::play(Space::S_PING, 0.8f);
            }
            else if (k == '5')
            {
                GalaxyMap::M->scenesOn = !GalaxyMap::M->scenesOn;
            }
            else if (k == '6')
            {
                Space::introOn = !Space::introOn;
            }
            else if (k == '7')
            {
                Aria::chatter = !Aria::chatter;
            }
            else if (k == '8')
            {
                Space::panelAuto = !Space::panelAuto;
            }
            else if (k == '9')
            {
                Space::warnFx = !Space::warnFx;
            }
            else if (k == '0' && !Screens::W.armedReset)
            {
                Screens::W.armedReset = 1;
                continue;
            }
            else if (k == '0')
            {
                Screens::W.armedReset = 0;

                for (int i = 0; i < LevelManager::NUM_LEVELS; i++)
                {
                    saved[i] = 0;

                    if (!devMode)
                    {
                        stars[i] = 0;
                    }
                }

                GalaxyMap::M->shipAt = 0;
                GalaxyMap::M->announced = 1;
                GalaxyMap::M->mode = GalaxyMap::MODE_MAP;
                GalaxyMap::M->sel = 0;
                shipAt = 0;
                announced = 1;
                Aria::greeted = false;
                Space::play(Space::S_BOOM, 0.7f);
            }

            saveGame();
        }
    }

    void campaign()
    {
        while (true)
        {
            prepareMap();
            bool unlocked[LevelManager::NUM_LEVELS];
            fillUnlocked(unlocked);
            int mission = -1;
            int go = GalaxyMap::run(stars, unlocked, devMode, mission);

            if (go == GalaxyMap::GO_MENU)
            {
                return;
            }

            if (go == GalaxyMap::GO_DEV)
            {
                devScreen();
                continue;
            }

            if (mission < 0 || !unlocked[mission] || !briefing(mission))
            {
                continue;
            }

            int got = playLevel(mission);

            if (got > stars[mission])
            {
                stars[mission] = got;

                if (!devMode)
                {
                    saved[mission] = got;
                    saveGame();
                }
            }

            if (flyRequest)
            {
                flyRequest = false;
                fillUnlocked(unlocked);
                GalaxyMap::flyNext(mission / 2, stars, unlocked, devMode);
            }
        }
    }

    void help()
    {
        int page = 0;

        while (true)
        {
            int k = Renderer::help(page);

            if (k == KEY_ESC || k == 'q' || k == 'Q')
            {
                return;
            }

            if (k == KEY_RIGHT || k == 'd' || k == 'D' || k == 'n' || k == 'N')
            {
                page = page < 3 ? page + 1 : page;
            }
            else if (k == KEY_LEFT || k == 'a' || k == 'A')
            {
                page = page > 0 ? page - 1 : page;
            }
            else if (k >= '1' && k <= '4')
            {
                page = k - '1';
            }
            else if (k == KEY_ENTER || k == ' ')
            {
                if (page < 3)
                {
                    page++;
                }
                else
                {
                    return;
                }
            }
        }
    }

    void mainMenu()
    {
        int sel = 0;

        while (true)
        {
            int k = Renderer::menu(sel, totalStars(), devMode);

            if (k >= KEY_PICK && k < KEY_PICK + 5)
            {
                sel = k - KEY_PICK;
                k = KEY_ENTER;
            }

            if (k == KEY_UP || k == 'w' || k == 'W')
            {
                sel = (sel + 4) % 5;
            }
            else if (k == KEY_DOWN || k == 's' || k == 'S')
            {
                sel = (sel + 1) % 5;
            }
            else if (k >= '1' && k <= '5')
            {
                sel = k - '1';
                k = KEY_ENTER;
            }

            if (k == KEY_ENTER || k == ' ')
            {
                if (sel == 0)
                {
                    campaign();
                }
                else if (sel == 1)
                {
                    help();
                }
                else if (sel == 2)
                {
                    settings();
                }
                else if (sel == 3)
                {
                    devScreen();
                }
                else
                {
                    return;
                }
            }
            else if (k == KEY_ESC)
            {
                return;
            }
        }
    }
}

int main()
{
    Gfx::init();
    Gfx::keyHook = Game::keyHook;
    Game::loadSave();

    if (Space::introOn)
    {
        Intro::play();
    }

    Game::mainMenu();
    Game::saveGame();
    Gfx::shutdown();
    cout << "Thanks for playing Vault Heist: The Escape Network." << endl;
    return 0;
}
