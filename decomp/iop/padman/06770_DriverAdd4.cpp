// padman 0x6770 DriverAdd4(): registers the built-in driver for controller type 4 (its Drv4* functions).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6770, DriverAdd4)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x4);
    static const uint16_t words[17] = {0x66D0, 0x66F0, 0x6710, 0x6730, 0x673C, 0x6744, 0x674C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
