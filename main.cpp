#include <iostream>
#include "units.h"
#include "physics.h"
#include <iomanip>
#include <string_view>
#include "mission.h"

// Three overloads
void printLine(std::string_view label, double value, std::string_view unit)
{
	std::cout << "  " 
			  << std::left << std::setw(22) << label
			  << std::right << std::fixed << std::setprecision(3) << value  << ' ' 
			  << unit  << '\n';
}

void printLine(std::string_view label, std::string_view text)
{
	std::cout << " "
			  << std::left << std::setw(22) << label
			  << std::right << std::fixed << std::setprecision(3) <<  text  << '\n';
}

void printLine(std::string_view label, int value)
{
	std::cout << "  "
			  << std::left << std::setw(22)  << label
			  << std::right << std::fixed << std::setprecision(3) << value  << '\n';
}

// An orbit report
void orbitReport(const Orbit& o)
{
	std::cout << "Orbit report: " << o.altitudeKm << " km";

	printLine("circular speed", circularSpeedKmS(o), "km/s");
	printLine("period", periodS(o), "min");
	printLine("escape speed", escapeSpeedKmS(o), "km/s");
	std::cout << '\n';



}

int main()
{
	// orbitReport(Orbit{420.0});

	Leg raise{ "LEO 300 km to GEO", nullptr, Orbit{300.0}, Orbit{35786.0} };

	Leg trim{ "station-keeping reserve", nullptr, {}, {}, 0.050, LegType::fixed };

	raise.next = &trim;

	// orbitReport(Orbit{100.0, Body::moon});
	// printLine("verdict", "FEASIBLE");

	printLine("leg 1", raise.name);
	printLine("leg 2", raise.next->name);


	printLine("raise cost", legDeltaVKmS(raise), "km/s");
	printLine("trim cost", legDeltaVKmS(trim), "km/s");



	printLine("empty total", totalDeltaVKmS(nullptr), "km/s");
	printLine("empty count", countLegs(nullptr));

	const Leg* none{ mostExpensiveLeg(nullptr) };
	if(none == nullptr){
		printLine("empty worst", "none");
	}

	printLine("mission total", totalDeltaVKmS(&raise), "km/s");
	printLine("mission legs", countLegs(&raise));

	const Leg* worst{ mostExpensiveLeg(&raise) };
	if(worst != nullptr)
	{
		printLine("most expensive", worst->name);
	}


	Stage upper{ 450.0, 20000.0, 8000.0 };
	const double required{ totalDeltaVKmS(&raise) };
	const double available{ stageDeltaVKmS(upper) };
	printLine("verdict", toString(evaluate(required, available)));
	printLine("leg 1 type", toString(raise.type));
	printLine("body", toString(raise.from.body));
	return 0;
}
