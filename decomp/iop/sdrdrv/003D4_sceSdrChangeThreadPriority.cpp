// sdrdrv 0x03D4 sceSdrChangeThreadPriority(main, callback) (export 4, also RPC 0x8F10): moves the RPC server
// thread to priority main and the callback thread to callback (raised to main when numerically below it, with a
// message). Both must be 9 to 0x7B, else returns -403 (0xFFFFFE6D). The calling thread runs at priority 8 meanwhile
// and is put back to the priority ReferThreadStatus reported. Returns 0, or ChangeThreadPriority's negative result
// (the caller's priority is then left at 8).
// Quirks kept: g_mainPriority is never updated, and g_callbackPriority only when there is no callback thread.
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x03D4, sceSdrChangeThreadPriority)
{
    const uint32_t mainPriority = arg(c, 0);
    uint32_t callbackPriority = arg(c, 1);
    const uint32_t status = frame(c, 0x68) + 0x10; // iop_thread_info_t
    saveRa(c, 0x60);
    if (!validPriority(mainPriority) || !validPriority(callbackPriority))
    {
        ret(c, static_cast<uint32_t>(-403));
        return;
    }
    if (static_cast<int32_t>(callbackPriority) < static_cast<int32_t>(mainPriority))
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_error));
        callbackPriority = mainPriority;
        call(c, mod(c, stub::Kprintf), mod(c, s_cbHigher));
    }
    call(c, mod(c, stub::ReferThreadStatus), 0, status);
    call(c, mod(c, stub::ChangeThreadPriority), 0, 8);
    if (static_cast<int32_t>(ld32(c, mod(c, g_mainThread))) > 0)
    {
        if (static_cast<int32_t>(call(c, mod(c, stub::ChangeThreadPriority), ld32(c, mod(c, g_mainThread)),
                                      mainPriority)) < 0)
            return; // v0: the error
    }
    if (static_cast<int32_t>(ld32(c, mod(c, g_callbackThread))) > 0)
    {
        if (static_cast<int32_t>(call(c, mod(c, stub::ChangeThreadPriority), ld32(c, mod(c, g_callbackThread)),
                                      callbackPriority)) < 0)
            return;
    }
    else
        st32(c, mod(c, g_callbackPriority), callbackPriority);
    call(c, mod(c, stub::ChangeThreadPriority), 0, ld32(c, status + 0x20)); // its current priority
    ret(c, 0);
}
