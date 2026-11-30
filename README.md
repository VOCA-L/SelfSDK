# YAC

YAC is a pure C11 library for embedded and application code. It replaces the
earlier C++ SelfSDK; the SelfSDK sources remain in git history.

`base` uses standard C11 and has no OS API dependencies. Geometry operations and
maritime calculations require the target's standard C math library. `advanced`
implementations may use OS APIs; when implementations share a public symbol,
select only one at link time.

## Build

```sh
cmake -S . -B build -DYAC_MEDIAN_FILTER_SIZE=10
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Link the CMake target `yac::yac` for everything, or only the components you use:

| Target | Contents | Depends on |
| --- | --- | --- |
| `yac::core` | `yac.h`, `yac-code.h`, `yac-types.h`, `utility/function.h`, `utility/bitwise.h` (header-only) | - |
| `yac::geometry` | `geometry/geometry.c` | `yac::core`, libm |
| `yac::filter` | EMA and median filters | `yac::core` |
| `yac::crc` | CRC-8 / CRC-16 | `yac::core` |
| `yac::maritime` | `maritime/calc/calc.c` | `yac::geometry` |

```cmake
add_subdirectory(third_party/yac)
target_link_libraries(app PRIVATE yac::crc)   # only crc8.c/crc16.c are built into app
```

Headers are included as, for example,
`#include "base/utility/filter/median-filter.h"`.

Options: `YAC_BUILD_TESTS` (default ON only when YAC is the top-level project),
`YAC_ENABLE_WARNINGS` (ON), `YAC_WARNINGS_AS_ERRORS` (OFF),
`YAC_MEDIAN_FILTER_SIZE` (10). When YAC is added with `add_subdirectory()`,
its host tests are not built and no global CMake variables are changed.

## Version

`components/yac.h` defines `YAC_VERSION_MAJOR`, `YAC_VERSION_MINOR`,
`YAC_VERSION_PATCH`, `YAC_VERSION_STRING` (`"0.1.0"`) and `YAC_VERSION_NUMBER`
(`100`). CMake reads the same header for `project(VERSION)`, so edit the version
only there.

## Bitwise

`base/utility/bitwise.h` provides `YAC_BIT_SET`, `YAC_BIT_CLEAR`,
`YAC_BIT_CHECK`, `YAC_BIT_TOGGLE` and `YAC_BIT_MASK`. Masks are built from
`1ULL`, so bits 0..63 work on any unsigned integer as long as `pos` is smaller
than the variable's width.

```c
uint8_t reg = 0;
YAC_BIT_SET(reg, 3);   /* reg == 0x08 */
```

## CRC

`base/utility/crc/crc8.h` and `crc16.h` implement CRC-8 (20 presets) and CRC-16
(23 presets) with the catalogue parameter model. Every preset is tested against
its catalogue check value for `"123456789"`.

```c
/* one shot, no table */
uint16_t crc = yacCrc16(&YAC_CRC16_MODBUS, frame, len);

/* streaming, e.g. from a UART ISR */
uint16_t s = yacCrc16Init(&YAC_CRC16_MODBUS);
s = yacCrc16Update(&YAC_CRC16_MODBUS, s, chunk, chunk_len);
crc = yacCrc16Final(&YAC_CRC16_MODBUS, s);

/* table driven: faster, the table object costs about 520 bytes */
static yacCrc16Table table;
yacCrc16TableInit(&table, &YAC_CRC16_MODBUS);
crc = yacCrc16WithTable(&table, frame, len);
```

Presets are `const` objects (placed in flash on most MCUs). A custom CRC is a
`yacCrc16Params` / `yacCrc8Params` value with `poly`, `init`, `xorout`,
`refin`, `refout`.

## Coordinates

`Point2D` (`x`, `y`) and `Point3D` (`x`, `y`, `z`) represent Cartesian
components. `GeographicCoordinates2D` (`latitude`, `longitude`) and
`GeographicCoordinates3D` (`latitude`, `longitude`, `altitude`) are separate
struct types. Angles are degrees, north/east positive; altitude is meters,
positive upward, with the vertical reference specified by the caller.

Use `geographicCoordinates2DToPoint2D` / `point2DToGeographicCoordinates2D`
or `geographicCoordinates3DToPoint3D` / `point3DToGeographicCoordinates3D`
for explicit value copies. These map latitude to x, longitude to y, and
altitude to z; they do not calculate projected, ECEF, or local Cartesian
positions. No shared storage or direct assignment between the distinct types
is provided. `Point2D_t` remains an alias of `Point2D`, and the legacy
`GeometryCoordinates` name aliases `GeographicCoordinates2D`.

Cartesian helpers: `distancePoint2D`, `distancePoint3D`, `point2DToPolar`,
`polarToPoint2D` (`PolarPoint2D`: `radius`, `theta` in radians). Polygons are
caller-owned `Point2D` arrays with no heap use: `polygonSignedArea`
(counter-clockwise positive), `polygonArea`, `polygonPerimeter` and
`polygonContains` (even-odd rule; edge points may go either way). Fewer than
three vertices or a `NULL` array returns 0 / false.

Maritime constants are `YAC_EARTH_RADIUS_M`, `YAC_PI`, `YAC_DEG_TO_RAD` and
`YAC_RAD_TO_DEG`.

## Filters


- No heap allocation or variable-length arrays are used.
- Median capacity is fixed at compile time (default 10). CMake propagates the
  selected capacity to consumers. When building without CMake, define
  `MEDIAN_FILTER_SIZE` consistently in all library and application translation
  units; changing it requires rebuilding both because it changes the struct layout.
- Initialize each filter before use. Pass a valid filter pointer and finite
  samples. EMA alpha should be in `[0, 1]`.
- The median uses only samples received so far. Once full, it uses the latest
  capacity-sized window. Even sample counts average the two middle values.
- Each median instance stores one fixed float array and two integers. Updates
  use another capacity-sized float array on the stack and insertion sort
  (`O(n^2)` worst case); choose a modest capacity for embedded targets.
- EMA needs no sample buffer; its memory usage is constant.
