// rwa 0x5450 HandlesOpen(): an empty g_allHandles and g_handles, the FreeList of 0x18-byte Handles (64 per block,
// 64-byte aligned). Returns 1, or 0 on failure (also left in g_handlesOpen).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x5450, HandlesOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_allHandles + link::next), mod(c, g_allHandles));
    st32(c, mod(c, g_allHandles + link::prev), mod(c, g_allHandles));
    const uint32_t ok = call(c, mod(c, FreeListCreate), handle::size, 0x40, 0x40, 0, mod(c, g_handles), 0x4080B) != 0;
    st32(c, mod(c, g_handlesOpen), ok);
    ret(c, ok);
}
