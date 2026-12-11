// padman 0x4768 PadRequestMode(): library entry: asks the pad thread of an open, configurable pad (state 1, at least 2 modes, actuator
// info bit 2) to switch modes: the request word (mode << 6 | 0x3F) goes to +0xF0 and twelve 2s to +0xF8, request 6.
// Returns 1, or 0 when the pad cannot take it now (or a request is already running).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4768, PadRequestMode)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const uint32_t mode = arg(c, 2);
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 || !(ld8(c, p + 0xC2) & 2) || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    const uint32_t w = (mode << 6) | 0x3F;
    st8(c, p + 0xF1, w >> 8);
    st8(c, p + 0xF2, w >> 16);
    st8(c, p + 0xF0, w);
    st8(c, p + 0xF3, w >> 24);
    for (int32_t i = 11; i >= 0; --i)
        st8(c, p + 0xF8 + i, 2);
    st16(c, p + 0x1B2, 6);
    st16(c, p + 0x17E, 2);
    st32(c, p + 0x1B4, ld32(c, p + 0x1A0));
    ret(c, 1);
}
