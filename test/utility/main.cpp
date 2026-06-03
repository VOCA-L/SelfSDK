#include <stdio.h>

#include "utility/bitwise.h"
#include "utility/crc/include/crc16.h"
#include "utility/crc/include/crc8.h"

int main()
{
  byte_t data[] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09 };

  /* CRC8 Test Logic */
  CRC8_t autosar_crc8_ctx;
  setCRC8(&autosar_crc8_ctx, CRC8_POLY_AUTOSAR, CRC8_INIT_AUTOSAR,
          false, false, 0x00);
  byte_t crc8 = calculateCRC8(&autosar_crc8_ctx, data, sizeof(data));

  printf("CRC8 (AUTOSAR): 0x%02X\n", crc8);

  /* CRC16 Test Logic */
  CRC16_t xmodem_crc16_ctx;
  setCRC16(&xmodem_crc16_ctx, CRC16_POLY_XMODEM, CRC16_INIT_XMODEM,
           false, false, 0x0000);

  word_t crc16 = calculateCRC16(&xmodem_crc16_ctx, data, sizeof(data));

  printf("CRC16 (XMODEM): 0x%04X\n", crc16);

  /* Bitwise Operations */
  byte_t value = 0b10101010;

  printf("Original Value: 0x%02X\n", value);
  printf("Bitwise SET with 5: 0x%02X\n", BIT_SET(value, 5));
  printf("Bitwise CLEAR with 0: 0x%02X\n", BIT_CLEAR(value, 0));
  printf("Bitwise CHECK with 7: 0x%02X\n", BIT_CHECK(value, 7));
  printf("Bitwise TOGGLE with 3: 0x%02X\n", BIT_TOGGLE(value, 3));

  return 0;
}
