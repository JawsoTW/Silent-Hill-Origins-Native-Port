// sio2man 0x0B44 sio2_mtap_update_slots_set(fn): installs the multitap hook behind sio2_mtap_update_slots (0 = none).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0B44, sio2_mtap_update_slots_set)
{
    st32(c, mod(c, g_mtapUpdateSlots), arg(c, 0));
}
