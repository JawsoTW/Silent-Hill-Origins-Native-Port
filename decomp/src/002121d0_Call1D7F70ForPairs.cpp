// 0x2121D0 Call1D7F70ForPairs(a, i, b, j, n, x): for k < n: 0x1D7F70(b[j + k], a[i + k], x) (word arrays; n and x in
// t0 / t1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2121D0, Call1D7F70ForPairs, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t pa = arg(ctx, 0) + (arg(ctx, 1) << 2);
    uint32_t pb = arg(ctx, 2) + (arg(ctx, 3) << 2);
    setReg(ctx, 7, arg(ctx, 3) << 2);
    const uint64_t x = reg64(ctx, 9);
    int64_t n = static_cast<int64_t>(reg64(ctx, 8));
    if (n <= 0)
        return retVoid(ctx);
    do
    {
        const uint32_t va = g.ld32(pa);
        setReg64(ctx, 6, x);
        const uint32_t vb = g.ld32(pb);
        pa += 4u;
        pb += 4u;
        n = static_cast<int64_t>(sext(static_cast<uint32_t>(n) - 1u));
        call(rdram, ctx, runtime, 0x1D7F70u, {vb, va});
    } while (n > 0);
    retVoid(ctx);
}
