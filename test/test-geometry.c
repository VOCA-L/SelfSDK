#include "test-check.h"
#include "base/geometry/geometry.h"

#include <math.h>

#define NEAR(a, b) (fabs((a) - (b)) < 1e-9)

int main(void)
{
    Point2D origin = { 0.0, 0.0 };
    Point2D p = { 3.0, 4.0 };
    CHECK(NEAR(distancePoint2D(origin, p), 5.0));
    CHECK(NEAR(distancePoint2D(p, origin), 5.0));

    Point3D a = { 1.0, 2.0, 3.0 }, b = { 3.0, 5.0, 9.0 };
    CHECK(NEAR(distancePoint3D(a, b), 7.0)); /* 2,3,6 -> 7 */

    PolarPoint2D polar = point2DToPolar(p);
    CHECK(NEAR(polar.radius, 5.0));
    CHECK(NEAR(polar.theta, atan2(4.0, 3.0)));
    Point2D back = polarToPoint2D(polar);
    CHECK(NEAR(back.x, 3.0) && NEAR(back.y, 4.0));
    polar = point2DToPolar(origin);
    CHECK(polar.radius == 0.0 && polar.theta == 0.0);
    Point2D neg_x = { -2.0, 0.0 };
    CHECK(NEAR(point2DToPolar(neg_x).theta, acos(-1.0)));

    Point2D tri[3] = { { 0, 0 }, { 4, 0 }, { 0, 3 } };
    CHECK(NEAR(polygonSignedArea(tri, 3), 6.0));    /* counter-clockwise */
    CHECK(NEAR(polygonArea(tri, 3), 6.0));
    CHECK(NEAR(polygonPerimeter(tri, 3), 12.0));
    Point2D inside = { 1.0, 1.0 }, outside = { 3.0, 3.0 };
    CHECK(polygonContains(tri, 3, inside));
    CHECK(!polygonContains(tri, 3, outside));

    /* Clockwise square: signed area negative, area positive */
    Point2D square[4] = { { 0, 0 }, { 0, 2 }, { 2, 2 }, { 2, 0 } };
    CHECK(NEAR(polygonSignedArea(square, 4), -4.0));
    CHECK(NEAR(polygonArea(square, 4), 4.0));
    CHECK(NEAR(polygonPerimeter(square, 4), 8.0));

    /* Concave "C" shape: the notch is outside */
    Point2D c_shape[8] = { { 0, 0 }, { 3, 0 }, { 3, 1 }, { 1, 1 },
                           { 1, 2 }, { 3, 2 }, { 3, 3 }, { 0, 3 } };
    Point2D in_notch = { 2.0, 1.5 }, in_body = { 0.5, 1.5 };
    CHECK(!polygonContains(c_shape, 8, in_notch));
    CHECK(polygonContains(c_shape, 8, in_body));
    CHECK(NEAR(polygonArea(c_shape, 8), 7.0));

    /* Degenerate input */
    CHECK(polygonArea(tri, 2) == 0.0);
    CHECK(polygonPerimeter(NULL, 3) == 0.0);
    CHECK(!polygonContains(NULL, 3, inside));
    return EXIT_SUCCESS;
}
