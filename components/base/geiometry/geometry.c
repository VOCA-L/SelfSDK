#include "geometry.h"

Point2D geographicCoordinates2DToPoint2D(GeographicCoordinates2D coordinates)
{
    Point2D point = { coordinates.latitude, coordinates.longitude };
    return point;
}

GeographicCoordinates2D point2DToGeographicCoordinates2D(Point2D point)
{
    GeographicCoordinates2D coordinates = { point.x, point.y };
    return coordinates;
}

Point3D geographicCoordinates3DToPoint3D(GeographicCoordinates3D coordinates)
{
    Point3D point = { coordinates.latitude, coordinates.longitude, coordinates.altitude };
    return point;
}

GeographicCoordinates3D point3DToGeographicCoordinates3D(Point3D point)
{
    GeographicCoordinates3D coordinates = { point.x, point.y, point.z };
    return coordinates;
}
