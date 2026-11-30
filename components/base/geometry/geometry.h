/**
 * @file geometry.h
 * @author changwon (lcw0115a@gmail.comvinetel.co.kr)
 * @brief 
 * @version 0.1
 * @date 2026-11-13
 * 
 * 
 */

#ifndef YAC_BASE_GEOMETRY_H
#define YAC_BASE_GEOMETRY_H

#include <stdbool.h>
#include <stddef.h>

/* Cartesian point components; units and reference frame belong to the caller. */
typedef struct Point2D {
    double x;
    double y;
} Point2D;

typedef struct Point3D {
    double x;
    double y;
    double z;
} Point3D;

/* Polar form of a 2D point: radius >= 0, theta in radians measured
 * counter-clockwise from the +x axis, in (-pi, pi]. */
typedef struct PolarPoint2D {
    double radius;
    double theta;
} PolarPoint2D;

typedef Point2D Point2D_t;
typedef Point3D Point3D_t;

/* Latitude and longitude in degrees, north/east positive. */
typedef struct GeographicCoordinates2D {
    double latitude;
    double longitude;
} GeographicCoordinates2D;

/* Altitude in meters, positive upward. The caller must specify its vertical
 * reference (e.g. mean sea level or a reference ellipsoid) and use it consistently.
 */
typedef struct GeographicCoordinates3D {
    double latitude;
    double longitude;
    double altitude;
} GeographicCoordinates3D;

/* Compatibility name for the previous geographic 2D API only. */
typedef GeographicCoordinates2D GeometryCoordinates;

/* Representation conversions only: x <-> latitude, y <-> longitude,
 * z <-> altitude. No projection, ECEF/ENU transform, unit conversion or range
 * validation is performed. A packed Point is not a Cartesian metric position.
 */
#ifdef __cplusplus
extern "C" {
#endif

Point2D geographicCoordinates2DToPoint2D(GeographicCoordinates2D coordinates);

GeographicCoordinates2D point2DToGeographicCoordinates2D(Point2D point);

Point3D geographicCoordinates3DToPoint3D(GeographicCoordinates3D coordinates);

GeographicCoordinates3D point3DToGeographicCoordinates3D(Point3D point);

/* ---- Cartesian operations (ported from SelfSDK geometry, C++ -> C) ------
 * These use the standard C math library. Units follow the caller's input.
 * Example:
 *   Point2D a = { 0.0, 0.0 }, b = { 3.0, 4.0 };
 *   distancePoint2D(a, b);                 -> 5.0
 *   point2DToPolar(b);                     -> { radius 5.0, theta 0.927 rad }
 *   Point2D tri[3] = { {0,0}, {4,0}, {0,3} };
 *   polygonArea(tri, 3);                   -> 6.0
 *   polygonPerimeter(tri, 3);              -> 12.0
 *   polygonContains(tri, 3, (Point2D){1,1}) -> true
 */

/** Euclidean distance between two 2D points. */
double distancePoint2D(Point2D a, Point2D b);

/** Euclidean distance between two 3D points. */
double distancePoint3D(Point3D a, Point3D b);

/** Cartesian -> polar. The origin maps to { 0, 0 }. */
PolarPoint2D point2DToPolar(Point2D point);

/** Polar -> Cartesian. */
Point2D polarToPoint2D(PolarPoint2D polar);

/* Polygons are caller-owned vertex arrays (no heap, no fixed capacity),
 * in order, closed implicitly (last vertex connects to the first).
 * With vertices == NULL or count < 3 the functions return 0 / false.
 */

/** Signed area (shoelace formula): > 0 counter-clockwise, < 0 clockwise. */
double polygonSignedArea(const Point2D *vertices, size_t count);

/** Area (absolute value of the signed area). */
double polygonArea(const Point2D *vertices, size_t count);

/** Perimeter, including the closing edge. */
double polygonPerimeter(const Point2D *vertices, size_t count);

/** Point-in-polygon test (even-odd ray casting). Points exactly on an edge
 * may be reported either way; do not rely on boundary results. */
bool polygonContains(const Point2D *vertices, size_t count, Point2D point);

#ifdef __cplusplus
}
#endif

#endif /* YAC_BASE_GEOMETRY_H */
