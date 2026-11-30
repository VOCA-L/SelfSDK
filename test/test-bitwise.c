#include "test-check.h"
#include "yac.h"
#include "base/yac-types.h"
#include "base/utility/bitwise.h"

#include <stdint.h>
#include <string.h>

int main(void)
{
    yac_byte_t reg = 0xAA; /* 1010 1010 */
    YAC_BIT_SET(reg, 0);
    CHECK(reg == 0xAB);
    YAC_BIT_CLEAR(reg, 7);
    CHECK(reg == 0x2B);
    YAC_BIT_TOGGLE(reg, 2);
    CHECK(reg == 0x2F);
    CHECK(YAC_BIT_CHECK(reg, 5) == 1);
    CHECK(YAC_BIT_CHECK(reg, 4) == 0);

    /* Bits above 31 were undefined behaviour with SelfSDK's 1U mask. */
    uint64_t wide = 0;
    YAC_BIT_SET(wide, 40);
    CHECK(wide == (UINT64_C(1) << 40));
    CHECK(YAC_BIT_CHECK(wide, 40) == 1);
    YAC_BIT_SET(wide, 63);
    YAC_BIT_CLEAR(wide, 40);
    CHECK(wide == (UINT64_C(1) << 63));

    /* Clearing a bit must not touch the others in narrow types. */
    yac_word_t word = 0xFFFF;
    YAC_BIT_CLEAR(word, 15);
    CHECK(word == 0x7FFF);

    CHECK(strcmp(YAC_VERSION_STRING, "0.1.0") == 0);
    CHECK(YAC_VERSION_NUMBER == 100);
    return EXIT_SUCCESS;
}
