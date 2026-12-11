// rwa 0x54C8 HandlesClose(): releases every live Handle (HandleRelease) and destroys g_handles. Returns nothing.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t HandleRelease = 0x57C8, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x54C8, HandlesClose)
{
    frame(c, 0x18);
    const uint32_t head = mod(c, g_allHandles);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, head))
        call(c, mod(c, HandleRelease), lk - handle::link, 0);
    c.v0 = head; // the loop's compare leaves the list head in v0, and FreeListDestroy hands it back
    call(c, mod(c, FreeListDestroy), mod(c, g_handles));
    st32(c, mod(c, g_handlesOpen), 0);
}
