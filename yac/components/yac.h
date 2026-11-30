/**
 * @file yac.h
 * @author changwon (lcw0115a@gmail.com)
 * @brief
 * @version 0.1
 * @date 2026-11-13
 *
 *
 */

#ifndef YAC_H
#define YAC_H

/* Single source of the YAC version. CMakeLists.txt reads these lines for
 * project(VERSION), so non-CMake (IDE) builds and CMake builds always agree. */
#define YAC_VERSION_MAJOR 0
#define YAC_VERSION_MINOR 1
#define YAC_VERSION_PATCH 0

/* Deprecated unprefixed names, kept for existing code. */
#define MAJOR_VERSION YAC_VERSION_MAJOR
#define MINOR_VERSION YAC_VERSION_MINOR
#define PATCH_VERSION YAC_VERSION_PATCH

#endif /* YAC_H */
