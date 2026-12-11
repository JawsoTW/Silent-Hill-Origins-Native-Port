// libsd 0x3340 SifSendAndWait(dest, src, size): sends size bytes from IOP src to EE dest over SIF DMA (one
// SifDmaTransfer {src, dest, size, attr 0} on the stack, queued with interrupts off) and waits for it to finish.
// Returns -1 when the DMA couldn't be queued (or, never in practice, after 2^31 polls), else 0.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3340, SifSendAndWait)
{
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38);
    const uint32_t transfer = f + 0x10, intrState = f + 0x20;
    st32(c, transfer + 4, arg(c, 0));
    st32(c, transfer + 0, arg(c, 1));
    st32(c, transfer + 8, arg(c, 2));
    st32(c, transfer + 0xC, 0);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t id = call(c, mod(c, stub::sceSifSetDma), transfer, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (id == 0)
    {
        ret(c, 0xFFFFFFFFu);
        return;
    }
    for (int32_t polls = 0;;)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const int32_t status = static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        polls = static_cast<int32_t>(static_cast<uint32_t>(polls) + 1);
        if (status < 0)
            break;
        if (polls < 0)
        {
            ret(c, 0xFFFFFFFFu);
            return;
        }
    }
    ret(c, 0);
}
