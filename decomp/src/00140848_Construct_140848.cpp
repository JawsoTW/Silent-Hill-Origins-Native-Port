// 0x140848 Construct_140848(obj, desc): +0 = the count desc->+0 (at most 10) and +8 = a table of that many
// words copied from desc + 4 (func_202490 (0x202490)(n * 4, 2)); the fields +0xC..+0x40 cleared but +0x10 = 1.0f and
// +0x28 = 1; +0x44 = a marker func_257830 (0x257830)(1), +0x48 = a frame f = func_226248 (0x226248) with +0x4C = f +
// 0x10,
// func_226810 (0x226810)(f), func_22B5A8 (0x22B5A8)(marker, f), func_2570E8 (0x2570E8)(marker) with 50.0f,
// func_17BAA8
// (0x17BAA8)(*0x33870C, marker, *0x33870C->+0xC); +4 = the first free slot 2..7 of the table 0x338448 (which then
// holds obj), the marker's byte +2 = 1 << +4, and each table entry gets func_25EC78 (0x25EC78)(entry, 1 << +4 | 1);
// returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140848, Construct_140848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), desc = arg(ctx, 1);
    g.st32(obj, g.ld32(desc));
    if (static_cast<int32_t>(g.ld32(desc)) >= 11)
        g.st32(obj, 10);
    g.st32(obj + 8, call(rdram, ctx, runtime, 0x202490u, {g.ld32(obj) * 4, 2}));
    int32_t i = 0;
    for (; i < static_cast<int32_t>(g.ld32(obj)); ++i)
        g.st32(g.ld32(obj + 8) + 4 * i, g.ld32(desc + 4 + 4 * i));
    if (i > 0)
        setReg(ctx, 5, desc + 4 + 4 * i); // a1 / a2 are left as the copy loop has them
    setReg(ctx, 6, static_cast<uint32_t>(i));
    ctx->f[0] = 1.0f;
    for (const uint32_t at : {0x18u, 0x1Cu, 0x20u, 0x24u, 0x2Cu, 0x30u, 0x14u, 0x38u, 0x40u, 0x34u, 0x3Cu, 0xCu})
        g.st32(obj + at, 0);
    g.stf(obj + 0x10, ctx->f[0]);
    g.st32(obj + 0x28, 1);
    const uint32_t marker = call(rdram, ctx, runtime, 0x257830u, {1});
    g.st32(obj + 0x44, marker);
    const uint32_t frameObj = call(rdram, ctx, runtime, 0x226248u); // a0 is still 1
    g.st32(obj + 0x4C, frameObj + 0x10);
    g.st32(obj + 0x48, frameObj);
    call(rdram, ctx, runtime, 0x226810u, {frameObj});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x44), g.ld32(obj + 0x48)});
    const uint32_t view = g.ld32(g.ld32(0x33870Cu) + 0xC);
    ctx->f[12] = 50.0f;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x17BAA8u, {g.ld32(0x33870Cu), g.ld32(obj + 0x44), view});
    g.st32(obj + 4, 0);
    for (uint32_t slot = 2; slot < 8; ++slot)
    {
        if (g.ld32(0x338448u + 4 * slot) == 0)
        {
            g.st32(0x338448u + 4 * slot, obj);
            g.st32(obj + 4, slot);
            break;
        }
    }
    g.st8(g.ld32(obj + 0x44) + 2, static_cast<uint8_t>(1u << (g.ld32(obj + 4) & 31)));
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(obj)); ++k)
        call(rdram, ctx, runtime, 0x25EC78u, {g.ld32(g.ld32(obj + 8) + 4 * k), (1u << (g.ld32(obj + 4) & 31)) | 1});
    ret(ctx, obj);
}
