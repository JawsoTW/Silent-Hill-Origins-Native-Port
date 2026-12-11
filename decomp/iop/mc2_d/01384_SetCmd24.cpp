// mc2_d 0x1384 SetCmd24(): (port, slot, value, i): puts {0x81, 0x24, value} in the transfer as command i.
// Command 0x24 (its answer is 0x86 bytes).
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1384, SetCmd24)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x24);
    st8(c, f + 0x1A, arg(c, 2));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 3, arg(c, 3), 0x86);
}
