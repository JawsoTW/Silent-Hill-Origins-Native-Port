// mc2_d 0x1540 SetTerminator(): (port, slot, value): sends SetSetTerminator alone; 1 when the transfer went through and answer byte 0x4 is 0x55.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1540, SetTerminator)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetSetTerminator), arg(c, 0), arg(c, 1), arg(c, 2), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    ret(c, ld8(c, mod(c, g_reply + 0x4)) == 0x55);
}
