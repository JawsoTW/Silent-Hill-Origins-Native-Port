// sio2man 0x0B54 sio2_mtap_change_slot(slots): selects multitap slots. slots holds 4 requested slots (one per port)
// followed by 4 results. With a multitap hook installed the hook does it. Without one only slot 0 (or -1, "don't
// care") can be chosen: each port's result is 1 for those and 0 otherwise. Returns 1 when every port succeeded.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0B54, sio2_mtap_change_slot)
{
    const uint32_t slots = arg(c, 0);
    frame(c, 0x18);
    if (const uint32_t hook = ld32(c, mod(c, g_mtapChangeSlot)))
    {
        call(c, hook, slots);
        return;
    }
    uint32_t allOk = 1;
    for (uint32_t port = 0; port < 4; ++port)
    {
        const uint32_t slot = ld32(c, slots + port * 4);
        if (slot + 1 < 2) // 0 or -1
            st32(c, slots + 0x10 + port * 4, 1);
        else
        {
            st32(c, slots + 0x10 + port * 4, 0);
            allOk = 0;
        }
    }
    ret(c, allOk);
}
