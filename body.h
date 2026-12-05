
#ifndef BODY_H
#define BODY_H
#include <string_view>
enum class Body
{
    earth,
    moon,
    mars,
};

struct BodyData
{
    std::string_view name{};
    double mu{};
    double radiusKm{};

};

constexpr BodyData getBodyData(Body b)
{
    switch (b)
    {
        case Body::earth: return BodyData{"Earth", 398600.4418, 6378.137};
        case Body::moon: return BodyData{"Moon", 4902.800, 1737.4};
        case Body::mars: return BodyData{"Mars", 42828.37, 3389.5};
    }

    return BodyData{"???", 1.0, 1.0};
}

static_assert(getBodyData(Body::earth).radiusKm > getBodyData(Body::mars).radiusKm);
static_assert(getBodyData(Body::earth).radiusKm > getBodyData(Body::moon).radiusKm);


#endif
