#pragma once

#include <cstdio>
#include "StepAlgorithms.h"
#include "LevelManager.h"
#include "ScoreManager.h"

namespace StepController
{
    using namespace GraphAlgorithms;

    const int FB_NONE = 0;
    const int FB_GOOD = 1;
    const int FB_BAD = 2;

    struct Session
    {
        LevelManager::Level L;
        LevelManager::Outcome out;
        Trace tr;
        ScoreManager::Score sc;
        int pos;
        bool finished;
        char feedback[160];
        int fbKind;
        int lastWrong;
        int wrongCount;
    };

    void restart(Session& s)
    {
        s.tr.nForced = 0;
        LevelManager::buildTrace(s.L, s.tr, s.out);
        s.pos = 0;
        s.finished = false;
        s.feedback[0] = '\0';
        s.fbKind = FB_NONE;
        s.lastWrong = -1;
        s.wrongCount = 0;
        ScoreManager::start(s.sc, s.L.route, s.out.refCost, s.L.fixedCap);
    }

    void open(Session& s, int levelIndex)
    {
        LevelManager::loadLevel(levelIndex, s.L);
        traceInit(s.tr);
        restart(s);
    }

    void close(Session& s)
    {
        traceFree(s.tr);
    }

    const Step& current(const Session& s)
    {
        return s.tr.steps[s.pos];
    }

    bool atDecision(const Session& s)
    {
        return s.tr.steps[s.pos].ask != ASK_NONE;
    }

    bool stepForward(Session& s)
    {
        if (atDecision(s))
        {
            return false;
        }

        if (s.pos + 1 < s.tr.n)
        {
            s.pos++;
            s.feedback[0] = '\0';
            s.fbKind = FB_NONE;
        }
        else
        {
            s.finished = true;
        }

        return true;
    }

    int answer(Session& s, int value)
    {
        const Step& st = s.tr.steps[s.pos];
        int idx = -1;

        for (int i = 0; i < st.nCand; i++)
        {
            if (st.cand[i] == value)
            {
                idx = i;
            }
        }

        if (idx < 0)
        {
            ScoreManager::addMistake(s.sc, s.L.penalty);
            snprintf(s.feedback, 160, "[x] Not correct: +%d heat. Read the state panel and try again (or press R to Run).", s.L.penalty);
            s.fbKind = FB_BAD;
            s.lastWrong = value;
            s.wrongCount++;
            return 0;
        }

        if (st.ask == ASK_MOVE)
        {
            ScoreManager::addTravel(s.sc, st.cost[idx]);
        }

        if (value != st.chosen)
        {
            int k = 0;

            for (int i = 0; i < s.pos; i++)
            {
                if (s.tr.steps[i].ask != ASK_NONE && k < MAXFORCED - 1)
                {
                    s.tr.forced[k] = s.tr.steps[i].chosen;
                    k++;
                }
            }

            s.tr.forced[k] = value;
            s.tr.nForced = k + 1;
            LevelManager::buildTrace(s.L, s.tr, s.out);
        }

        s.pos++;

        if (s.pos >= s.tr.n)
        {
            s.pos = s.tr.n - 1;
        }

        if (st.ask == ASK_MOVE)
        {
            snprintf(s.feedback, 160, "[+] Moved. That street cost %d heat.", s.tr.steps[s.pos - 1].cost[idx]);
        }
        else
        {
            snprintf(s.feedback, 160, "[+] Correct!");
        }

        s.fbKind = FB_GOOD;
        return 1;
    }

    void runToEnd(Session& s, void (*show)(Session&))
    {
        s.sc.assisted = true;

        while (!s.finished && !s.sc.failed)
        {
            if (atDecision(s))
            {
                answer(s, s.tr.steps[s.pos].chosen);
            }
            else if (s.pos + 1 < s.tr.n)
            {
                s.pos++;
            }
            else
            {
                break;
            }

            if (show != nullptr)
            {
                show(s);
            }
        }

        snprintf(s.feedback, 160, "Run finished the algorithm for you (assisted: at most 1 star). Press S for the result.");
        s.fbKind = FB_NONE;
    }

    bool resultValid(const Session& s)
    {
        return Validator::allPass(s.out.checks) && !s.tr.overflow;
    }
}
