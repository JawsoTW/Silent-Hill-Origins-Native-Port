// padman 0x64C4 DriverAdd0(): registers the built-in driver for controller type 0 (its Drv0* functions).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x64C4, DriverAdd0)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x0);
    static const uint16_t words[17] = {0x6410, 0x6430, 0x6450, 0x6480, 0x6470, 0x6478, 0x64BC, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
