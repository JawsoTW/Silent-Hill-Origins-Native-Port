// 0x1BFF38 StepSpriteMenu(menu, args): steps a sprite menu. A pending refresh (+0x310) refreshes and restarts it
// (RefreshSpriteMenu_1BF600, Start_1C13F0(menu, 0, 0, 2.5)). A pending open (+0x308) waits until no window is up
// (HasNonZero10_6B4120 0x1EF8E0), then sets 64 bytes at block +0x44 +0xF8 to 1 and either finishes a pending
// refresh request (+0x304: clears [0x33870C]'s +0x2C via SetField2C when its +0x28 is set, and sets +0x310) or
// closes a pending window (+0x300: CloseWindow_1EFD78([0x6B4120], 0, 1, 0, 2.5), EndAction_1AFB78([0x339168], 0, 1)).
// While +0x2CC is set and nothing is pending it zooms: +0x2CC = Call1B40B8_2DC(menu, args+4), ZoomRect_1C03E8(menu,
// 1, +0x2D0); a zoom within 0.25 of 0.7 (+0x2DC) marks +0x2C4 (unless +0x2A3 is 0xFF); when the zoom ends the block is
// refilled and, with +0x2C8, the halves are copied (DuplicateHalves4, DuplicateHalvesList318) and +8 / +0xC set from
// the 0x1C-byte entry [0x3394D8 + 0x1C * +0x260]. Last, a set +0x2C4 is stepped (Call1B4198At2A0, kept in +0x2C4).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1BFF38, StepSpriteMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto fillBlock = [&]() {
        setReg(ctx, 4, g.ld32(menu + 0x44u) + 0xF8u);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, 0x40u);
        callAt(0x3124F4u); // memset(block + 0xF8, 1, 64)
    };
    // EE mult: the low 32 bits of the product (sign-extended) in lo, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    setReg(ctx, 16, menu);
    setReg(ctx, 17, args);

    if (g.ld32(menu + 0x310u) != 0)
    {
        g.st32(menu + 0x310u, 0u);
        setReg(ctx, 4, menu);
        callAt(0x1BF600u); // RefreshSpriteMenu_1BF600
        ctx->f[12] = 2.5f;
        setReg(ctx, 4, menu);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0u);
        callAt(0x1C13F0u); // Start_1C13F0
    }
    if (g.ld32(menu + 0x308u) != 0 && callAt(0x1EF8E0u) == 0) // HasNonZero10_6B4120
    {
        g.st32(menu + 0x308u, 0u);
        fillBlock();
        setReg(ctx, 2, 0x340000u);
        if (g.ld32(menu + 0x304u) != 0)
        {
            g.st32(menu + 0x304u, 0u);
            const uint32_t screen = g.ld32(0x33870Cu);
            setReg(ctx, 4, screen);
            setReg(ctx, 3, g.ld32(screen + 0x28u));
            setReg(ctx, 2, 1u);
            if (g.ld32(screen + 0x28u) != 0)
            {
                setReg(ctx, 5, 0u);
                callAt(0x17BB88u); // SetField2C
                setReg(ctx, 2, 1u);
            }
            g.st32(menu + 0x310u, 1u);
        }
        else if (setReg(ctx, 2, 0x6B0000u), g.ld32(menu + 0x300u) != 0)
        {
            g.st32(menu + 0x300u, 0u);
            ctx->f[12] = 2.5f;
            setReg(ctx, 4, g.ld32(0x6B4120u));
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 1u);
            setReg(ctx, 7, 0u);
            callAt(0x1EFD78u); // CloseWindow_1EFD78
            setReg(ctx, 2, 0x340000u);
            setReg(ctx, 4, g.ld32(0x339168u));
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 1u);
            callAt(0x1AFB78u); // EndAction_1AFB78
        }
    }

    if (g.ld32(menu + 0x2CCu) != 0 && g.ld32(menu + 0x308u) == 0 && g.ld32(menu + 0x310u) == 0)
    {
        ctx->f[12] = g.ldf(args + 4u);
        setReg(ctx, 4, menu);
        const uint32_t zooming = callAt(0x1C1348u); // Call1B40B8_2DC
        ctx->f[12] = g.ldf(menu + 0x2D0u);
        setReg(ctx, 4, menu);
        setReg(ctx, 5, 1u);
        g.st32(menu + 0x2CCu, zooming);
        callAt(0x1C03E8u); // ZoomRect_1C03E8
        if (g.ld32(menu + 0x2C8u) == 0 && g.ld32(menu + 0x2C4u) == 0)
        {
            ctx->f[0] = g.ldf(menu + 0x2DCu);
            ctx->f[2] = 0.25f;
            ctx->f[1] = sub_s(0.7f, ctx->f[0]);
            setReg(ctx, 3, 0xFFu);
            if (le_s(ctx->f[1], ctx->f[2]))
            {
                setReg(ctx, 2, g.ld8(menu + 0x2A3u));
                if (g.ld8(menu + 0x2A3u) != 0xFFu)
                {
                    setReg(ctx, 2, 1u);
                    g.st8(menu + 0x2A7u, 0xFFu);
                    g.st32(menu + 0x2C4u, 1u);
                    g.st32(menu + 0x2ACu, 0u);
                    g.st8(menu + 0x2ABu, 0u);
                }
                else
                    setReg(ctx, 2, 1u);
            }
        }
        if (g.ld32(menu + 0x2CCu) == 0)
        {
            fillBlock();
            setReg(ctx, 3, g.ld32(menu + 0x2C8u));
            if (g.ld32(menu + 0x2C8u) != 0)
            {
                setReg(ctx, 4, menu);
                setReg(ctx, 5, g.ld32(menu + 0x454u));
                callAt(0x1C1750u); // DuplicateHalves4
                setReg(ctx, 4, menu);
                callAt(0x1C1940u); // DuplicateHalvesList318
                const uint32_t entry = 0x3394D8u + mult(g.ld32(menu + 0x260u), 0x1Cu);
                setReg(ctx, 3, entry - 0x3394D8u);
                setReg(ctx, 4, entry);
                setReg(ctx, 2, entry);
                ctx->f[0] = g.ldf(entry + 4u);
                g.stf(menu + 8u, ctx->f[0]);
                ctx->f[1] = g.ldf(entry + 8u);
                g.stf(menu + 0xCu, ctx->f[1]);
            }
        }
    }
    const uint32_t stepping = g.ld32(menu + 0x2C4u);
    if (stepping == 0)
        return finish(0u);
    ctx->f[12] = g.ldf(args + 4u);
    setReg(ctx, 4, menu);
    const uint32_t v0 = callAt(0x1C1380u); // Call1B4198At2A0
    g.st32(menu + 0x2C4u, v0);
    finish(v0);
}
