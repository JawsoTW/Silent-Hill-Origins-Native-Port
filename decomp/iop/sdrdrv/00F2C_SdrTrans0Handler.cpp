// sdrdrv 0x0F2C SdrTrans0Handler(): libsd's handler for DMA channel 0's transfer-done interrupt: sets 0x100 in g_eventFlags and wakes the
// callback thread. Returns 0.
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0F2C, SdrTrans0Handler)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eventFlags), ld32(c, mod(c, g_eventFlags)) | 0x100);
    call(c, mod(c, stub::iWakeupThread), ld32(c, mod(c, g_callbackThread)));
    ret(c, 0);
}
