#include "test-check.h"
#include "base/utility/crc/crc8.h"
#include "base/utility/crc/crc16.h"

#include <string.h>

static const uint8_t CHECK_INPUT[] = "123456789";
#define CHECK_LEN 9u

typedef struct { const char *name; const yacCrc16Params *params; uint16_t check; } Crc16Case;
typedef struct { const char *name; const yacCrc8Params *params; uint8_t check; } Crc8Case;

/* Check values from the CRC catalogue (CRC of ASCII "123456789"). */
static const Crc16Case CRC16_CASES[] = {
    { "ARC", &YAC_CRC16_ARC, 0xBB3D },           { "CCITT_FALSE", &YAC_CRC16_CCITT_FALSE, 0x29B1 },
    { "AUG_CCITT", &YAC_CRC16_AUG_CCITT, 0xE5CC }, { "BUYPASS", &YAC_CRC16_BUYPASS, 0xFEE8 },
    { "CDMA2000", &YAC_CRC16_CDMA2000, 0x4C06 }, { "DDS_110", &YAC_CRC16_DDS_110, 0x9ECF },
    { "DECT_R", &YAC_CRC16_DECT_R, 0x007E },     { "DECT_X", &YAC_CRC16_DECT_X, 0x007F },
    { "DNP", &YAC_CRC16_DNP, 0xEA82 },           { "EN_13757", &YAC_CRC16_EN_13757, 0xC2B7 },
    { "GENIBUS", &YAC_CRC16_GENIBUS, 0xD64E },   { "MAXIM", &YAC_CRC16_MAXIM, 0x44C2 },
    { "MCRF4XX", &YAC_CRC16_MCRF4XX, 0x6F91 },   { "RIELLO", &YAC_CRC16_RIELLO, 0x63D0 },
    { "T10_DIF", &YAC_CRC16_T10_DIF, 0xD0DB },   { "TELEDISK", &YAC_CRC16_TELEDISK, 0x0FB3 },
    { "TMS37157", &YAC_CRC16_TMS37157, 0x26B1 }, { "USB", &YAC_CRC16_USB, 0xB4C8 },
    { "A", &YAC_CRC16_A, 0xBF05 },               { "KERMIT", &YAC_CRC16_KERMIT, 0x2189 },
    { "MODBUS", &YAC_CRC16_MODBUS, 0x4B37 },     { "X_25", &YAC_CRC16_X_25, 0x906E },
    { "XMODEM", &YAC_CRC16_XMODEM, 0x31C3 },
};

static const Crc8Case CRC8_CASES[] = {
    { "AUTOSAR", &YAC_CRC8_AUTOSAR, 0xDF },       { "BLUETOOTH", &YAC_CRC8_BLUETOOTH, 0x26 },
    { "CDMA2000", &YAC_CRC8_CDMA2000, 0xDA },     { "DARC", &YAC_CRC8_DARC, 0x15 },
    { "DVB_S2", &YAC_CRC8_DVB_S2, 0xBC },         { "GSM_A", &YAC_CRC8_GSM_A, 0x37 },
    { "GSM_B", &YAC_CRC8_GSM_B, 0x94 },           { "HITAG", &YAC_CRC8_HITAG, 0xB4 },
    { "I_432_1", &YAC_CRC8_I_432_1, 0xA1 },       { "I_CODE", &YAC_CRC8_I_CODE, 0x7E },
    { "LTE", &YAC_CRC8_LTE, 0xEA },               { "MAXIM_DOW", &YAC_CRC8_MAXIM_DOW, 0xA1 },
    { "MIFARE_MAD", &YAC_CRC8_MIFARE_MAD, 0x99 }, { "NRSC_5", &YAC_CRC8_NRSC_5, 0xF7 },
    { "OPENSAFETY", &YAC_CRC8_OPENSAFETY, 0x3E }, { "ROHC", &YAC_CRC8_ROHC, 0xD0 },
    { "SAE_J1850", &YAC_CRC8_SAE_J1850, 0x4B },   { "SMBUS", &YAC_CRC8_SMBUS, 0xF4 },
    { "TECH_3250", &YAC_CRC8_TECH_3250, 0x97 },   { "WCDMA", &YAC_CRC8_WCDMA, 0x25 },
};

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

