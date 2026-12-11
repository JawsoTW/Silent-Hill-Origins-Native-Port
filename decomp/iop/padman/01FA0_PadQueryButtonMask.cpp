// padman 0x1FA0 PadQueryButtonMask(): asks for the button mask (driver word +0x34): +0xF4..+0xF7 = reply bytes 3..6 when the last
// reply byte is 0x5A, else 0. 1 whenever the exchange went through.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x1FA0, PadQueryButtonMask)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x0612C), 0xF3, p + 0x108); // driver word +0x34
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x130) == 0x5A)
        {
            for (uint32_t k = 0; k < 4; ++k)
                st8(c, p + 0xF4 + k, ld8(c, p + 0x12B + k));
        }
        else
        {
            for (uint32_t k = 0; k < 4; ++k)
                st8(c, p + 0xF4 + k, 0);
        }
        r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
