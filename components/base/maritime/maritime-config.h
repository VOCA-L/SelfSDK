/**
 * @file maritime-config.h
 * @author changwon (lcw0115a@gmail.comvinetel.co.kr)
 * @brief 
 * @version 0.1
 * @date 2026-11-13
 * 
 * Constants carry the YAC_ prefix so they cannot collide with PI or
 * EARTH_RADIUS macros from HAL, RTOS or vendor headers.
 */

#ifndef YAC_BASE_MARITIME_CONFIG_H
#define YAC_BASE_MARITIME_CONFIG_H

#define YAC_EARTH_RADIUS_M 6371000.0 /**< Mean Earth radius (meter) */
#define YAC_PI             3.14159265358979323846
#define YAC_DEG_TO_RAD     (YAC_PI / 180.0)
#define YAC_RAD_TO_DEG     (180.0 / YAC_PI)

#endif /* YAC_BASE_MARITIME_CONFIG_H */
