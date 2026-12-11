// rwa 0x15B34 Object *AdmaFlushSetter(Object *o, index, const int *value): the "flush" input: when *value is
// non-zero, the same as AdmaFlush(o, 1) written out again (every queued request finished from the read index on,
// then the counters zeroed). Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x15B34, AdmaFlushSetter)
{
    const uint32_t o = arg(c, 0), value = arg(c, 2);
    const uint32_t fr = frame(c, 0x28);
    const uint32_t p = o + 0x40;
    if (ld32(c, value) != 0)
    {
        st32(c, p + 0x248, ld32(c, p + 0x248) | 0x10);
        const uint32_t state = fr + 0x24;
        while (ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4) != 0)
        {
            call(c, mod(c, stub::CpuSuspendIntr), state);
            const uint32_t r = ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4);
            const uint32_t cb = ld32(c, r + 0x10);
            c.v0 = ld32(c, cb + 0);
            call(c, c.v0, r, ld32(c, cb + 4));
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
            st32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4, 0);
            st32(c, p + 0xB4, ld32(c, p + 0xB4) + 1);
            if (ld32(c, p + 0xB4) == ld32(c, p + 0x84))
                st32(c, p + 0xB4, 0);
        }
        st32(c, p + 0xC8, 0);
        st32(c, p + 0xB8, 0);
        st32(c, p + 0xAC, 0);
        st32(c, p + 0xB0, 0);
        st32(c, p + 0xB4, 0);
    }
    ret(c, o);
}
