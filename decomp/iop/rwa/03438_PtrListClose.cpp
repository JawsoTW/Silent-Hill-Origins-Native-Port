// rwa 0x3438 PtrListClose(): destroys g_ptrNodes. Returns nothing (v0 is FreeListDestroy's result).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x3438, PtrListClose)
{
    frame(c, 0x18);
    call(c, mod(c, FreeListDestroy), mod(c, g_ptrNodes));
    st32(c, mod(c, g_ptrNodesOpen), 0);
}
