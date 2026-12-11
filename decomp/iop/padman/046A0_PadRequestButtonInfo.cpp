// padman 0x46A0 PadRequestButtonInfo(): asks the pad's thread to send new button info (12 bytes from data): only when the pad is ready,
// has config mode, a model of at least 2 (+0xC2) and no request is running. 1 when asked.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x46A0, PadRequestButtonInfo)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1)), data = arg(c, 2);
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 || ld8(c, p + 0xC2) < 2 || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    for (uint32_t i = 0; i < 12; ++i)
        st8(c, p + 0xF8 + i, ld8(c, data + i));
    st16(c, p + 0x1B2, 7);
    st16(c, p + 0x17E, 2);
    st32(c, p + 0x1B4, ld32(c, p + 0x1A4));
    ret(c, 1);
}
