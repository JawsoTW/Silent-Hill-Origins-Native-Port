// rtfssiop 0x0D20 RwFSSeekEE(handle, offset, whence): the EE's seek request, in sectors (whence 0 = from the
// start, 1 = from the current sector, 2 = back from the end; anything else seeks to 0). A target already in the
// read-ahead ring (after the current sector, before the read position) is reached at once by using up the ring
// and telling the EE; any other target is left for the read thread. Returns 1, or 0 when a read or seek is
// already waiting.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSAdvanceRingBuffer = 0x2478, RwFSEETransferNotifyCompletion = 0x0F94;

IOP_DECOMP(rtfssiop, 0x0D20, RwFSSeekEE)
{
    const uint32_t handle = arg(c, 0);
    const uint32_t f = fileFromHandle(c, handle);
    const int32_t offset = static_cast<int32_t>(arg(c, 1));
    const uint32_t whence = arg(c, 2);
    frame(c, 0x28);
    uint32_t done = 0;
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
    if (ld32(c, f + file::readPending) == 0 && ld32(c, f + file::seekPending) == 0)
    {
        int32_t target = 0;
        if (whence == 2)
            target = static_cast<int32_t>(ld32(c, f + file::sectors) - offset);
        else if (whence == 0)
            target = offset;
        else if (whence == 1)
            target = static_cast<int32_t>(ld32(c, f + file::readPos) - 1 + offset);

        const int32_t current = static_cast<int32_t>(ld32(c, f + file::readPos));
        if (current < target && target < static_cast<int32_t>(ld32(c, f + file::position)))
        {
            call(c, mod(c, RwFSAdvanceRingBuffer), f + file::ring, target - current);
            const uint32_t now = ld32(c, f + file::readPos);
            st32(c, f + file::readPos, now + (target - now));
            call(c, mod(c, RwFSEETransferNotifyCompletion), handle - 1, ld32(c, f + file::readPos));
        }
        else
        {
            st32(c, f + file::seekPending, 1);
            st32(c, f + file::seekTarget, target);
        }
        call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 1);
        done = 1;
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
    ret(c, done);
}
