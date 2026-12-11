// 0x1C58B8 DrawSlotMenu_1C58B8(menu, view): draws a menu of five slots (0x44 bytes each from +0x264), the last one
// first. A slot not hidden (+0x290 == 0) submits its texture (+0x288) and builds a quad (SetSpriteQuad_1B38A8 with
// sprite 0x69ED78, scale 1 / view+0x80) from its picked rectangle (+0x274..+0x280, when +0x28C is set) or else its
// normal one (+0x264..+0x270, when +0x298 is set); the quad is sent (CallHook730FF8_4) either way. Then, when a
// slot is held (+0x3BC) and it is not slot 6 (+0x3B8), the held slot's texture is drawn centred on the marker
// +0x3B4 at its damped size (DampFloats_1B22E8); with +0x3C0 the cursor texture +0x3D0 is drawn over the menu's own
// quad (+0..+0xC). The marker is drawn (DrawMarker_1B6E38) and, with a caption (+0x3C8) and a current text entry for
// owner+0x144, caption +0x3DC (mode +0x3E4 0) or +0x3E0 (mode 1) is printed at (?, [0x3398D4], 512, 10) in size
// [0x3398D8] (ApplyWithTag with font 0x69ED80, 1).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C58B8, DrawSlotMenu_1C58B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1C0);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x160}, {22, 0x130}, {18, 0x170}, {20, 0x150}, {21, 0x140}, {16, 0x190}, {17, 0x180}};
    const uint64_t menuReg = reg64(ctx, 4), viewReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0x1B0u), ctx->f[22]);
    g.stf(frame.at(0x1A8u), ctx->f[21]);
    g.stf(frame.at(0x1A0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x120u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t sprite = 0x69ED78u;
    setReg64(ctx, 19, menuReg);
    setReg64(ctx, 22, viewReg);
    setReg(ctx, 18, 4u);
    setReg(ctx, 20, 0x6A0000u);
    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    ctx->f[21] = 0.0f;
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[0] = 1.0f;
    setReg(ctx, 2, 0x730000u);
    ctx->f[1] = g.ldf(view + 0x80u);
    setReg(ctx, 21, 0x730FC8u);
    ctx->f[20] = 1.0f;
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[22] = scale;

    // a quad from the four words at rect (x, y, w, h as integers), with sprite 0x69ED78 and mode 1
    const auto setQuadFromInts = [&](uint32_t entry, uint32_t rect) {
        ctx->f[16] = g.ldf(0x730FE0u);
        setReg(ctx, 5, entry);
        ctx->f[12] = cvtsw(static_cast<int32_t>(g.ld32(rect)));
        ctx->f[14] = cvtsw(static_cast<int32_t>(g.ld32(rect + 8u)));
        setReg(ctx, 6, entry);
        ctx->f[13] = cvtsw(static_cast<int32_t>(g.ld32(rect + 4u)));
        setReg(ctx, 4, quad);
        g.stf(sp, 1.0f);
        ctx->f[17] = scale;
        setReg(ctx, 5, sprite);
        ctx->f[18] = 0.0f;
        ctx->f[15] = cvtsw(static_cast<int32_t>(g.ld32(rect + 0xCu)));
        ctx->f[19] = 0.0f;
        g.stf(sp + 8u, 1.0f);
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
    };

    for (int32_t slot = 4; slot >= 0; --slot)
    {
        setReg(ctx, 2, 0x44u);
        const uint32_t off = mult(static_cast<uint32_t>(slot), 0x44u);
        setReg(ctx, 16, off);
        const uint32_t entry = menu + off;
        setReg(ctx, 3, entry);
        setReg(ctx, 2, g.ld32(entry + 0x290u));
        if (g.ld32(entry + 0x290u) == 0)
        {
            setReg(ctx, 2, entry);
            setReg(ctx, 4, g.ld32(entry + 0x288u));
            callAt(0x1B4010u); // Submit_1B4010(texture)
            setReg(ctx, 17, quad);
            setReg(ctx, 5, 0u);
            setReg(ctx, 4, quad);
            setReg(ctx, 6, 0x100u);
            callAt(0x3124F4u); // memset(quad, 0, 0x100)
            setReg(ctx, 3, entry);
            setReg(ctx, 2, g.ld32(entry + 0x28Cu));
            if (g.ld32(entry + 0x28Cu) != 0)
            {
                setReg(ctx, 2, entry);
                setQuadFromInts(entry, entry + 0x274u);
            }
            else
            {
                setReg(ctx, 2, entry);
                setReg(ctx, 3, g.ld32(entry + 0x298u));
                setReg(ctx, 5, entry);
                if (g.ld32(entry + 0x298u) != 0)
                {
                    setReg(ctx, 3, entry);
                    setQuadFromInts(entry, entry + 0x264u);
                }
            }
            setReg(ctx, 4, quad);
            setReg(ctx, 5, 4u);
            callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
        }
        setReg(ctx, 18, static_cast<uint32_t>(slot - 1));
    }
    setReg(ctx, 2, 0x44u);

    setReg(ctx, 2, g.ld32(menu + 0x3BCu));
    if (g.ld32(menu + 0x3BCu) != 0)
    {
        const uint32_t which = g.ld32(menu + 0x3B8u);
        setReg(ctx, 3, which);
        setReg(ctx, 2, which ^ 6u);
        setReg(ctx, 16, 0x44u);
        if (which != 6u)
        {
            const uint32_t off = mult(which, 0x44u);
            setReg(ctx, 4, off);
            setReg(ctx, 2, off + menu);
            setReg(ctx, 4, g.ld32(off + menu + 0x288u));
            callAt(0x1B4010u); // Submit_1B4010(held slot's texture)
            setReg(ctx, 17, quad);
            const uint32_t marker = g.ld32(menu + 0x3B4u);
            setReg(ctx, 18, marker);
            setReg(ctx, 6, 0x100u);
            setReg(ctx, 4, quad);
            setReg(ctx, 5, 0u);
            callAt(0x3124F4u); // memset(quad, 0, 0x100)
            const uint32_t off2 = mult(g.ld32(menu + 0x3B8u), 0x44u);
            setReg(ctx, 5, sp + 0x114u);
            setReg(ctx, 4, sp + 0x110u);
            const uint32_t slotAt = menu + off2;
            setReg(ctx, 2, slotAt);
            setReg(ctx, 3, slotAt);
            ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(slotAt + 0x280u)));
            ctx->f[0] = cvtsw(static_cast<int32_t>(g.ld32(slotAt + 0x27Cu)));
            g.stf(sp + 0x114u, ctx->f[1]);
            g.stf(sp + 0x110u, ctx->f[0]);
            callAt(0x1B3748u); // DampFloats_1B22E8(&w, &h)
            const float w = g.ldf(sp + 0x110u), h = g.ldf(sp + 0x114u);
            setReg(ctx, 2, 0x730000u);
            setReg(ctx, 1, 0x3F000000u);
            ctx->f[0] = 0.5f;
            ctx->f[15] = h;
            ctx->f[14] = w;
            const float halfW = mul_s(w, 0.5f);
            ctx->f[3] = g.ldf(marker + 4u);
            const float halfH = mul_s(h, 0.5f);
            ctx->f[2] = g.ldf(marker);
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[1] = 1.0f;
            setReg(ctx, 5, sprite);
            ctx->f[18] = 0.0f;
            setReg(ctx, 4, quad);
            ctx->f[13] = sub_s(ctx->f[3], halfH);
            ctx->f[16] = g.ldf(0x730FE0u);
            ctx->f[12] = sub_s(ctx->f[2], halfW);
            g.stf(sp + 8u, 1.0f);
            g.stf(sp, 1.0f);
            ctx->f[17] = scale;
            ctx->f[19] = 0.0f;
            setReg(ctx, 6, 0u);
            callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 0)
            setReg(ctx, 4, quad);
            setReg(ctx, 5, 4u);
            callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
        }
    }
    setReg(ctx, 2, g.ld32(menu + 0x3C0u));
    if (g.ld32(menu + 0x3C0u) != 0)
    {
        setReg(ctx, 4, g.ld32(menu + 0x3D0u));
        callAt(0x1B4010u); // Submit_1B4010(cursor texture)
        setReg(ctx, 16, quad);
        setReg(ctx, 5, 0u);
        setReg(ctx, 4, quad);
        setReg(ctx, 6, 0x100u);
        callAt(0x3124F4u); // memset(quad, 0, 0x100)
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 1.0f;
        setReg(ctx, 2, 0x730000u);
        ctx->f[18] = 0.0f;
        ctx->f[12] = g.ldf(menu);
        setReg(ctx, 5, sprite);
        ctx->f[13] = g.ldf(menu + 4u);
        setReg(ctx, 4, quad);
        ctx->f[14] = g.ldf(menu + 8u);
        ctx->f[17] = scale;
        ctx->f[15] = g.ldf(menu + 0xCu);
        ctx->f[19] = 0.0f;
        ctx->f[16] = g.ldf(0x730FE0u);
        setReg(ctx, 6, 1u);
        g.stf(sp + 8u, 1.0f);
        g.stf(sp, 1.0f);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    }
    setReg(ctx, 4, g.ld32(menu + 0x3B4u));
    setReg64(ctx, 5, viewReg);
    callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)

    setReg(ctx, 2, g.ld32(menu + 0x3C8u));
    setReg(ctx, 4, sp + 0x20u);
    if (g.ld32(menu + 0x3C8u) != 0)
    {
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x10u);
        callAt(0x3124F4u); // memset(place, 0, 16)
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 1, 0x44000000u);
        ctx->f[1] = 512.0f;
        ctx->f[0] = g.ldf(0x3398D4u);
        setReg(ctx, 16, quad);
        setReg(ctx, 1, 0x41200000u);
        ctx->f[2] = 10.0f;
        g.stf(sp + 0x24u, ctx->f[0]);
        g.stf(sp + 0x28u, 512.0f);
        g.stf(sp + 0x2Cu, 10.0f);
        const uint32_t owner = g.ld32(menu + 0x44u);
        setReg(ctx, 2, owner);
        const uint64_t a = g.ldu64(sp + 0x20u), b = g.ldu64(sp + 0x28u);
        setReg64(ctx, 5, a);
        setReg64(ctx, 6, b);
        g.stu64(sp + 0x10u, a);
        g.stu64(sp + 0x18u, b);
        setReg(ctx, 4, g.ld32(owner + 0x144u));
        callAt(0x216EA0u); // GetCurrent702D34(owner+0x144)
        const uint64_t entryReg = reg64(ctx, 2);
        setReg64(ctx, 4, entryReg);
        if (entryReg != 0)
        {
            const uint32_t mode = g.ld32(menu + 0x3E4u);
            setReg(ctx, 3, mode);
            setReg(ctx, 2, 1u);
            if (mode == 0 || mode == 1u)
            {
                setReg(ctx, 2, 0x340000u);
                setReg(ctx, 7, 0x6A0000u);
                setReg(ctx, 5, g.ld32(menu + (mode == 0 ? 0x3DCu : 0x3E0u)));
                setReg(ctx, 6, quad);
                ctx->f[12] = g.ldf(0x3398D8u);
                setReg(ctx, 7, 0x69ED80u);
                setReg(ctx, 8, 1u);
                callAt(0x2173B0u); // ApplyWithTag(entry, caption, place, font, 1, size)
            }
            else
                setReg(ctx, 2, 0x340000u);
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x120u)), 8);
    ctx->f[22] = g.ldf(frame.at(0x1B0u));
    ctx->f[21] = g.ldf(frame.at(0x1A8u));
    ctx->f[20] = g.ldf(frame.at(0x1A0u));
    retVoid(ctx);
}
