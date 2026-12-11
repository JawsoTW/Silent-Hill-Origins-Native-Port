// rwa 0x7EEC ListFindById(LinkList *list, id): the first entry whose word at +0x18 is id, or 0. Quirk kept: as in
// ListFindByGuid the first entry is checked before the list is checked for being empty.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x7EEC, ListFindById)
{
    const uint32_t l = arg(c, 0), id = arg(c, 1);
    const uint32_t head = l + list::head;
    uint32_t lk = ld32(c, l + list::first);
    for (;;)
    {
        const uint32_t entry = lk - kListLink;
        if (ld32(c, entry + 0x18) == id)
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
