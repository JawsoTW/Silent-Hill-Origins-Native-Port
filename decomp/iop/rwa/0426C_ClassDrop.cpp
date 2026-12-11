// rwa 0x426C int ClassDrop(Class *cls): drops a class and everything under it: its children first (0 at once when one
// can't be dropped), then its close function (+0x38), its port bindings and its own Ports, its pool (FreeList or
// block pool), its link in the parent (not for the root's static space), then ClassFree's work. Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListDestroy = 0x38B0, FreeListFree = 0x3B40, ClassPortsRelease = 0x4CD4,
                          PortFree = 0x680C, PortRelease = 0x6C60, IdentityRelease = 0x80E4, HeapDestroy = 0x8E14;
static constexpr uint32_t g_rootClassSpace = 0x1F1D4;

IOP_DECOMP(rwa, 0x426C, ClassDrop)
{
    frame(c, 0x20);
    const uint32_t cls = arg(c, 0), children = cls + rwclass::children;
    for (uint32_t l; (l = ld32(c, children + link::next)) != children;)
        if (call(c, mod(c, 0x426C), l - rwclass::childLink) == 0)
            return ret(c, 0);
    if (const uint32_t close = ld32(c, cls + 0x38))
    {
        c.v0 = close; // jalr v0
        call(c, close, cls);
    }
    if (ld32(c, cls + rwclass::flags) & 4)
    {
        const uint32_t t = ld32(c, cls + rwclass::ports);
        for (uint32_t b; (b = ld32(c, t + 0x4)) != t + 0x4;)
            call(c, mod(c, PortRelease), b - 0x14);
    }
    if (ld32(c, cls + rwclass::flags) & 8)
    {
        const uint32_t head = ld32(c, cls + 0x50);
        for (uint32_t p; (p = ld32(c, head + link::next)) != head;)
            call(c, mod(c, PortFree), p - 0x20);
    }
    if (const uint32_t pool = ld32(c, cls + rwclass::pool))
    {
        const uint32_t flags = ld32(c, cls + rwclass::flags);
        if (flags & 0x40)
            call(c, mod(c, FreeListDestroy), pool);
        else if (flags & 0x80)
            call(c, mod(c, HeapDestroy), pool);
        st32(c, cls + rwclass::pool, 0);
    }
    if (cls != mod(c, g_rootClassSpace))
    {
        const uint32_t l = cls + rwclass::childLink;
        st32(c, ld32(c, l + link::prev) + link::next, ld32(c, l + link::next));
        st32(c, ld32(c, l + link::next) + link::prev, ld32(c, l + link::prev));
    }
    call(c, mod(c, ClassPortsRelease), cls);
    call(c, mod(c, IdentityRelease), cls);
    const uint32_t flags8 = ld32(c, cls + rwclass::flags);
    if ((flags8 & 8) && !(flags8 & 0x20))
        call(c, mod(c, FreeListFree), mod(c, g_portListPool), ld32(c, cls + 0x50));
    const uint32_t flags4 = ld32(c, cls + rwclass::flags);
    if ((flags4 & 4) && !(flags4 & 0x10))
        call(c, mod(c, FreeListFree), mod(c, g_portTablePool), ld32(c, cls + rwclass::ports));
    if (ld32(c, cls + rwclass::flags) & 2)
        call(c, mod(c, FreeListFree), mod(c, g_classPool), cls);
    ret(c, 1);
}
