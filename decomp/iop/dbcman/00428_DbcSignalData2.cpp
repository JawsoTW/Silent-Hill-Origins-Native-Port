// dbcman 0x0428 DbcSignalData2(): library entry dbcSignalData2(depNo, ofs, src, size): like dbcSignalData, into EE buffer 0 at byte
// offset ofs (a multiple of 64). Returns 1, or 0 when the size or the offset is not aligned.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0428, DbcSignalData2)
{
    const uint32_t f = frame(c, 0x30);
    saveRa(c, 0x28); // next to the interrupt state CpuSuspendIntr is given
    const uint32_t intrState = f + 0x10;
    const uint32_t ofs = arg(c, 1), src = arg(c, 2), size = arg(c, 3);
    st32(c, intrState, 0);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), arg(c, 0)));
    if (s < 0)
        return ret(c, 1);
    if (size & 0x7F)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badSize2), size);
        return ret(c, 0);
    }
    if (ofs & 0x3F)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badOffset2), ofs);
        return ret(c, 0);
    }
    const uint32_t buffer = call(c, mod(c, fn::SocketBuffer), s, 0);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t dma = mod(c, g_dma2);
    st32(c, dma + 0x4, buffer + ofs);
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
