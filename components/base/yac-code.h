/**
 * @file yac-code.h
 * @author changwon (lcw0115a@gmail.com)
 * @brief
 * @version 0.1
 * @date 2026-11-13
 *
 *
 */

#ifndef YAC_BASE_CODE_H
#define YAC_BASE_CODE_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum yacResponseCode
{
    RS_FAIL = -1,
    RS_SUCCESS,
} yacResponseCode;

typedef enum yacErrorCode
{
    EC_SUCCESS,       /// 성공적
    EC_NOT_ENOUGH,    /// 충분하지 않음
    EC_IS_NEGATIVE,   /// 음수임 (양수가 아님)
    EC_OUT_OF_RANGE,  /// 범위를 넘음
    EC_VALUE_INVALID, /// 유효하지 않음 (사용자의 정의, 범위에)
    EC_IS_NULL,       /// NULL임
} yacErrorCode;

typedef struct yacResponse
{
    yacResponseCode response_code;
    yacErrorCode error_code;
} yacResponse_t;

/**
 * @brief RC와 EC가 모두 SUCCESS인지 확인
 * @details 함수의 결과는 성공이나, 범위를 벗어나거나, NULL일 수 있음 @n
 * 이를 대비하여 모두 성공인지를 확인
 * 
 * @param rs 응답용 구조체
 * @return bool 처리 성공 여부
 * @retval true 응답 코드와 오류 코드가 모두 성공
 * @retval false 둘 중의 하나라도 성공이 아님
 */
static inline bool varifySuccess(yacResponse_t rs)
{
    return (rs.response_code == RS_SUCCESS && rs.error_code == EC_SUCCESS);
}

#ifdef __cplusplus
}
#endif

#endif /* YAC_BASE_CODE_H */
