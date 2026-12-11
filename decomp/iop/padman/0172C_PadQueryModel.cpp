// padman 0x172C PadQueryModel(): asks the pad for its model info (driver word +0x24) and keeps it at +0xC2..+0xC6 (+0xC3 mode count,
// +0xC5 actuator count, +0xC6 combination count, each at most 4). 1 when the reply was in config mode.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x172C, PadQueryModel)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x05EDC), 0xF3, p + 0x108); // driver word +0x24
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
        {
            const uint32_t acts = ld8(c, p + 0x12E);
            st8(c, p + 0xC5, acts);
            st8(c, p + 0xC2, ld8(c, p + 0x12B));
            st8(c, p + 0xC3, ld8(c, p + 0x12C));
            st8(c, p + 0xC4, ld8(c, p + 0x12D));
            st8(c, p + 0xC6, ld8(c, p + 0x12F));
            if ((acts & 0xFF) >= 4)
                st8(c, p + 0xC5, 4);
            if (ld8(c, p + 0xC6) >= 4)
                st8(c, p + 0xC6, 4);
            r = 1;
            if (ld8(c, p + 0xC3) >= 4)
                st8(c, p + 0xC3, 4);
        }
    }
    exchangeDone(c, p);
    ret(c, r);
}
