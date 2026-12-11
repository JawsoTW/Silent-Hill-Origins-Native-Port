// padman 0x1C78 PadQueryMode(): asks for mode `i` (driver word +0x30) and keeps its id (reply bytes 5 and 6, big end first) at
// +0xE8 + i*2. 1 when the reply was in config mode.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x1C78, PadQueryMode)
{
    frame(c, 0x30);
    const uint32_t i = arg(c, 0), p = arg(c, 1);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x06098), 0xF3, p + 0x108); // driver word +0x30
    st8(c, p + 0x10B, i);
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
        {
            r = 1;
            st16(c, p + (i << 1) + 0xE8, ld8(c, p + 0x12E) + (ld8(c, p + 0x12D) << 8));
        }
    }
    exchangeDone(c, p);
    ret(c, r);
}
