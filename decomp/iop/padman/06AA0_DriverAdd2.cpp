// padman 0x6AA0 DriverAdd2(): registers the built-in driver for controller type 2 (its Drv2* functions).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6AA0, DriverAdd2)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x2);
    static const uint16_t words[17] = {0x69E0, 0x6A10, 0x6A30, 0x6A50, 0x6A5C, 0x6A64, 0x6A6C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
