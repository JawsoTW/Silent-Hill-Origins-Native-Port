// libsd 0x00B0 LibsdStart(): the module's entry point (export 0). Registers the "libsd" export table, then sets
// up the SPU2 bus timing (InitHardware) and the driver's state (InitState). Returns 0 (stay resident), or 1 when
// the registration failed.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x00B0, LibsdStart)
{
    const uint32_t intrState = frame(c, 0x20) + 0x10;
    saveRa(c, 0x1C);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t registered = call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (registered != 0)
    {
        ret(c, 1);
        return;
    }
    call(c, mod(c, fn_InitHardware));
    call(c, mod(c, fn_InitState));
    ret(c, 0);
}
