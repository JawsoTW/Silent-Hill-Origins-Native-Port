// padman 0x0000 PadTakeActRequest(): the pad's two actuator request slots (+0x80 and +0xA0, 0x20 bytes each: +0 counter, +4 pending, +0xC
// the six bytes): takes the one with the larger counter (+0xA0 unless +0x80's is larger or equal) and, when it is
// pending, hands its bytes to PadSetActDirect and clears it. Returns which slot (0 or 1).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0000, PadTakeActRequest)
{
    frame(c, 0x20);
    const uint32_t p = arg(c, 0);
    const uint32_t which = ld32(c, p + 0x80) < ld32(c, p + 0xA0) ? 1 : 0;
    const uint32_t r = p + 0x80 + which * 0x20;
    if (ld32(c, r + 0x4) != 0)
    {
        call(c, mod(c, 0x0447C), ld16(c, p + 0x1AC), ld16(c, p + 0x1AE), r + 0xC); // PadSetActDirect
        st32(c, r + 0x4, 0);
    }
    ret(c, which);
}
