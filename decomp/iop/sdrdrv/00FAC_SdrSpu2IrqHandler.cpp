// sdrdrv 0x0FAC SdrSpu2IrqHandler(argument): libsd's SPU2 interrupt handler: sets 0x400 in g_eventFlags, keeps
// the argument (which cores raised it) for the EE and wakes the callback thread. Returns 0.
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0FAC, SdrSpu2IrqHandler)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eventFlags), ld32(c, mod(c, g_eventFlags)) | 0x400);
    st32(c, mod(c, g_eventIrqArg), arg(c, 0));
    call(c, mod(c, stub::iWakeupThread), ld32(c, mod(c, g_callbackThread)));
    ret(c, 0);
}
