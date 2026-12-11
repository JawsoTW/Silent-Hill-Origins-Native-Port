// rwa 0x7DD4 ListAddHead(LinkList *list, entry): links entry (its Link at +0x20) in at the front. Returns list.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x7DD4, ListAddHead)
{
    const uint32_t l = arg(c, 0), entry = arg(c, 1);
    const uint32_t lk = entry + kListLink;
    st32(c, lk + link::prev, 0);
    st32(c, lk + link::next, 0);
    st32(c, lk + link::next, ld32(c, l + list::first));
    st32(c, lk + link::prev, l + list::head);
    st32(c, ld32(c, l + list::first) + link::prev, lk);
    st32(c, l + list::first, lk);
    st32(c, l + list::count, ld32(c, l + list::count) + 1);
    ret(c, l);
}
