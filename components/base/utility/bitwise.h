/**
 * @file bitwise.h
 * @author changwon (lcw0115a@gmail.com)
 * @brief Single-bit helpers (ported from SelfSDK utility/bitwise.h)
 * @version 0.1
 * @date 2026-11-30
 *
 * Differences from SelfSDK:
 * - The mask is built from 1ULL instead of 1U. `1U << 40` is undefined
 *   behaviour, so SelfSDK could not touch bits 32..63 of a uint64_t.
 *   The 64-bit mask is narrowed on assignment, so 8/16/32-bit variables
 *   behave exactly as before.
 * - YAC_ prefix so the names cannot clash with vendor HAL macros.
 * - No extern "C": macros have no linkage.
 *
 * Example:
 * @code
 * uint8_t reg = 0x00;
 * YAC_BIT_SET(reg, 3);          // reg == 0x08
 * if (YAC_BIT_CHECK(reg, 3)) {} // true
 * YAC_BIT_TOGGLE(reg, 0);       // reg == 0x09
 * YAC_BIT_CLEAR(reg, 3);        // reg == 0x01
 * @endcode
 *
 * `pos` must be in [0, 63] and smaller than the bit width of `value`.
 * `value` is evaluated twice in SET/CLEAR/TOGGLE, so pass a plain lvalue.
 * With -Wconversion, YAC_BIT_CLEAR on 8/16-bit variables warns, exactly as
 * SelfSDK's `&= ~(1U << pos)` did; the result is still correct.
 */

#ifndef YAC_BASE_UTILITY_BITWISE_H
#define YAC_BASE_UTILITY_BITWISE_H

/** Mask with only bit `pos` set (unsigned long long, at least 64 bits). */
#define YAC_BIT_MASK(pos) (1ULL << (pos))

/** Set bit `pos` of `value` to 1. */
#define YAC_BIT_SET(value, pos) ((value) |= YAC_BIT_MASK(pos))

/** Clear bit `pos` of `value` to 0. */
#define YAC_BIT_CLEAR(value, pos) ((value) &= ~YAC_BIT_MASK(pos))

/** 1 if bit `pos` of `value` is set, otherwise 0. */
#define YAC_BIT_CHECK(value, pos) ((((value) & YAC_BIT_MASK(pos)) != 0) ? 1 : 0)

/** Flip bit `pos` of `value`. */
#define YAC_BIT_TOGGLE(value, pos) ((value) ^= YAC_BIT_MASK(pos))

#endif /* YAC_BASE_UTILITY_BITWISE_H */
