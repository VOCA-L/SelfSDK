#ifndef SELF_SDK_RESOURCE_H
#define SELF_SDK_RESOURCE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
  #include <windows.h>
#elif __linux__
  #include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
#endif

/**
 * @brief Return the current memory usage as a percentage of total memory.
 *
 * @return double
 */
double getMemoryUsage();

/**
 * @brief Return the current CPU usage as a percentage.
 *
 * @return double
 */
double getCPUUsage();

#ifdef __cplusplus
}
#endif

#endif /* SELF_SDK_RESOURCE_H */
