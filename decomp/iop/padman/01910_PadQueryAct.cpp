// padman 0x1910 PadQueryAct(): asks for actuator `i`'s info (driver word +0x28) and keeps its 4 bytes at +0xC8 + i*4. 1 when the
// reply was in config mode.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x1910, PadQueryAct)
{
    frame(c, 0x30);
    const uint32_t i = arg(c, 0), p = arg(c, 1);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x05F70), 0xF3, p + 0x108); // driver word +0x28
    st8(c, p + 0x10B, i);
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
        {
            const uint32_t q = p + i * 4;
            for (uint32_t k = 0; k < 4; ++k)
                st8(c, q + 0xC8 + k, ld8(c, p + 0x12D + k));
            r = 1;
        }
    }
    exchangeDone(c, p);
    ret(c, r);
}
