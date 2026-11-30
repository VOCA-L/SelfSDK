#include "ema-filter.h"

void initEMAFileter(EMAFilter* filter, float alpha)
{
    filter->alpha = alpha;
    filter->previous = 0.0f;
    filter->is_first_run = 1; // 초기화 플래그
}

float updateEMAFilter(EMAFilter* filter, float value)
{
    // 첫 데이터가 들어오면 그 값을 초기 기준으로 삼음 (초기값 튀는 현상 방지)
    if (filter->is_first_run) {
        filter->previous = value;
        filter->is_first_run = 0;
    } else {
        filter->previous = (filter->alpha * value) + ((1.0f - filter->alpha) * filter->previous);
    }
    
    return filter->previous;
}
