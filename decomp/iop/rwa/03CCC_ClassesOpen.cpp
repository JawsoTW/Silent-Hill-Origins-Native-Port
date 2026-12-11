// rwa 0x3CCC int ClassesOpen(void): opens the class system: the three pools (classes, port tables, port lists;
// 8 per block, aligned 64) and the root class (in its static space, GUID 0x1DE1C, one object per pool block). While
// the root is made, ClassCreate does not default to the root as parent. Returns 1, or 0 (pools made so far
// destroyed) when something can't be made.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListCreate = 0x3650, FreeListDestroy = 0x38B0, ClassCreate = 0x3E98,
                          IdentityInitNamed = 0x44CC;
static constexpr uint32_t g_classesOpen = 0x1F1CC, g_classesOpening = 0x1F1D0, g_rootClassSpace = 0x1F1D4,
                          g_classesClosing = 0x1F29C, s_rootClassGuid = 0x1DE1C;

IOP_DECOMP(rwa, 0x3CCC, ClassesOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_classesClosing), 0);
    st32(c, mod(c, g_classesOpening), 1);
    const uint32_t pools[3] = {mod(c, g_classPool), mod(c, g_portTablePool), mod(c, g_portListPool)};
    const uint32_t sizes[3] = {0x5C, 0x18, 8};
    int made = 0;
    for (; made < 3; ++made)
        if (call(c, mod(c, FreeListCreate), sizes[made], 8, 0x40, 0, pools[made], 0x40809) == 0)
            break;
    if (made == 3)
    {
        st32(c, mod(c, g_classesOpen), 1);
        const uint32_t root = call(c, mod(c, ClassCreate), 0, 0, mod(c, g_rootClassSpace), 0, 0, 0x40809);
        st32(c, mod(c, g_rootClass), root);
        if (root != 0)
        {
            call(c, mod(c, IdentityInitNamed), root, mod(c, s_rootClassGuid), 0);
            st16(c, ld32(c, mod(c, g_rootClass)) + rwclass::poolCount, 1);
            st32(c, mod(c, g_classesOpening), 0);
            return ret(c, 1);
        }
    }
    while (made > 0) // the pools made so far, newest first
        call(c, mod(c, FreeListDestroy), pools[--made]);
    st32(c, mod(c, g_classesOpening), 0);
    st32(c, mod(c, g_classesOpen), 0);
    ret(c, 0);
}
