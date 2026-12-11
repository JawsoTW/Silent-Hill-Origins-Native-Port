// 0x1ED1F8 BindSlotTextures33E7BC(obj, list): when list is set and obj's slot (obj + word at 0x33E7BC) has a root
// node (+4), does for that root what BindTreeTextures (0x1ECFE8) does, with list's first word as the table: the
// children (+0x10, +0x14) through 0x1ECFE8, then binds the root itself when it is used and not yet bound (+0x1C,
// +0x20 = table entries, 0x1E9D90, +0 = 0x1ECC40, name copied into +0x2C). Returns obj (whole register). 0x40-byte
// frame: return address at +0, s2 at +0x10, s1 at +0x20, s0 at +0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ED1F8, BindSlotTextures33E7BC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64), list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 18, obj64);
    const auto done = [&]
    {
        std::memcpy(&ctx->r[16], s, 48);
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
    };
    if (list64 == 0)
        return done();
    setReg(ctx, 3, 0x340000u);
    const uint32_t root = g.ld32(obj + g.ld32(0x33E7BCu) + 4u);
    const uint32_t table = g.ld32(list);
    setReg(ctx, 16, root);
    setReg(ctx, 17, table);
    if (root == 0)
        return done();
    for (const uint32_t off : {0x10u, 0x14u})
    {
        const uint32_t child = g.ld32(root + off);
        setReg(ctx, 4, child);
        if (child != 0)
        {
            setReg(ctx, 5, table);
            call(rdram, ctx, runtime, 0x1ECFE8u);
        }
    }
    for (const uint32_t off : {4u, 0x1Cu, 0x20u, 0u})
    {
        const uint32_t v = g.ld32(root + off);
        if ((off == 4u) == (v == 0))
            return done();
    }
    const uint32_t a = g.ld32((g.ld32(root + 8u) << 2) + table);
    g.st32(root + 0x1Cu, a);
    const uint32_t bAt = (g.ld32(root + 0xCu) << 2) + table;
    setReg(ctx, 3, bAt);
    const uint32_t b = g.ld32(bAt);
    g.st32(root + 0x20u, b);
    setReg(ctx, 2, b);
    setReg(ctx, 4, root);
    setReg(ctx, 5, table);
    setReg(ctx, 6, a);
    call(rdram, ctx, runtime, 0x1E9D90u);
    setReg(ctx, 4, root);
    call(rdram, ctx, runtime, 0x1ECC40u);
    const uint64_t bound = reg64(ctx, 2);
    g.st32(root, static_cast<uint32_t>(bound));
    if (bound == 0)
        return done();
    setReg(ctx, 4, root);
    if (g.ld32(root + 0x20u) == 0)
        return done();
    setReg(ctx, 17, 0);
    call(rdram, ctx, runtime, 0x1EC0B8u);
    uint32_t item = 0;
    if (reg64(ctx, 2) != 0)
        item = g.ld32(reg(ctx, 2));
    setReg(ctx, 17, item);
    setReg(ctx, 4, root + 0x2Cu);
    setReg(ctx, 6, 0xFFu);
    setReg(ctx, 5, item != 0 ? item + 0x10u : 0x6A1E90u);
    call(rdram, ctx, runtime, 0x312FA8u);
    done();
}
