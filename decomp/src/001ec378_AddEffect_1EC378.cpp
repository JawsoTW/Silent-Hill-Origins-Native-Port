// 0x1EC378 AddEffect_1EC378(idx, value, name, table): with all of value, name and table, finds the effect set
// 0x2EEB08(name, 0x6A1D50); table[idx] = value; when entry idx of the set (+8) has a kind below 4, allocates a
// 0x134-byte effect (the allocator of 0x24CB50) from its template (+0x28: three words to +4/+8/+0xC, the rest
// cleared, +0x130 = 1.0), gives it the shapes 0x1EC260(+0xC) / 0x1EC260(+0x10) at +0x10 and 0x1E9F70(+0x18) at
// +0x24, and returns it (the shapes are stored even when the allocation failed). Otherwise returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC378, AddEffect_1EC378, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t idx = arg(ctx, 0), value = arg(ctx, 1), name = arg(ctx, 2), table = arg(ctx, 3);
    if (reg64(ctx, 6) == 0 || reg64(ctx, 5) == 0 || reg64(ctx, 7) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t set = call(rdram, ctx, runtime, 0x2EEB08u, {name, 0x6A1D50u});
    if (set == 0)
    {
        setReg(ctx, 3, idx << 2);
        ret(ctx, 0);
        return;
    }
    g.st32(table + (idx << 2), value);
    const uint32_t entries = g.ld32(set + 8u);
    const uint32_t entry = g.ld32(entries + (idx << 2));
    setReg(ctx, 3, entry);
    if (static_cast<int32_t>(g.ld32(entry)) >= 4)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t tmpl = g.ld32(entry + 0x28u);
    const uint32_t w0 = g.ld32(tmpl), w1 = g.ld32(tmpl + 4u), w2 = g.ld32(tmpl + 8u);
    const uint32_t alloc = call(rdram, ctx, runtime, 0x24CB50u, {entries});
    const uint32_t fx = call(rdram, ctx, runtime, g.ld32(alloc), {0x134u, 0});
    if (fx != 0)
    {
        g.st32(fx + 4u, w0);
        g.st32(fx + 8u, w1);
        g.st32(fx + 0xCu, w2);
        g.st32(fx, 0);
        g.st32(fx + 0x18u, 0);
        g.st32(fx + 0x14u, 0);
        g.st32(fx + 0x10u, 0);
        g.st32(fx + 0x12Cu, 0);
        g.st32(fx + 0x24u, 0);
        g.st32(fx + 0x1Cu, 0);
        g.st32(fx + 0x20u, 0);
        g.st32(fx + 0x28u, 0);
        for (uint32_t i = 0; i < 0x100u; ++i)
            g.st8(fx + 0x2Cu + i, 0);
        g.stf(fx + 0x130u, 1.0f);
        ctx->f[0] = 1.0f;
    }
    if (g.ld32(tmpl + 0xCu) != 0)
        g.st32(fx + 0x10u, call(rdram, ctx, runtime, 0x1EC260u, {g.ld32(tmpl + 0xCu)}));
    if (g.ld32(tmpl + 0x10u) != 0)
        g.st32(fx + 0x10u, call(rdram, ctx, runtime, 0x1EC260u, {g.ld32(tmpl + 0x10u)}));
    g.st32(fx + 0x24u, call(rdram, ctx, runtime, 0x1E9F70u, {g.ld32(tmpl + 0x18u)}));
    ret(ctx, fx);
}
