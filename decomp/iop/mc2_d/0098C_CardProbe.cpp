// mc2_d 0x098C CardProbe(): (port, slot): sends SetCardProbe alone; 1 when the transfer went through and answer byte 0x3 is 0x55.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x098C, CardProbe)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetCardProbe), arg(c, 0), arg(c, 1), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    ret(c, ld8(c, mod(c, g_reply + 0x3)) == 0x55);
}
