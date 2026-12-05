#include <iostream>
#include "units.h"
#include "physics.h"


int main()
{
	std::cout << "OrbitCalc v0.1" << '\n';
	Orbit iss{420.0};
	Orbit lunar{100.0, Body::moon};
	std::cout << iss.altitudeKm << '\n';
	std::cout << lunar.altitudeKm << '\n';
	return 0;
}
