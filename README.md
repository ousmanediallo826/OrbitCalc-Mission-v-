# OrbitCalc — Mission Δv Planner

**Can this rocket get my satellite where it needs to go?**
OrbitCalc is a command-line tool in modern C++ that answers that question. You describe a mission (orbit changes, reserves) and a rocket stage; it computes how much Δv the mission costs, how much the stage can deliver, and gives a verdict: **FEASIBLE**, **MARGINAL** or **NOT FEASIBLE**.

It works for Earth, the Moon and Mars, and every result is checked against hand calculations and real-world reference values.

---

## Example run

Planning a satellite delivery from a 300 km parking orbit to geostationary orbit, with a 50 m/s station-keeping reserve, on a 450 s upper stage (20 t full, 8 t dry):

```
Mission: GEO delivery
  leg 1: LEO 300 km to GEO (TRANSFER)  3.893 km/s
  leg 2: station-keeping reserve (FIXED)  0.050 km/s
  legs                  2
  required dv           3.943 km/s
  stage can deliver     4.044 km/s
  margin                0.101 km/s
  verdict               MARGINAL
  most expensive leg    LEO 300 km to GEO
```

The stage *can* do it, but with only 2.6 % to spare. Even without the reserve the spare (0.151 km/s) stays under the 5 % safety line, so a real mission would need a bigger stage or a lighter payload. That is the kind of insight the tool is for.

---

## Features

| Menu option | What it computes |
|---|---|
| 1. Orbit report | Circular orbit speed, period and escape speed at any altitude |
| 2. Hohmann transfer | Both burns, total Δv and transfer time between two circular orbits |
| 3. Escape speed | Speed needed to leave the body from a given altitude |
| 4. Rocket stage Δv | Tsiolkovsky rocket equation from Isp, full mass and dry mass |
| 5. Mission planner | Up to 8 legs (transfers or fixed Δv), total cost, margin and verdict |

Every input is validated: letters, negative altitudes, or a dry mass heavier than the full mass are rejected and re-asked. The program never crashes on bad input.

---

## Build and run

Requires a C++17 compiler (tested with clang on macOS).

```bash
git clone <this-repo-url>
cd OrbitCalc

# the app
clang++ -std=c++17 -Wall -Wextra -Wconversion -Wshadow -Wimplicit-fallthrough -Werror \
        -fsanitize=address,undefined physics.cpp mission.cpp main.cpp -o orbitcalc
./orbitcalc

# the test suite
clang++ -std=c++17 -Wall -Wextra -Wconversion -Wshadow -Wimplicit-fallthrough -Werror \
        -fsanitize=address,undefined physics.cpp mission.cpp tests.cpp -o tests
./tests
```

On Linux, replace `clang++` with `g++`. The code builds with **zero warnings** under the strict flags above and runs clean under AddressSanitizer and UndefinedBehaviorSanitizer.

---

## The physics

All internal values are in **km, km/s, seconds and kg**. Units are converted only at input and output (the Mars Climate Orbiter was lost to a unit mix-up; this project keeps one unit system everywhere).

| Quantity | Formula |
|---|---|
| Orbit radius | r = R<sub>body</sub> + altitude |
| Circular speed | v = √(μ / r) |
| Orbital period | T = 2π √(r³ / μ) |
| Escape speed | v<sub>esc</sub> = √(2μ / r) |
| Hohmann burn 1 | Δv₁ = √(μ/r₁) · (√(2r₂ / (r₁+r₂)) − 1) |
| Hohmann burn 2 | Δv₂ = √(μ/r₂) · (1 − √(2r₁ / (r₁+r₂))) |
| Transfer time | t = π √(a³ / μ), with a = (r₁ + r₂) / 2 |
| Rocket equation | Δv = I<sub>sp</sub> · g₀ · ln(m<sub>full</sub> / m<sub>dry</sub>) |

Body data (μ in km³/s², radius in km): Earth 398600.4418 / 6378.137, Moon 4902.800 / 1737.4, Mars 42828.37 / 3389.5.

