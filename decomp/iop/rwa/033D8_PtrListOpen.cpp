// rwa 0x33D8 PtrListOpen(): makes g_ptrNodes, the FreeList of 12-byte PtrList nodes (32 per block). Returns 1, or 0
// on failure.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x33D8, PtrListOpen)
{
    frame(c, 0x20);
    if (call(c, mod(c, FreeListCreate), 12, 32, 0, 0, mod(c, g_ptrNodes), 0x40804) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, mod(c, g_ptrNodesOpen), 1);
    ret(c, 1);
}
