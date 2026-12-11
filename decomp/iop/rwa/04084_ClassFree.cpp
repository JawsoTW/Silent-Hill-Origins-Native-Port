// rwa 0x4084 void ClassFree(Class *cls): gives back what ClassCreate took: the port entries' names (ClassPortsRelease),
// the Identity, the port list head and the PortTable (unless the caller's), the class itself (when pooled).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListFree = 0x3B40, ClassPortsRelease = 0x4CD4, IdentityRelease = 0x80E4;

IOP_DECOMP(rwa, 0x4084, ClassFree)
{
    frame(c, 0x18);
    const uint32_t cls = arg(c, 0);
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
}
