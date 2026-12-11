// rwa 0x8028 GuidPoolClose(): destroys g_guidPool. Returns nothing (v0 is FreeListDestroy's result).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x8028, GuidPoolClose)
{
    frame(c, 0x18);
    call(c, mod(c, FreeListDestroy), mod(c, g_guidPool));
    st32(c, mod(c, g_guidPoolOpen), 0);
}
