// 0x27F640 MatFXMaterialCopy(dst, src): the MatFX plugin's material copy callback: copies src's MatFX data (its
// plugin slot at the offset in gp-0x77E8, two effect slots typed 1 bump map, 2 environment map, 4 dual, 5 UV
// transform) to dst. Gives 0 when src has none, or when dst has none and making one fails (free list at *0x67E698,
// RwEngineInstance +0x118, hint 0x30120; a new one is cleared, 0x90 bytes, and stored). Then dst gets src's mode
// (0x2806F0, named SetTextureFilterMode: it sets the MatFX effects, with the record's +0x80) and each of src's
// two 64-byte slots is copied by its type at +0x20 (jump table 0x6ACC40) through the slot accessors:
//   1: first type-1 word and minus float (0x280C48 / 0x280C90) to 0x280BA0 / 0x280BF0, then the slot's +4 / +8
//      textures are copied raw and each gets one more reference (+0x54);
//   2: the type-2 word 4 / word 0 / float 8 / word C (0x280E98 / 0x280EE0 / 0x280F70 / 0x280F28) to 0x280CE0 (only
//      when word 4 is set) / 0x280D88 / 0x280E48 / 0x280DD8;
//   4: the type-4 word 0 and pair (0x281118 / 0x281160 into the frame) to 0x280FB8 (when set) / 0x281078;
//   5: the type-5 pair (0x281220 into the frame) to 0x2811C8;
//   0, 3 and 6 up: nothing.
// Quirk of the original: after a type-5 slot, src and dst become what 0x281220 / 0x2811C8 return (both return their
// object, so this changes nothing in practice). Returns dst.
// PS2RECOMP-QUIRK: none of its own float math (it only moves floats); kept in f20 like the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F640, MatFXMaterialCopy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the game's stack frame: the out-parameters at +0 / +4 / +8 / +0xC
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t dstObject = arg(ctx, 0);
    uint32_t src = arg(ctx, 1), dst = dstObject;
    const uint32_t gp = reg(ctx, 28);
    const float savedF20 = ctx->f[20];
    float &f20 = ctx->f[20];
    auto finish = [&](uint32_t value) {
        f20 = savedF20;
        return ret(ctx, value);
    };

    const uint32_t srcRecord = g.ld32(src + g.ld32(gp - 0x77E8u));
    if (srcRecord == 0)
        return finish(0);
    uint32_t dstRecord = g.ld32(dstObject + g.ld32(gp - 0x77E8u));
    if (dstRecord == 0)
    {
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 6, 0x680000u); // the game's lui base for the free list stays in a2
        dstRecord = call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {g.ld32(0x67E698u), 0x30120u});
        if (dstRecord == 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x3124F4u, {dstRecord, 0, 0x90u});
        g.st32(dstObject + g.ld32(gp - 0x77E8u), dstRecord);
    }
    call(rdram, ctx, runtime, 0x2806F0u, {dstObject, g.ld32(srcRecord + 0x80u)});

    const uint32_t outs = stackFrame.at(0);
    for (uint32_t index = 0; index < 2u; ++index)
    {
        const uint32_t offset = index << 6;
        setReg(ctx, 5, offset);
        switch (g.ld32(srcRecord + offset + 0x20u))
        {
        case 1:
        {
            const uint32_t to = dstRecord + offset, from = srcRecord + offset;
            const uint32_t word = call(rdram, ctx, runtime, 0x280C48u, {src});
            call(rdram, ctx, runtime, 0x280C90u, {src});
            f20 = ctx->f[0];
            call(rdram, ctx, runtime, 0x280BA0u, {dst, word});
            ctx->f[12] = f20;
            call(rdram, ctx, runtime, 0x280BF0u, {dst});
            const uint32_t first = g.ld32(from + 4u);
            g.st32(to + 4u, first);
            g.st32(to + 8u, g.ld32(from + 8u));
            if (first != 0)
                g.st32(first + 0x54u, g.ld32(first + 0x54u) + 1u);
            const uint32_t second = g.ld32(to + 8u);
            if (second != 0)
                g.st32(second + 0x54u, g.ld32(second + 0x54u) + 1u);
            break;
        }
        case 2:
        {
            const uint32_t texture = call(rdram, ctx, runtime, 0x280E98u, {src});
            const uint32_t word0 = call(rdram, ctx, runtime, 0x280EE0u, {src});
            call(rdram, ctx, runtime, 0x280F70u, {src});
            f20 = ctx->f[0];
            const uint32_t wordC = call(rdram, ctx, runtime, 0x280F28u, {src});
            if (texture != 0)
                call(rdram, ctx, runtime, 0x280CE0u, {dst, texture});
            call(rdram, ctx, runtime, 0x280D88u, {dst, word0});
            call(rdram, ctx, runtime, 0x280DD8u, {dst, wordC});
            ctx->f[12] = f20;
            call(rdram, ctx, runtime, 0x280E48u, {dst});
            break;
        }
        case 4:
        {
            const uint32_t texture = call(rdram, ctx, runtime, 0x281118u, {src});
            call(rdram, ctx, runtime, 0x281160u, {src, outs, outs + 4u});
            if (texture != 0)
                call(rdram, ctx, runtime, 0x280FB8u, {dst, texture});
            call(rdram, ctx, runtime, 0x281078u, {dst, g.ld32(outs), g.ld32(outs + 4u)});
            break;
        }
        case 5:
        {
            const uint32_t newSrc = call(rdram, ctx, runtime, 0x281220u, {src, outs + 8u, outs + 0xCu});
            dst = call(rdram, ctx, runtime, 0x2811C8u, {dst, g.ld32(outs + 8u), g.ld32(outs + 0xCu)});
            src = newSrc;
            break;
        }
        default:
            break;
        }
    }
    return finish(dstObject);
}
