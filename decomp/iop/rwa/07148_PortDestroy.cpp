// rwa 0x7148 int PortDestroy(Port *p): runs the port's own destroy callback (+0x1C) when it has one, releases
// the Identities of the port and of each of its inputs and outputs, frees the entries (unless they are the
// caller's, flag 1), takes the port out of g_ports and frees it (unless it is the caller's, flag 2). Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityRelease = 0x80E4, MemFree = 0x5B74, FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x7148, PortDestroy)
{
    const uint32_t p = arg(c, 0);
    frame(c, 0x20);
    const uint32_t destroy = ld32(c, p + 0x1C);
    if (destroy != 0)
        call(c, destroy, p);
    call(c, mod(c, IdentityRelease), p);
    for (uint32_t i = 0, n = ld16(c, p + port::inCount); i < n; ++i)
        call(c, mod(c, IdentityRelease), ld32(c, p + port::inputs) + port::entrySize * i);
    for (uint32_t i = 0, n = ld16(c, p + port::outCount); i < n; ++i)
        call(c, mod(c, IdentityRelease), ld32(c, p + port::outputs) + port::entrySize * i);
    if ((ld32(c, p + port::flags) & 1) == 0)
        call(c, mod(c, MemFree), ld32(c, p + port::inputs));
    const uint32_t lk = p + port::link;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    if ((ld32(c, p + port::flags) & 2) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_portPool), p);
    ret(c, 1);
}
