// rwa 0x1ABC0 StreamDone(Object *o, uint32_t *counts): a request came back: when output 0 of o's binding (+0x40,
// BindingGetOutput2) is 1 counts[0] goes up; counts[1] always goes down (each with interrupts off). v0 is left as
// the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BindingGetOutput2 = 0x9D08;

IOP_DECOMP(rwa, 0x1ABC0, StreamDone)
{
    const uint32_t o = arg(c, 0), counts = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    if (call(c, mod(c, BindingGetOutput2), o, ld32(c, o + 0x40), 0) == 1)
    {
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x1C);
        st32(c, counts + 0, ld32(c, counts + 0) + 1);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x1C));
    }
    call(c, mod(c, stub::CpuSuspendIntr), fr + 0x18);
    st32(c, counts + 4, ld32(c, counts + 4) - 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x18));
}
