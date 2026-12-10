#include "mission.h"
#include "physics.h"
#include "units.h"

#include <array>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>

// ---------- Step 8: printing ----------
void printLine(std::string_view label, double value, std::string_view unit)
{
    std::cout << "  " << std::left << std::setw(22) << label
              << std::right << std::fixed << std::setprecision(3) << value << ' ' << unit << '\n';
}
void printLine(std::string_view label, std::string_view text)
{
    std::cout << "  " << std::left << std::setw(22) << label << std::right << text << '\n';
}
void printLine(std::string_view label, int value)
{
    std::cout << "  " << std::left << std::setw(22) << label << std::right << value << '\n';
}

void orbitReport(const Orbit& o)
{
    std::cout << "Orbit report: " << toString(o.body) << ", altitude "
              << std::fixed << std::setprecision(1) << o.altitudeKm << " km\n";
    printLine("circular speed", circularSpeedKmS(o), "km/s");
    printLine("period", secondsToMinutes(periodS(o)), "min");
    printLine("escape speed", escapeSpeedKmS(o), "km/s");
}

// ---------- Step 13: mission report ----------
void missionReport(std::string_view name, const Leg* first, const Stage& stage)
{
    std::cout << "Mission: " << name << '\n';
    int n{ 1 };
    for (const Leg* c{ first }; c != nullptr; c = c->next)
    {
        std::cout << "  leg " << n << ": " << c->name << " (" << toString(c->type) << ")  "
                  << std::fixed << std::setprecision(3) << legDeltaVKmS(*c) << " km/s\n";
        ++n;
    }
    const double required{ totalDeltaVKmS(first) };
    const double available{ stageDeltaVKmS(stage) };
    printLine("legs", countLegs(first));
    printLine("required dv", required, "km/s");
    printLine("stage can deliver", available, "km/s");
    printLine("margin", available - required, "km/s");
    printLine("verdict", toString(evaluate(required, available)));
    const Leg* worst{ mostExpensiveLeg(first) };
    if (worst != nullptr) { printLine("most expensive leg", worst->name); }
}

// ---------- Step 14: safe input ----------
void ignoreLine()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Re-asks until the user types a whole number in [low, high].
int getInt(std::string_view prompt, int low, int high)
{
    while (true)
    {
        std::cout << prompt << " [" << low << "-" << high << "]: ";
        int value{};
        if (std::cin >> value && value >= low && value <= high)
        {
            ignoreLine();
            return value;
        }
        if (std::cin.eof()) { std::exit(0); }   // input closed (Ctrl+D): quit cleanly
        std::cin.clear();
        ignoreLine();
        std::cout << "  invalid, try again\n";
    }
}

// Re-asks until the user types a number in [low, high].
double getDouble(std::string_view prompt, double low, double high)
{
    while (true)
    {
        std::cout << prompt << ": ";
        double value{};
        if (std::cin >> value && value >= low && value <= high)
        {
            ignoreLine();
            return value;
        }
        if (std::cin.eof()) { std::exit(0); }
        std::cin.clear();
        ignoreLine();
        std::cout << "  invalid, must be between " << low << " and " << high << '\n';
    }
}

std::string getText(std::string_view prompt)
{
    std::cout << prompt << ": ";
    std::string text{};
    std::getline(std::cin >> std::ws, text);
    return text;
}

// Range is checked by getInt BEFORE the cast, so the enum is always valid.
Body getBody()
{
    const int choice{ getInt("Body: 1 Earth, 2 Moon, 3 Mars", 1, 3) };
    return static_cast<Body>(choice - 1);
}

constexpr double maxAltitudeKm{ 1'000'000.0 };

double getAltitude(std::string_view prompt)
{
    return getDouble(prompt, 0.0, maxAltitudeKm);
}

Stage getStage()
{
    Stage s{};
    s.ispS = getDouble("Engine Isp in seconds (1-500)", 1.0, 500.0);
    s.dryMassKg = getDouble("Dry mass in kg", 1.0, 1.0e9);
    s.fullMassKg = getDouble("Full mass in kg (must be more than dry)", s.dryMassKg + 1.0, 1.0e9);
    return s;
}

// ---------- the five menu options ----------
void optionOrbitReport()
{
    const Body b{ getBody() };
    orbitReport(Orbit{ getAltitude("Altitude in km"), b });
}

void optionHohmann()
{
    const Body b{ getBody() };
    const Orbit from{ getAltitude("From altitude in km"), b };
    const Orbit to{ getAltitude("To altitude in km"), b };
    const TransferResult t{ hohmann(from, to) };
    printLine("burn 1", t.dv1KmS, "km/s");
    printLine("burn 2", t.dv2KmS, "km/s");
    printLine("total", t.totalKmS, "km/s");
    printLine("transfer time", secondsToHours(t.timeS), "h");
}

void optionEscape()
{
    const Body b{ getBody() };
    const Orbit o{ getAltitude("Altitude in km"), b };
    printLine("escape speed", escapeSpeedKmS(o), "km/s");
}

void optionStage()
{
    printLine("stage dv", stageDeltaVKmS(getStage()), "km/s");
}

constexpr int maxLegs{ 8 };

void optionMission()
{
    const std::string name{ getText("Mission name") };
    const Stage stage{ getStage() };
    const int count{ getInt("How many legs", 1, maxLegs) };
    const Body b{ getBody() };

    // Fixed-size array: it never moves in memory, so the next pointers stay valid.
    std::array<Leg, maxLegs> legs{};

    // 1. Fill every leg first.
    for (int i{ 0 }; i < count; ++i)
    {
        Leg& leg{ legs[static_cast<std::size_t>(i)] };
        std::cout << "-- leg " << (i + 1) << " --\n";
        leg.name = getText("Leg name");
        const int kind{ getInt("Type: 1 transfer, 2 fixed dv", 1, 2) };
        if (kind == 1)
        {
            leg.type = LegType::transfer;
            leg.from = Orbit{ getAltitude("From altitude in km"), b };
            leg.to = Orbit{ getAltitude("To altitude in km"), b };
        }
        else
        {
            leg.type = LegType::fixed;
            leg.fixedDvKmS = getDouble("Fixed dv in km/s (0-20)", 0.0, 20.0);
        }
    }

    // 2. THEN link them. The last one keeps next = nullptr.
    for (int i{ 0 }; i < count - 1; ++i)
    {
        legs[static_cast<std::size_t>(i)].next = &legs[static_cast<std::size_t>(i + 1)];
    }

    missionReport(name, &legs[0], stage);
}

int main()
{
    std::cout << "OrbitCalc v1.0\n";
    while (true)
    {
        std::cout << "\n1  Orbit report\n2  Hohmann transfer\n3  Escape speed\n"
                     "4  Rocket stage dv\n5  Mission planner\n0  Quit\n";
        const int choice{ getInt("Choice", 0, 5) };
        switch (choice)
        {
        case 1: optionOrbitReport(); break;
        case 2: optionHohmann(); break;
        case 3: optionEscape(); break;
        case 4: optionStage(); break;
        case 5: optionMission(); break;
        case 0: std::cout << "Goodbye\n"; return 0;
        default: break;   // getInt already limits the range; never reached
        }
    }
}