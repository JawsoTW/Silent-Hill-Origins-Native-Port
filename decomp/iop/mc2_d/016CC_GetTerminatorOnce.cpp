// mc2_d 0x16CC GetTerminatorOnce(): (port, slot): the terminator query. 0 when the transfer failed; 1 when answer bytes 3 and 4
// are both 0x55; else 2.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x16CC, GetTerminatorOnce)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetGetTerminator), arg(c, 0), arg(c, 1), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    const uint32_t r = mod(c, g_reply);
    if (ld8(c, r + 3) != 0x55)
        return ret(c, 2);
    ret(c, ld8(c, r + 4) == 0x55 ? 1 : 2);
}
