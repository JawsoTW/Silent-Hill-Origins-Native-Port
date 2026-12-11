// rwa 0x57C8 HandleRelease(Handle *h, ReleaseInfo *out): drops one reference. A Handle with extra references
// (h->refs) just loses one. Otherwise: the port connection is released (PortRelease; when it returns 1 the
// connection goes in out->conn), the object's reference count is decremented and the object destroyed at zero
// (unless the Handle has flag 2) with out's first two words, the Handle is unlinked from g_allHandles and freed
// (unless flag 1: the caller's own space), and out->handle = h. out may be 0 (a zeroed local is used).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortRelease = 0x6C60, ObjectDestroy = 0x6318, FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x57C8, HandleRelease)
{
    const uint32_t h = arg(c, 0);
    uint32_t out = arg(c, 1);
    const uint32_t f = frame(c, 0x30);
    for (uint32_t i = 0; i < 16; ++i)
        st8(c, f + 0x20 + i, 0);
    if (out == 0)
        out = f + 0x20;

    const uint32_t refs = ld32(c, h + handle::refs);
    if (refs != 0)
    {
        st32(c, h + handle::refs, refs - 1);
        return;
    }

    const uint32_t conn = ld32(c, h + handle::extra);
    if (conn != 0 && call(c, mod(c, PortRelease), conn) == 1)
        st32(c, out + 0xC, ld32(c, h + handle::extra));

    const uint32_t obj = ld32(c, h + handle::object);
    const uint32_t count = ObjectRefs(c, obj);
    st32(c, count, ld32(c, count) - 1);
    if (ld32(c, count) == 0 && (ld32(c, h + handle::flags) & 2) == 0)
        call(c, mod(c, ObjectDestroy), obj, ld32(c, out), ld32(c, out + 4));

    const uint32_t next = ld32(c, h + handle::link + link::next), prev = ld32(c, h + handle::link + link::prev);
    st32(c, prev + link::next, next);
    st32(c, next + link::prev, prev);
    if ((ld32(c, h + handle::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_handles), h);
    st32(c, out + 8, h);
}
