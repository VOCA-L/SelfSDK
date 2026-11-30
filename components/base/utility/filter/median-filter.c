#include "median-filter.h"

void initMedianFilter(MedianFilter *filter)
{
    for (int i = 0; i < MEDIAN_FILTER_SIZE; i++)
    {
        filter->buffer[i] = 0.0f;
    }
    filter->index = 0;
    filter->count = 0;
}

float updateMedianFilter(MedianFilter *filter, float value)
{
    // 버퍼에 데이터 저장 (원형형 큐)
    filter->buffer[filter->index] = value;
    filter->index = (filter->index + 1) % MEDIAN_FILTER_SIZE;
    if (filter->count < MEDIAN_FILTER_SIZE)
    {
        filter->count++;
    }

    // 정렬을 위한 복사본 생성
    float sorted[MEDIAN_FILTER_SIZE];
    for (int i = 0; i < filter->count; i++)
    {
        sorted[i] = filter->buffer[i];
    }

    /* Insertion sort: bounded storage, no allocator or library sort needed. */
    for (int i = 1; i < filter->count; i++)
    {
        float current = sorted[i];
        int j = i;
        while (j > 0 && sorted[j - 1] > current)
        {
            sorted[j] = sorted[j - 1];
            j--;
        }
        sorted[j] = current;
    }

    int middle = filter->count / 2;
    if (filter->count % 2 == 0)
    {
        return sorted[middle - 1] * 0.5f + sorted[middle] * 0.5f;
    }
    return sorted[middle];
}
