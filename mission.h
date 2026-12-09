#ifndef MISSION_H
#define MISSION_H
#include "physics.h"
#include <string>
#include <string_view>
// everything for this file goes here, between the lines

enum class LegType{ transfer, fixed };
enum class Verdict{ feasible, marginal, notFeasible };

struct Leg 
{
    std::string name{};
    Leg* next{ nullptr };
    Orbit form{};
    Orbit to{};
    double fixedDvKmS{};
    LegType type{ LegType::transfer };

};

double legDeltaVKmS(const Leg& leg);

double totalDeltaVKmS(const Leg* first);
int countLegs(const Leg* first);
const Leg* mostExpensiveLeg(const Leg* first);

#endif
