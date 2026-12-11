// rwa 0x1D334 StreamRelease(a0, Stream *st): one holder less (st[0x3C], with interrupts off); when none are left
// (AtomicLoadMinus) the mode +0x38 goes back to 1. v0 is left as AtomicLoadMinus's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t AtomicLoadMinus = 0x1A868;

IOP_DECOMP(rwa, 0x1D334, StreamRelease)
{
    const uint32_t st = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    call(c, mod(c, stub::CpuSuspendIntr), fr + 0x1C);
    st32(c, st + 0x3C, ld32(c, st + 0x3C) - 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x1C));
    if (call(c, mod(c, AtomicLoadMinus), st + 0x3C, 0) == 0)
        st32(c, st + 0x38, 1);
}
