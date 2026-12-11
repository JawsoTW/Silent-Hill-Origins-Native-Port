// rwa 0x1D4A8 NodeListFree(Link *list): frees every node on list (as NodeFree), from the front. v0 is left as the
// last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x1D4A8, NodeListFree)
{
    const uint32_t list = arg(c, 0);
    frame(c, 0x18);
    for (uint32_t link = ld32(c, list); link != list; link = ld32(c, list))
    {
        const uint32_t n = link - 0x4C, next = ld32(c, link);
        if (next != 0)
        {
            st32(c, ld32(c, n + 0x50), next);
            st32(c, ld32(c, n + 0x4C) + 4, ld32(c, n + 0x50));
        }
        call(c, mod(c, MemFree), n);
    }
}
