// 0x30B820 ReadObjectChunk (obj, in): reads tag 0x1F, size 3 (each a whole word, else 0) and a type number from the stream in->+0, moves in->+4
// on by 8, looks the type up in in->+8 (0x2AD9A0; none gives 0), attaches it to obj (0x2AA1C8) and lets the type's reader
// (+0x30) read the rest (obj, stream); moves in->+4 on by 4 plus what it returns; returns 1, or 0 on failure
#include "decomp_d.h"

PS2X_DECOMP(0x30B820, ReadObjectChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp) != 0x1F)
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
    const uint32_t types = g.ld32(in + 8);
    if (types == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t type = jal(rdram, ctx, runtime, 0x2AD9A0u, {types, g.ld32(sp + 4)});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t type64 = reg64(ctx, 2);
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, type64);
    jal(rdram, ctx, runtime, 0x2AA1C8u);
    const uint32_t size = jal(rdram, ctx, runtime, g.ld32(type + 0x30), {obj, g.ld32(in)});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4 + size);
    ret(ctx, 1);
}
