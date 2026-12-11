// padman 0x1414 PadSetMainMode(): sets the main mode: +0x16A (mode) and +0x16B (lock) as command bytes 3 and 4 (driver word +0x40).
// 1 when the reply came back in config mode (0xF3).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x1414, PadSetMainMode)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x062E8), 0xF3, p + 0x108); // driver word +0x40
    st8(c, p + 0x10B, ld8(c, p + 0x16A));
    st8(c, p + 0x10C, ld8(c, p + 0x16B));
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
            r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
