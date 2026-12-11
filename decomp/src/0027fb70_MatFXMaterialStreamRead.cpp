// 0x27FB70 MatFXMaterialStreamRead(stream, length, material): the MatFX plugin's material stream reader (its data at
// the plugin offset in gp-0x77E8, made when missing: free list at *0x67E698, RwEngineInstance +0x118, hint
// 0x30120, cleared, 0x90 bytes; a failure gives 0). Reads the effects mode and sets it (0x2806F0), then for each
// of the two effect slots its type (jump table 0x6ACC80) and by type:
//   1 bump map: a real (the bumpiness), a flag + texture, a flag + texture; with the first texture the slot gets
//     both (+4, +8) and +0x10 = 1 / the height (+0xC) of the first texture's raster; else the second goes through
//     0x280858 (MatFXSetBumpMapTexture) and is destroyed, or the slot's +4 / +8 are cleared; then 0x280BF0 with
//     the real;
//   2 environment map: a real (coefficient), a word (frame buffer alpha), a flag + texture: 0x280CE0 with the
//     texture (then destroyed), 0x280E48 with the real, 0x280DD8 with the word;
//   4 dual: two words (8 bytes), a flag + texture: 0x280FB8 with the texture (then destroyed), 0x281078 with the
//     words;
//   0, 3, 5 and 6 up: nothing more.
// A "flag + texture" reads the flag (0x249EF8); when set it finds the texture chunk (0x249C28, type 6) and reads
// it (0x2233D0) with the error state saved (0x24A0D8) around it: a failed read whose error is 0x80000000 or 0x16
// counts as "no texture"; any other error is put back (0x24A068) and fails. When the bump map's second texture
// fails, the first is destroyed. Every word / real goes through the frame (0x249EF8 / 0x249EA8). Any failed read
// gives 0; returns the stream.
// PS2RECOMP-QUIRK: cvt.s.w / div.s for the bump map's 1 / height (through the upper_fpu helpers).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x27FB70, MatFXMaterialStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x110); // the game's stack frame: error records at +0 .. +0x40, read words at +0x30 .. +0x70
    constexpr uint32_t kEngine = 0x730FC8u;
    constexpr uint32_t kReadInt = 0x249EF8u, kReadReal = 0x249EA8u, kFindChunk = 0x249C28u, kErrorGet = 0x24A0D8u,
                       kErrorSet = 0x24A068u, kTextureRead = 0x2233D0u, kTextureDestroy = 0x22ADD0u;
    const uint32_t stream = arg(ctx, 0), material = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto read = [&](uint32_t fn, uint32_t offset, uint32_t bytes) {
        return call(rdram, ctx, runtime, fn, {stream, at(offset), bytes}) != 0;
    };
    // a flag, then (when set) the texture chunk; false = fail. texture = 0 when there is none.
    auto readTexture = [&](uint32_t flagOffset, uint32_t errorOffset, uint32_t &texture) {
        texture = 0;
        if (!read(kReadInt, flagOffset, 4u))
            return false;
        if (g.ld32(at(flagOffset)) == 0)
            return true;
        if (call(rdram, ctx, runtime, kFindChunk, {stream, 6, 0, 0}) == 0)
            return false;
        call(rdram, ctx, runtime, kErrorGet, {at(errorOffset)});
        texture = call(rdram, ctx, runtime, kTextureRead, {stream});
        if (texture != 0)
            return true;
        call(rdram, ctx, runtime, kErrorGet, {at(errorOffset)});
        const uint32_t error = g.ld32(at(errorOffset) + 4u);
        if (error == 0x80000000u || error == 0x16u)
            return true;
        call(rdram, ctx, runtime, kErrorSet, {at(errorOffset)});
        return false;
    };

    uint32_t record = g.ld32(material + g.ld32(gp - 0x77E8u));
    if (record == 0)
    {
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 6, 0x680000u); // the game's lui base for the free list stays in a2
        record = call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {g.ld32(0x67E698u), 0x30120u});
        if (record == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x3124F4u, {record, 0, 0x90u});
        g.st32(material + g.ld32(gp - 0x77E8u), record);
    }
    if (!read(kReadInt, 0x50, 4u))
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2806F0u, {material, g.ld32(at(0x50))});

    for (uint32_t index = 0; index < 2u; ++index)
    {
        if (!read(kReadInt, 0x54, 4u))
            return ret(ctx, 0);
        switch (g.ld32(at(0x54)))
        {
        case 1: // bump map
        {
            const uint32_t slot = record + (index << 6);
            uint32_t bumped, bump;
            if (!read(kReadReal, 0x58, 4u))
                return ret(ctx, 0);
            if (!readTexture(0x5C, 0x00, bumped))
                return ret(ctx, 0);
            if (!readTexture(0x60, 0x10, bump))
            {
                if (bumped != 0)
                    call(rdram, ctx, runtime, kTextureDestroy, {bumped});
                return ret(ctx, 0);
            }
            if (bumped != 0)
            {
                const uint32_t raster = g.ld32(bumped);
                ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(raster + 0xCu)));
                g.st32(slot + 8u, bump);
                g.st32(slot + 4u, bumped);
                ctx->f[0] = div_s(1.0f, ctx->f[1]);
                g.st32(slot + 0x10u, std::bit_cast<uint32_t>(ctx->f[0]));
                setReg(ctx, 2, raster);
            }
            else if (bump != 0)
            {
                call(rdram, ctx, runtime, 0x280858u, {material, bump});
                call(rdram, ctx, runtime, kTextureDestroy, {bump});
            }
            else
            {
                g.st32(slot + 8u, 0);
                g.st32(slot + 4u, 0);
            }
            ctx->f[12] = fbits(g.ld32(at(0x58)));
            call(rdram, ctx, runtime, 0x280BF0u, {material});
            break;
        }
        case 2: // environment map
        {
            uint32_t texture;
            if (!read(kReadReal, 0x64, 4u) || !read(kReadInt, 0x68, 4u))
                return ret(ctx, 0);
            if (!readTexture(0x6C, 0x20, texture))
                return ret(ctx, 0);
            if (texture != 0)
            {
                call(rdram, ctx, runtime, 0x280CE0u, {material, texture});
                call(rdram, ctx, runtime, kTextureDestroy, {texture});
            }
            ctx->f[12] = fbits(g.ld32(at(0x64)));
            call(rdram, ctx, runtime, 0x280E48u, {material});
            call(rdram, ctx, runtime, 0x280DD8u, {material, g.ld32(at(0x68))});
            break;
        }
        case 4: // dual
        {
            uint32_t texture;
            if (!read(kReadInt, 0x30, 8u))
                return ret(ctx, 0);
            if (!readTexture(0x70, 0x40, texture))
                return ret(ctx, 0);
            if (texture != 0)
            {
                call(rdram, ctx, runtime, 0x280FB8u, {material, texture});
                call(rdram, ctx, runtime, kTextureDestroy, {texture});
            }
            call(rdram, ctx, runtime, 0x281078u, {material, g.ld32(at(0x30)), g.ld32(at(0x34))});
            break;
        }
        default:
            break;
        }
    }
    return ret(ctx, stream);
}
