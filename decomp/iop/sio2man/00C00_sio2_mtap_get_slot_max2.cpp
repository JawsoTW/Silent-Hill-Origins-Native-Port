// sio2man 0x0C00 sio2_mtap_get_slot_max2(port): the same as sio2_mtap_get_slot_max through the second hook;
// 1 without one.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0C00, sio2_mtap_get_slot_max2)
{
    frame(c, 0x18);
    if (const uint32_t hook = ld32(c, mod(c, g_mtapGetSlotMax2)))
    {
        c.v0 = hook; // the original loads the hook into v0: a hook that sets no v0 returns its own address
        call(c, hook, arg(c, 0));
    }
    else
        ret(c, 1);
}
