#ifndef __UTILITY_BITWISE_H__
#define __UTILITY_BITWISE_H__

#ifdef __cplusplus
extern "C" {
#endif

// Set a specific bit to (set to 1)
#define BIT_SET(value, bit_pos) ((value) |= (1U << (bit_pos)))

// Clear a specific bit (set to 0)
#define BIT_CLEAR(value, bit_pos) ((value) &= ~(1U << (bit_pos)))

// Check if a specific bit is set (1) - returns true (1) or false (0)
#define BIT_CHECK(value, bit_pos) (((value) & (1U << (bit_pos))) != 0)

// Toggle the state of a specific bit (1->0, 0->1)
#define BIT_TOGGLE(value, bit_pos) ((value) ^= (1U << (bit_pos)))

#ifdef __cplusplus
}
#endif

#endif // __UTILITY_BITWISE_H__
