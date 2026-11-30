# YAC

`base` uses standard C11 and has no OS API dependencies. Maritime calculations
require the target's standard C math library. `advanced` implementations may use
OS APIs; when implementations share a public symbol, select only one at link time.

## Build

```sh
cmake -S . -B build-yac -DYAC_MEDIAN_FILTER_SIZE=10
cmake --build build-yac --config Release
ctest --test-dir build-yac -C Release --output-on-failure
```

Link the CMake target `yac::yac`. Headers are included as, for example,
`#include "base/utility/filter/median-filter.h"`.
For firmware builds without the host tests, set `-DBUILD_TESTING=OFF`.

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
