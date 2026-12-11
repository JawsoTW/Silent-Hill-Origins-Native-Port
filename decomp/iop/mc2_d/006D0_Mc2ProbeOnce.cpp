// mc2_d 0x06D0 Mc2ProbeOnce(): (port, slot): wakes a card up: authentication reset, authentication (secrman through sio2d),
// get terminator, set terminator 0x55, command 0xBF. 0 when a step fails, else 2 when the terminator query said 2
// (a card that is new to us), else 1.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x06D0, Mc2ProbeOnce)
{
    frame(c, 0x20);
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    if (call(c, mod(c, fn::AuthReset), port, slot) == 0)
        return ret(c, 0);
    const uint32_t cnum = call(c, mod(c, fn::SecrDevIdHandler), port, slot);
    if (call(c, mod(c, stub::Sio2dSecrAuthCard), port, slot, cnum) == 0)
        return ret(c, 0);
    const uint32_t t = call(c, mod(c, fn::GetTerminator), port, slot);
    if (t == 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::SetTerminator), port, slot, 0x55) == 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::CmdBF), port, slot, 0x55) == 0)
        return ret(c, 0);
    ret(c, t == 2 ? 2 : 1);
}
