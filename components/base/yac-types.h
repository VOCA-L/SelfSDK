/**
 * @file yac-types.h
 * @author changwon (lcw0115a@gmail.com)
 * @brief Fixed-width type aliases (ported from SelfSDK sdk-def.h)
 * @version 0.1
 * @date 2026-11-30
 *
 * SelfSDK used `#define byte_t uint8_t`. A typedef is used here instead:
 * it is a real type (visible in debuggers and error messages) and it cannot
 * rewrite unrelated identifiers named `byte_t` in user code.
 * New YAC APIs use <stdint.h> types directly; these aliases help code
 * migrated from SelfSDK.
 */

#ifndef YAC_BASE_TYPES_H
#define YAC_BASE_TYPES_H

#include <stdint.h>

typedef uint8_t  yac_byte_t;  /**< 8-bit unsigned  */
typedef uint16_t yac_word_t;  /**< 16-bit unsigned */
typedef uint32_t yac_dword_t; /**< 32-bit unsigned */

#endif /* YAC_BASE_TYPES_H */
