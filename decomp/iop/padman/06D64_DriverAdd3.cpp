// padman 0x6D64 DriverAdd3(): registers the built-in driver for controller type 3 (its Drv3* functions).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6D64, DriverAdd3)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x3);
    static const uint16_t words[17] = {0x6CC0, 0x6CE4, 0x6D04, 0x6D24, 0x6D30, 0x6D38, 0x6D40, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
