// rtfssiop 0x1498 RwFSReadRequestCompleted(command): book-keeping after the read thread read sectors into a file's
// ring. Ignored when the file was closed since (its close count changed). Otherwise moves the file position on,
// fills the ring slots (the write position goes back to 0 at the end of the ring, it does not wrap the
// remainder), and when the ring still has room or the file has ended, wakes the async file thread if there is one.
// Then wakes the EE transfer thread (event bit 2); returns SetEventFlag's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSFileIsEOF = 0x1B44;

IOP_DECOMP(rtfssiop, 0x1498, RwFSReadRequestCompleted)
{
    const uint32_t cmd = arg(c, 0);
    const uint32_t f = ld32(c, cmd + readcmd::file);
    frame(c, 0x18);
    if (ld32(c, cmd + readcmd::closes) != ld32(c, f + file::closes))
        return; // returns nothing

    const uint32_t sectors = ld32(c, cmd + readcmd::sectors);
    st32(c, f + file::position, ld32(c, f + file::position) + sectors);
    st32(c, f + file::ring + ring::free, ld32(c, f + file::ring + ring::free) - sectors);
    st32(c, f + file::ring + ring::write, ld32(c, f + file::ring + ring::write) + sectors);
    if (ld32(c, f + file::ring + ring::write) >= ld32(c, mod(c, g_ringSectors)))
        st32(c, f + file::ring + ring::write, 0);

    bool roomOrEnd = true;
    if (ld32(c, f + file::ring + ring::free) == 0)
        roomOrEnd = call(c, mod(c, RwFSFileIsEOF), f) != 0;
    if (!roomOrEnd)
    {
        // ring full and more file to come
        const uint32_t thread = ld32(c, mod(c, g_asyncThread));
        if (thread != 0xFFFFFFFFu)
            call(c, mod(c, stub::WakeupThread), thread);
    }
    ret(c, call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 2));
}
