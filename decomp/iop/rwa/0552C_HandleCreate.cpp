// rwa 0x552C Handle *HandleCreate(Class *cls, Handle *parent, void *settings, Port *port, HandleDesc *desc):
// makes an object of cls under parent's object (ObjectCreate), wraps it in a Handle and links the Handle at the
// head of g_allHandles. desc: { flags, allocFn, allocParam, port args x2, Handle space }.
// When port is 0 the class's default port (cls->ports[0], class +0x4C) is used; with a port a connection is
// made too (PortConnect) and kept in handle->extra. Returns the Handle, or 0 if any step fails (undoing the earlier
// ones). Without a desc a local one is used: { flags 2, everything else 0 }; a given desc gets flags |= 2, & 7.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t HandleAlloc = 0x5744, HandleFree = 0x5790, ObjectCreate = 0x5CB4, ObjectDestroy = 0x6318,
                          PortConnect = 0x6940;

IOP_DECOMP(rwa, 0x552C, HandleCreate)
{
    const uint32_t cls = arg(c, 0), parentHandle = arg(c, 1), settings = arg(c, 2), descArg = arg(c, 4);
    uint32_t port = arg(c, 3);
    const uint32_t f = frame(c, 0x50);

    uint32_t desc = descArg;
    if (desc != 0)
    {
        st32(c, desc, ld32(c, desc) | 2);
        st32(c, desc, ld32(c, desc) & 7);
    }
    else
    {
        desc = f + 0x38;
        st32(c, desc + 0x10, 0);
        st32(c, desc + 0x0C, 0);
        st32(c, desc + 0x08, 0);
        st32(c, desc + 0x04, 0);
        st32(c, desc + 0x14, 0);
        st32(c, desc + 0x00, 2);
    }
    const uint32_t parent = parentHandle != 0 ? ld32(c, parentHandle + handle::object) : 0;

    const uint32_t h = call(c, mod(c, HandleAlloc), desc);
    if (h == 0)
    {
        ret(c, 0);
        return;
    }

    const uint32_t obj = call(c, mod(c, ObjectCreate), cls, parent, ld32(c, desc), settings, ld32(c, desc + 4), ld32(c, desc + 8));
    st32(c, h + handle::object, obj);
    if (obj == 0)
    {
        call(c, mod(c, HandleFree), h);
        ret(c, 0);
        return;
    }

    st32(c, h + handle::extra, 0);
    st32(c, h + handle::refs, 0);
    if (port == 0)
        port = ld32(c, ld32(c, ld32(c, obj) + rwclass::ports));
    if (port != 0)
    {
        const uint32_t conn =
            call(c, mod(c, PortConnect), port, ld32(c, obj), ld32(c, desc + 0xC), ld32(c, desc + 0x10));
        st32(c, h + handle::extra, conn);
        if (conn == 0)
        {
            call(c, mod(c, ObjectDestroy), ld32(c, h + handle::object), 0, 0);
            call(c, mod(c, HandleFree), h);
            ret(c, 0);
            return;
        }
    }

    const uint32_t refs = ObjectRefs(c, ld32(c, h + handle::object));
    st32(c, refs, ld32(c, refs) + 1);

    // link at the head of g_allHandles
    const uint32_t head = mod(c, g_allHandles), lk = h + handle::link;
    st32(c, lk + link::prev, 0);
    st32(c, lk + link::next, 0);
    st32(c, lk + link::next, ld32(c, head));
    st32(c, lk + link::prev, head);
    st32(c, ld32(c, head) + link::prev, lk);
    st32(c, head, lk);
    ret(c, h);
}
