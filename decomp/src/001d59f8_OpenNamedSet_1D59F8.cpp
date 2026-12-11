// 0x1D59F8 OpenNamedSet(unused, name, e0, e1, e2, e3): replaces the named set kept at 0x339B94. An old set is
// finished first (Finish_1AE140(set, 0)) and the word cleared. With a name, a new set is made (CreateNamedSet_1AD780(
// name, 0, ...)) and kept, its +0xC4 callback set to 0x1D64C8 (SetFieldC4_1AE3E8), and each non-zero entry
// number e0..e3 adds the entry from the table at 0x339B98 (AddEntry_1AE310(set, table[e], 0)), is stored at
// 0x6F8818 + 4i and sets bit i of the mask at 0x6F8828.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D59F8, OpenNamedSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    const uint32_t entries[4] = {arg(ctx, 2), arg(ctx, 3), static_cast<uint32_t>(reg64(ctx, 8)), static_cast<uint32_t>(reg64(ctx, 9))};
    const Frame frame(ctx, 0x80);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x50}, {16, 0x70}, {17, 0x60}, {19, 0x40}, {20, 0x30}, {21, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg64(ctx, 17, reg64(ctx, 6));
    setReg64(ctx, 19, reg64(ctx, 7));
    setReg64(ctx, 20, reg64(ctx, 8));
    setReg64(ctx, 21, reg64(ctx, 9));
    setReg64(ctx, 16, reg64(ctx, 5));
    setReg(ctx, 18, 0x340000u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t keptAt = 0x339B94u, table = 0x339B98u, mask = 0x6F8828u;

    const uint32_t old = g.ld32(keptAt);
    setReg(ctx, 4, old);
    if (old != 0)
    {
        setReg(ctx, 5, 0u);
        callAt(0x1AE140u); // Finish_1AE140(set, 0)
    }
    g.st32(keptAt, 0u);
    setReg(ctx, 4, name);
    if (name != 0)
    {
        setReg(ctx, 5, 0u);
        g.st32(frame.at(0u), 0u);
        for (int r = 6; r <= 11; ++r)
            setReg(ctx, r, 0u);
        const uint32_t set = callAt(0x1AD780u); // CreateNamedSet_1AD780(name, 0, ...)
        setReg(ctx, 4, set);
        setReg(ctx, 5, 0x1D64C8u);
        g.st32(keptAt, set);
        callAt(0x1AE3E8u); // SetFieldC4_1AE3E8(set, 0x1D64C8)
        for (uint32_t i = 0; i < 4; ++i)
        {
            const uint32_t e = entries[i];
            setReg(ctx, 2, 0x340000u);
            if (e == 0)
                continue;
            setReg(ctx, 3, e * 4u + table);
            setReg(ctx, 2, table);
            setReg(ctx, 4, g.ld32(keptAt));
            setReg(ctx, 6, 0u);
            setReg(ctx, 5, g.ld32(e * 4u + table));
            callAt(0x1AE310u); // AddEntry_1AE310(set, table[e], 0)
            setReg(ctx, 4, 0x700000u);
            setReg(ctx, 3, 0x700000u);
            g.st32(0x6F8818u + 4u * i, e);
            const uint32_t bits = g.ld32(mask) | (1u << i);
            setReg(ctx, 2, bits);
            g.st32(mask, bits);
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}
