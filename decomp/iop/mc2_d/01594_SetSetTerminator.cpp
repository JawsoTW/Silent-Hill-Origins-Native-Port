// mc2_d 0x1594 SetSetTerminator(): (port, slot, value, i): puts {0x81, 0x27, value} in the transfer as command i.
// The "set terminator" command (0x27).
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1594, SetSetTerminator)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x27);
    st8(c, f + 0x1A, arg(c, 2));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 3, arg(c, 3), 0x5);
}
