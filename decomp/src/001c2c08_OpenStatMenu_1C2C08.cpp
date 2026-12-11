// 0x1C2C08 OpenStatMenu(menu): sets up a stats menu as it opens. Clears 0x28 bytes at +0x828 and +0x28C, finds the
// resource named +0x264 into +0x268 (FindResource_1B44D0) and sends the three texts +0x80C..+0x814 to the block +0x44
// (SendTo_1B25F0) into +0x818..+0x820, copying the first two answers' +4 floats to +0x834 / +0x848. Stat 9 goes up by
// 1.0 (GetFloat6BF9A0 0x17E428, SetFloat6BF9A0 0x17E440), the percentages are updated (0x180158), the options set up
// (InitOptions_1C3228) and value 1 set (SetValue_181060). Then the first of stats 10..12 above zero picks the colour
// i (Call1807D8On6BFA38 0x180DF8 with the pair at +0x850 + 12*i, SetColor_1C3798(menu, i)), or colour 0 when none is.
// Last +0x878 = 0 and +0x874 = 1; returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C2C08, OpenStatMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto with = [&](uint32_t fn, uint32_t a0, uint32_t a1) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        return callAt(fn);
    };
    setReg(ctx, 16, menu);
    setReg(ctx, 18, 0u);
    setReg(ctx, 17, 0u);

    setReg(ctx, 6, 0x28u);
    with(0x3124F4u, menu + 0x828u, 0u); // memset(menu + 0x828, 0, 0x28)
    setReg(ctx, 4, menu);
    callAt(0x1AEF80u); // UpdateFlag14From17E428
    g.st32(menu + 0x28Cu, 0u);
    setReg(ctx, 4, g.ld32(menu + 0x264u));
    g.st32(menu + 0x268u, callAt(0x1B44D0u)); // FindResource_1B44D0
    g.st32(menu + 0x818u, with(0x1B25F0u, g.ld32(menu + 0x44u), g.ld32(menu + 0x80Cu))); // SendTo_1B25F0
    g.st32(menu + 0x81Cu, with(0x1B25F0u, g.ld32(menu + 0x44u), g.ld32(menu + 0x810u)));
    g.st32(menu + 0x820u, with(0x1B25F0u, g.ld32(menu + 0x44u), g.ld32(menu + 0x814u)));
    const uint32_t first = g.ld32(menu + 0x818u), second = g.ld32(menu + 0x81Cu);
    setReg(ctx, 2, first);
    setReg(ctx, 3, second);
    ctx->f[0] = g.ldf(first + 4u);
    g.stf(menu + 0x834u, ctx->f[0]);
    ctx->f[1] = g.ldf(second + 4u);
    g.stf(menu + 0x848u, ctx->f[1]);
    setReg(ctx, 4, 9u);
    callAt(0x17E428u); // GetFloat6BF9A0 (9)
    ctx->f[12] = add_s(ctx->f[0], 1.0f);
    setReg(ctx, 4, 9u);
    callAt(0x17E440u); // SetFloat6BF9A0 (9, stat + 1)
    callAt(0x180158u); // UpdateStatPercentages_180158
    setReg(ctx, 4, menu);
    callAt(0x1C3228u); // InitOptions_1C3228
    const uint32_t stats = frame.at(0u);
    setReg(ctx, 6, 0xCu);
    with(0x3124F4u, stats, 0u); // memset(stats, 0, 12)
    for (uint32_t i = 0; i < 3u; ++i)
    {
        setReg(ctx, 4, 0xAu + i);
        callAt(0x17E428u); // GetFloat6BF9A0 (10 + i)
        g.stf(stats + 4u * i, ctx->f[0]);
    }
    setReg(ctx, 4, 1u);
    callAt(0x181060u); // SetValue_181060

    ctx->f[1] = 0.0f;
    uint32_t colour = 0;
    bool found = false;
    for (; colour < 3u; ++colour)
    {
        setReg(ctx, 17, colour);
        ctx->f[0] = g.ldf(stats + 4u * colour);
        if (lt_s(0.0f, ctx->f[0]))
        {
            found = true;
            break;
        }
    }
    if (found)
    {
        setReg(ctx, 18, 1u);
        with(0x180DF8u, g.ld32(menu + 0x850u + 0xCu * colour), g.ld32(menu + 0x854u + 0xCu * colour)); // Call1807D8On6BFA38
        with(0x1C3798u, menu, colour); // SetColor_1C3798
    }
    else
    {
        setReg(ctx, 17, 3u);
        with(0x180DF8u, g.ld32(menu + 0x850u), g.ld32(menu + 0x854u));
        with(0x1C3798u, menu, 0u);
    }
    g.st32(menu + 0x878u, 0u);
    g.st32(menu + 0x874u, 1u);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, 1u);
}
