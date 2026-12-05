#ifndef UNITS_H
#define UNITS_H

constexpr double PI{ 3.14159265358979323846 };
constexpr double gO{ 9.80665 }; // m/s^2, standard gravity


// Part C: First template, square
template <typename T>
constexpr T square(T x)
{
    return x * x;
}

// Part D: cube
template <typename T>
constexpr T cube(T x)
{
    return x * x * x;
}

// Part E: clampValue
template <typename T>
constexpr T clampValue(T value, T low, T high)
{
    if(value <= low) return low;
    if (value >= high) return high;
    return value;
};

// Part F: Conversions
constexpr double kmToM(double km)
{
    return km * 1000.0;
};

constexpr double secondsToMinutes(double s)
{
    return s / 60.0;
};

constexpr double secondsToHours(double s)
{
    return s / 3600.0;
};

// Part G: Compile-time tests

static_assert(square(3) == 9);
static_assert(cube(2.0) == 8.0);
static_assert(clampValue(150, 0, 100) == 100);
static_assert(kmToM(1.5) == 1500.0);
static_assert(secondsToHours(7200.0) == 2.0);

#endif
