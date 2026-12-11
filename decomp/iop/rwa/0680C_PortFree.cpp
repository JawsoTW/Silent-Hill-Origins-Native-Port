// rwa 0x680C PortFree(Port *p): takes the port out of g_ports, releases its Identity and frees it.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityRelease = 0x80E4, MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x680C, PortFree)
{
    const uint32_t p = arg(c, 0);
    frame(c, 0x18);
    const uint32_t lk = p + port::link;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    call(c, mod(c, IdentityRelease), p);
    call(c, mod(c, MemFree), p);
}
