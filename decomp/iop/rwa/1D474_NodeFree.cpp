// rwa 0x1D474 NodeFree(Node *n): takes n off its list (when linked, +0x4C / +0x50) and frees it (a tail call to
// MemFree).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x1D474, NodeFree)
{
    const uint32_t n = arg(c, 0);
    if (const uint32_t next = ld32(c, n + 0x4C))
    {
        st32(c, ld32(c, n + 0x50), next);
        st32(c, ld32(c, n + 0x4C) + 4, ld32(c, n + 0x50));
    }
    call(c, mod(c, MemFree), n, arg(c, 1), arg(c, 2), arg(c, 3));
}
