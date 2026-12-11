// rwa 0x7084 Port *PortCreate(Port *space): a new empty Port in space (flag 2) or from g_portPool, with a fresh
// Identity, at the head of g_ports. Returns it, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970, IdentityInit = 0x81D4;

IOP_DECOMP(rwa, 0x7084, PortCreate)
{
    uint32_t p = arg(c, 0);
    frame(c, 0x18);
    if (p != 0)
        st32(c, p + port::flags, 2);
    else
    {
        p = call(c, mod(c, FreeListAlloc), mod(c, g_portPool), 0x3080A);
        if (p != 0)
            st32(c, p + port::flags, 0);
    }
    if (p == 0)
    {
        ret(c, 0);
        return;
    }
    st16(c, p + port::inCount, 0);
    st16(c, p + port::outCount, 0);
    st32(c, p + port::inputs, 0);
    st32(c, p + port::outputs, 0);
    st32(c, p + 0x1C, 0);
    call(c, mod(c, IdentityInit), p);
    st32(c, p + port::link + link::prev, 0);
    st32(c, p + port::link + link::next, 0);
    const uint32_t head = mod(c, g_ports), lk = p + port::link;
    st32(c, lk + link::next, ld32(c, head));
    st32(c, lk + link::prev, head);
    st32(c, ld32(c, head) + link::prev, lk);
    st32(c, head, lk);
    ret(c, p);
}
