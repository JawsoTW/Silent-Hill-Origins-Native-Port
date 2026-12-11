// sio2man 0x0BCC sio2_mtap_get_slot_max(port): how many slots the port has; 1 without a multitap hook.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0BCC, sio2_mtap_get_slot_max)
{
    frame(c, 0x18);
    if (const uint32_t hook = ld32(c, mod(c, g_mtapGetSlotMax)))
    {
        c.v0 = hook; // the original loads the hook into v0: a hook that sets no v0 returns its own address
        call(c, hook, arg(c, 0));
    }
    else
        ret(c, 1);
}
