// 0x156E20 Construct_156E20(obj): sets the vtable obj+4 = 0x692C30 and obj+0 = 1, resets the sixteen 0x70-byte
// entries at obj+0x30 and the four 0x50-byte entries at obj+0x710 (two cleared words, then an identity matrix with the
// 0x20003 flags), clears +8 / +0xC / +0x850, sets up the static refs 0x6B46A0 / 0x6B46A8 (func_1FE690 (0x1FE690)
// (ref, 0x692C08 / 0x692C18, 0)) and registers them with obj (Call1FECD8IfNot701A70 (0x1FF260)(obj, ref, 0,
// 0x8000)). v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156E20, Construct_156E20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    g.st32(obj + 4, 0x692C30u);
    g.st32(obj, 1);
    auto resetEntry = [&](uint32_t m) { // m = the entry's matrix; the two words before it are cleared too
        g.st32(m - 0x10, 0);
        g.st32(m - 0xC, 0);
        g.stf(m + 0x28, 1.0f);
        const uint32_t flags = g.ld32(m + 0xC);
        g.stf(m + 0x14, 1.0f);
        g.stf(m, 1.0f);
        g.st32(m + 0xC, flags | 0x20003u);
        for (uint32_t off : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.st32(m + off, 0);
    };
    for (uint32_t i = 0; i < 16; ++i)
        resetEntry(obj + 0x40 + i * 0x70);
    for (uint32_t i = 0; i < 4; ++i)
        resetEntry(obj + 0x720 + i * 0x50);
    ctx->f[0] = 1.0f;
    g.st32(obj + 0xC, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0x850, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46A0u, 0x692C08u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46A8u, 0x692C18u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6B46A0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6B46A8u, 0, 0x8000});
    ret(ctx, obj);
}
