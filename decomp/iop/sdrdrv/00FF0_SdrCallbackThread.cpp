// sdrdrv 0x0FF0 SdrCallbackThread(): the callback thread (started by RPC 0xE620). Clears g_eventFlags, binds
// g_eeClient to the EE's server 0x80000704 (retrying after a short busy wait until the EE has it), then runs
// SdrCallbackLoop. When sceSifBindRpc fails it prints "error" and hangs (the original jumps to itself).
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0FF0, SdrCallbackThread)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eventFlags), 0);
    do
    {
        if (static_cast<int32_t>(call(c, mod(c, stub::sceSifBindRpc), mod(c, g_eeClient), 0x80000704u, 0)) < 0)
        {
            call(c, mod(c, stub::Kprintf), mod(c, s_bindError));
            for (;;)
                c.m.r32(mod(c, g_eeClientServer)); // the original spins here for ever (j to itself)
        }
        // the original counts a register down from 0x270F to -1 here (a delay with no other effect)
    } while (ld32(c, mod(c, g_eeClientServer)) == 0);
    call(c, mod(c, fn_SdrCallbackLoop));
    ret(c, 0);
}
