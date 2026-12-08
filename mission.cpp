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