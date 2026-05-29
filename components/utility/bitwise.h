#ifndef __UTILITY_BITWISE_H__
#define __UTILITY_BITWISE_H__

#ifdef __cplusplus
extern "C" {
#endif

// 특정 비트를 1로
#define BIT_SET(value, bit_pos) ((value) |= (1U << (bit_pos)))

// 특정 비트를 0으로
#define BIT_CLEAR(value, bit_pos) ((value) &= ~(1U << (bit_pos)))

// 특정 비트가 1인지 확인 - 참(1) 또는 거짓(0) 반환
#define BIT_CHECK(value, bit_pos) (((value) & (1U << (bit_pos))) != 0)

// 특정 비트의 상태를 반전 (Toggle: 1->0, 0->1)
#define BIT_TOGGLE(value, bit_pos) ((value) ^= (1U << (bit_pos)))

#ifdef __cplusplus
}
#endif

#endif // __UTILITY_BITWISE_H__
