// rtfssiop 0x3C34 __rwaSemaphoreSignal(sema): SignalSema(sema->id), only when g_kernelMode is 2. Returns nothing
// (v0 is SignalSema's result, else as it was).
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3C34, rwaSemaphoreSignal)
{
    const uint32_t sema = arg(c, 0);
    frame(c, 0x18);
    RWASSERT(c, sema != 0, s_sema);
    if (ld32(c, mod(c, g_kernelMode)) == 2)
        ret(c, call(c, mod(c, stub::SignalSema), ld32(c, sema)));
}
