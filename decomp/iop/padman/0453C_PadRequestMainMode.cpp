// padman 0x453C PadRequestMainMode(): asks the pad's thread to set main mode `mode` (with `lock`): only when the pad is ready, has config
// mode (+0xC0 >= 2), has that mode (< +0xC3) and no request is running. 1 when asked.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x453C, PadRequestMainMode)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const uint32_t mode = arg(c, 2), lock = arg(c, 3);
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 ||
        !(static_cast<int32_t>(mode) < static_cast<int32_t>(ld8(c, p + 0xC3))) || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    st8(c, p + 0x16A, mode);
    st8(c, p + 0x16B, lock);
    st16(c, p + 0x1B2, 4);
    st16(c, p + 0x17E, 2);
    st32(c, p + 0x1B4, ld32(c, p + 0x198));
    ret(c, 1);
}
