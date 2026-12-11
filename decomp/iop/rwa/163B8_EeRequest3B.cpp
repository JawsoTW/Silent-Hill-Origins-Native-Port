// rwa 0x163B8 EeRequest3B(a0, a1, a2): g_2789C = a1, then the EE command 0x3B (EeRequest(0, 0, 0, 0x3B, 0, a2, a0,
// 0x2791C)); returns its result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0, g_2789C = 0x2789C, g_2791C = 0x2791C;

IOP_DECOMP(rwa, 0x163B8, EeRequest3B)
{
    const uint32_t a0 = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x28);
    st32(c, mod(c, g_2789C), a1);
    call(c, mod(c, EeRequest), 0, 0, 0, 0x3B, 0, a2, a0, mod(c, g_2791C));
}
