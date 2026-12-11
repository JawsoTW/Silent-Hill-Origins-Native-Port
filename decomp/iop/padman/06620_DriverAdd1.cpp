// padman 0x6620 DriverAdd1(): registers the built-in driver for controller type 1 (its Drv1* functions).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6620, DriverAdd1)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x1);
    static const uint16_t words[17] = {0x6570, 0x6598, 0x65B8, 0x65D8, 0x65E4, 0x65EC, 0x65F4, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
