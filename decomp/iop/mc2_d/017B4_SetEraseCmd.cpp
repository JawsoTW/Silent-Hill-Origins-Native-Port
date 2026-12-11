// mc2_d 0x17B4 SetEraseCmd(): (port, slot, i): puts {0x81, 0x82} in the transfer as command i.
// The erase command (0x82, after SetEraseAddr).
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x17B4, SetEraseCmd)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x82);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 2, arg(c, 2), 0x4);
}
