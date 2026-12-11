// cdvdstm 0x15DC CdvdstmStart(argc, ...): the module's entry point (export 0).
//   argc >= 0 (load): registers the "cdvdstm" exports and the "cdrom_stm" device (removing an old one first), then
//      gets cdvdman's interrupt event flag (sceCdSC(-11)). Returns 2 (resident), or 1 when either registration
//      failed (a failed AddDrv also runs DevDeinit).
//   argc < 0 (unload): refused (2) while sceCdSC(-1) says a stream is running; otherwise removes the device and
//      releases the exports (returns 1, unloaded; or 2, and the unloading mark cleared, when that failed with
//      anything but -213 "library not found").
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x15DC, CdvdstmStart)
{
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    const uint32_t f = frame(c, 0x20);
    saveRa(c, 0x1C);
    if (argc >= 0)
    {
        if (call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports)) != 0)
        {
            ret(c, 1);
            return;
        }
        call(c, mod(c, stub::DelDrv), mod(c, str_DevName));
        if (call(c, mod(c, stub::AddDrv), mod(c, g_device)) != 0)
        {
            call(c, mod(c, fn_DevDeinit), static_cast<uint32_t>(-11)); // (a0: left over, unused)
            ret(c, 1);
            return;
        }
        st32(c, mod(c, g_cdIntrEvent), call(c, mod(c, stub::sceCdSC), 0xFFFFFFF5u, f + 0x10));
        ret(c, 2);
        return;
    }
    if (call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, f + 0x10) != 0)
    {
        ret(c, 2);
        return;
    }
    st32(c, mod(c, g_inDelDrv), 1);
    call(c, mod(c, stub::DelDrv), mod(c, str_DevName));
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x14);
    const uint32_t released = call(c, mod(c, stub::ReleaseLibraryEntries), mod(c, g_exports));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x14));
    if (released == 0 || released == static_cast<uint32_t>(-213))
    {
        ret(c, 1);
        return;
    }
    st32(c, mod(c, g_inDelDrv), 0);
    ret(c, 2);
}
