/**
 * @file function.h
 * @author changwon (lcw0115a@gmail.comvinetel.co.kr)
 * @brief 
 * @version 0.1
 * @date 2026-11-13
 * 
 * 
 */

#ifndef YAC_BASE_UTILITY_FUNCTION_H
#define YAC_BASE_UTILITY_FUNCTION_H

#include <stdbool.h>

/**
 * @brief 짝수 판별 함수
 * 
 * @param number 판별하고자 하는 대상 
 * @return true 짝수
 * @return false 짝수가 아님 (홀수)
 */
static inline bool isEven(int number)
{
    return number % 2 == 0;
}

/**
 * @brief 홀수 판별 함수
 * 
 * @param number 판별하고자 하는 대상
 * @return true 홀수
 * @return false 홀수가 아님 (짝수)
 */
static inline bool isOdd(int number)
{
    return number % 2 != 0;
}

#endif /* YAC_BASE_UTILITY_FUNCTION_H */
