// rwa 0x1D394 Node *NodeCreate(Link *list, a1, a2, const void *descA, const void *descB, arg5, arg6): a 0x54-byte
// node (MemAlloc, hint 0x3080E; none: returns 0) put at the front of list (link at +0x4C); +4 = a1, +8 = a2, the
// 28-byte descA at +0xC and descB at +0x28 (each when given), +0x48 = arg5, +0x44 = arg6, +0 = 0. Returns it.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x1D394, NodeCreate)
{
    const uint32_t list = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2), descA = arg(c, 3), descB = arg(c, 4);
    const uint32_t arg5 = arg(c, 5), arg6 = arg(c, 6);
    frame(c, 0x28);
    const uint32_t n = call(c, mod(c, MemAlloc), 0x54, 0x3080E);
    if (n == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, n + 0x4C, ld32(c, list));
    st32(c, n + 0x50, list);
    st32(c, ld32(c, list) + 4, n + 0x4C);
    st32(c, list, n + 0x4C);
    if (descA != 0)
        call(c, mod(c, stub::memcpy), n + 0xC, descA, 0x1C);
    if (descB != 0)
        call(c, mod(c, stub::memcpy), n + 0x28, descB, 0x1C);
    st32(c, n + 4, a1);
    st32(c, n + 8, a2);
    st32(c, n + 0x48, arg5);
    st32(c, n + 0x44, arg6);
    st32(c, n + 0, 0);
    ret(c, n);
}
