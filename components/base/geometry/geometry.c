#include "geometry.h"

#include <math.h>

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

double distancePoint2D(Point2D a, Point2D b)
{
    /* hypot avoids overflow/underflow of dx*dx + dy*dy for extreme values. */
    return hypot(b.x - a.x, b.y - a.y);
}

double distancePoint3D(Point3D a, Point3D b)
{
    return hypot(hypot(b.x - a.x, b.y - a.y), b.z - a.z);
}

PolarPoint2D point2DToPolar(Point2D point)
{
    PolarPoint2D polar = { hypot(point.x, point.y), atan2(point.y, point.x) };
    return polar;
}

Point2D polarToPoint2D(PolarPoint2D polar)
{
    Point2D point = { polar.radius * cos(polar.theta), polar.radius * sin(polar.theta) };
    return point;
}

double polygonSignedArea(const Point2D *vertices, size_t count)
{
    if (vertices == NULL || count < 3)
    {
        return 0.0;
    }
    double twice_area = 0.0;
    for (size_t i = 0, j = count - 1; i < count; j = i++)
    {
        twice_area += vertices[j].x * vertices[i].y - vertices[i].x * vertices[j].y;
    }
    return twice_area * 0.5;
}

double polygonArea(const Point2D *vertices, size_t count)
{
    return fabs(polygonSignedArea(vertices, count));
}

double polygonPerimeter(const Point2D *vertices, size_t count)
{
    if (vertices == NULL || count < 3)
    {
        return 0.0;
    }
    double perimeter = 0.0;
    for (size_t i = 0, j = count - 1; i < count; j = i++)
    {
        perimeter += distancePoint2D(vertices[j], vertices[i]);
    }
    return perimeter;
}

bool polygonContains(const Point2D *vertices, size_t count, Point2D point)
{
    if (vertices == NULL || count < 3)
    {
        return false;
    }
    bool inside = false;
    for (size_t i = 0, j = count - 1; i < count; j = i++)
    {
        const Point2D a = vertices[i];
        const Point2D b = vertices[j];
        /* Edge straddles the horizontal line through point (a.y != b.y here). */
        if ((a.y > point.y) != (b.y > point.y))
        {
            const double cross_x = a.x + (point.y - a.y) * (b.x - a.x) / (b.y - a.y);
            if (point.x < cross_x)
            {
                inside = !inside;
            }
        }
    }
    return inside;
}
