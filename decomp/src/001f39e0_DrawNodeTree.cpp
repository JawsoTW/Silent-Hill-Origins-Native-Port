// 0x1F39E0 DrawNodeTree(node, x, y): debug tree print. Formats the node's line into a 0x400-byte stack buffer
// (0x313F10(buf, 0x6A2680, '-' when it has children (+0x1C) else ' ', name +0); for type (+0xC) 2 again with
// 0x6A2688, 0x6A2690, name); with the font 0x216EA0(0x6A26A0), when 0 < *y < 448 draws it at {*x, *y} with
// 0x217190(font, buf, &pos, 0x1F4358(word at 0x33EAF8, node), size) (size in f12 = the int at 0x33EAF4 as a float).
// Then *y += (int)(size * 1.5) and, when +0x28 is set, draws each child (+0x1C, then siblings +0x24) one size step to
// the right (recursively, x on the stack). 0x4B0-byte frame: return address at +0x430, s5..s0 at +0x440..+0x490, f20
// at +0x4A0; pos at +0x400, its build copy at +0x410, the child x at +0x420.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

// The body; the recursion calls it directly, as the game's jal does, with the return address 0x1F3B7C (saved in the
// child's frame like the original's).
static void drawNodeTree(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4), x64 = reg64(ctx, 5), y64 = reg64(ctx, 6);
    const uint32_t node = static_cast<uint32_t>(node64), x = static_cast<uint32_t>(x64), y = static_cast<uint32_t>(y64);
    Frame f(ctx, 0x4B0);
    uint64_t s[12];
    std::memcpy(s, &ctx->r[16], 96);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(0x490u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x498u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x430), ra);
    const float f20 = ctx->f[20];
    g.stf(f.at(0x4A0), f20);
    setReg64(ctx, 16, node64);
    setReg64(ctx, 17, y64);
    setReg64(ctx, 20, x64);
    const uint32_t buf = f.at(0);
    // The line: "-name" with children, " name" without (format 0x6A2680), type 2 nodes use 0x6A2688 instead.
    const uint32_t kids = g.ld32(node + 0x1Cu);
    setReg(ctx, 3, kids);
    setReg(ctx, 2, 0x20u);
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x6A2680u, kids == 0 ? 0x20u : 0x2Du, g.ld32(node)});
    const uint32_t type = g.ld32(node + 0xCu);
    setReg(ctx, 3, type);
    setReg(ctx, 2, 2);
    if (type == 2)
        call(rdram, ctx, runtime, 0x313F10u, {buf, 0x6A2688u, 0x6A2690u, g.ld32(node)});
    setReg(ctx, 21, 0x340000u);
    call(rdram, ctx, runtime, 0x216EA0u, {0x6A26A0u});
    const uint64_t font = reg64(ctx, 2);
    setReg64(ctx, 18, font);
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x410), 0u, 8u});
    const float px = g.ldf(x), py = g.ldf(y);
    g.stf(f.at(0x410), px);
    g.stf(f.at(0x414), py);
    const uint64_t pos = g.ldu64(f.at(0x410));
    setReg64(ctx, 2, pos);
    g.stu64(f.at(0x400), pos);
    const float top = g.ldf(f.at(0x404));
    ctx->f[0] = 0.0f;
    ctx->f[1] = top;
    setReg(ctx, 19, f.at(0x400));
    if (lt_s(0.0f, top))
    {
        ctx->f[0] = fbits(0x43E00000u);
        setReg(ctx, 1, 0x43E00000u);
        if (lt_s(top, fbits(0x43E00000u)))
        {
            setReg(ctx, 2, 0x340000u);
            if (font != 0)
            {
                const float size = cvtsw(static_cast<int32_t>(g.ld32(0x33EAF4u)));
                ctx->f[20] = size;
                call(rdram, ctx, runtime, 0x1F4358u, {g.ld32(0x33EAF8u), node});
                setReg64(ctx, 7, reg64(ctx, 2));
                setReg64(ctx, 4, font);
                setReg(ctx, 6, f.at(0x400));
                setReg(ctx, 5, buf);
                ctx->f[12] = size;
                call(rdram, ctx, runtime, 0x217190u);
            }
        }
    }
    const float step = mul_s(cvtsw(static_cast<int32_t>(g.ld32(0x33EAF4u))), 1.5f);
    const int32_t stepInt = cvtws(step);
    const float stepF = cvtsw(stepInt);
    const float ny = add_s(g.ldf(y), stepF);
    ctx->f[0] = step;
    ctx->f[1] = stepF;
    ctx->f[2] = ny;
    setReg(ctx, 1, 0x3FC00000u);
    g.stf(y, ny);
    const uint32_t open = g.ld32(node + 0x28u);
    setReg(ctx, 2, open);
    if (open != 0)
    {
        const float indent = cvtsw(static_cast<int32_t>(g.ld32(0x33EAF4u)));
        const float cx = add_s(g.ldf(x), indent);
        ctx->f[1] = indent;
        ctx->f[0] = cx;
        uint32_t child = g.ld32(node + 0x1Cu);
        g.stf(f.at(0x420), cx);
        while (child != 0)
        {
            setReg(ctx, 16, child);
            setReg(ctx, 4, child);
            setReg(ctx, 5, f.at(0x420));
            setReg64(ctx, 6, y64);
            setReg(ctx, 31, 0x1F3B7Cu);
            drawNodeTree(rdram, ctx, runtime);
            child = g.ld32(child + 0x24u);
            setReg(ctx, 4, child);
        }
    }
    std::memcpy(&ctx->r[16], s, 96);
    ctx->f[20] = f20;
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}

PS2X_DECOMP(0x1F39E0, DrawNodeTree, ps2x_decomp::Calls)
{
    drawNodeTree(rdram, ctx, runtime);
}
