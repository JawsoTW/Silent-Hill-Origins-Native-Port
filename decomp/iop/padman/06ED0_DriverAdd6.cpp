// padman 0x6ED0 DriverAdd6(): registers the built-in driver for controller type 6 (its Drv6* functions).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6ED0, DriverAdd6)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x6);
    static const uint16_t words[17] = {0x6E10, 0x6E40, 0x6E60, 0x6E80, 0x6E8C, 0x6E94, 0x6E9C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
