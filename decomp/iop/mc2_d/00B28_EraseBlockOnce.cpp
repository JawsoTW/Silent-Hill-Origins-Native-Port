// mc2_d 0x0B28 EraseBlockOnce(): (port, slot, page): set erase address + erase in one transfer; when both answered 0x55, asks
// "ready?" up to ten times, 1 ms apart. 1 once the card says it is ready, else 0.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0B28, EraseBlockOnce)
{
    frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    call(c, mod(c, fn::SetEraseAddr), port, slot, arg(c, 2), 0);
    call(c, mod(c, fn::SetEraseCmd), port, slot, 1);
    call(c, mod(c, fn::SetCmdCount), 2);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    const uint32_t r = mod(c, g_reply);
    if (ld8(c, r + 8) != 0x55 || ld8(c, r + kCmdSize + 3) != 0x55)
        return ret(c, 0);
    for (int n = 0; n < 10; ++n)
    {
        call(c, mod(c, stub::DelayThread), 1000);
        if (call(c, mod(c, fn::CardReady), port, slot, 0) == 1 && ld8(c, r + 3) == 0x55)
            return ret(c, 1);
    }
    ret(c, 0);
}
