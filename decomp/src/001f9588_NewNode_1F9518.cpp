// 0x1F9588 NewNode_1F9518(a, b, c): p = 0x1F94D0(0x30) (allocates); p {+0 0x1F9518 (handler), +4 u16 4, +6 u16 1,
// +8 a, +0xC b, +0x10 c, +0x14 0, +0x20 0 (64-bit), +0x28 a}; then p is pushed on the list at *0x1F8510() (p+0x18 =
// old head). Returns the list holder.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9588, NewNode_1F9518, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x1F94D0u, {0x30u});
    const uint32_t p = reg(ctx, 2);
    g.st32(p + 0xCu, b);
    g.st32(p + 0x10u, c);
    g.st32(p + 0x28u, a);
    g.st32(p + 8u, a);
    g.st64(p + 0x20u, 0);
    g.st32(p + 0x14u, 0);
    g.st32(p, 0x1F9518u);
    g.st16(p + 4u, 4);
    g.st16(p + 6u, 1);
    setReg(ctx, 4, 4);
    call(rdram, ctx, runtime, 0x1F8510u);
    const uint32_t holder = reg(ctx, 2);
    g.st32(p + 0x18u, g.ld32(holder));
    g.st32(holder, p);
    retVoid(ctx);
}
