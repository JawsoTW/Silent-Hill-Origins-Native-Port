// padman 0x45EC PadRequestActAlign(): asks the pad's thread to send a new actuator alignment (6 bytes from data): only when the pad is
// ready, has config mode and no request is running. 1 when asked.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x45EC, PadRequestActAlign)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1)), data = arg(c, 2);
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    for (uint32_t i = 0; i < 6; ++i)
        st8(c, p + 0x176 + i, ld8(c, data + i));
    st16(c, p + 0x17E, 2);
    st16(c, p + 0x1B2, 5);
    st32(c, p + 0x1B4, ld32(c, p + 0x19C));
    ret(c, 1);
}
