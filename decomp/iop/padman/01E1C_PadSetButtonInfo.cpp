// padman 0x1E1C PadSetButtonInfo(): sends button-info entry `i` (+0xF8 + i) as command bytes 3 and 4 (i, value; driver word +0x3C).
// 1 when the reply was in config mode.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x1E1C, PadSetButtonInfo)
{
    frame(c, 0x30);
    const uint32_t i = arg(c, 0), p = arg(c, 1);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x06254), 0xF3, p + 0x108); // driver word +0x3C
    st8(c, p + 0x10B, i);
    st8(c, p + 0x10C, ld8(c, p + 0xF8 + i));
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
            r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
