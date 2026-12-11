// 0x152C98 DrawTextBox_152C98(box, screen): only while the game state (0x339168)->+0x150 is 0x1B (else returns
// state ^ 0x1B). Starts the box's text (Start2157B8At 0x217510 at size 14 with the rect at box+0xAC) when +0x74 is 0,
// +0x7C is set and Set25C_216C70b (0x2176F0) agrees. While +0x44 and +0x74 are set it draws the 0x692730 backdrop
// (512 wide, raised 14 when +0x74 >= 3) with 1 / screen->+0x80 as the texture scale, then, when +0x6C is set, lays
// out the text with ApplyWithTag (0x2173B0) after scrolling it by the reveal (+0xC0: centred on 448 by +0xA8 lines
// of 16; +0xBC: the lines not yet shown) times 14 * Const1_75 (0x216F08), and finishes with func_153A50 (when
// ApplyWithTag gave a result) or PlaceText_153B18.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x152C98, DrawTextBox_152C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), screen = arg(ctx, 1);
    const Frame frame(ctx, 0x190);
    const uint32_t rect = frame.at(0x10), quad = frame.at(0x20);
    const float lineHeight = fbits(0x41600000u); // 14

    const uint32_t notShowing = g.ld32(g.ld32(0x339168u) + 0x150) ^ 0x1B;
    if (notShowing != 0)
        return ret(ctx, notShowing);

    // copies the box's rect (16 bytes at +0xAC, unaligned) to the stack
    const auto copyRect = [&] {
        g.stu64(rect, g.ldu64(box + 0xAC));
        g.stu64(rect + 8, g.ldu64(box + 0xB4));
    };

    if (g.ld32(box + 0x74) == 0 && g.ld32(box + 0x7C) != 0 &&
        call(rdram, ctx, runtime, 0x2176F0u, {g.ld32(box + 0x68), g.ld32(box + 0x7C)}) != 0)
    {
        ctx->f[12] = lineHeight;
        copyRect();
        g.st32(box + 0x74, call(rdram, ctx, runtime, 0x217510u, {g.ld32(box + 0x68), g.ld32(box + 0x7C), rect}));
        g.st32(box + 0x78, 0);
    }
    if (g.ld32(box + 0x44) == 0)
        return ret(ctx, 0);
    if (g.ld32(box + 0x74) == 0)
        return ret(ctx, 1);

    // the backdrop
    copyRect();
    const float one = fbits(0x3F800000u), width = fbits(0x44000000u); // 512
    const float top = g.ldf(rect + 4);
    g.st32(rect, 0);
    // PS2RECOMP-QUIRK: div.s / sub.s / mul.s / add.s go through the recompiler's FPU helpers.
    const float texScale = div_s(one, g.ldf(screen + 0x80));
    g.stf(rect + 8, width);
    g.stf(rect + 0xC, sub_s(width, top));
    if (int32_t(g.ld32(box + 0x74)) >= 3)
        g.stf(rect + 4, sub_s(top, lineHeight));
    g.stf(frame.at(8), one);
    g.stf(frame.at(0), one);
    ctx->f[12] = g.ldf(rect);
    ctx->f[13] = g.ldf(rect + 4);
    ctx->f[14] = g.ldf(rect + 8);
    ctx->f[15] = g.ldf(rect + 0xC);
    ctx->f[16] = g.ldf(0x730FE0u);
    ctx->f[17] = texScale;
    ctx->f[18] = 0.0f;
    ctx->f[19] = 0.0f;
    call(rdram, ctx, runtime, 0x1B38A8u, {quad, 0x692730u, 0});
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});

    const uint32_t text = g.ld32(box + 0x6C);
    if (text != 0)
    {
        const uint32_t tag = g.ld32(box + 0x50);
        copyRect();
        // the copy is left in a3 / t0, which the reveal's Const1_75 calls see
        setReg64(ctx, 7, g.ldu64(box + 0xAC));
        setReg64(ctx, 8, g.ldu64(box + 0xB4));
        if (g.ld32(box + 0xC0) != 0)
        {
            // centred: the lines shown so far, scrolled up from 448
            const float half = fbits(0x3F000000u);
            call(rdram, ctx, runtime, 0x216F08u, {});
            const float scale1 = ctx->f[0];
            const int32_t lines = int32_t(g.ld32(box + 0xA8));
            const float linesF = cvtsw(lines);
            const int32_t hidden = lines - int32_t(g.ld32(box + 0x74) - g.ld32(box + 0x78));
            g.stf(rect + 0xC, mul_s(mul_s(linesF, lineHeight), scale1));
            g.stf(rect + 4, mul_s(sub_s(fbits(0x43E00000u), mul_s(linesF, fbits(0x41800000u))), half));
            call(rdram, ctx, runtime, 0x216F08u, {g.ld32(box + 0x78)});
            const float shift = mul_s(mul_s(mul_s(cvtsw(hidden), lineHeight), ctx->f[0]), half);
            g.stf(rect + 4, add_s(g.ldf(rect + 4), shift));
        }
        else if (g.ld32(box + 0xBC) != 0)
        {
            // the lines not yet revealed push the text down
            const int32_t shown = int32_t(g.ld32(box + 0x74)), lines = int32_t(g.ld32(box + 0xA8));
            if (!(lines < shown))
            {
                const int32_t start = shown - int32_t(g.ld32(box + 0x78));
                if (start < lines)
                {
                    const float rest = cvtsw(lines - start);
                    call(rdram, ctx, runtime, 0x216F08u, {uint32_t(lines)});
                    const float shift = mul_s(mul_s(rest, lineHeight), ctx->f[0]);
                    g.stf(rect + 4, add_s(g.ldf(rect + 4), shift));
                }
            }
        }
        ctx->f[12] = lineHeight;
        g.st32(box + 0x70, call(rdram, ctx, runtime, 0x2173B0u, {g.ld32(box + 0x68), text, rect, 0x3385D8u, tag}));
    }
    if (g.ld32(box + 0x70) != 0)
    {
        ctx->f[12] = texScale;
        return (static_cast<void>(call(rdram, ctx, runtime, 0x153A50u, {box})), retVoid(ctx));
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x153B18u, {box})), retVoid(ctx));
}