### Model limits (stated honestly)
- Two-body, circular, coplanar orbits. No atmospheric drag, no J2 (Earth's bulge), no plane changes unless entered as a fixed-Δv leg.
- Hohmann is the cheapest two-burn transfer for most cases, but for r₂/r₁ > 11.94 a bi-elliptic transfer can be cheaper.
- Single-stage rocket model. Real launches lose an extra ~1.5–2 km/s to gravity and drag on the way up.

---

## Validation

Before writing the code, I calculated the key values by hand. The program must match them, and `tests.cpp` checks **37 cases** automatically:

| Case | Expected | Real-world check |
|---|---|---|
| ISS orbit, 420 km | 7.657 km/s, 92.97 min | The ISS circles Earth about every 93 minutes |
| GEO, 35 786 km | 3.075 km/s, 23.93 h | One sidereal day, so the satellite hangs over one spot |
| Escape from Earth's surface | 11.180 km/s | The well-known 11.2 km/s |
| Escape from the Moon / Mars | 2.376 / 5.027 km/s | |
| LEO 300 km → GEO | 2.426 + 1.467 = 3.893 km/s, 5.275 h | The standard ~3.9 km/s figure |
| GEO → LEO (reverse) | 3.893 km/s, both burns positive | Going down costs fuel too |
| Same orbit → same orbit | 0.000 km/s | No change, no cost |
| Stage: 450 s, 20 t → 8 t | 4.044 km/s | |
| Stage with masses swapped | 0.000 (guarded, never NaN) | Bad input is rejected |
| Verdict branches | feasible / marginal / not feasible | One test per branch |
| Empty mission | 0 legs, no crash | Null-pointer safety |

`./tests` prints PASS/FAIL per case and returns exit code 1 if anything fails, so it can run in CI.

---

## Design notes

This project was built to master seven core C++ features, each used where it solves a real problem:

| Concept | Where | Why |
|---|---|---|
| **Structs** | `Orbit`, `BodyData`, `TransferResult`, `Stage`, `Leg` | A Hohmann transfer produces four numbers; a struct returns them together, each with a name and unit. Structs hold inputs; functions compute results. |
| **Enums** (`enum class`) | `Body`, `LegType`, `Verdict` | Invalid values can't be passed. Every `switch` has no `default`, so `-Wswitch` flags any case missed when a new value is added. |
| **References** | All physics functions take `const Orbit&`, `const Stage&`, `const Leg&` | Read-only access with no copy and no null check. |
| **Pointers** | The mission is a linked chain (`Leg* next`); walkers take `const Leg*`; `mostExpensiveLeg` returns `nullptr` for an empty mission | A mission has any number of legs, and "no answer" is a real answer. Legs are stored in a fixed `std::array` and linked *after* they are filled, so pointers never dangle. |
| **constexpr** | `pi`, `g0`, unit conversions, `getBodyData()`, with `static_assert` tests | Constants and planet data are checked at compile time, so a typo fails the build. |
| **Function overloading** | `printLine` (number / text / count), `toString` (`Body` / `LegType` / `Verdict`) | One name per idea, a different body per type. |
| **Function templates** | `square`, `cube`, `clampValue` | The same body for `int` and `double`, written once. |

### Project structure
```
units.h        constants, unit conversions, templates, static_asserts
body.h         Body enum, BodyData, constexpr getBodyData()
physics.h/.cpp Orbit, TransferResult, Stage + the physics functions
mission.h/.cpp Leg chain, LegType/Verdict, walkers, evaluate(), toString overloads
main.cpp       input validation, menu, reports
tests.cpp      37 automated checks against the validation table
```
Dependencies flow one way only: `units.h ← body.h ← physics ← mission ← main / tests`.

---

## Bugs this project caught (and what they taught me)

- **Using the planet's radius instead of r = R + h** gave 7.905 km/s for the ISS: wrong but believable. Only the hand calculation caught it.
- **Missing parentheses** (`speed * sqrt(...) - 1.0`) made the GEO transfer cost 11.7 km/s instead of 3.9. Operator precedence matters.
- **The reverse-direction test** exposed a negative burn that three "going up" tests never could. Test every branch, not just the happy path.
- **A null-pointer crash at address `0x48`**: 72 bytes into `Leg`, exactly where the `type` member lives. Reading the sanitizer report down to the struct offset found the bug in seconds.

---

## Roadmap

- [ ] More bodies (Venus, Jupiter) — `-Wswitch` will show every place to update
- [ ] Plane-change legs (Δv = 2v sin(Δi/2))
- [ ] Bi-elliptic transfer and a "which is cheaper" comparison
- [ ] Multi-stage rockets (a chain of stages, dropping empty ones)
- [ ] Load missions from a file to share with friends
- [ ] **OrbitSim**: a time-stepping simulator (Euler vs. velocity Verlet), validated against OrbitCalc's analytic results
- [ ] Port the physics core to an ESP32 microcontroller

---

## Author

**Ousmane Diallo**, a Computer Systems Technology student at City Tech (CUNY), writing the software that lets machines reason about the physical world: today orbits, tomorrow the robots that will explore it.

**Great achievements are gifts of knowledge to humanity.**