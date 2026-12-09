#include "mission.h"



double legDeltaVKmS(const Leg& leg)
{
    switch (leg.type)
    {
        case LegType::transfer: return hohmann(leg.form, leg.to).totalKmS;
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