yac_add_component(core)                                   # yac-code.h, utility/function.h (header-only)
yac_add_component(geometry SOURCES geiometry/geometry.c)
yac_add_component(filter   SOURCES utility/filter/ema-filter.c
                                   utility/filter/median-filter.c)
yac_add_component(maritime SOURCES maritime/calc/calc.c
                           DEPENDS yac::geometry)

# Only maritime uses <math.h>, so only it links libm.
include(CheckLibraryExists)
check_library_exists(m sin "" YAC_HAS_LIBM)
if(YAC_HAS_LIBM)
    target_link_libraries(yac_maritime PUBLIC m)
endif()
