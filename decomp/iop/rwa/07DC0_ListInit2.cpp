// rwa 0x7DC0 ListInit2(LinkList *list): an empty list (count 0, head linked to itself). Returns nothing. A second copy of ListInit.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x7DC0, ListInit2)
{
    const uint32_t l = arg(c, 0);
    st32(c, l + list::count, 0);
    st32(c, l + list::first, l + list::head);
    st32(c, l + list::last, l + list::head);
}
