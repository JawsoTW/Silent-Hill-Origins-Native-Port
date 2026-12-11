// 0x1EB9C8 LoadPath_1EB9C8(path): marks it loaded (+0x10 = 1, 0x1EAE50(path)), reads its two counts 0x1E3B80(+4,
// 0x10) and 0x1E3B80(+4, 0x11) into +0x2C and +0x30, allocates +0x30 0x18-byte points (the allocator from 0x24CB50)
// into +0x34 and fills each with a position from the array 0x1E3B68(+4, 0x12) and a direction from 0x1E3B68(+4,
// 0x13); then 0x1EAC28(path).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EB9C8, LoadPath_1EB9C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    g.st32(path + 0x10u, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1EAE50u, {});
    g.st32(path + 0x2Cu, call(rdram, ctx, runtime, 0x1E3B80u, {g.ld32(path + 4u), 0x10u}));
    g.st32(path + 0x30u, call(rdram, ctx, runtime, 0x1E3B80u, {g.ld32(path + 4u), 0x11u}));
    const uint32_t fn = g.ld32(call(rdram, ctx, runtime, 0x24CB50u, {}));
    const uint32_t count = g.ld32(path + 0x30u);
    setReg(ctx, 3, count);
    g.st32(path + 0x34u, call(rdram, ctx, runtime, fn, {count * 0x18u, 0}));
    const uint32_t pos = call(rdram, ctx, runtime, 0x1E3B68u, {g.ld32(path + 4u), 0x12u});
    const uint32_t dir = call(rdram, ctx, runtime, 0x1E3B68u, {g.ld32(path + 4u), 0x13u});
    setReg(ctx, 3, dir);
    int32_t i = 0;
    if (static_cast<int32_t>(g.ld32(path + 0x30u)) > 0)
    {
        uint32_t a = pos, b = dir;
        do
        {
            const uint32_t off = static_cast<uint32_t>(i) * 0x18u;
            ++i;
            for (uint32_t k = 0; k < 3; ++k)
            {
                ctx->f[0] = g.ldf(a + k * 4u);
                g.stf(g.ld32(path + 0x34u) + off + k * 4u, ctx->f[0]);
            }
            a += 0xCu;
            for (uint32_t k = 0; k < 3; ++k)
            {
                ctx->f[0] = g.ldf(b + k * 4u);
                g.stf(g.ld32(path + 0x34u) + off + 0xCu + k * 4u, ctx->f[0]);
            }
            b += 0xCu;
        } while (i < static_cast<int32_t>(g.ld32(path + 0x30u)));
        setReg(ctx, 5, a);
        setReg(ctx, 6, b);
    }
    setReg(ctx, 7, static_cast<uint32_t>(i));
    call(rdram, ctx, runtime, 0x1EAC28u, {path});
    retVoid(ctx);
}
