#include "mission.h"
#include "units.h"
#include <cmath>
#include <iostream>
#include <string_view>

int failures{ 0 };

bool near(double a, double b, double tol)
{
    return std::abs(a - b) < tol;
}

void check(std::string_view name, bool ok)
{
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << '\n';
    if (!ok) { ++failures; }
}

int main()
{
    constexpr double speedTol{ 0.001 };   // km/s
    constexpr double minTol{ 0.01 };      // minutes
    constexpr double hourTol{ 0.01 };     // hours

    // Orbits
    const Orbit leo{ 400.0 };
    check("1  LEO 400 speed", near(circularSpeedKmS(leo), 7.669, speedTol));
    check("1  LEO 400 period", near(secondsToMinutes(periodS(leo)), 92.56, minTol));
    const Orbit iss{ 420.0 };
    check("2  ISS speed", near(circularSpeedKmS(iss), 7.657, speedTol));
    check("2  ISS period", near(secondsToMinutes(periodS(iss)), 92.97, minTol));
    check("2  ISS escape", near(escapeSpeedKmS(iss), 10.829, speedTol));
    const Orbit geo{ 35786.0 };
    check("3  GEO speed", near(circularSpeedKmS(geo), 3.075, speedTol));
    check("3  GEO period", near(secondsToHours(periodS(geo)), 23.93, hourTol));

    // Escape from the surface
    check("4  Earth escape", near(escapeSpeedKmS(Orbit{ 0.0 }), 11.180, speedTol));
    check("5  Moon escape", near(escapeSpeedKmS(Orbit{ 0.0, Body::moon }), 2.376, speedTol));
    check("6  Mars escape", near(escapeSpeedKmS(Orbit{ 0.0, Body::mars }), 5.027, speedTol));

    // Other bodies
    const Orbit moon{ 100.0, Body::moon };
    check("7  Moon 100 speed", near(circularSpeedKmS(moon), 1.634, speedTol));
    check("7  Moon 100 period", near(secondsToMinutes(periodS(moon)), 117.79, minTol));
    const Orbit mars{ 400.0, Body::mars };
    check("8  Mars 400 speed", near(circularSpeedKmS(mars), 3.362, speedTol));
    check("8  Mars 400 period", near(secondsToMinutes(periodS(mars)), 118.04, minTol));

    // Hohmann
    const TransferResult up{ hohmann(Orbit{ 300.0 }, geo) };
    check("9  LEO->GEO burn 1", near(up.dv1KmS, 2.426, speedTol));
    check("9  LEO->GEO burn 2", near(up.dv2KmS, 1.467, speedTol));
    check("9  LEO->GEO total", near(up.totalKmS, 3.893, speedTol));
    check("9  LEO->GEO time", near(secondsToHours(up.timeS), 5.275, hourTol));
    const TransferResult down{ hohmann(geo, Orbit{ 300.0 }) };
    check("10 GEO->LEO total", near(down.totalKmS, 3.893, speedTol));
    check("10 GEO->LEO burns positive", down.dv1KmS > 0.0 && down.dv2KmS > 0.0);
    const TransferResult small{ hohmann(leo, Orbit{ 1000.0 }) };
    check("11 400->1000 total", near(small.totalKmS, 0.318, speedTol));
    check("11 400->1000 time", near(secondsToHours(small.timeS), 0.82, hourTol));
    check("11b same orbit costs 0", near(hohmann(leo, leo).totalKmS, 0.0, speedTol));

    // Rocket equation
    check("12 stage dv", near(stageDeltaVKmS(Stage{ 450.0, 20000.0, 8000.0 }), 4.044, speedTol));
    check("13 swapped masses -> 0", near(stageDeltaVKmS(Stage{ 450.0, 8000.0, 20000.0 }), 0.0, speedTol));

    // Verdicts: one test per branch
    check("14 feasible", evaluate(3.0, 4.0) == Verdict::feasible);
    check("14 marginal", evaluate(3.0, 3.1) == Verdict::marginal);
    check("14 not feasible", evaluate(4.0, 3.0) == Verdict::notFeasible);

    // Empty mission
    check("15 empty total", near(totalDeltaVKmS(nullptr), 0.0, speedTol));
    check("15 empty count", countLegs(nullptr) == 0);
    check("15 empty worst", mostExpensiveLeg(nullptr) == nullptr);

    // Full mission
    Leg raise{ "LEO 300 km to GEO", nullptr, Orbit{ 300.0 }, geo };
    Leg trim{ "station-keeping reserve", nullptr, {}, {}, 0.050, LegType::fixed };
    raise.next = &trim;
    const double required{ totalDeltaVKmS(&raise) };
    const double available{ stageDeltaVKmS(Stage{ 450.0, 20000.0, 8000.0 }) };
    check("16 mission total", near(required, 3.943, speedTol));
    check("16 mission legs", countLegs(&raise) == 2);
    check("16 mission margin", near(available - required, 0.101, speedTol));
    check("16 mission verdict", evaluate(required, available) == Verdict::marginal);
    check("16 worst leg", mostExpensiveLeg(&raise) == &raise);

    std::cout << '\n' << (failures == 0 ? "ALL PASSED" : "FAILURES: ") ;
    if (failures != 0) { std::cout << failures; }
    std::cout << '\n';
    return failures == 0 ? 0 : 1;
}