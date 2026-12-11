// 0x1BA830 DrawLabelMenu_1BA830(menu, view): draws a label menu. After its parts (ForEach_1AF040) and sparkles
// (DrawSparkles_1BDBA8(+0x364)) it draws either its title (+0x32C set: ApplyWithTag of +0x2D8 at the place
// 0x69D540, size 12) or the row of labels (DrawLabelRow_1BCB70 with the label list +0x368 and its current entry
// +0x350). When the menu has entries (+0x324 > 0) and its box +0x35C is not busy (+0xDC), the current entry
// (NthNode_2DC) is shown by kind +0x2AC: kinds 1 and 3 print a number (+0x58, or +0x64 when +0x60 is not 999999,
// else the "--" text 0x221E) at the place 0x3392D0 (20 to the left unless Global33830CHas198); kind 2 draws the
// charge (DrawCharge_1BAD68 with 1 / view+0x80); kind 0 with +0x300 draws the entry's name (+0x2D0, or +0x2D4 when
// the entry's +0x68 is 0) at the same place, the colour 0x69D7A0 dimmed (alpha 0x4B) unless the hook at 0x7310B0
// says yes or [0x338474] / [0x338478] is set. Then, with a text set and the box not busy, the menu's caption +0x2C8
// goes in the damped box 0x3392D8 at size 12, or 8 if it does not fit in one line, or in the box 0x3392E8 if it
// still does not fit. Last the choice labels +0x360 (DrawChoiceLabels_1BC758) when it has any.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1BA830, DrawLabelMenu_1BA830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t menuReg = reg64(ctx, 4), viewReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x100);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0xD0}, {22, 0x80}, {16, 0xE0}, {18, 0xC0}, {19, 0xB0}, {20, 0xA0}, {21, 0x90}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x70u)), &ctx->r[31], 8);
    g.stf(frame.at(0xF0u), ctx->f[20]);
    setReg64(ctx, 17, menuReg);
    setReg64(ctx, 22, viewReg);
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto copy16 = [&](uint32_t dst, uint32_t src, int r0, int r1) {
        const uint64_t a = g.ldu64(src), b = g.ldu64(src + 8u);
        setReg64(ctx, r0, a);
        setReg64(ctx, r1, b);
        g.stu64(dst, a);
        g.stu64(dst + 8u, b);
    };
    const auto current = [&]() {
        setReg(ctx, 2, g.ld32(menu + 0x44u));
        setReg(ctx, 4, g.ld32(g.ld32(menu + 0x44u) + 0x144u));
        return static_cast<uint32_t>(callAt(0x216EA0u)); // GetCurrent702D34(owner+0x144)
    };
    const auto nthNode = [&]() {
        setReg64(ctx, 4, menuReg);
        return callAt(0x1BE2D0u); // NthNode_2DC(menu)
    };
    // the place at 0x3392D0 copied to `at`, damped (DampPair_1B22E8, result kept at `keep`), its x 20 to the left
    // unless Global33830CHas198
    const auto placeText = [&](uint32_t at, uint32_t keep, uint32_t copyAt) {
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, 0x3392D0u);
        const uint64_t xy = g.ldu64(0x3392D0u);
        setReg64(ctx, 8, xy);
        g.stu64(at, xy);
        g.stu64(copyAt, g.ldu64(at));
        const uint64_t lo = g.ld32(copyAt), hi = g.ld32(copyAt + 4u);
        setReg64(ctx, 2, lo);
        setReg64(ctx, 4, hi << 32 | lo);
        const uint64_t pair = callAt(0x1B37C0u); // DampPair_1B22E8(x, y)
        setReg64(ctx, 3, pair & 0xFFFFFFFFu);
        setReg64(ctx, 2, pair >> 32);
        g.st32(keep, static_cast<uint32_t>(pair));
        g.st32(keep + 4u, static_cast<uint32_t>(pair >> 32));
        ctx->f[20] = g.ldf(at);
        const uint64_t has = callAt(0x1B22E8u); // Global33830CHas198()
        ctx->f[0] = 0.0f;
        if (has == 0)
        {
            setReg(ctx, 1, 0x41A00000u);
            ctx->f[0] = 20.0f;
        }
        ctx->f[0] = sub_s(ctx->f[20], ctx->f[0]);
        g.stf(at, ctx->f[0]);
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    setReg(ctx, 4, g.ld32(menu + 0x364u));
    setReg64(ctx, 5, viewReg);
    callAt(0x1BDBA8u); // DrawSparkles_1BDBA8(sparkles, view)
    setReg(ctx, 2, g.ld32(menu + 0x32Cu));
    const bool title = g.ld32(menu + 0x32Cu) != 0;
    setReg(ctx, 2, 0x6A0000u);
    if (title)
    {
        setReg(ctx, 3, g.ld32(menu + 0x44u));
        setReg(ctx, 7, 0x69D540u);
        copy16(sp + 0x20u, 0x69D540u, 4, 5);
        setReg(ctx, 16, sp + 0x20u);
        setReg(ctx, 4, g.ld32(g.ld32(menu + 0x44u) + 0x144u));
        const uint64_t text = callAt(0x216EA0u); // GetCurrent702D34(owner+0x144)
        setReg(ctx, 5, g.ld32(menu + 0x2D8u));
        setReg(ctx, 1, 0x41400000u);
        ctx->f[12] = 12.0f;
        setReg64(ctx, 4, text);
        setReg(ctx, 6, sp + 0x20u);
        setReg(ctx, 7, 0x69D768u);
        setReg(ctx, 8, 1u);
        callAt(0x2173B0u); // ApplyWithTag(text, +0x2D8, place, 0x69D768, 1, 12)
    }
    else
    {
        const uint32_t list = menu + 0x368u;
        setReg(ctx, 16, list);
        const uint32_t node = g.ld32(list + (g.ld32(menu + 0x350u) << 3));
        setReg(ctx, 2, node);
        setReg(ctx, 18, 0u);
        if (node != 0)
            setReg(ctx, 18, g.ld32(node + 8u));
        const uint32_t label = static_cast<uint32_t>(reg64(ctx, 18));
        const uint64_t nth = nthNode();
        g.st32(sp, g.ld32(menu + 0x354u));
        g.st32(sp + 8u, g.ld32(menu + 0x358u));
        g.st32(sp + 0x10u, label);
        setReg(ctx, 12, g.ld32(menu + 0x354u));
        setReg(ctx, 7, list);
        setReg(ctx, 3, g.ld32(menu + 0x358u));
        setReg64(ctx, 9, nth);
        setReg(ctx, 4, g.ld32(menu + 0x35Cu));
        setReg64(ctx, 5, viewReg);
        setReg(ctx, 8, g.ld32(menu + 0x324u));
        setReg(ctx, 6, menu + 0x33Cu);
        setReg(ctx, 10, g.ld32(menu + 0x2DCu));
        setReg(ctx, 11, g.ld32(menu + 0x10u));
        callAt(0x1BCB70u); // DrawLabelRow_1BCB70(box, view, menu+0x33C, list, count, entry, +0x2DC, +0x10)
    }

    setReg(ctx, 2, g.ld32(menu + 0x324u));
    if (static_cast<int32_t>(g.ld32(menu + 0x324u)) > 0)
    {
        const uint32_t text = current();
        setReg(ctx, 18, text);
        const uint32_t entry = g.ld32(static_cast<uint32_t>(nthNode()));
        setReg(ctx, 19, entry);
        setReg(ctx, 2, g.ld32(menu + 0x35Cu));
        setReg(ctx, 3, g.ld32(g.ld32(menu + 0x35Cu) + 0xDCu));
        bool caption = true;
        if (g.ld32(g.ld32(menu + 0x35Cu) + 0xDCu) == 0)
        {
            setReg(ctx, 21, 1u);
            if (text == 0)
                caption = false;
            else
            {
                const uint32_t kind = g.ld32(menu + 0x2ACu);
                setReg(ctx, 3, kind);
                if (kind == 1u || kind == 3u)
                {
                    setReg(ctx, 2, 3u);
                    const uint32_t buf = sp + 0x30u;
                    setReg(ctx, 4, buf);
                    setReg(ctx, 5, 0u);
                    setReg(ctx, 16, buf);
                    setReg(ctx, 6, 0x20u);
                    callAt(0x3124F4u); // memset(buf, 0, 0x20)
                    setReg(ctx, 3, g.ld32(menu + 0x2ACu));
                    setReg(ctx, 2, 0xF0000u);
                    bool number = true;
                    if (g.ld32(menu + 0x2ACu) == 1u)
                        setReg(ctx, 6, g.ld32(entry + 0x58u));
                    else
                    {
                        setReg(ctx, 3, g.ld32(entry + 0x60u));
                        setReg(ctx, 2, 999999u);
                        if (g.ld32(entry + 0x60u) == 999999u)
                            number = false;
                        else
                            setReg(ctx, 6, g.ld32(entry + 0x64u));
                    }
                    setReg(ctx, 4, buf);
                    if (number)
                        setReg(ctx, 5, 0x69D550u);
                    else
                    {
                        setReg(ctx, 5, 0x69D558u);
                        setReg(ctx, 6, 0x221Eu);
                    }
                    callAt(0x314E00u); // sprintfWide(buf, fmt, value)
                    placeText(sp + 0x20u, sp + 0x50u, sp + 0x60u);
                    setReg(ctx, 1, 0x41400000u);
                    ctx->f[12] = 12.0f;
                    setReg(ctx, 5, buf);
                    setReg(ctx, 7, 0x69D7A0u);
                    setReg(ctx, 4, text);
                    setReg(ctx, 6, sp + 0x20u);
                    callAt(0x2172B0u); // DrawTextAt_2172B0(text, buf, place, 0x69D7A0, 12)
                }
                else if (kind == 2u)
                {
                    setReg(ctx, 2, 2u);
                    setReg(ctx, 5, entry);
                    setReg(ctx, 1, 0x3F800000u);
                    ctx->f[0] = g.ldf(view + 0x80u);
                    ctx->f[12] = div_s(1.0f, ctx->f[0]);
                    setReg64(ctx, 4, menuReg);
                    callAt(0x1BAD68u); // DrawCharge_1BAD68(menu, entry, 1 / view+0x80)
                }
                else
                {
                    setReg(ctx, 2, 2u);
                    setReg(ctx, 5, entry);
                    if (kind == 0)
                    {
                        setReg(ctx, 2, g.ld32(menu + 0x300u));
                        const bool named = g.ld32(menu + 0x300u) != 0;
                        setReg(ctx, 2, 0x6A0000u);
                        if (named)
                        {
                            setReg(ctx, 16, 0x73108Cu);
                            setReg(ctx, 3, 0x69D7A0u);
                            setReg(ctx, 8, g.ld32(0x69D7A0u));
                            g.st32(sp + 0x20u, g.ld32(0x69D7A0u));
                            setReg(ctx, 20, 0u);
                            const uint32_t first = g.ld32(static_cast<uint32_t>(nthNode()));
                            setReg(ctx, 3, 0x340000u);
                            const uint32_t hook = g.ld32(0x7310B0u);
                            setReg(ctx, 6, hook);
                            setReg(ctx, 4, first);
                            setReg(ctx, 5, g.ld32(0x33932Cu));
                            const uint64_t yes = callAt(hook); // hook(first entry, [0x33932C])
                            setReg(ctx, 2, 0x340000u);
                            uint32_t dim = 0;
                            if (yes == 0)
                            {
                                setReg(ctx, 3, g.ld32(0x338474u));
                                setReg(ctx, 4, 1u);
                                if (g.ld32(0x338474u) == 0)
                                {
                                    setReg(ctx, 3, 0x340000u);
                                    setReg(ctx, 2, g.ld32(0x338478u));
                                    setReg(ctx, 4, g.ld32(0x338478u) == 0 ? 0u : 1u);
                                }
                                dim = static_cast<uint32_t>(reg64(ctx, 4)) ^ 1u;
                                setReg(ctx, 20, dim);
                            }
                            setReg(ctx, 2, 0x4Bu);
                            if (dim != 0)
                                g.st8(sp + 0x23u, 0x4Bu);
                            setReg(ctx, 7, 0x3392D0u);
                            setReg64(ctx, 4, g.ldu64(0x3392D0u));
                            placeText(sp + 0x30u, sp + 0x40u, sp + 0x50u);
                            setReg(ctx, 2, g.ld32(entry + 0x68u));
                            setReg(ctx, 5, g.ld32(entry + 0x68u) == 0 ? g.ld32(menu + 0x2D4u) : g.ld32(menu + 0x2D0u));
                            setReg(ctx, 1, 0x41400000u);
                            ctx->f[12] = 12.0f;
                            setReg(ctx, 4, text);
                            setReg(ctx, 6, sp + 0x30u);
                            setReg(ctx, 7, sp + 0x20u);
                            callAt(0x2172B0u); // DrawTextAt_2172B0(text, name, place, colour, 12)
                        }
                    }
                }
            }
        }
        if (caption)
        {
            if (text == 0)
                caption = false;
            else
            {
                setReg(ctx, 2, g.ld32(menu + 0x35Cu));
                setReg(ctx, 3, g.ld32(g.ld32(menu + 0x35Cu) + 0xDCu));
                if (g.ld32(g.ld32(menu + 0x35Cu) + 0xDCu) != 0)
                    caption = false;
            }
        }
        if (caption)
        {
            const uint32_t box = sp + 0x20u, wide = sp + 0x30u;
            setReg(ctx, 16, box);
            copy16(box, 0x3392D8u, 4, 5);
            setReg(ctx, 7, 0x3392D8u);
            setReg(ctx, 19, wide);
            setReg(ctx, 2, 0x3392E8u);
            copy16(wide, 0x3392E8u, 8, 9);
            setReg(ctx, 3, 0x340000u);
            setReg(ctx, 4, box);
            setReg(ctx, 5, box + 4u);
            setReg(ctx, 6, box + 8u);
            setReg(ctx, 7, box + 0xCu);
            callAt(0x1B3680u); // DampFloats4_1B22E8(box)
            setReg(ctx, 1, 0x41400000u);
            ctx->f[20] = 12.0f;
            setReg(ctx, 4, wide);
            setReg(ctx, 5, wide + 4u);
            setReg(ctx, 6, wide + 8u);
            setReg(ctx, 7, wide + 0xCu);
            callAt(0x1B3680u); // DampFloats4_1B22E8(wide box)
            const auto lines = [&](float size) {
                setReg(ctx, 5, g.ld32(menu + 0x2C8u));
                setReg(ctx, 4, text);
                setReg(ctx, 6, box);
                ctx->f[12] = size;
                const bool fits = static_cast<int64_t>(callAt(0x217510u)) < 2; // Start2157B8At(text, caption, box, size)
                setReg(ctx, 2, fits ? 1u : 0u);
                setReg(ctx, 7, 0x6A0000u);
                return fits;
            };
            uint32_t place = box;
            if (!lines(12.0f))
            {
                setReg(ctx, 1, 0x41000000u);
                ctx->f[20] = 8.0f;
                if (!lines(8.0f))
                    place = wide;
            }
            setReg(ctx, 5, g.ld32(menu + 0x2C8u));
            setReg(ctx, 4, text);
            setReg(ctx, 6, place);
            ctx->f[12] = ctx->f[20];
            setReg(ctx, 7, 0x69D790u);
            setReg(ctx, 8, 1u);
            callAt(0x2173B0u); // ApplyWithTag(text, caption, place, 0x69D790, 1, size)
        }
    }

    const uint32_t choices = g.ld32(menu + 0x360u);
    setReg(ctx, 4, choices);
    setReg(ctx, 2, g.ld32(choices));
    if (g.ld32(choices) != 0)
    {
        setReg64(ctx, 5, viewReg);
        callAt(0x1BC758u); // DrawChoiceLabels_1BC758(choices, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x70u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xF0u));
    retVoid(ctx);
}
