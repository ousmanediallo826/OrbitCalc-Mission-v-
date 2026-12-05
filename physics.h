
#ifndef PHYSICS_H
#define PHYSICS_H
#include "body.h"

struct Orbit
{
    double altitudeKm{};
    Body body{Body::earth};

};

struct TransferResult
{
    double dv1KmS{};
    double dv2KmS{};
    double totalKmS{};
    double timeS{};
};

struct Stage
{
    double ispS{};
    double fullMassKg = fullMassKg / dryMassKg;
    double dryMassKg{};
};


double radiusKm(const Orbit& o);
double circularSpeedKmS(const Orbit& c);
double periodS(const Orbit& p);
double escapeSpeedKmS(const Orbit& e);
TransferResult hohmann(const Orbit& from, const Orbit& to);
double stageDeltaVKmS(const Stage& s);


#endif
