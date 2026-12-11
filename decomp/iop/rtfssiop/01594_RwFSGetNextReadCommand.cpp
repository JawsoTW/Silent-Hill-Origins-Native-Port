// rtfssiop 0x1594 RwFSGetNextReadCommand(command): finds the first open file that wants data and makes a disc read
// for it: g_readChunk sectors (fewer at the end of the file) into the ring's write slot (returns 1). A seek the EE
// asked for is done first (ring emptied, EE told). A file whose ring has no room for a chunk, or that is at its end,
// gets no read; if it is an async file at its end, the free count of the file in command (the last one handed out,
// not this one: kept as the original does it) is zeroed and the async thread woken. Returns 0 when nothing wants
// reading.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSFlushRingBuffer = 0x2460, RwFSSeekFile = 0x1AB0, RwFSEETransferNotifyCompletion = 0x0F94,
                          RwFSFileIsEOF = 0x1B44;

IOP_DECOMP(rtfssiop, 0x1594, RwFSGetNextReadCommand)
{
    const uint32_t cmd = arg(c, 0);
    frame(c, 0x20);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_maxFiles))); i++)
    {
        const uint32_t f = ld32(c, mod(c, g_files)) + i * 0x90;
        if (ld32(c, f + file::inUse) == 0 || ld32(c, f + file::wantData) == 0)
            continue;
        if (ld32(c, f + file::seekPending) != 0)
        {
            call(c, mod(c, RwFSFlushRingBuffer), f + file::ring);
            call(c, mod(c, RwFSSeekFile), f, ld32(c, f + file::seekTarget));
            st32(c, f + file::seekPending, 0);
            call(c, mod(c, RwFSEETransferNotifyCompletion), i, 0);
        }
        if (ld32(c, f + file::ring + ring::free) >= ld32(c, mod(c, g_readChunk)) &&
            call(c, mod(c, RwFSFileIsEOF), f) == 0)
        {
            st32(c, cmd + readcmd::file, f);
            st32(c, cmd + readcmd::sectors, ld32(c, mod(c, g_readChunk)));
            st32(c, cmd + readcmd::closes, ld32(c, f + file::closes));
            st32(c, cmd + readcmd::dest, ld32(c, f + file::buffer) + (ld32(c, f + file::ring + ring::write) << 11));
            const uint32_t left = ld32(c, f + file::sectors) - ld32(c, f + file::position);
            if (left < ld32(c, mod(c, g_readChunk)))
                st32(c, cmd + readcmd::sectors, left);
            if (ld32(c, f + file::keepWanting) == 0)
                st32(c, f + file::wantData, 0);
            ret(c, 1);
            return;
        }
        if (ld32(c, f + file::async) != 0 && call(c, mod(c, RwFSFileIsEOF), f) != 0)
        {
            st32(c, ld32(c, cmd + readcmd::file) + file::ring + ring::free, 0);
            if (ld32(c, mod(c, g_asyncActive)) != 0)
                call(c, mod(c, stub::WakeupThread), ld32(c, mod(c, g_asyncThread)));
        }
    }
    ret(c, 0);
}
