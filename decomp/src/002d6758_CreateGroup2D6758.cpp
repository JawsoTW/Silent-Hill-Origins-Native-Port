// 0x2D6758 CreateGroup2D6758 (count): allocates a 0x80-byte group through the allocator hook at 0x7310D0 (0x80, 0x30900), +4 = count, +0 an
// array of count 0x60-byte items (0x2B4AD0(count * 0x60, 0x10, 0x30900)), each set up by 0x2D6B18. Then clears the three
// vectors +0x10 / +0x20 / +0x30 and +0x3C, +0x6C = 1, +0x70 = 2, +0x40 = -1.0. Returns the group
#include "decomp_d.h"

PS2X_DECOMP(0x2D6758, CreateGroup2D6758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0);
    const uint32_t group = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x80, 0x30900u});
    g.st32(group + 4, count);
    g.st32(group + 0, jal(rdram, ctx, runtime, 0x2B4AD0u, {count * 0x60, 0x10, 0x30900u}));
    for (uint32_t i = 0; i < count; ++i)
        jal(rdram, ctx, runtime, 0x2D6B18u, {g.ld32(group + 0) + i * 0x60});
    g.st32(group + 0x3C, 0);
    const float zero = g.ldf(group + 0x3C);
    for (const uint32_t off : {0x34u, 0x38u, 0x30u, 0x24u, 0x28u, 0x20u, 0x14u, 0x18u})
        g.stf(group + off, zero);
    g.st32(group + 0x6C, 1);
    g.st32(group + 0x70, 2);
    g.stf(group + 0x10, zero);
    g.stf(group + 0x40, -1.0f);
    ctx->f[0] = zero;
    ctx->f[1] = -1.0f;
    ret(ctx, group);
}
