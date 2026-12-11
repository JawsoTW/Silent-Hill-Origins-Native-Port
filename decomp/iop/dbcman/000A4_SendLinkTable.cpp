// dbcman 0x00A4 SendLinkTable(): copies the 16-word link table (1 = that socket is linked to a device) to the EE address the EE gave
// with SetEeLinkAddr, by SIF DMA, and waits for the copy to finish. Returns 1, or 0 (after a debug print that is
// compiled out) when the EE has not said where its table is yet.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x00A4, SendLinkTable)
{
    const uint32_t f = frame(c, 0xA0);
    saveRa(c, 0x9C); // next to the interrupt state CpuSuspendIntr is given
    const uint32_t intrState = f + 0x90;
    st32(c, intrState, 0);
    const uint32_t eeAddr = ld32(c, mod(c, g_eeLinkAddr));
    if (eeAddr == 0)
    {
        call(c, mod(c, fn::DebugPrint), mod(c, s_dmaFailedCommon));
        return ret(c, 0);
    }
    const uint32_t dma = f + 0x10; // SifDmaTransfer {src, dest, size, attr}
    st32(c, dma + 0x4, eeAddr);
    st32(c, dma + 0x0, mod(c, g_eeLinks));
    st32(c, dma + 0x8, 0x80);
    st32(c, dma + 0xC, 0);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t id = call(c, mod(c, stub::sceSifSetDma), dma, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (id == 0)
        call(c, mod(c, stub::Kprintf), mod(c, s_dmaFailed));
    while (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id)) >= 0)
        call(c, mod(c, stub::DelayThread), 100);
    ret(c, 1);
}
