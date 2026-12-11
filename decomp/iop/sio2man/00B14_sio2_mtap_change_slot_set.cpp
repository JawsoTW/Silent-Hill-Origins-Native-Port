// sio2man 0x0B14 sio2_mtap_change_slot_set(fn): installs the multitap hook behind sio2_mtap_change_slot (0 = none).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0B14, sio2_mtap_change_slot_set)
{
    st32(c, mod(c, g_mtapChangeSlot), arg(c, 0));
}
