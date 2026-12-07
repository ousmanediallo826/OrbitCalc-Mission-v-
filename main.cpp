#include <iostream>
#include "units.h"
#include "physics.h"
#include <iomanip>
#include <string_view>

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
	std::cout << "\n\n"
			  << std::left << std::setw(22) << label
			  << std::right << std::fixed << std::setprecision(3) <<  text  << '\n';
}

void printLine(std::string_view label, int value)
{
	std::cout << "\n\n"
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

	orbitReport(Orbit{100.0, Body::moon});
	printLine("verdict", "FEASIBLE");
	return 0;
}
