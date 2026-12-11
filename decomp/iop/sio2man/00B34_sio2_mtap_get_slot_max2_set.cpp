// sio2man 0x0B34 sio2_mtap_get_slot_max2_set(fn): installs the multitap hook behind sio2_mtap_get_slot_max2 (0 = none).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0B34, sio2_mtap_get_slot_max2_set)
{
    st32(c, mod(c, g_mtapGetSlotMax2), arg(c, 0));
}
