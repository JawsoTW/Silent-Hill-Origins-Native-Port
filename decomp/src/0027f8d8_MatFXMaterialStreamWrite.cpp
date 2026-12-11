// 0x27F8D8 MatFXMaterialStreamWrite(stream, length, material): the MatFX plugin's material stream writer (its data at
// the plugin offset in gp-0x77E8; effect types 1 bump map, 2 environment map, 4 dual, 5 UV transform). Writes
// the mode (+0x80), then for each of the two 64-byte slots its type (+0x20) and by type (jump table 0x6ACC60, the
// type read back from the frame):
//   1: minus the float at +0xC (0x249D70), then for the textures at +4 and +8 a "present" flag and, when present,
//      the texture itself (0x2232D8 RwTextureStreamWrite);
//   2: the float at +8 (written straight from the slot), the word at +0xC, then the flag and texture at +4;
//   4: the words at +4 and +8, then the flag and texture at +0;
//   0, 3, 5: nothing more.
// Every word goes through 0x249E08 from the frame (4 bytes). Any failed write gives 0; returns the stream.
// PS2RECOMP-QUIRK: neg.s on the +0xC float (through the upper_fpu helper).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x27F8D8, MatFXMaterialStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: the words written are staged at +0 .. +0x18
    constexpr uint32_t kWriteInt = 0x249E08u, kWriteReal = 0x249D70u, kTextureWrite = 0x2232D8u;
    const uint32_t stream = arg(ctx, 0), texture = arg(ctx, 2);
    const uint32_t record = g.ld32(texture + g.ld32(reg(ctx, 28) - 0x77E8u));
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto writeWord = [&](uint32_t offset, uint32_t value) {
        g.st32(at(offset), value);
        return call(rdram, ctx, runtime, kWriteInt, {stream, at(offset), 4u}) != 0;
    };
    // a present flag, then the texture when there is one
    auto writeTexture = [&](uint32_t offset, uint32_t tex) {
        if (!writeWord(offset, tex != 0 ? 1u : 0u))
            return false;
        if (g.ld32(at(offset)) == 0)
            return true;
        return call(rdram, ctx, runtime, kTextureWrite, {tex, stream}) != 0;
    };

    if (!writeWord(0, g.ld32(record + 0x80u)))
        return ret(ctx, 0);
    for (uint32_t index = 0; index < 2u; ++index)
    {
        const uint32_t slot = record + (index << 6);
        if (!writeWord(4, g.ld32(slot + 0x20u)))
            return ret(ctx, 0);
        bool ok = true;
        switch (g.ld32(at(4)))
        {
        case 1:
            ctx->f[0] = neg_s(fbits(g.ld32(slot + 0xCu))); // left in f0, as in the game
            g.st32(at(8), std::bit_cast<uint32_t>(ctx->f[0]));
            if (call(rdram, ctx, runtime, kWriteReal, {stream, at(8), 4u}) == 0)
                return ret(ctx, 0);
            if (!writeTexture(0xC, g.ld32(slot + 4u)))
                return ret(ctx, 0);
            ok = writeTexture(0x10, g.ld32(slot + 8u));
            break;
        case 2:
            if (call(rdram, ctx, runtime, kWriteReal, {stream, slot + 8u, 4u}) == 0)
                return ret(ctx, 0);
            if (!writeWord(0, g.ld32(slot + 0xCu)))
                return ret(ctx, 0);
            ok = writeTexture(0x14, g.ld32(slot + 4u));
            break;
        case 4:
            if (!writeWord(0, g.ld32(slot + 4u)) || !writeWord(0, g.ld32(slot + 8u)))
                return ret(ctx, 0);
            ok = writeTexture(0x18, g.ld32(slot));
            break;
        default:
            break;
        }
        if (!ok)
            return ret(ctx, 0);
    }
    return ret(ctx, stream);
}
