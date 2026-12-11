// 0x203108 AllocZeroed_202D80(a, n): p = 0x202D80(a, n); if p is non-null its n / 4 words (n / 4 rounded toward 0,
// n as the whole register for the sign) are set to 0. Returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203108, AllocZeroed_202D80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t n = static_cast<int64_t>(reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x202D80u);
    const uint64_t p64 = reg64(ctx, 2);
    if (p64 == 0)
        return ret(ctx, 0);
    const uint32_t t = n > -1 ? static_cast<uint32_t>(n) : static_cast<uint32_t>(n) + 3u;
    uint32_t p = static_cast<uint32_t>(p64);
    for (int32_t k = static_cast<int32_t>(t) >> 2; k > 0; --k, p += 4u)
        g.st32(p, 0);
    setReg64(ctx, 2, p64);
    retVoid(ctx);
}
