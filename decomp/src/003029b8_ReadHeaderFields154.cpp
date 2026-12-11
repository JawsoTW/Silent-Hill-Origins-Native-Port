// 0x3029B8 ReadHeaderFields154 (r): skips 3 bits; when the next bit is set reads two 8-bit values (dropped) and a third into +0x154; then
// +0x158 = 14 bits, skips 1, +0x15C = 14 bits (bit reader 0x300488)
#include "decomp_d.h"

PS2X_DECOMP(0x3029B8, ReadHeaderFields154, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0);
    auto bits = [&](uint32_t n) { return jal(rdram, ctx, runtime, 0x300488u, {r, n}); };
    bits(3);
    bits(1);
    if (reg64(ctx, 2) != 0)
    {
        bits(8);
        bits(8);
        g.st32(r + 0x154, bits(8));
    }
    g.st32(r + 0x158, bits(14));
    bits(1);
    g.st32(r + 0x15C, bits(14));
    retVoid(ctx);
}
