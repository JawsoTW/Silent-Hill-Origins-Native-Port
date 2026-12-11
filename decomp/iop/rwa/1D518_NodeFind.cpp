// rwa 0x1D518 Node *NodeFind(Link *list, key): the first node on list whose +8 is key, or 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1D518, NodeFind)
{
    const uint32_t list = arg(c, 0), key = arg(c, 1);
    for (uint32_t link = ld32(c, list); link != list; link = ld32(c, link))
        if (ld32(c, link - 0x44) == key)
        {
            ret(c, link - 0x4C);
            return;
        }
    ret(c, 0);
}
