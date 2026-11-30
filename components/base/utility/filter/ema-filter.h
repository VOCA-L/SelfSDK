/**
 * @file ema-filter.h
 * @author changwon (lcw0115a@gmail.comvinetel.co.kr)
 * @brief 
 * @version 0.1
 * @date 2026-11-13
 * 
 * 
 */

#ifndef YAC_BASE_UTILITY_FILTER_EMA_H
#define YAC_BASE_UTILITY_FILTER_EMA_H

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct EMAFilter{
    float alpha;
    float previous;
    int is_first_run;
} EMAFilter;

void initEMAFileter(EMAFilter* filter, float alpha);

float updateEMAFilter(EMAFilter* filter, float value);

#ifdef __cplusplus
}
#endif

#endif /* YAC_BASE_UTILITY_FILTER_EMA_H */
