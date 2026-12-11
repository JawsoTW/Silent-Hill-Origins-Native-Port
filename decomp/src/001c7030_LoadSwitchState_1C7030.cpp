// 0x1C7030 LoadSwitchState(panel): opens a switch panel and loads its switches (the other half of SaveSwitchState
// 0x1C71D0). After UpdateFlag14From17E428 (0x1AEF80) the range +0x260, when set, goes to the middle (SetRange256Mid
// 0x1B6DF0). The switch block +0x44 has +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 cleared and +0x298, +0x2A4, +0x29C
// are cleared. The saved word under the name [0x3398EC] (FindOrCreate_6B4144 0x1F48D0, FindOrAddByName 0x1F4F58,
// Call1F5340Kind3 0x1F4D70 with 0x69F2C8) is unpacked four bits per switch into +0x278..+0x294; with no saved word
// (0) the eight defaults at 0x69F410 are copied instead. Last +0x2A0, +0x2A8..+0x2B0, +0x2B8 = 0 and +0x2B4 = 5.0.
// Returns the top four bits of the saved word, or 0x6A0000 (an upper-half load) for the defaults.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C7030, LoadSwitchState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 16, panel);

    callAt(0x1AEF80u); // UpdateFlag14From17E428 (panel)
    const uint32_t range = g.ld32(panel + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, 4u);
    if (range != 0)
        callAt(0x1B6DF0u); // SetRange256Mid (range, 4)
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(panel + 0x44u) + 4u * i + 0x1D0u, 0u);
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, 8u);
    for (uint32_t off : {0xF4u, 0x2Cu, 0x1D0u})
        g.st32(g.ld32(panel + 0x44u) + off, 0u);
    setReg(ctx, 3, g.ld32(panel + 0x44u));
    for (uint32_t off : {0x298u, 0x2A4u, 0x29Cu})
        g.st32(panel + off, 0u);
    const uint32_t word = frame.at(0u);
    g.st32(word, 0u);
    const uint32_t name = g.ld32(0x3398ECu);
    setReg(ctx, 17, name);
    setReg(ctx, 18, 0x69F2C8u);

    const uint32_t table = callAt(0x1F48D0u); // FindOrCreate_6B4144
    if (table != 0)
    {
        setReg(ctx, 4, table);
        setReg(ctx, 5, name);
        setReg(ctx, 6, 0u);
        const uint32_t entry = callAt(0x1F4F58u); // FindOrAddByName
        if (entry != 0)
        {
            setReg(ctx, 4, entry);
            setReg(ctx, 5, 0x69F2C8u);
            setReg(ctx, 6, word);
            callAt(0x1F4D70u); // Call1F5340Kind3 (fills the word)
        }
    }

    const uint32_t bits = g.ld32(word);
    uint32_t v0;
    if (bits != 0)
    {
        for (uint32_t i = 0; i < 8u; ++i)
            g.st32(panel + 0x278u + 4u * i, (bits >> (4u * i)) & 0xFu);
        v0 = bits >> 28;
    }
    else
    {
        for (uint32_t k = 0; k < 0x20u; k += 8)
            g.stu64(panel + 0x278u + k, g.ldu64(0x69F410u + k));
        v0 = 0x6A0000u;
    }
    ctx->f[0] = 0.0f;
    ctx->f[1] = 5.0f;
    g.stf(panel + 0x2A0u, 0.0f);
    g.stf(panel + 0x2B4u, 5.0f);
    g.st32(panel + 0x2A8u, 0u);
    g.st32(panel + 0x2ACu, 0u);
    g.stf(panel + 0x2B8u, 0.0f);
    g.stf(panel + 0x2B0u, 0.0f);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, v0);
}
