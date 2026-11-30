# Header-only pieces every component may use: yac.h, yac-code.h,
# yac-types.h, utility/function.h, utility/bitwise.h.
yac_add_component(core)

yac_add_component(geometry SOURCES geometry/geometry.c)
yac_add_component(filter   SOURCES utility/filter/ema-filter.c
                                   utility/filter/median-filter.c)
yac_add_component(crc      SOURCES utility/crc/crc8.c
                                   utility/crc/crc16.c)
yac_add_component(maritime SOURCES maritime/calc/calc.c
                           DEPENDS yac::geometry)

# geometry.c uses <math.h>. Some toolchains put it in a separate libm, so it
# is linked PUBLIC on geometry only; maritime gets it through its dependency.
include(CheckLibraryExists)
check_library_exists(m sin "" YAC_HAS_LIBM)
if(YAC_HAS_LIBM)
    target_link_libraries(yac_geometry PUBLIC m)
endif()
