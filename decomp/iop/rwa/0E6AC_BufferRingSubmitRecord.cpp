// rwa 0xE6AC int BufferRingSubmitRecord(Ring *ring, uint32_t buffer): while the ring is on (+4 is 1) and has a free block
// (queued +0x34 below count +0x28), makes the next free block record into buffer (BufferRingSubmit for a record
// ring: the block's SPU2-side field +0x14 is set). Quirk kept: like BufferRingSubmit it compares buffer with the
// play buffer, not the record buffer, so submitting the record buffer itself still counts as queued. Returns 1, or 0
// when the ring is off, full, or the block is still moving (state 4).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_playBuffer = 0x1E6E8;

IOP_DECOMP(rwa, 0xE6AC, BufferRingSubmitRecord)
{
    const uint32_t ring = arg(c, 0), buffer = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    uint32_t done = 0;
    if (ld32(c, ring + 4) == 1)
    {
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t n = ld16(c, ring + 0x28), queued = ld16(c, ring + 0x34);
        if (static_cast<int32_t>(queued) < static_cast<int32_t>(n))
        {
            uint32_t i = ld16(c, ring + 0x2A) + queued;
            if (i >= n)
                i -= n;
            const uint32_t b = ld32(c, ring + 0x24) + i * 0x38;
            if (ld32(c, b) != 4)
            {
                st32(c, b + dmaq::bSpu, buffer);
                if (buffer != ld32(c, mod(c, g_playBuffer)))
                {
                    st16(c, ring + 0x34, ld16(c, ring + 0x34) + 1);
                    st32(c, ring + 0x38, ld32(c, ring + 0x38) + 1);
                }
                done = 1;
            }
        }
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    }
    ret(c, done);
}
