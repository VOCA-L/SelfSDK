/**
 * @file crc8.h
 * @author changwon (lcw0115a@gmail.com)
 * @brief CRC-8 (ported from SelfSDK utility/crc, with fixed presets)
 * @version 0.1
 * @date 2026-11-30
 *
 * Same model and usage as crc16.h. Every preset is tested against its
 * catalogue check value: the CRC of the ASCII string "123456789".
 *
 * @code
 * uint8_t crc = yacCrc8(&YAC_CRC8_SMBUS, packet, len);   // 0xF4 for "123456789"
 *
 * uint8_t s = yacCrc8Init(&YAC_CRC8_AUTOSAR);
 * s = yacCrc8Update(&YAC_CRC8_AUTOSAR, s, part, part_len);
 * uint8_t crc = yacCrc8Final(&YAC_CRC8_AUTOSAR, s);
 * @endcode
 */

#ifndef YAC_BASE_UTILITY_CRC8_H
#define YAC_BASE_UTILITY_CRC8_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** CRC-8 parameter set (Rocksoft model). */
typedef struct yacCrc8Params
{
    uint8_t poly;   /**< Generator polynomial, normal (MSB-first) form */
    uint8_t init;   /**< Initial register value */
    uint8_t xorout; /**< Value XORed into the final result */
    bool refin;     /**< Process each input byte LSB first */
    bool refout;    /**< Reflect the register before xorout */
} yacCrc8Params;

/* Catalogue presets. Check value of "123456789" in comments. */
extern const yacCrc8Params YAC_CRC8_AUTOSAR;    /* 0xDF */
extern const yacCrc8Params YAC_CRC8_BLUETOOTH;  /* 0x26 */
extern const yacCrc8Params YAC_CRC8_CDMA2000;   /* 0xDA */
extern const yacCrc8Params YAC_CRC8_DARC;       /* 0x15 */
extern const yacCrc8Params YAC_CRC8_DVB_S2;     /* 0xBC */
extern const yacCrc8Params YAC_CRC8_GSM_A;      /* 0x37 */
extern const yacCrc8Params YAC_CRC8_GSM_B;      /* 0x94 */
extern const yacCrc8Params YAC_CRC8_HITAG;      /* 0xB4 */
extern const yacCrc8Params YAC_CRC8_I_432_1;    /* 0xA1 */
extern const yacCrc8Params YAC_CRC8_I_CODE;     /* 0x7E */
extern const yacCrc8Params YAC_CRC8_LTE;        /* 0xEA */
extern const yacCrc8Params YAC_CRC8_MAXIM_DOW;  /* 0xA1 */
extern const yacCrc8Params YAC_CRC8_MIFARE_MAD; /* 0x99 */
extern const yacCrc8Params YAC_CRC8_NRSC_5;     /* 0xF7 */
extern const yacCrc8Params YAC_CRC8_OPENSAFETY; /* 0x3E */
extern const yacCrc8Params YAC_CRC8_ROHC;       /* 0xD0 */
extern const yacCrc8Params YAC_CRC8_SAE_J1850;  /* 0x4B */
extern const yacCrc8Params YAC_CRC8_SMBUS;      /* 0xF4 */
extern const yacCrc8Params YAC_CRC8_TECH_3250;  /* 0x97 */
extern const yacCrc8Params YAC_CRC8_WCDMA;      /* 0x25 */

/** Start a streaming calculation. */
uint8_t yacCrc8Init(const yacCrc8Params *params);

/** Feed `length` bytes. `data` may be NULL only when `length` is 0. */
uint8_t yacCrc8Update(const yacCrc8Params *params, uint8_t state,
                      const uint8_t *data, size_t length);

/** Finish a streaming calculation and return the CRC. */
uint8_t yacCrc8Final(const yacCrc8Params *params, uint8_t state);

/** One-shot CRC of a buffer (bitwise, no table). Returns 0 if params is NULL. */
uint8_t yacCrc8(const yacCrc8Params *params, const uint8_t *data, size_t length);

/** Precomputed lookup table bound to one parameter set (about 260 bytes). */
typedef struct yacCrc8Table
{
    yacCrc8Params params;
    uint8_t table[256];
} yacCrc8Table;

/** Build the table for `params`. Call once, e.g. at start-up. */
void yacCrc8TableInit(yacCrc8Table *table, const yacCrc8Params *params);

/** Table-driven Update. Same state as yacCrc8Init/Final with table->params. */
uint8_t yacCrc8TableUpdate(const yacCrc8Table *table, uint8_t state,
                           const uint8_t *data, size_t length);

/** Table-driven one-shot CRC. Returns 0 if table is NULL. */
uint8_t yacCrc8WithTable(const yacCrc8Table *table, const uint8_t *data, size_t length);

/** Reverse the bit order of an 8-bit value. */
uint8_t yacCrc8Reflect(uint8_t value);

#ifdef __cplusplus
}
#endif

#endif /* YAC_BASE_UTILITY_CRC8_H */
