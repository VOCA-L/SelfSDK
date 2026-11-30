#include "crc16.h"

/*
 * Implementation notes
 *
 * SelfSDK reflected every input byte through a 256-byte table and then ran
 * the MSB-first algorithm. Here a reflected CRC (refin == true) runs the
 * LSB-first algorithm with the reflected polynomial instead, which is the
 * standard way: no per-byte reflection and no extra table.
 *
 * The internal state is therefore kept in "input orientation":
 *   refin == false : normal register (MSB first)
 *   refin == true  : reflected register (LSB first)
 * Final converts it to the requested output orientation and applies xorout.
 */

/* clang-format off */
const yacCrc16Params YAC_CRC16_ARC         = { 0x8005, 0x0000, 0x0000, true,  true  };
const yacCrc16Params YAC_CRC16_CCITT_FALSE = { 0x1021, 0xFFFF, 0x0000, false, false };
const yacCrc16Params YAC_CRC16_AUG_CCITT   = { 0x1021, 0x1D0F, 0x0000, false, false };
const yacCrc16Params YAC_CRC16_BUYPASS     = { 0x8005, 0x0000, 0x0000, false, false };
const yacCrc16Params YAC_CRC16_CDMA2000    = { 0xC867, 0xFFFF, 0x0000, false, false };
const yacCrc16Params YAC_CRC16_DDS_110     = { 0x8005, 0x800D, 0x0000, false, false };
const yacCrc16Params YAC_CRC16_DECT_R      = { 0x0589, 0x0000, 0x0001, false, false };
const yacCrc16Params YAC_CRC16_DECT_X      = { 0x0589, 0x0000, 0x0000, false, false };
const yacCrc16Params YAC_CRC16_DNP         = { 0x3D65, 0x0000, 0xFFFF, true,  true  };
const yacCrc16Params YAC_CRC16_EN_13757    = { 0x3D65, 0x0000, 0xFFFF, false, false };
const yacCrc16Params YAC_CRC16_GENIBUS     = { 0x1021, 0xFFFF, 0xFFFF, false, false };
const yacCrc16Params YAC_CRC16_MAXIM       = { 0x8005, 0x0000, 0xFFFF, true,  true  };
const yacCrc16Params YAC_CRC16_MCRF4XX     = { 0x1021, 0xFFFF, 0x0000, true,  true  };
const yacCrc16Params YAC_CRC16_RIELLO      = { 0x1021, 0xB2AA, 0x0000, true,  true  };
const yacCrc16Params YAC_CRC16_T10_DIF     = { 0x8BB7, 0x0000, 0x0000, false, false };
const yacCrc16Params YAC_CRC16_TELEDISK    = { 0xA097, 0x0000, 0x0000, false, false };
const yacCrc16Params YAC_CRC16_TMS37157    = { 0x1021, 0x89EC, 0x0000, true,  true  };
const yacCrc16Params YAC_CRC16_USB         = { 0x8005, 0xFFFF, 0xFFFF, true,  true  };
const yacCrc16Params YAC_CRC16_A           = { 0x1021, 0xC6C6, 0x0000, true,  true  };
const yacCrc16Params YAC_CRC16_KERMIT      = { 0x1021, 0x0000, 0x0000, true,  true  };
const yacCrc16Params YAC_CRC16_MODBUS      = { 0x8005, 0xFFFF, 0x0000, true,  true  };
const yacCrc16Params YAC_CRC16_X_25        = { 0x1021, 0xFFFF, 0xFFFF, true,  true  };
const yacCrc16Params YAC_CRC16_XMODEM      = { 0x1021, 0x0000, 0x0000, false, false };
/* clang-format on */

uint16_t yacCrc16Reflect(uint16_t value)
{
    uint16_t reflected = 0;
    for (int i = 0; i < 16; i++)
    {
        reflected = (uint16_t)((reflected << 1) | (value & 1u));
        value >>= 1;
    }
    return reflected;
}

/* Shift one byte through the register, bit by bit. */
static uint16_t stepByte(uint16_t crc, uint8_t byte, uint16_t poly, bool reflected)
{
    if (reflected)
    {
        crc ^= byte;
        for (int bit = 0; bit < 8; bit++)
        {
            crc = (crc & 1u) ? (uint16_t)((crc >> 1) ^ poly) : (uint16_t)(crc >> 1);
        }
    }
    else
    {
        crc ^= (uint16_t)(byte << 8);
        for (int bit = 0; bit < 8; bit++)
        {
            crc = (crc & 0x8000u) ? (uint16_t)((crc << 1) ^ poly) : (uint16_t)(crc << 1);
        }
    }
    return crc;
}

uint16_t yacCrc16Init(const yacCrc16Params *params)
{
    if (params == NULL)
    {
        return 0;
    }
    return params->refin ? yacCrc16Reflect(params->init) : params->init;
}

uint16_t yacCrc16Update(const yacCrc16Params *params, uint16_t state,
                        const uint8_t *data, size_t length)
{
    if (params == NULL || data == NULL)
    {
        return state;
    }
    const uint16_t poly = params->refin ? yacCrc16Reflect(params->poly) : params->poly;
    for (size_t i = 0; i < length; i++)
    {
        state = stepByte(state, data[i], poly, params->refin);
    }
    return state;
}

uint16_t yacCrc16Final(const yacCrc16Params *params, uint16_t state)
{
    if (params == NULL)
    {
        return 0;
    }
    /* The state is in input orientation; flip it only if output differs. */
    if (params->refin != params->refout)
    {
        state = yacCrc16Reflect(state);
    }
    return (uint16_t)(state ^ params->xorout);
}

uint16_t yacCrc16(const yacCrc16Params *params, const uint8_t *data, size_t length)
{
    uint16_t state = yacCrc16Init(params);
    state = yacCrc16Update(params, state, data, length);
    return yacCrc16Final(params, state);
}

void yacCrc16TableInit(yacCrc16Table *table, const yacCrc16Params *params)
{
    if (table == NULL || params == NULL)
    {
        return;
    }
    table->params = *params;
    const uint16_t poly = params->refin ? yacCrc16Reflect(params->poly) : params->poly;
    for (unsigned i = 0; i < 256; i++)
    {
        /* Table entry = register contribution of one byte fed into a zero register. */
        table->table[i] = stepByte(0, (uint8_t)i, poly, params->refin);
    }
}

uint16_t yacCrc16TableUpdate(const yacCrc16Table *table, uint16_t state,
                             const uint8_t *data, size_t length)
{
    if (table == NULL || data == NULL)
    {
        return state;
    }
    if (table->params.refin)
    {
        for (size_t i = 0; i < length; i++)
        {
            state = (uint16_t)((state >> 8) ^ table->table[(state ^ data[i]) & 0xFFu]);
        }
    }
    else
    {
        for (size_t i = 0; i < length; i++)
        {
            state = (uint16_t)((state << 8) ^ table->table[((state >> 8) ^ data[i]) & 0xFFu]);
        }
    }
    return state;
}

uint16_t yacCrc16WithTable(const yacCrc16Table *table, const uint8_t *data, size_t length)
{
    if (table == NULL)
    {
        return 0;
    }
    uint16_t state = yacCrc16Init(&table->params);
    state = yacCrc16TableUpdate(table, state, data, length);
    return yacCrc16Final(&table->params, state);
}
