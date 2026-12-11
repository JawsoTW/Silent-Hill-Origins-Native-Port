// padman 0x159C PadSetActAlign(): sends the actuator alignment (+0x176, 6 bytes) as command bytes 3..8 (driver word +0x44). 1 when
// the reply came back in config mode (0xF3).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x159C, PadSetActAlign)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x0637C), 0xF3, p + 0x108); // driver word +0x44
    for (uint32_t i = 0; i < 6; ++i)
        st8(c, p + 0x10B + i, ld8(c, p + 0x176 + i));
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
            r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
