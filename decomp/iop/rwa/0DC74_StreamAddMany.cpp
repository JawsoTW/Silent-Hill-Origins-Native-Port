// rwa 0xDC74 int StreamAddMany(Source *sources, uint32_t n, int priority): StreamAdd for an array of n sources
// (0x48 bytes each), all under one interrupt lock. Returns 1.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xDC74, StreamAddMany)
{
    const uint32_t sources = arg(c, 0), n = arg(c, 1), priority = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t seq = mod(c, stream::g_state);
    const uint32_t list = mod(c, stream::g_lists) + (priority - 1) * 8;
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t src = sources + i * 0x48;
        st32(c, src + 0x40, ld32(c, seq));
        st32(c, seq, ld32(c, seq) + 1);
        st32(c, src, ld32(c, list));
        st32(c, src + 4, list);
        st32(c, ld32(c, list) + 4, src);
        st32(c, list, src);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, 1);
}
