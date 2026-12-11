// sio2man 0x0C34 sio2_mtap_update_slots(): runs the multitap update hook if there is one. Returns the hook's
// result, or 0 without one (v0 still holds the empty hook).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0C34, sio2_mtap_update_slots)
{
    frame(c, 0x18);
    if (const uint32_t hook = ld32(c, mod(c, g_mtapUpdateSlots)))
    {
        c.v0 = hook; // the original loads the hook into v0: a hook that sets no v0 returns its own address
        call(c, hook, arg(c, 0));
    }
    else
        ret(c, 0);
}
