// padman 0x447C PadSetActDirect(): sets the actuator values (6 bytes) of the pad at port, slot when it is not a plain pad (+0xC0 != 1) but is
// ready (+0x1B0 == 1), after limiting the power. 1 when set.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x447C, PadSetActDirect)
{
    frame(c, 0x20);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), data = arg(c, 2);
    const uint32_t p = padAt(c, port, slot);
    if (ld8(c, p + 0xC0) == 1 || ld16(c, p + 0x1B0) != 1)
        return ret(c, 0);
    call(c, mod(c, fn::ActLimitPower), port, slot, data);
    for (uint32_t i = 0; i < 6; ++i)
        st8(c, p + 0x16C + i, ld8(c, data + i));
    st16(c, p + 0x174, 6);
    ret(c, 1);
}
