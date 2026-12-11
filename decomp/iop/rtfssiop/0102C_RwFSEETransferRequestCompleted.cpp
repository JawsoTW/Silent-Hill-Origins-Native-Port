// rtfssiop 0x102C RwFSEETransferRequestCompleted(transfer): book-keeping after a DMA job went to the EE: moves the
// file on, frees the ring slots, and advances the EE read. When the read is finished, or the ring is empty at the
// end of the file, the read is closed and the EE told. Always wakes the read thread (event bit 1); returns
// SetEventFlag's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSAdvanceRingBuffer = 0x2478, RwFSEETransferNotifyCompletion = 0x0F94,
                          RwFSFileIsEOF = 0x1B44;

IOP_DECOMP(rtfssiop, 0x102C, RwFSEETransferRequestCompleted)
{
    const uint32_t t = arg(c, 0);
    const uint32_t f = ld32(c, t + xfer::file);
    frame(c, 0x20);
    st32(c, f + file::readPos, ld32(c, f + file::readPos) + ld32(c, t + xfer::sectors));
    call(c, mod(c, RwFSAdvanceRingBuffer), f + file::ring, ld32(c, t + xfer::sectors));
    st32(c, f + file::readSectors, ld32(c, f + file::readSectors) - ld32(c, t + xfer::sectors));
    st32(c, f + file::readDest, ld32(c, f + file::readDest) + (ld32(c, t + xfer::sectors) << 11));

    if (ld32(c, f + file::readSectors) == 0)
    {
        st32(c, f + file::readPending, 0);
        st32(c, f + file::eeAck, 0);
        call(c, mod(c, RwFSEETransferNotifyCompletion), ld32(c, t + xfer::index), 0);
    }
    else if (ld32(c, f + file::ring + ring::free) == ld32(c, mod(c, g_ringSectors)) &&
             call(c, mod(c, RwFSFileIsEOF), f) != 0)
    {
        st32(c, f + file::readPending, 0);
        st32(c, f + file::eeAck, 0);
        call(c, mod(c, RwFSEETransferNotifyCompletion), ld32(c, t + xfer::index), ld32(c, f + file::readSectors));
    }
    ret(c, call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 1));
}
