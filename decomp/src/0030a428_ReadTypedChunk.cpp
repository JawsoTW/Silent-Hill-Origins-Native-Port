// 0x30A428 ReadTypedChunk (obj, in): reads tag 0xB, size 3 (whole words, else 0) and a type from the stream in->+0, moves in->+4 on by 8, and
// hands the rest to the reader for the type (the game's table at 0x6B0EF0: 0xC 0x30D998, 0xD 0x30DA20, 0xE ReadEmptyChunkTag,
// 0xF ReadFloatChunk, 0x10 ReadVectorChunk, 0x11 ReadTwoFloatChunk, 0x12 0x30DC38, 0x13 0x30DCD0, 0x1D 0x30B488, 0x1E
// 0x30DD70, 0x1F ReadObjectChunk; others give 0); when it succeeds moves in->+4 on by 4 more and returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x30A428, ReadTypedChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp) != 0xB)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp | 8, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 8) != 3)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 4, 4});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);
    uint32_t reader = 0;
    switch (g.ld32(sp + 4))
    {
    case 0xC: reader = 0x30D998u; break;
    case 0xD: reader = 0x30DA20u; break;
    case 0xE: reader = 0x30DAA8u; break;
    case 0xF: reader = 0x30DB38u; break;
    case 0x10: reader = 0x30A620u; break;
    case 0x11: reader = 0x30A878u; break;
    case 0x12: reader = 0x30DC38u; break;
    case 0x13: reader = 0x30DCD0u; break;
    case 0x1D: reader = 0x30B488u; break;
    case 0x1E: reader = 0x30DD70u; break;
    case 0x1F: reader = 0x30B820u; break;
    default: break;
    }
    if (reader == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, reader, {obj, in});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
