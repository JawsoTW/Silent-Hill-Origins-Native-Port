// dbcman 0x031C DbcSignalData(): library entry dbcSignalData(depNo, which, src, size): the driver sends size bytes (a multiple of
// 128) to EE buffer `which` (0 or 1) of the socket linked to its dep, by SIF DMA; the DMA lock is held until the
// copy ends (DmaDone). Returns 1 (also when the dep has no socket, or the DMA could not be queued) or 0 when the size
// is not a multiple of 128.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x031C, DbcSignalData)
{
    const uint32_t f = frame(c, 0x30);
    saveRa(c, 0x28); // next to the interrupt state CpuSuspendIntr is given
    const uint32_t intrState = f + 0x10;
    const uint32_t which = arg(c, 1), src = arg(c, 2), size = arg(c, 3);
    st32(c, intrState, 0);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), arg(c, 0)));
    if (s < 0)
        return ret(c, 1);
    if (size & 0x7F)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badSize), size);
        return ret(c, 0);
    }
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t dest = call(c, mod(c, fn::SocketBuffer), s, which);
    const uint32_t dma = mod(c, g_dma1);
    st32(c, dma + 0x4, dest);
    st32(c, dma + 0x0, src);
    st32(c, dma + 0x8, size);
    st32(c, dma + 0xC, 0);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t id = call(c, mod(c, stub::sceSifSetDmaIntr), dma, 1, mod(c, fn::DmaDone), 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (id == 0)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_setDmaFailed));
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    }
    ret(c, 1);
}
