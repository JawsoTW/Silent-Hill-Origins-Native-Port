// rwa 0x7FC8 GuidPoolOpen(): makes g_guidPool, the free list of 16-byte GUIDs (8 per block, 64-byte aligned).
// Returns 1, or 0 when it could not be made.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x7FC8, GuidPoolOpen)
{
    frame(c, 0x20);
    if (call(c, mod(c, FreeListCreate), 16, 8, 0x40, 0, mod(c, g_guidPool), 0x40802) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, mod(c, g_guidPoolOpen), 1);
    ret(c, 1);
}
