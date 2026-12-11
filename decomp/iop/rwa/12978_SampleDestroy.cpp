// rwa 0x12978 SampleDestroy(Object *o, a1, a2): the SPU2 sample voice class's destroy. Stops the stream, gives
// back a held block, frees the three tables with the allocator (p[0x34] { alloc, free, param }, p = o + 0x40),
// tells the EE side the voices are free (fn_10EA0 command 0x22, sleeping until it answers), stops the voices, then
// PlayerReleaseBinding (fn_9A20) with o, a1, a2. v0 is its result.
#include "rwa.h"
#include <initializer_list>
using namespace rwa;

static constexpr uint32_t SampleStreamStop = 0x114BC, SampleBlockRelease = 0x11540, EeRequest = 0x10EA0;
static constexpr uint32_t SampleVoicesKeyOff = 0x11D14, PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x12978, SampleDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2), p = o + 0x40;
    frame(c, 0x38);
    call(c, mod(c, SampleStreamStop), o);
    if (ld32(c, p + 0x98) != 0)
        call(c, mod(c, SampleBlockRelease), o);
    for (uint32_t table : {0x3Cu, 0x40u, 0x44u})
    {
        const uint32_t alloc = ld32(c, p + 0x34);
        c.v0 = ld32(c, alloc + 4); // jalr v0
        call(c, c.v0, ld32(c, p + table), ld32(c, alloc + 8));
    }
    call(c, mod(c, EeRequest), ld32(c, p + 0x48), ld32(c, p + 0x4C), 0x40, 0x22, 0, 0, 0, 0);
    call(c, mod(c, stub::SleepThread));
    call(c, mod(c, SampleVoicesKeyOff), o);
    ret(c, call(c, mod(c, PlayerReleaseBinding), o, a1, a2));
}
