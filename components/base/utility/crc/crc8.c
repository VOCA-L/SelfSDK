#include "crc8.h"

/*
 * Same approach as crc16.c: reflected CRCs (refin == true) run the LSB-first
 * algorithm with the reflected polynomial, so the state is kept in input
 * orientation and Final converts it to output orientation.
 */

/* clang-format off */
const yacCrc8Params YAC_CRC8_AUTOSAR    = { 0x2F, 0xFF, 0xFF, false, false };
const yacCrc8Params YAC_CRC8_BLUETOOTH  = { 0xA7, 0x00, 0x00, true,  true  };
const yacCrc8Params YAC_CRC8_CDMA2000   = { 0x9B, 0xFF, 0x00, false, false };
const yacCrc8Params YAC_CRC8_DARC       = { 0x39, 0x00, 0x00, true,  true  };
const yacCrc8Params YAC_CRC8_DVB_S2     = { 0xD5, 0x00, 0x00, false, false };
const yacCrc8Params YAC_CRC8_GSM_A      = { 0x1D, 0x00, 0x00, false, false };
const yacCrc8Params YAC_CRC8_GSM_B      = { 0x49, 0x00, 0xFF, false, false };
const yacCrc8Params YAC_CRC8_HITAG      = { 0x1D, 0xFF, 0x00, false, false };
const yacCrc8Params YAC_CRC8_I_432_1    = { 0x07, 0x00, 0x55, false, false };
const yacCrc8Params YAC_CRC8_I_CODE     = { 0x1D, 0xFD, 0x00, false, false };
const yacCrc8Params YAC_CRC8_LTE        = { 0x9B, 0x00, 0x00, false, false };
const yacCrc8Params YAC_CRC8_MAXIM_DOW  = { 0x31, 0x00, 0x00, true,  true  };
const yacCrc8Params YAC_CRC8_MIFARE_MAD = { 0x1D, 0xC7, 0x00, false, false };
const yacCrc8Params YAC_CRC8_NRSC_5     = { 0x31, 0xFF, 0x00, false, false };
const yacCrc8Params YAC_CRC8_OPENSAFETY = { 0x2F, 0x00, 0x00, false, false };
const yacCrc8Params YAC_CRC8_ROHC       = { 0x07, 0xFF, 0x00, true,  true  };
const yacCrc8Params YAC_CRC8_SAE_J1850  = { 0x1D, 0xFF, 0xFF, false, false };
const yacCrc8Params YAC_CRC8_SMBUS      = { 0x07, 0x00, 0x00, false, false };
const yacCrc8Params YAC_CRC8_TECH_3250  = { 0x1D, 0xFF, 0x00, true,  true  };
const yacCrc8Params YAC_CRC8_WCDMA      = { 0x9B, 0x00, 0x00, true,  true  };
/* clang-format on */

uint8_t yacCrc8Reflect(uint8_t value)
{
    uint8_t reflected = 0;
    for (int i = 0; i < 8; i++)
    {
        reflected = (uint8_t)((reflected << 1) | (value & 1u));
        value >>= 1;
    }
    return reflected;
}

static uint8_t stepByte(uint8_t crc, uint8_t byte, uint8_t poly, bool reflected)
{
    crc ^= byte;
    for (int bit = 0; bit < 8; bit++)
    {
        if (reflected)
        {
            crc = (crc & 0x01u) ? (uint8_t)((crc >> 1) ^ poly) : (uint8_t)(crc >> 1);
        }
        else
        {
            crc = (crc & 0x80u) ? (uint8_t)((crc << 1) ^ poly) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

uint8_t yacCrc8Init(const yacCrc8Params *params)
{
    if (params == NULL)
    {
        return 0;
    }
    return params->refin ? yacCrc8Reflect(params->init) : params->init;
}

uint8_t yacCrc8Update(const yacCrc8Params *params, uint8_t state,
                      const uint8_t *data, size_t length)
{
    if (params == NULL || data == NULL)
    {
        return state;
    }
    const uint8_t poly = params->refin ? yacCrc8Reflect(params->poly) : params->poly;
    for (size_t i = 0; i < length; i++)
    {
        state = stepByte(state, data[i], poly, params->refin);
    }
    return state;
}

uint8_t yacCrc8Final(const yacCrc8Params *params, uint8_t state)
{
    if (params == NULL)
    {
        return 0;
    }
    if (params->refin != params->refout)
    {
        state = yacCrc8Reflect(state);
    }
    return (uint8_t)(state ^ params->xorout);
}

uint8_t yacCrc8(const yacCrc8Params *params, const uint8_t *data, size_t length)
{
    uint8_t state = yacCrc8Init(params);
    state = yacCrc8Update(params, state, data, length);
    return yacCrc8Final(params, state);
}

void yacCrc8TableInit(yacCrc8Table *table, const yacCrc8Params *params)
{
    if (table == NULL || params == NULL)
    {
        return;
    }
    table->params = *params;
    const uint8_t poly = params->refin ? yacCrc8Reflect(params->poly) : params->poly;
    for (unsigned i = 0; i < 256; i++)
    {
        table->table[i] = stepByte(0, (uint8_t)i, poly, params->refin);
    }
}

uint8_t yacCrc8TableUpdate(const yacCrc8Table *table, uint8_t state,
                           const uint8_t *data, size_t length)
{
    if (table == NULL || data == NULL)
    {
        return state;
    }
    /* For an 8-bit CRC the whole register is replaced by one lookup. */
    for (size_t i = 0; i < length; i++)
    {
        state = table->table[state ^ data[i]];
    }
    return state;
}

uint8_t yacCrc8WithTable(const yacCrc8Table *table, const uint8_t *data, size_t length)
{
    if (table == NULL)
    {
        return 0;
    }
    uint8_t state = yacCrc8Init(&table->params);
    state = yacCrc8TableUpdate(table, state, data, length);
    return yacCrc8Final(&table->params, state);
}
