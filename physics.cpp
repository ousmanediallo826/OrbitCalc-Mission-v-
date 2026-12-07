#include <cassert>
#include "physics.h"
#include "units.h"
#include <cmath>


double radiusKm(const Orbit& o)
{
    double r{};
    r = getBodyData(o.body).radiusKm + o.altitudeKm;
    return r;
}

double circularSpeedKmS(const Orbit& c)
{
    const BodyData body{ getBodyData(c.body) };
    return std::sqrt(body.mu / radiusKm(c));
}


double periodS(const Orbit& p)
{
    const BodyData body {
        getBodyData(p.body)};

    return 2.0 * pi * std::sqrt( cube(radiusKm(p)) / body.mu ) / 60;
}

double escapeSpeedKmS(const Orbit& e)
{
    const BodyData body {
        getBodyData(e.body)};
    return  std::sqrt(2.0 * body.mu / radiusKm(e));
}



// Step 6: hohmann()Formula


TransferResult hohmann(const Orbit& from, const Orbit& to)
{
    assert(from.body == to.body && "hohmann: both orbits must be around the same body");

    const double mu{getBodyData(from.body).mu};
    const double r1{radiusKm(from)};
    const double r2{radiusKm(to)};
    const double sum{r1 + r2};
    TransferResult t{};
    t.dv1KmS = std::abs( std::sqrt(mu / r1) * ( std::sqrt(2.0 * r2 / sum) - 1.0 ) );
    t.dv2KmS = std::abs( std::sqrt(mu / r2) * (1.0 - std::sqrt(2.0 * r1 / sum)));
    t.totalKmS = t.dv1KmS + t.dv2KmS;
    double a  = sum / 2.0;
    t.timeS = pi * std::sqrt(cube(a) / mu);
    return t;
}

// tep 7: the rocket equation

double stageDeltaVKmS(const Stage& s)
{
    if(s.dryMassKg <= 0.0 || s.fullMassKg <= s.dryMassKg || s.ispS <= 0.0)
    {
        return 0.0;
    }

    const double massRatio{ s.fullMassKg / s.dryMassKg };

    return s.ispS * gO * std::log(massRatio) / 1000.0;
}

