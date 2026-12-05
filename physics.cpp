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

    return 2.0 * PI * std::sqrt( cube(radiusKm(p)) / body.mu );
}

double escapeSpeedKmS(const Orbit& e)
{
    const BodyData body {
        getBodyData(e.body)};
    return  std::sqrt(2.0 * body.mu / radiusKm(e));
}