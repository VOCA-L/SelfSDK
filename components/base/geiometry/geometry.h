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

#ifdef __cplusplus
}
#endif

#endif /* YAC_BASE_GEOMETRY_H */
