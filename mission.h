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
    Orbit from{};
    Orbit to{};
    double fixedDvKmS{};
    LegType type{ LegType::transfer };

};

double legDeltaVKmS(const Leg& leg);

double totalDeltaVKmS(const Leg* first);
int countLegs(const Leg* first);
const Leg* mostExpensiveLeg(const Leg* first);
constexpr double marginalFraction{ 0.05 };   // under 5% spare = marginal

Verdict evaluate(double requiredKmS, double availableKmS);
std::string_view toString(Verdict v);
std::string_view toString(LegType t);
std::string_view toString(Body b);



#endif
