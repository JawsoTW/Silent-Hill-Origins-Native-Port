// rtfssiop 0x124C RwFSTransferToEE(transfer): DMAs the job's sectors from the file's ring buffer to the EE. A job
// that runs past the end of the ring goes as two DMAs (the end of the ring, then from slot 0); only the last one
// is waited for. Returns the final sceSifDmaStat result (negative: done).
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x124C, RwFSTransferToEE)
{
    const uint32_t t = arg(c, 0);
    const uint32_t fr = frame(c, 0x38);
    const uint32_t oldState1 = fr + 0x20, dma = fr + 0x24, oldState2 = fr + 0x34; // sceSifDmaData dma
    st32(c, dma + 0xC, 0); // dma.attr

    const uint32_t ringSize = ld32(c, mod(c, g_ringSectors));
    const uint32_t start = ld32(c, t + xfer::start);
    if (ringSize < start + ld32(c, t + xfer::sectors))
    {
        const uint32_t bytes = (ringSize - start) << 11;
        st32(c, dma + 0x0, ld32(c, ld32(c, t + xfer::file) + file::buffer) + (start << 11)); // src
        st32(c, dma + 0x4, ld32(c, t + xfer::dest));                                       // dest
        st32(c, dma + 0x8, bytes);                                                         // size
        call(c, mod(c, stub::CpuSuspendIntr), oldState1);
        call(c, mod(c, stub::sceSifSetDma), dma, 1);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState1));
        st32(c, t + xfer::dest, ld32(c, t + xfer::dest) + bytes);
        st32(c, t + xfer::sectors,
             ld32(c, t + xfer::sectors) - (ld32(c, mod(c, g_ringSectors)) - ld32(c, t + xfer::start)));
        st32(c, t + xfer::start, 0);
    }
    st32(c, dma + 0x0, ld32(c, ld32(c, t + xfer::file) + file::buffer) + (ld32(c, t + xfer::start) << 11));
    st32(c, dma + 0x4, ld32(c, t + xfer::dest));
    st32(c, dma + 0x8, ld32(c, t + xfer::sectors) << 11);
    call(c, mod(c, stub::CpuSuspendIntr), oldState2);
    const uint32_t id = call(c, mod(c, stub::sceSifSetDma), dma, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState2));
    uint32_t status;
    do
        status = call(c, mod(c, stub::sceSifDmaStat), id);
    while (static_cast<int32_t>(status) >= 0);
    ret(c, status);
}
