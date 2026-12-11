// rwa 0x3E98 Class *ClassCreate(Class *parent, flags, Class *space, PortTable *portSpace, Link *portListSpace, hint): a new class under parent (the root when 0, except while the root itself is
// made): in space or from the class pool (flag 2); with flag 4 a PortTable (the caller's when given: flag 0x10),
// with flag 8 a list head for its own Ports (the caller's: flag 0x20). It is set up empty (ClassInit) and put first
// in the parent's children. Returns it, or 0 when memory runs out.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListAlloc = 0x3970, ClassFree = 0x4084, ClassInit = 0x4134;
static constexpr uint32_t g_classesOpening = 0x1F1D0;

IOP_DECOMP(rwa, 0x3E98, ClassCreate)
{
    frame(c, 0x28);
    uint32_t parent = arg(c, 0), cls = arg(c, 2);
    const uint32_t flags = arg(c, 1), portSpace = arg(c, 3), listSpace = arg(c, 4);
    if (parent == 0 && ld32(c, mod(c, g_classesOpening)) == 0)
        parent = ld32(c, mod(c, g_rootClass));
    if (cls == 0)
    {
        cls = call(c, mod(c, FreeListAlloc), mod(c, g_classPool), 0x30809);
        if (cls == 0)
            return ret(c, 0);
        st32(c, cls + rwclass::flags, 2);
    }
    else
        st32(c, cls + rwclass::flags, 0);
    st32(c, cls + rwclass::memHint, arg(c, 5));
    if (flags & 4)
    {
        if (portSpace == 0)
        {
            st32(c, cls + rwclass::ports, call(c, mod(c, FreeListAlloc), mod(c, g_portTablePool), 0x30809));
            if (ld32(c, cls + rwclass::ports) == 0)
            {
                call(c, mod(c, ClassFree), cls);
                return ret(c, 0);
            }
        }
        else
        {
            st32(c, cls + rwclass::ports, portSpace);
            st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 0x10);
        }
        call(c, mod(c, stub::memset), ld32(c, cls + rwclass::ports), 0, 0x18);
        st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 4);
    }
    if (flags & 8)
    {
        if (listSpace == 0)
        {
            st32(c, cls + 0x50, call(c, mod(c, FreeListAlloc), mod(c, g_portListPool), 0x30809));
            if (ld32(c, cls + 0x50) == 0)
            {
                call(c, mod(c, ClassFree), cls);
                return ret(c, 0);
            }
        }
        else
        {
            st32(c, cls + 0x50, listSpace);
            st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 0x20);
        }
        call(c, mod(c, stub::memset), ld32(c, cls + 0x50), 0, 8);
        st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 8);
    }
    call(c, mod(c, ClassInit), cls);
    if (parent != 0)
    {
        const uint32_t head = parent + rwclass::children, l = cls + rwclass::childLink;
        st32(c, l + link::next, ld32(c, head + link::next));
        st32(c, l + link::prev, head);
        st32(c, ld32(c, head + link::next) + link::prev, l);
        st32(c, head + link::next, l);
    }
    ret(c, cls);
}
