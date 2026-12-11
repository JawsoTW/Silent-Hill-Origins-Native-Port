// padman 0x7060 DriverAddE(): registers the built-in driver for controller type E (its DrvE* functions).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7060, DriverAddE)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0xE);
    static const uint16_t words[17] = {0x6F80, 0x6FC0, 0x6FE0, 0x7000, 0x700C, 0x7014, 0x701C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
