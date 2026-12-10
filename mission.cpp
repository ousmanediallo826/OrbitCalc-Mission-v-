#include "mission.h"



double legDeltaVKmS(const Leg& leg)
{
    switch (leg.type)
    {
        case LegType::transfer: return hohmann(leg.from, leg.to).totalKmS;
        case LegType::fixed: return leg.fixedDvKmS;
    }
    return 0.0;
}

double totalDeltaVKmS(const Leg* first)
{
    double total{ 0.0 };
    const Leg* current{ first };

    while(current != nullptr)
    {
        total += legDeltaVKmS(*current);
        current = current->next;
    }
    return total;
}

int countLegs(const Leg* first)
{
    int count{ 0 };

    for(const Leg* c{ first }; c != nullptr; c = c->next)
    {
        ++count;

    }
    return count;
}

const Leg* mostExpensiveLeg(const Leg* first)
{
    const Leg* best{ nullptr };
    const Leg* current{ first };

    while(current != nullptr) 
    {
        if (best == nullptr || legDeltaVKmS(*current) > legDeltaVKmS(*best))
        {
            best = current;
        }
        current = current->next;
    }

    return best;

}

Verdict evaluate(double requiredKmS, double availableKmS)
{
    if(availableKmS < requiredKmS)
    {
        return Verdict::notFeasible;
    }
    if (availableKmS - requiredKmS < requiredKmS * marginalFraction)
    {
        return Verdict::marginal;
    }

    return Verdict::feasible;
}

std::string_view toString(Verdict v)
{
    switch (v)
    {
        case Verdict::feasible: return "FEASIBLE";
        case Verdict::marginal: return "MARGINAL";
        case Verdict::notFeasible: return "NOT FEASIBLE";
    }
    return "???";
}
std::string_view toString(LegType leg)
{
    switch (leg)
    {
        case LegType::transfer: return "TRANSFER";
        case LegType::fixed: return "FIXED";
    }
    return "???";
}
std::string_view toString(Body b)
{
    return getBodyData(b).name;
}