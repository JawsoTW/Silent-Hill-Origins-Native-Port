// cdvdstm 0x0000 vCancelAlarm(handler, arg): CancelAlarm, or iCancelAlarm when called from an interrupt.
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0000, vCancelAlarm)
{
    const uint32_t handler = arg(c, 0), argument = arg(c, 1);
    frame(c, 0x20);
    saveRa(c, 0x18);
    if (call(c, mod(c, stub::QueryIntrContext)) != 0)
        call(c, mod(c, stub::iCancelAlarm), handler, argument);
    else
        call(c, mod(c, stub::CancelAlarm), handler, argument);
}
