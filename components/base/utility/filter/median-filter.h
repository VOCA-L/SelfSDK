/**
 * @file median-filter.h
 * @author changwon (lcw0115a@gmail.comvinetel.co.kr)
 * @brief 
 * @version 0.1
 * @date 2026-11-13
 * 
 * 
 */

#ifndef YAC_BASE_UTILITY_FILTER_MEDIAN_H
#define YAC_BASE_UTILITY_FILTER_MEDIAN_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Set consistently for the library and every consumer. No heap allocation. */
#ifndef MEDIAN_FILTER_SIZE
#define MEDIAN_FILTER_SIZE 10
#endif
#if MEDIAN_FILTER_SIZE < 1
#error "MEDIAN_FILTER_SIZE must be positive"
#endif

typedef struct MedianFilter
{
    float buffer[MEDIAN_FILTER_SIZE];
    int index;
    int count;
} MedianFilter;

void initMedianFilter(MedianFilter* filter);

/* Uses received samples only, then the most recent MEDIAN_FILTER_SIZE samples.
 * Even counts return the mean of the two middle values.
 * filter must be initialized and non-null; values must be finite.
 * Uses a fixed MEDIAN_FILTER_SIZE-element temporary array on the stack.
 */
float updateMedianFilter(MedianFilter* filter, float value);

#ifdef __cplusplus
}
#endif

#endif /* YAC_BASE_UTILITY_FILTER_MEDIAN_H */
