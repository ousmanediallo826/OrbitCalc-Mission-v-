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



	//"LEO 300 -> GEO"
	std::cout << "LEO 300 -> GEO" << '\n';

	TransferResult geo{ hohmann(Orbit{300.0}, Orbit{35786.0}) };
	

	std::cout << "  burn 1: " << geo.dv1KmS << " km/s" << '\n';
	std::cout << "  burn 2: " << geo.dv2KmS << " km/s" << '\n';

	std::cout << "  total:  " << geo.totalKmS << " km/s" << '\n';
	std::cout << "  time:   " << secondsToHours(geo.timeS) <<  " h" << '\n';


	// Earth 400 → 1000 km
	std::cout << "Earth 400 -> 1000 total: " << '\n';
	TransferResult small{ hohmann(Orbit{400.0}, Orbit{1000.0}) };

	std::cout << "  burn 1: " << small.dv1KmS << " km/s" << '\n';
    std::cout << "  burn 2: " << small.dv2KmS << " km/s" << '\n';
	std::cout << "   total:  " << small.totalKmS << " km/s" << '\n';
	std::cout << "  time:   " << secondsToHours(small.timeS) <<  " h" << '\n';

	// Test 3: Moon 100 → 500 km
	TransferResult lunar{ hohmann(Orbit{100.0, Body::moon}, Orbit{500.0, Body::moon}) };

	std::cout << "Moon 100 -> 500 total: " << '\n';

	std::cout << "  burn 1: " << lunar.dv1KmS << " km/s" << '\n';
	std::cout << "  burn 2: " << lunar.dv2KmS << " km/s" << '\n';
	std::cout << "    total:  " << lunar.totalKmS << " km/s" << '\n';
	std::cout << "  time:   " << secondsToHours(lunar.timeS) <<  " h" << '\n';


	// Bonus test: reverse direction
	std::cout << "Bonus test: reverse direction" << '\n';


	TransferResult down{ hohmann(Orbit{35786.0}, Orbit{300.0}) };
	std::cout << "  burn 1: " << down.dv1KmS << " km/s" << '\n';
    std::cout << "  burn 2: " << down.dv2KmS << " km/s" << '\n';
	std::cout << "    total:  " << down.totalKmS << " km/s" << '\n';         
    std::cout << "  time:   " << secondsToHours(down.timeS) <<  " h" << '\n';



	Stage upper{ 450.0, 20000.0, 8000.0 };
	std::cout << "stage dv: " << stageDeltaVKmS(upper) << " km/s" << '\n';

	Stage broken{ 450.0, 8000.0, 20000.0 };
	std::cout << "stage dv: " << stageDeltaVKmS(broken) << " km/s" << '\n';

	Stage smal{ 300.0, 1000.0, 500.0 };
	std::cout << "stage dv: " << stageDeltaVKmS(smal) << " km/s" << '\n';


	std::cout << " The verdict: " << '\n';
	std::cout << stageDeltaVKmS(upper) - geo.totalKmS << '\n';


	return 0;
}
