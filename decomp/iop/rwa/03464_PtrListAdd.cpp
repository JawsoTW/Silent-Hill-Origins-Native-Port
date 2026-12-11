// rwa 0x3464 PtrListAdd(Link *list, value): a new node holding value at the front of list. Returns the node, 0
// when none can be allocated.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970;

IOP_DECOMP(rwa, 0x3464, PtrListAdd)
{
    const uint32_t l = arg(c, 0), value = arg(c, 1);
    frame(c, 0x20);
    const uint32_t node = call(c, mod(c, FreeListAlloc), mod(c, g_ptrNodes), 0x30804);
    if (node == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, node + 8, value);
    st32(c, node + link::next, ld32(c, l + link::next));
    st32(c, node + link::prev, l);
    st32(c, ld32(c, l + link::next) + link::prev, node);
    st32(c, l + link::next, node);
    ret(c, node);
}
