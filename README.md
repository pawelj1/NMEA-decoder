# NMEA-decoder

A C++14 library for decoding individual NMEA 0183 sentences from GNSS receivers.
It accepts a complete sentence as a string, checks its checksum and returns a
typed message. The application handles transport, line buffering and PPS timing.

## Quick start

Add [app/inc](app/inc) to your include path and compile the C++ files in
[app/src](app/src) with exceptions and RTTI enabled. Include
[NMEA.hpp](app/inc/NMEA.hpp) for the full public API.

```cpp
#include <NMEA.hpp>
#include <iostream>
#include <memory>
#include <stdexcept>

int main() {
    try {
        auto message = NMEAFactory::createMessage(
            "$GPZDA,201530.00,04,07,2002,00,00*60");

        if (!message) return 1;  // Unsupported or disabled sentence type

        if (auto timed = std::dynamic_pointer_cast<ITime>(message)) {
            auto utc = timed->getTime();
            std::cout << static_cast<int>(utc.getHour()) << ':'
                      << static_cast<int>(utc.getMinute()) << ':'
                      << utc.getSecond() << " UTC\n";
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 2;
    }
}
```

Save the example as `example.cpp` in the repository root. With GCC and a shell
that expands wildcards, run

```sh
g++ -std=c++14 -Iapp/inc example.cpp app/src/*.cpp -o example
./example
```

Expected output is `20:15:30 UTC`.

## Class diagram

![NMEAFactory, the four sentence classes, their shared base classes and the values they store](docs/classes.svg)

[PlantUML source](docs/classes.puml) · [Full-size diagram](docs/classes.svg)

Each sentence derives from `NMEAStandardMessage`. The green classes are
mixins that store a value and expose a virtual getter. For example, the same
`ITime` cast works with RMC, GLL and ZDA. The filled diamonds show which
value each mixin owns.

## Supported sentences

| Type | Available data |
| --- | --- |
| RMC | UTC, date, location, speed, track, magnetic variation, status |
| GLL | Location, UTC, status |
| ZDA | UTC, date, local time zone offset |
| VTG | Speed, track, magnetic variation, mode |

All four types are enabled in [NMEAConfig.hpp](app/inc/NMEAConfig.hpp).
Remove the corresponding `NMEA_*_SUPPORT` definition and rebuild the library
to disable a type in the factory.

Pass complete sentences with a leading `$`, the expected fields and a
two-digit checksum after `*`. Reject truncated input before calling the
parser. A valid checksum alone does not establish a valid position fix.
Check the RMC or GLL status before using the coordinates.

## License

[MIT](LICENSE)
