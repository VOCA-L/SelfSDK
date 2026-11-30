/**
 * @file calc.h
 * @author changwon (lcw0115a@gmail.comvinetel.co.kr)
 * @brief
 * @version 0.1
 * @date 2026-11-13
 *
 *
 */

#ifndef YAC_BASE_MARITIME_CALC_H
#define YAC_BASE_MARITIME_CALC_H

#include "../../geometry/geometry.h"
#include "../maritime-config.h"

#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 시작 좌표에서 거리와 침로를 이용해 목적지 좌표 계산
 *
 * @param start_lat 시작 위도 (degree)
 * @param start_lon 시작 경도 (degree)
 * @param distance 이동 거리 (meter)
 * @param bearing  침로 (degree, 북쪽 0°, 시계방향)
 * @return GeographicCoordinates2D 목적지 latitude 및 longitude (degree)
 */
GeographicCoordinates2D calcDestinationCoordinates(double start_lat, double start_lon,
                                     double distance, double bearing);

#ifdef __cplusplus
}
#endif

#endif /* YAC_BASE_MARITIME_CALC_H */
