// 0x1BEFE8 OpenLabelMenu(menu): sets up a label menu as it opens. The block +0x44's kind +0x150 picks the mode:
// 0x1B clears +0x2F8 and +0x2FC, 1 sets +0x2F8, 2 sets +0x2FC. +0x27C = the hash of the name [0x33943C]
// (HashNameNoCase_1F36B8 0x1F3648); with no resource yet (+0x29C) the one named +0x278, if any, is found
// (FindResource_1B44D0). After UpdateFlag14From17E428, InitTextures_196780 and Global33898C_17F648
// (kept in +0x2C8) the state words are cleared, +0x2A3 = 0xFF, and without +0x2FC the entry +0x2C8 is opened
// (OpenEntry_1BF158(menu, 0, entry)). The block's +0x1E0..+0x1EC are cleared, the 38 names +0x324.. are looked up into
// +0x3BC.. (skipping empty ones) and the block's +0x1D0 is cleared. Returns the block.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BEFE8, OpenLabelMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 16, menu);

    const uint32_t kind = g.ld32(g.ld32(menu + 0x44u) + 0x150u);
    setReg(ctx, 3, 1u);
    if (kind == 0x1Bu)
    {
        g.st32(menu + 0x2F8u, 0u);
        g.st32(menu + 0x2FCu, 0u);
    }
    else if (setReg(ctx, 2, 2u), kind == 1u)
    {
        g.st32(menu + 0x2F8u, 1u);
        g.st32(menu + 0x2FCu, 0u);
    }
    else if (kind == 2u)
    {
        g.st32(menu + 0x2FCu, 1u);
        g.st32(menu + 0x2F8u, 0u);
    }
    setReg(ctx, 4, g.ld32(0x33943Cu));
    setReg(ctx, 5, 0u);
    const uint32_t v0 = callAt(0x1F3648u); // HashNameNoCase_1F36B8
    g.st32(menu + 0x27Cu, v0);
    setReg(ctx, 3, g.ld32(menu + 0x29Cu));
    if (g.ld32(menu + 0x29Cu) == 0)
    {
        const uint32_t name = g.ld32(menu + 0x278u);
        setReg(ctx, 4, name);
        if (name != 0)
            g.st32(menu + 0x29Cu, callAt(0x1B44D0u)); // FindResource_1B44D0
    }
    setReg(ctx, 4, menu);
    callAt(0x1AEF80u); // UpdateFlag14From17E428
    callAt(0x196780u); // InitTextures_196780
    g.st32(menu + 0x2C8u, callAt(0x17F648u)); // Global33898C_17F648
    setReg(ctx, 3, g.ld32(menu + 0x44u));
    setReg(ctx, 4, 0xFFu);
    for (uint32_t off : {0x30Cu, 0x300u, 0x2C4u, 0x2CCu, 0x2F4u})
        g.st32(menu + off, 0u);
    g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 0u);
    g.st8(menu + 0x2A3u, 0xFFu);
    setReg(ctx, 2, g.ld32(menu + 0x2FCu));
    if (g.ld32(menu + 0x2FCu) == 0)
    {
        setReg(ctx, 6, g.ld32(menu + 0x2C8u));
        setReg(ctx, 4, menu);
        setReg(ctx, 5, 0u);
        callAt(0x1BF158u); // OpenEntry_1BF158
    }
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(menu + 0x44u) + 4u * i + 0x1D0u, 0u);
    setReg(ctx, 5, 8u);
    setReg(ctx, 6, menu + 0x324u);
    for (int i = 0x25; i >= 0; --i)
    {
        const uint32_t k = static_cast<uint32_t>(0x25 - i);
        setReg(ctx, 18, menu + 0x324u + 4u * k);
        setReg(ctx, 17, menu + 0x3BCu + 4u * k);
        setReg(ctx, 19, static_cast<uint32_t>(i));
        const uint32_t name = g.ld32(menu + 0x324u + 4u * k);
        setReg(ctx, 4, name);
        if (name != 0)
            g.st32(menu + 0x3BCu + 4u * k, callAt(0x1B44D0u)); // FindResource_1B44D0
    }
    const uint32_t block = g.ld32(menu + 0x44u);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    g.st32(block + 0x1D0u, 0u);
    ret(ctx, block);
}
