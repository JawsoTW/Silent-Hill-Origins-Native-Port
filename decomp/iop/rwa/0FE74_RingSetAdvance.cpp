// rwa 0xFE74 RingSetAdvance(a0, int notify, int i): moves ring set i (g_ringSets + i * 0x190) on by one step: the
// position (+0x178) grows by the step (+0x184); at the end of the buffer (base +0x17C plus size +0x180) it goes back
// to the base when looping (+0x188), otherwise the copy job is cancelled. The new position is submitted to the set's
// rings (a play set: ring 0 at the position, ring 1 at position + 0x200; a record set: ring 0). With notify, the copy
// job's callback is called as fn(i, arg) when the position is back at the base or at half the buffer. v0 is whatever
// the last call left.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BufferRingSubmit = 0xE5B8, BufferRingSubmitRecord = 0xE6AC, CopyJobCancel = 0xFBA8;
static constexpr uint32_t g_copyJobs = 0x21E00, g_ringSets = 0x21ADC;

IOP_DECOMP(rwa, 0xFE74, RingSetAdvance)
{
    const uint32_t notify = arg(c, 1), i = arg(c, 2);
    frame(c, 0x20);
    const uint32_t set = mod(c, g_ringSets) + i * 0x190;
    st32(c, set + 0x178, ld32(c, set + 0x178) + ld32(c, set + 0x184));
    if (ld32(c, set + 0x178) >= ld32(c, set + 0x17C) + ld32(c, set + 0x180))
    {
        if (ld32(c, set + 0x188) != 0)
            st32(c, set + 0x178, ld32(c, set + 0x17C));
        else
            call(c, mod(c, CopyJobCancel), static_cast<uint32_t>(static_cast<int16_t>(i)));
    }
    if (ld8(c, set) == 1)
    {
        call(c, mod(c, BufferRingSubmit), set, ld32(c, set + 0x178));
        call(c, mod(c, BufferRingSubmit), set + 0x4C, ld32(c, set + 0x178) + 0x200);
    }
    else
        call(c, mod(c, BufferRingSubmitRecord), set, ld32(c, set + 0x178));
    if (notify == 0)
        return;
    const uint32_t fill = ld32(c, set + 0x178) - ld32(c, set + 0x17C);
    if (fill != 0 && fill != (ld32(c, set + 0x180) >> 1))
        return;
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58;
    const uint32_t fn = ld32(c, job);
    if (fn != 0)
    {
        c.v0 = job + 4; // v0 still holds the address the argument was loaded from
        call(c, fn, i, ld32(c, job + 4), arg(c, 2), arg(c, 3)); // jalr v1
    }
}
