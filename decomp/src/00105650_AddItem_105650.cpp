// 0x105650 AddItem_105650(obj, a, b, pos, c, d, e, x f12, y f13): fills the next 0x80-byte item at the
// cursor +0x14: {a, b, x, y, .., the matrix +0xC (64 bytes) at +0x10, pos (12 bytes) at +0x50, model func_2A8AD8
// (0x2A8AD8) at +0x5C, func_2D6DC0 (0x2D6DC0)(func_2D6FB0 (0x2D6FB0)) at +0x60, the matrix's row +0x40 at +0x64, c,
// d, e
// at +0x70}; the model's +0x10->+0 = +0x5C and +0x10->+8 = the matrix (func_24B650 (0x24B650) on it first),
// func_2ABC18
// (0x2ABC18)(+0x60, 0) twice, +0x60->+8 |= 0x40 and +0x60->+0x28 = obj->+0 ? obj->+0 + 0x44 : 0; the cursor moves on
// by 0x80; returns that last value
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105650, AddItem_105650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), pos = arg(ctx, 3);
    const uint32_t c = arg(ctx, 4), d = arg(ctx, 5), e = arg(ctx, 6);
    const float x = ctx->f[12];
    g.stf(g.ld32(obj + 0x14) + 0xC, ctx->f[13]);
    ctx->f[13] = 0.2f; // f13 is left as 0.2f, as in the game
    ctx->f[0] = x;
    g.stf(g.ld32(obj + 0x14) + 8, x);
    g.stu64(g.ld32(obj + 0x14) + 0x50, g.ldu64(pos));
    g.st32(g.ld32(obj + 0x14) + 0x58, g.ld32(pos + 8));
    setReg(ctx, 4, g.ld32(pos + 8)); // a0 still holds the last word copied: the callees below get it
    g.st32(g.ld32(obj + 0x14) + 0, a);
    g.st32(g.ld32(obj + 0x14) + 4, b);
    g.st32(g.ld32(obj + 0x14) + 0x70, c);
    g.st32(g.ld32(obj + 0x14) + 0x74, d);
    g.st32(g.ld32(obj + 0x14) + 0x78, e);
    const uint32_t model = call(rdram, ctx, runtime, 0x2A8AD8u);
    g.st32(g.ld32(obj + 0x14) + 0x5C, model);
    const uint32_t shape = call(rdram, ctx, runtime, 0x2D6FB0u);
    g.st32(g.ld32(obj + 0x14) + 0x60, call(rdram, ctx, runtime, 0x2D6DC0u, {shape}));
    const uint32_t item = g.ld32(obj + 0x14);
    g.st32(g.ld32(g.ld32(item + 0x60) + 0x10), g.ld32(item + 0x5C));
    const uint32_t to = g.ld32(obj + 0x14), from = g.ld32(obj + 0xC);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(to + 0x10 + i, g.ldu64(from + i));
    for (int k = 1; k < 4; ++k) // a1-a3 still hold the last words copied
        setReg64(ctx, 4 + k, g.ldu64(from + 0x20 + 8 * k));
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x14) + 0x10});
    const uint32_t it = g.ld32(obj + 0x14);
    setReg64(ctx, 11, g.ldu64(it + 0x40)); // t3 / t4 hold the copied row
    setReg(ctx, 12, g.ld32(it + 0x48));
    g.stu64(it + 0x64, g.ldu64(it + 0x40));
    g.st32(it + 0x6C, g.ld32(it + 0x48));
    g.st32(g.ld32(g.ld32(g.ld32(obj + 0x14) + 0x60) + 0x10) + 8, g.ld32(obj + 0x14) + 0x10);
    setReg(ctx, 6, g.ld32(obj + 0x14));
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0x14) + 0x60), 0});
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0x14) + 0x60), 0});
    const uint32_t node = g.ld32(g.ld32(obj + 0x14) + 0x60);
    g.st32(node + 8, g.ld32(node + 8) | 0x40);
    const uint32_t owner = g.ld32(obj);
    const uint32_t link = owner != 0 ? owner + 0x44 : 0u;
    g.st32(node + 0x28, link);
    g.st32(obj + 0x14, g.ld32(obj + 0x14) + 0x80);
    ret(ctx, link);
}
