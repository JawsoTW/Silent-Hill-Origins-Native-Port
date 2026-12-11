// rwa 0x7E18 ListRemove(LinkList *list, entry): unlinks entry and counts it out. Returns list.
// Quirk kept: it first walks the list looking for entry, but unlinks it whether it was found or not.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x7E18, ListRemove)
{
    const uint32_t l = arg(c, 0), entry = arg(c, 1);
    const uint32_t head = l + list::head;
    for (uint32_t lk = ld32(c, l + list::first); lk != head; lk = ld32(c, lk + link::next))
        if (lk - kListLink == entry)
            break;
    st32(c, l + list::count, ld32(c, l + list::count) - 1);
    const uint32_t lk = entry + kListLink;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    ret(c, l);
}
