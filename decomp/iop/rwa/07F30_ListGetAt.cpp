// rwa 0x7F30 ListGetAt(LinkList *list, index): the entry at index (0 = first), or 0 when the list is empty, too
// short, or the walk comes back to the head first.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x7F30, ListGetAt)
{
    const uint32_t l = arg(c, 0);
    const int32_t index = static_cast<int32_t>(arg(c, 1));
    const int32_t count = static_cast<int32_t>(ld32(c, l + list::count));
    if (count < index || count == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t head = l + list::head;
    uint32_t lk = ld32(c, l + list::first);
    for (int32_t i = 0; i < index; ++i)
    {
        lk = ld32(c, lk + link::next);
        if (lk == head)
        {
            ret(c, 0);
            return;
        }
    }
    ret(c, lk - kListLink);
}
