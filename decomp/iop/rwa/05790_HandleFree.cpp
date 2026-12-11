// rwa 0x5790 HandleFree(Handle *h): gives h back to g_handles unless it lives in the caller's space (flags bit 0).
// Returns nothing.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x5790, HandleFree)
{
    const uint32_t h = arg(c, 0);
    frame(c, 0x18);
    if ((ld32(c, h + handle::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_handles), h);
}
