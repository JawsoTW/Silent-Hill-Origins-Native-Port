// 0x301FC0 StartPicture (r): +0xFC = 0, +0x864 = 1, +0x85C = +0x860 + 1; reads fields of 1, 5, 6, 1, 6, 6 bits (dropped), +0x1B4 = 1 bit,
// +0x1B8 = 1 bit (bit reader 0x300488), then goes on in 0x3025F8(r) (a tail call)
#include "decomp_d.h"

PS2X_DECOMP(0x301FC0, StartPicture, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0);
    auto bits = [&](uint32_t n) { return jal(rdram, ctx, runtime, 0x300488u, {r, n}); };
    g.st32(r + 0xFC, 0);
    const uint32_t pictures = g.ld32(r + 0x860);
    g.st32(r + 0x864, 1);
    g.st32(r + 0x85C, pictures + 1);
    for (uint32_t n : {1u, 5u, 6u, 1u, 6u, 6u})
        bits(n);
    g.st32(r + 0x1B4, bits(1));
    g.st32(r + 0x1B8, bits(1));
    setReg(ctx, 4, r);
    tailJump(ctx, 0x3025F8u);
}
