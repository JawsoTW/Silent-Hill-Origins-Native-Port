// rwa 0xDEAC int FillerRemove(Filler *f): unlinks a filler from its list. Returns 1.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xDEAC, FillerRemove)
{
    const uint32_t f = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ld32(c, f + 4), ld32(c, f));
    st32(c, ld32(c, f) + 4, ld32(c, f + 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, 1);
}
