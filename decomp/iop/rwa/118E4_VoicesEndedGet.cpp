// rwa 0x118E4 VoicesEndedGet(uint32_t *low, uint32_t *high): the voices that reached their end and haven't been
// dealt with yet (g_voicesEnded without g_voicesHandled). Leaf, v0 untouched.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_voicesHandled = 0x27540, g_voicesEnded = 0x2760C;

IOP_DECOMP(rwa, 0x118E4, VoicesEndedGet)
{
    st32(c, arg(c, 0), ld32(c, mod(c, g_voicesEnded)) & ~ld32(c, mod(c, g_voicesHandled)));
    st32(c, arg(c, 1), ld32(c, mod(c, g_voicesEnded) + 4) & ~ld32(c, mod(c, g_voicesHandled) + 4));
}
