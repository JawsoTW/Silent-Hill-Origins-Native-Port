// rwa 0x6C60 int PortRelease(Binding *b): drops one reference; the last one unlinks the binding and frees it
// (unless flag 1: the caller's memory). Returns 1 when the binding went away, else 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x6C60, PortRelease)
{
    const uint32_t b = arg(c, 0);
    frame(c, 0x18);
    const uint32_t refs = ld32(c, b + 0xC);
    if (refs != 0)
    {
        st32(c, b + 0xC, refs - 1);
        ret(c, 0);
        return;
    }
    const uint32_t lk = b + 0x14;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    if ((ld32(c, b + 0x10) & 1) == 0)
        call(c, mod(c, MemFree), b);
    ret(c, 1);
}
