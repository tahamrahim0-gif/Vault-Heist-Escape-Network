#pragma once

namespace ScoreManager
{
    struct Score
    {
        int heat;
        int cap;
        int mistakes;
        int pathCost;
        int refCost;
        bool route;
        bool assisted;
        bool failed;
        bool hinted;
    };

    int routeCapacity(int refCost)
    {
        return (3 * refCost + 1) / 2 + 2;
    }

    void start(Score& s, bool route, int refCost, int fixedCap)
    {
        s.heat = 0;
        s.mistakes = 0;
        s.pathCost = 0;
        s.refCost = refCost;
        s.route = route;
        s.assisted = false;
        s.failed = false;
        s.hinted = false;

        if (route)
        {
            s.cap = routeCapacity(refCost);
        }
        else
        {
            s.cap = fixedCap;
        }
    }

    void checkBudget(Score& s)
    {
        if (s.heat >= s.cap)
        {
            s.failed = true;
        }
    }

    void addMistake(Score& s, int penalty)
    {
        s.mistakes++;
        s.heat += penalty;
        checkBudget(s);
    }

    void addTravel(Score& s, int cost)
    {
        s.pathCost += cost;

        if (cost > 0)
        {
            s.heat += cost;
        }

        checkBudget(s);
    }

    int stars(const Score& s, bool valid)
    {
        if (!valid || s.failed)
        {
            return 0;
        }

        if (s.assisted)
        {
            return 1;
        }

        if (s.hinted)
        {
            int full = stars(Score{s.heat, s.cap, s.mistakes, s.pathCost, s.refCost, s.route, false, false, false}, true);
            return full < 2 ? full : 2;
        }

        if (s.route)
        {
            if (s.pathCost == s.refCost && s.mistakes == 0)
            {
                return 3;
            }

            if (s.pathCost * 4 <= s.refCost * 5 && s.mistakes <= 1)
            {
                return 2;
            }

            return 1;
        }

        if (s.mistakes == 0)
        {
            return 3;
        }

        if (s.mistakes == 1)
        {
            return 2;
        }

        return 1;
    }

    const char* rankName(int totalStars)
    {
        if (totalStars >= 28)
        {
            return "Legend of the Escape Network";
        }

        if (totalStars >= 21)
        {
            return "Master Thief";
        }

        if (totalStars >= 14)
        {
            return "Vault Cracker";
        }

        if (totalStars >= 8)
        {
            return "Cat Burglar";
        }

        if (totalStars >= 3)
        {
            return "Lock Tinkerer";
        }

        return "Pickpocket";
    }
}
