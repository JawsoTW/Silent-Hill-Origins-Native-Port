// rtfssiop 0x111C RwFSGetNextEETransferCommand(transfer): finds the first open file with an EE read waiting and
// sectors ready in its ring, and fills transfer with a DMA job for as many of them as the read still needs
// (returns 1). On the way, reads the EE has already answered are closed, and files with an empty ring ask the
// read thread for data. Returns 0 when there is nothing to send.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSEETransferNotifyCompletion = 0x0F94;

IOP_DECOMP(rtfssiop, 0x111C, RwFSGetNextEETransferCommand)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x20);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_maxFiles))); i++)
    {
        const uint32_t f = ld32(c, mod(c, g_files)) + i * 0x90;
        if (ld32(c, f + file::inUse) == 0 || ld32(c, f + file::readPending) == 0)
            continue;
        if (ld32(c, f + file::eeAck) != 0)
        {
            st32(c, f + file::eeAck, 0);
            st32(c, f + file::readPending, 0);
            call(c, mod(c, RwFSEETransferNotifyCompletion), i, ld32(c, f + file::readSectors));
            continue;
        }
        const uint32_t ready = ld32(c, mod(c, g_ringSectors)) - ld32(c, f + file::ring + ring::free);
        if (ready == 0)
        {
            st32(c, f + file::wantData, 1);
            call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 1);
            continue;
        }
        uint32_t sectors = ld32(c, f + file::readSectors);
        if (sectors >= ready)
            sectors = ready;
        st32(c, t + xfer::index, i);
        st32(c, t + xfer::file, f);
        st32(c, t + xfer::start, ld32(c, f + file::ring + ring::read));
        st32(c, t + xfer::sectors, sectors);
        st32(c, t + xfer::dest, ld32(c, f + file::readDest));
        ret(c, 1);
        return;
    }
    ret(c, 0);
}
