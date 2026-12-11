// sdrdrv 0x0F6C SdrTrans1Handler(): libsd's handler for DMA channel 1's transfer-done interrupt: sets 0x200 in g_eventFlags and wakes the
// callback thread. Returns 0.
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0F6C, SdrTrans1Handler)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eventFlags), ld32(c, mod(c, g_eventFlags)) | 0x200);
    call(c, mod(c, stub::iWakeupThread), ld32(c, mod(c, g_callbackThread)));
    ret(c, 0);
}
