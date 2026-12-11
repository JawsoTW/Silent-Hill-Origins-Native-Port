// rwa 0xE3D8 BufferRingStop(Ring *ring): stops a ring (+4 = 2), takes its filler off the channel, then cancels its
// handed-out blocks (count at +0x30) from the read position (+0x2A) on. A block already moving (DmaBlockCancel
// returns 4) gets BlockDoneWakeup as its done callback, the ring remembering the old one (+0x48) and this thread
// (+0x44), and the thread sleeps until the transfer ends. Then the ring is off (+4 = 3). v0 is whatever the last
// call left.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t DmaBlockCancel = 0xC55C, FillerRemove = 0xDEAC, BlockDoneWakeup = 0xE394;

IOP_DECOMP(rwa, 0xE3D8, BufferRingStop)
{
    const uint32_t ring = arg(c, 0);
    const uint32_t state = frame(c, 0x30) + 0x2C;
    st32(c, ring + 4, 2);
    call(c, mod(c, FillerRemove), ring + 0x14);
    uint32_t pos = ld16(c, ring + 0x2A);
    for (uint32_t left = ld32(c, ring + 0x30); left != 0; --left)
    {
        const uint32_t b = ld32(c, ring + 0x24) + pos * 0x38;
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t r = call(c, mod(c, DmaBlockCancel), b);
        if (r == 4)
        {
            st32(c, ring + 0x48, ld32(c, b + 0x30));
            st32(c, b + 0x30, mod(c, BlockDoneWakeup));
            st32(c, ring + 0x44, call(c, mod(c, stub::GetThreadId)));
        }
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        if (r == 4)
            call(c, mod(c, stub::SleepThread));
        ++pos;
        if (static_cast<int32_t>(pos) >= static_cast<int32_t>(ld16(c, ring + 0x28)))
            pos = 0;
    }
    st32(c, ring + 4, 3);
}
