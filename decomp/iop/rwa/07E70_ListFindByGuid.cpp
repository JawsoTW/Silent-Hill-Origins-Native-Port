// rwa 0x7E70 ListFindByGuid(LinkList *list, const GUID *guid): the first entry whose first word points at a GUID
// equal to guid, or 0. Quirk kept: the first entry is compared before the list is checked for being empty, so an
// empty list compares the word at head - 0x20.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x7E70, ListFindByGuid)
{
    const uint32_t l = arg(c, 0), guid = arg(c, 1);
    frame(c, 0x28);
    const uint32_t head = l + list::head;
    uint32_t lk = ld32(c, l + list::first);
    for (;;)
    {
        const uint32_t entry = lk - kListLink;
        if (call(c, mod(c, GuidCompare), ld32(c, entry), guid) == 0)
        {
            ret(c, entry);
            return;
        }
        lk = ld32(c, lk + link::next);
        if (lk == head)
        {
            ret(c, 0);
            return;
        }
    }
}
