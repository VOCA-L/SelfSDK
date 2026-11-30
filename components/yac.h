/**
 * @file yac.h
 * @author changwon (lcw0115a@gmail.com)
 * @brief YAC version information
 * @version 0.1
 * @date 2026-11-13
 *
 * This header is the single source of truth for the library version.
 * CMake reads these three macros to set project(VERSION), so builds with
 * and without CMake always report the same version.
 */

#ifndef YAC_H
#define YAC_H

#define YAC_VERSION_MAJOR 0
#define YAC_VERSION_MINOR 1
#define YAC_VERSION_PATCH 0

#define YAC_STRINGIFY_(x) #x
#define YAC_STRINGIFY(x)  YAC_STRINGIFY_(x)

/** "MAJOR.MINOR.PATCH", e.g. "0.1.0" */
#define YAC_VERSION_STRING \
    YAC_STRINGIFY(YAC_VERSION_MAJOR) "." \
    YAC_STRINGIFY(YAC_VERSION_MINOR) "." \
    YAC_STRINGIFY(YAC_VERSION_PATCH)

/** Comparable integer, e.g. 0.1.0 -> 100, 1.2.3 -> 10203 */
#define YAC_VERSION_NUMBER \
    (YAC_VERSION_MAJOR * 10000 + YAC_VERSION_MINOR * 100 + YAC_VERSION_PATCH)

#endif /* YAC_H */
