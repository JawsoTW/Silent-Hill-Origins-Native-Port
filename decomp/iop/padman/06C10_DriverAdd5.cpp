// padman 0x6C10 DriverAdd5(): registers the built-in driver for controller type 5 (its Drv5* functions).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6C10, DriverAdd5)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x5);
    static const uint16_t words[17] = {0x6B50, 0x6B80, 0x6BA0, 0x6BC0, 0x6BCC, 0x6BD4, 0x6BDC, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