static int checkCrc16(const Crc16Case *c)
{
    /* One shot */
    uint16_t got = yacCrc16(c->params, CHECK_INPUT, CHECK_LEN);
    if (got != c->check) {
        fprintf(stderr, "CRC16 %s: got 0x%04X, expected 0x%04X\n", c->name, got, c->check);
        return 0;
    }
    /* Streaming in uneven chunks must match */
    uint16_t s = yacCrc16Init(c->params);
    s = yacCrc16Update(c->params, s, CHECK_INPUT, 2);
    s = yacCrc16Update(c->params, s, CHECK_INPUT + 2, 0);
    s = yacCrc16Update(c->params, s, CHECK_INPUT + 2, 7);
    if (yacCrc16Final(c->params, s) != c->check) {
        fprintf(stderr, "CRC16 %s: streaming mismatch\n", c->name);
        return 0;
    }
    /* Table driven must match */
    yacCrc16Table table;
    yacCrc16TableInit(&table, c->params);
    if (yacCrc16WithTable(&table, CHECK_INPUT, CHECK_LEN) != c->check) {
        fprintf(stderr, "CRC16 %s: table mismatch\n", c->name);
        return 0;
    }
    return 1;
}

static int checkCrc8(const Crc8Case *c)
{
    uint8_t got = yacCrc8(c->params, CHECK_INPUT, CHECK_LEN);
    if (got != c->check) {
        fprintf(stderr, "CRC8 %s: got 0x%02X, expected 0x%02X\n", c->name, got, c->check);
        return 0;
    }
    uint8_t s = yacCrc8Init(c->params);
    s = yacCrc8Update(c->params, s, CHECK_INPUT, 5);
    s = yacCrc8Update(c->params, s, CHECK_INPUT + 5, 4);
    if (yacCrc8Final(c->params, s) != c->check) {
        fprintf(stderr, "CRC8 %s: streaming mismatch\n", c->name);
        return 0;
    }
    yacCrc8Table table;
    yacCrc8TableInit(&table, c->params);
    if (yacCrc8WithTable(&table, CHECK_INPUT, CHECK_LEN) != c->check) {
        fprintf(stderr, "CRC8 %s: table mismatch\n", c->name);
        return 0;
    }
    return 1;
}

int main(void)
{
    int ok = 1;
    for (size_t i = 0; i < COUNT(CRC16_CASES); i++) ok &= checkCrc16(&CRC16_CASES[i]);
    for (size_t i = 0; i < COUNT(CRC8_CASES); i++) ok &= checkCrc8(&CRC8_CASES[i]);
    CHECK(ok);

    /* A custom parameter set where refin != refout (not in the catalogue
     * presets) must agree between the bitwise and table paths. */
    const yacCrc16Params mixed = { 0x1021, 0xFFFF, 0x0000, true, false };
    yacCrc16Table mixed_table;
    yacCrc16TableInit(&mixed_table, &mixed);
    CHECK(yacCrc16(&mixed, CHECK_INPUT, CHECK_LEN) ==
          yacCrc16WithTable(&mixed_table, CHECK_INPUT, CHECK_LEN));
    CHECK(yacCrc16(&mixed, CHECK_INPUT, CHECK_LEN) ==
          yacCrc16Reflect(yacCrc16(&YAC_CRC16_MCRF4XX, CHECK_INPUT, CHECK_LEN)));

    /* Empty input returns init processed by Final */
    CHECK(yacCrc16(&YAC_CRC16_CCITT_FALSE, NULL, 0) == 0xFFFF);
    CHECK(yacCrc8(&YAC_CRC8_AUTOSAR, NULL, 0) == 0x00);
    CHECK(yacCrc16(NULL, CHECK_INPUT, CHECK_LEN) == 0);

    CHECK(yacCrc16Reflect(0x0001) == 0x8000);
    CHECK(yacCrc8Reflect(0x01) == 0x80);
    return EXIT_SUCCESS;
}
