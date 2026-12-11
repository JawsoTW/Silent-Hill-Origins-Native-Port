// padman 0x48F8 PadSlotMax(): library entry: how many slots a port has (sio2man's multitap answer).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x48F8, PadSlotMax)
{
    frame(c, 0x18);
    call(c, mod(c, stub::sio2_mtap_get_slot_max), arg(c, 0));
}
