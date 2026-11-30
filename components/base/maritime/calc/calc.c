#include "calc.h"

GeographicCoordinates2D calcDestinationCoordinates(double start_lat, double start_lon,
                                     double distance, double bearing)
{
    const double delta = distance / YAC_EARTH_RADIUS_M;
    const double theta = bearing * YAC_DEG_TO_RAD;

    const double lat1 = start_lat * YAC_DEG_TO_RAD;
    const double lon1 = start_lon * YAC_DEG_TO_RAD;

    double sinLat2 = sin(lat1) * cos(delta) +
                     cos(lat1) * sin(delta) * cos(theta);

    // asin 입력 범위를 [-1, 1]로 제한
    sinLat2 = fmax(-1.0, fmin(1.0, sinLat2));

    const double lat2 = asin(sinLat2);

    const double y = sin(theta) * sin(delta) * cos(lat1);
    const double x = cos(delta) - sin(lat1) * sinLat2;

    const double lon2 = lon1 + atan2(y, x);

    GeographicCoordinates2D result;
    result.latitude = lat2 * YAC_RAD_TO_DEG;
    result.longitude = lon2 * YAC_RAD_TO_DEG;

    // 경도를 [-180, 180) 범위로 정규화
    result.longitude = fmod(fmod(result.longitude + 180.0, 360.0) + 360.0, 360.0) - 180.0;
    return result;
}

