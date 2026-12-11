// 0x1ECFE8 BindTreeTextures(node, table): recursively for the children +0x10 and +0x14 first. Then, for a node that
// is used (+4) and not yet bound (+0x1C, +0x20 and +0 all 0): +0x1C = table[+8], +0x20 = table[+0xC],
// 0x1E9D90(node, table, +0x1C), +0 = 0x1ECC40(node); when that worked and +0x20 is set, copies (0x312FA8, 0xFF bytes)
// into node+0x2C the name at +0x10 of the item 0x1EC0B8(node) points at, or 0x6A1E90 when there is none.
// 0x30-byte frame: return address at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ECFE8, BindTreeTextures, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4), table64 = reg64(ctx, 5);
    const uint32_t node = static_cast<uint32_t>(node64), table = static_cast<uint32_t>(table64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, node64);
    setReg64(ctx, 17, table64);
    const auto done = [&]
    {
        std::memcpy(&ctx->r[16], s, 32);
        retVoid(ctx);
    };
    const uint32_t left = g.ld32(node + 0x10u);
    setReg(ctx, 4, left);
    if (left != 0)
        call(rdram, ctx, runtime, 0x1ECFE8u);
    const uint32_t right = g.ld32(node + 0x14u);
    setReg(ctx, 4, right);
    if (right != 0)
    {
        setReg64(ctx, 5, table64);
        call(rdram, ctx, runtime, 0x1ECFE8u);
    }
    for (const uint32_t off : {4u, 0x1Cu, 0x20u, 0u})
    {
        const uint32_t v = g.ld32(node + off);
        setReg(ctx, 2, v);
        if ((off == 4u) == (v == 0))
            return done();
    }
    const uint32_t a = g.ld32((g.ld32(node + 8u) << 2) + table);
    g.st32(node + 0x1Cu, a);
    const uint32_t bAt = (g.ld32(node + 0xCu) << 2) + table;
    setReg(ctx, 3, bAt);
    const uint32_t b = g.ld32(bAt);
    g.st32(node + 0x20u, b);
    setReg(ctx, 2, b);
    setReg64(ctx, 4, node64);
    setReg64(ctx, 5, table64);
    setReg(ctx, 6, a);
    call(rdram, ctx, runtime, 0x1E9D90u);
    setReg64(ctx, 4, node64);
    call(rdram, ctx, runtime, 0x1ECC40u);
    const uint64_t bound = reg64(ctx, 2);
    g.st32(node, static_cast<uint32_t>(bound));
    if (bound == 0)
        return done();
    const uint32_t tex = g.ld32(node + 0x20u);
    setReg(ctx, 2, tex);
    setReg64(ctx, 4, node64);
    if (tex == 0)
        return done();
    setReg(ctx, 17, 0);
    call(rdram, ctx, runtime, 0x1EC0B8u);
    uint32_t item = 0;
    if (reg64(ctx, 2) != 0)
        item = g.ld32(reg(ctx, 2));
    setReg(ctx, 17, item);
    setReg(ctx, 4, node + 0x2Cu);
    setReg(ctx, 6, 0xFFu);
    setReg(ctx, 5, item != 0 ? item + 0x10u : 0x6A1E90u);
    call(rdram, ctx, runtime, 0x312FA8u);
    done();
}
