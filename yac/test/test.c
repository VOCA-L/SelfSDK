#include "yac.h"
#include "base/yac-code.h"
#include "base/utility/function.h"
#include "base/utility/filter/median-filter.h"
#include "base/utility/filter/ema-filter.h"
#include "base/maritime/calc/calc.h"

#include <float.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "Failed at line %d: %s\n", __LINE__, #condition); \
    return EXIT_FAILURE; } } while (0)

int main(void)
{
    GeographicCoordinates2D geo_coor = { .latitude = 37.0, .longitude = 127.0 };
    Point2D coordinates = geographicCoordinates2DToPoint2D(geo_coor);
    CHECK(coordinates.x == 37.0 && coordinates.y == 127.0);
    coordinates.x = -12.0;
    coordinates.y = 45.0;
    geo_coor = point2DToGeographicCoordinates2D(coordinates);
    CHECK(geo_coor.latitude == -12.0 && geo_coor.longitude == 45.0);
    Point2D_t legacy = geographicCoordinates2DToPoint2D(geo_coor);
    CHECK(legacy.x == geo_coor.latitude && legacy.y == geo_coor.longitude);

    GeographicCoordinates3D geo3 = { -35.0, 179.5, -20.0 };
    Point3D point3 = geographicCoordinates3DToPoint3D(geo3);
    CHECK(point3.x == -35.0 && point3.y == 179.5 && point3.z == -20.0);
    point3.x = 90.0;
    point3.y = -180.0;
    point3.z = 12000.0;
    geo3 = point3DToGeographicCoordinates3D(point3);
    CHECK(geo3.latitude == 90.0 && geo3.longitude == -180.0 && geo3.altitude == 12000.0);

    MedianFilter median;
    initMedianFilter(&median);
    CHECK(updateMedianFilter(&median, 9.0f) == 9.0f);
    if (MEDIAN_FILTER_SIZE >= 2) {
        CHECK(updateMedianFilter(&median, 1.0f) == 5.0f);
    }
    if (MEDIAN_FILTER_SIZE >= 3) {
        CHECK(updateMedianFilter(&median, 5.0f) == 5.0f);
    }
    initMedianFilter(&median);
    for (int i = 1; i <= MEDIAN_FILTER_SIZE * 3; ++i) {
        int count = i < MEDIAN_FILTER_SIZE ? i : MEDIAN_FILTER_SIZE;
        float expected = (float)i - (float)(count - 1) * 0.5f;
        CHECK(updateMedianFilter(&median, (float)i) == expected);
    }
    initMedianFilter(&median);
    CHECK(updateMedianFilter(&median, FLT_MAX) == FLT_MAX);
    CHECK(updateMedianFilter(&median, FLT_MAX) == FLT_MAX);
    initMedianFilter(&median);
    CHECK(updateMedianFilter(&median, -7.0f) == -7.0f);
    CHECK(updateMedianFilter(&median, -7.0f) == -7.0f);

    EMAFilter ema;
    initEMAFileter(&ema, 0.5f);
    CHECK(updateEMAFilter(&ema, 10.0f) == 10.0f);
    CHECK(updateEMAFilter(&ema, 20.0f) == 15.0f);
    CHECK(isEven(-2) && isOdd(-3));
    yacResponse_t response = { RS_SUCCESS, EC_SUCCESS };
    CHECK(varifySuccess(response));
    response.error_code = EC_IS_NULL;
    CHECK(!varifySuccess(response));

    GeographicCoordinates2D point = calcDestinationCoordinates(37.0, 127.0, 0.0, 0.0);
    CHECK(fabs(point.latitude - 37.0) < 1e-9);
    CHECK(fabs(point.longitude - 127.0) < 1e-9);
    point = calcDestinationCoordinates(0.0, 179.0, EARTH_RADIUS * DEG_TO_RAD * 2.0, 90.0);
    CHECK(fabs(point.latitude) < 1e-9);
    CHECK(fabs(point.longitude + 179.0) < 1e-9);
    CHECK(YAC_VERSION_MAJOR == 0 && YAC_VERSION_MINOR == 1 && MAJOR_VERSION == YAC_VERSION_MAJOR);
    return EXIT_SUCCESS;
}
