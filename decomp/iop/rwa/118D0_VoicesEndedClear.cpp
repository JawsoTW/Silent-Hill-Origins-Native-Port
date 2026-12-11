// rwa 0x118D0 VoicesEndedClear(): clears the masks of voices that reached their end (g_voicesEnded, 48 bits as two
// words). Leaf, v0 untouched.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_voicesEnded = 0x2760C;

IOP_DECOMP(rwa, 0x118D0, VoicesEndedClear)
{
    st32(c, mod(c, g_voicesEnded), 0);
    st32(c, mod(c, g_voicesEnded) + 4, 0);
}
