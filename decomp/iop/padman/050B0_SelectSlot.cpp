// padman 0x50B0 SelectSlot(): points the multitaps of the ports with an active exchange in `slot` at that slot. Returns 1, or 0
// when neither port has one (nothing is changed then).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x50B0, SelectSlot)
{
    frame(c, 0x18);
    const uint32_t slot = arg(c, 0);
    const uint32_t m = mod(c, g_mtapSlots);
    for (int i = 0; i < 4; ++i)
        st32(c, m + i * 4, static_cast<uint32_t>(-1));
    if (ld32(c, tdAt(c, 0, slot) + td::active) == 0 && ld32(c, tdAt(c, 1, slot) + td::active) == 0)
        return ret(c, 0);
    if (ld32(c, tdAt(c, 0, slot) + td::active) == 1)
        st32(c, m + 0, slot);
    if (ld32(c, tdAt(c, 1, slot) + td::active) == 1)
        st32(c, m + 4, slot);
    call(c, mod(c, stub::sio2_mtap_change_slot), m);
    ret(c, 1);
}
