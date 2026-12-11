// padman 0x214C PadSetButtonMask(): sends the button mask (+0xF0, 4 bytes) as command bytes 3..6 (driver word +0x38). 1 when the reply
// was in config mode.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x214C, PadSetButtonMask)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x061C0), 0xF3, p + 0x108); // driver word +0x38
    for (uint32_t i = 0; i < 4; ++i)
        st8(c, p + 0x10B + i, ld8(c, p + 0xF0 + i));
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
            r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
