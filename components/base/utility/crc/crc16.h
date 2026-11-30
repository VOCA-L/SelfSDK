/**
 * @file crc16.h
 * @author changwon (lcw0115a@gmail.com)
 * @brief CRC-16 (ported from SelfSDK utility/crc, with fixed presets)
 * @version 0.1
 * @date 2026-11-30
 *
 * Parameters follow the Rocksoft model used by the CRC catalogue
 * (width, poly, init, refin, refout, xorout). Every preset is tested against
 * its catalogue check value: the CRC of the ASCII string "123456789".
 *
 * Three ways to use it:
 * @code
 * // 1) One shot, no RAM table (smallest footprint)
 * uint16_t crc = yacCrc16(&YAC_CRC16_MODBUS, frame, len);
 *
 * // 2) Streaming, e.g. bytes arriving from a UART interrupt
 * uint16_t s = yacCrc16Init(&YAC_CRC16_MODBUS);
 * s = yacCrc16Update(&YAC_CRC16_MODBUS, s, chunk1, len1);
 * s = yacCrc16Update(&YAC_CRC16_MODBUS, s, chunk2, len2);
 * uint16_t crc = yacCrc16Final(&YAC_CRC16_MODBUS, s);
 *
 * // 3) Table driven, faster, costs 512 bytes for the table object
 * static yacCrc16Table table;
 * yacCrc16TableInit(&table, &YAC_CRC16_MODBUS);
 * uint16_t crc = yacCrc16WithTable(&table, frame, len);
 * @endcode
 *
 * The state value between Init/Update/Final is internal: only pass it back
 * to Update/Final with the same parameters.
 */

#ifndef YAC_BASE_UTILITY_CRC16_H
#define YAC_BASE_UTILITY_CRC16_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** CRC-16 parameter set (Rocksoft model). */
typedef struct yacCrc16Params
{
    uint16_t poly;   /**< Generator polynomial, normal (MSB-first) form */
    uint16_t init;   /**< Initial register value */
    uint16_t xorout; /**< Value XORed into the final result */
    bool refin;      /**< Process each input byte LSB first */
    bool refout;     /**< Reflect the register before xorout */
} yacCrc16Params;

/* Catalogue presets. Check value of "123456789" in comments. */
extern const yacCrc16Params YAC_CRC16_ARC;         /* 0xBB3D */
extern const yacCrc16Params YAC_CRC16_CCITT_FALSE; /* 0x29B1 */
extern const yacCrc16Params YAC_CRC16_AUG_CCITT;   /* 0xE5CC */
extern const yacCrc16Params YAC_CRC16_BUYPASS;     /* 0xFEE8 */
extern const yacCrc16Params YAC_CRC16_CDMA2000;    /* 0x4C06 */
extern const yacCrc16Params YAC_CRC16_DDS_110;     /* 0x9ECF */
extern const yacCrc16Params YAC_CRC16_DECT_R;      /* 0x007E */
extern const yacCrc16Params YAC_CRC16_DECT_X;      /* 0x007F */
extern const yacCrc16Params YAC_CRC16_DNP;         /* 0xEA82 */
extern const yacCrc16Params YAC_CRC16_EN_13757;    /* 0xC2B7 */
extern const yacCrc16Params YAC_CRC16_GENIBUS;     /* 0xD64E */
extern const yacCrc16Params YAC_CRC16_MAXIM;       /* 0x44C2 */
extern const yacCrc16Params YAC_CRC16_MCRF4XX;     /* 0x6F91 */
extern const yacCrc16Params YAC_CRC16_RIELLO;      /* 0x63D0 */
extern const yacCrc16Params YAC_CRC16_T10_DIF;     /* 0xD0DB */
extern const yacCrc16Params YAC_CRC16_TELEDISK;    /* 0x0FB3 */
extern const yacCrc16Params YAC_CRC16_TMS37157;    /* 0x26B1 */
extern const yacCrc16Params YAC_CRC16_USB;         /* 0xB4C8 */
extern const yacCrc16Params YAC_CRC16_A;           /* 0xBF05 */
extern const yacCrc16Params YAC_CRC16_KERMIT;      /* 0x2189 */
extern const yacCrc16Params YAC_CRC16_MODBUS;      /* 0x4B37 */
extern const yacCrc16Params YAC_CRC16_X_25;        /* 0x906E */
extern const yacCrc16Params YAC_CRC16_XMODEM;      /* 0x31C3 */

/** Start a streaming calculation. */
uint16_t yacCrc16Init(const yacCrc16Params *params);

/** Feed `length` bytes. `data` may be NULL only when `length` is 0. */
uint16_t yacCrc16Update(const yacCrc16Params *params, uint16_t state,
                        const uint8_t *data, size_t length);

/** Finish a streaming calculation and return the CRC. */
uint16_t yacCrc16Final(const yacCrc16Params *params, uint16_t state);

/** One-shot CRC of a buffer (bitwise, no table). Returns 0 if params is NULL. */
uint16_t yacCrc16(const yacCrc16Params *params, const uint8_t *data, size_t length);

/** Precomputed lookup table bound to one parameter set (about 520 bytes). */
typedef struct yacCrc16Table
{
    yacCrc16Params params;
    uint16_t table[256];
} yacCrc16Table;

/** Build the table for `params`. Call once, e.g. at start-up. */
void yacCrc16TableInit(yacCrc16Table *table, const yacCrc16Params *params);

/** Table-driven Update. Same state as yacCrc16Init/Final with table->params. */
uint16_t yacCrc16TableUpdate(const yacCrc16Table *table, uint16_t state,
                             const uint8_t *data, size_t length);

/** Table-driven one-shot CRC. Returns 0 if table is NULL. */
uint16_t yacCrc16WithTable(const yacCrc16Table *table, const uint8_t *data, size_t length);

/** Reverse the bit order of a 16-bit value. */
uint16_t yacCrc16Reflect(uint16_t value);

#ifdef __cplusplus
}
#endif

#endif /* YAC_BASE_UTILITY_CRC16_H */
