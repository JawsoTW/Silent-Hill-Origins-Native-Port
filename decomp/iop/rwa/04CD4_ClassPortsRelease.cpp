// rwa 0x4CD4 Class *ClassPortsRelease(Class *cls): for a class with ports: releases every entry's Identity
// (inputs, then outputs, last first), frees the entry memory when the class owns it (flag 1 clear) and forgets
// both arrays. Returns cls.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, IdentityRelease = 0x80E4;
static constexpr uint32_t kEntrySize = 24;

IOP_DECOMP(rwa, 0x4CD4, ClassPortsRelease)
{
    frame(c, 0x20);
    const uint32_t cls = arg(c, 0);
    if ((ld32(c, cls + rwclass::flags) & 4) == 0)
        return ret(c, cls);
    for (uint32_t which = 0; which < 2; ++which) // inputs (+0x10, count +0xC), then outputs (+0x14, +0xE)
    {
        const uint32_t t = ld32(c, cls + rwclass::ports);
        const uint32_t entries = ld32(c, t + 0x10 + which * 4);
        for (uint32_t n = ld16(c, t + 0xC + which * 2); n > 0;)
        {
            --n;
            call(c, mod(c, IdentityRelease), entries + n * kEntrySize);
        }
    }
    if ((ld32(c, cls + rwclass::flags) & 1) == 0)
        call(c, mod(c, MemFree), ld32(c, ld32(c, cls + rwclass::ports) + 0x10));
    st32(c, ld32(c, cls + rwclass::ports) + 0x10, 0);
    st32(c, ld32(c, cls + rwclass::ports) + 0x14, 0);
    ret(c, cls);
}
