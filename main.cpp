#include <iostream>
#include "units.h"
#include "physics.h"
#include <iomanip>


int main()
{
	std::cout << "OrbitCalc v0.1" << '\n';
	Orbit iss{420.0};
	std::cout << std::fixed << std::setprecision(3);
	std::cout << "speed:  " << circularSpeedKmS(iss) << " km/s" << '\n';
	std::cout << "period: " << secondsToMinutes(periodS(iss)) << " min" << '\n';
	std::cout << "escape: " << escapeSpeedKmS(iss) << " km/s" << '\n';
	return 0;
}
