// sio2d 0x17F8 Sio2dMcResult(port, slot, reply, length): copies length bytes of the memory-card reply. Returns 1
// when a card answered (reply byte 3 is 0x2B), else 0.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x17F8, Sio2dMcResult)
{
    homeArgs(c, 4);
    frame(c, 0x20);
    const uint32_t reply = arg(c, 2), length = arg(c, 3);
    call(c, mod(c, stub::memcpy), reply, mod(c, g_mcOut), length);
    ret(c, ld8(c, reply + 3) == 0x2B ? 1 : 0);
}
