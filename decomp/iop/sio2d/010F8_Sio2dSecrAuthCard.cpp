// sio2d 0x10F8 Sio2dSecrAuthCard(port, slot, cnum) (export 12): secrman's SecrAuthCard (memory-card
// authentication) under g_secrSema. Returns its result.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x10F8, Sio2dSecrAuthCard)
{
    homeArgs(c, 3);
    frame(c, 0x20);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_secrSema)));
    const uint32_t result = call(c, mod(c, stub::SecrAuthCard), arg(c, 0), arg(c, 1), arg(c, 2));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_secrSema)));
    ret(c, result);
}
