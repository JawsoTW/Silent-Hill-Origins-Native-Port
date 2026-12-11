// rwa 0x1636C EeRequest39(a0, a1, a2): g_27898 = a1, then the EE command 0x39 (EeRequest(0, 0, 0, 0x39, 0, a2, a0,
// 0x2799C)); returns its result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0, g_27898 = 0x27898, g_2799C = 0x2799C;

IOP_DECOMP(rwa, 0x1636C, EeRequest39)
{
    const uint32_t a0 = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x28);
    st32(c, mod(c, g_27898), a1);
    call(c, mod(c, EeRequest), 0, 0, 0, 0x39, 0, a2, a0, mod(c, g_2799C));
}
