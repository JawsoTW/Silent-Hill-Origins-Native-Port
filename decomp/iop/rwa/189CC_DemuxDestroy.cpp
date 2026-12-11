// rwa 0x189CC DemuxDestroy(Object *o, a1, a2): finishes everything (fn_18DA4(o, 1)), gives the allocation back to
// the allocator and releases the binding (PlayerReleaseBinding(o, a1, a2), whose result it returns).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t DemuxFlush = 0x18DA4, PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x189CC, DemuxDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x28);
    const uint32_t p = o + 0x40;
    call(c, mod(c, DemuxFlush), o, 1);
    const uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 4);
    call(c, c.v0, ld32(c, p + 0x6C), ld32(c, alloc + 8));
    call(c, mod(c, PlayerReleaseBinding), o, a1, a2);
}
