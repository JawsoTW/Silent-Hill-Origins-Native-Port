// rwa 0x6318 ObjectDestroy(Object *o, freeFn, param): the class's destroy(o, freeFn, param) first, then the
// object is taken out of its parent's children, its own children are cut loose (unlinked, not destroyed), its
// port connections are dropped (inputs, then outputs), it leaves g_objects and its memory is freed
// (ObjectFree(o, freeFn, param)).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ObjectDisconnectAll = 0x675C, ObjectFree = 0x46C8;

IOP_DECOMP(rwa, 0x6318, ObjectDestroy)
{
    const uint32_t o = arg(c, 0), freeFn = arg(c, 1), param = arg(c, 2);
    frame(c, 0x20);
    const uint32_t destroy = ld32(c, ld32(c, o + rwobj::cls) + rwclass::destroy);
    if (destroy != 0)
        call(c, destroy, o, freeFn, param);

    const uint32_t lk = o + rwobj::childLink;
    if (ld32(c, lk + link::next) != 0)
    {
        st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
        st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
        st32(c, lk + link::prev, 0);
        st32(c, lk + link::next, 0);
    }
    const uint32_t head = o + rwobj::children;
    for (uint32_t child = ld32(c, head); child != head;)
    {
        const uint32_t next = ld32(c, child + link::next);
        st32(c, ld32(c, child + link::prev) + link::next, next);
        st32(c, ld32(c, child + link::next) + link::prev, ld32(c, child + link::prev));
        child = next;
    }
    if (ld32(c, o + rwobj::flags) & 1)
    {
        call(c, mod(c, ObjectDisconnectAll), o, 1);
        call(c, mod(c, ObjectDisconnectAll), o, 2);
    }
    const uint32_t ol = o + rwobj::link;
    st32(c, ld32(c, ol + link::prev) + link::next, ld32(c, ol + link::next));
    st32(c, ld32(c, ol + link::next) + link::prev, ld32(c, ol + link::prev));
    call(c, mod(c, ObjectFree), o, freeFn, param);
}
