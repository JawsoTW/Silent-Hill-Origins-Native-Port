// padman 0x73C0 DriverAddF(): registers the built-in driver for controller type F (its DrvF* functions).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x73C0, DriverAddF)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0xF);
    static const uint16_t words[17] = {0x7110, 0x7144, 0x7164, 0x7184, 0x7190, 0x7198, 0x0000, 0x71A0, 0x71D8, 0x7210, 0x7248, 0x7280, 0x72B8, 0x72F0, 0x7324, 0x7358, 0x738C};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
