// rwa 0x3E3C void ClassesClose(void): drops the whole class tree (from the root's static space) and destroys the
// three pools.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListDestroy = 0x38B0, ClassDrop = 0x426C;
static constexpr uint32_t g_classesOpen = 0x1F1CC, g_rootClassSpace = 0x1F1D4, g_classesClosing = 0x1F29C;

IOP_DECOMP(rwa, 0x3E3C, ClassesClose)
{
    frame(c, 0x18);
    st32(c, mod(c, g_classesClosing), 1);
    call(c, mod(c, ClassDrop), mod(c, g_rootClassSpace));
    call(c, mod(c, FreeListDestroy), mod(c, g_portListPool));
    call(c, mod(c, FreeListDestroy), mod(c, g_portTablePool));
    call(c, mod(c, FreeListDestroy), mod(c, g_classPool));
    st32(c, mod(c, g_classesOpen), 0);
}
