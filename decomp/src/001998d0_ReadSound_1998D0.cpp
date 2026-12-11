// 0x1998D0 ReadSound_1998D0(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src,
// the word 0x6F8100)) and walks its records {size, type, data...} until a size of 0 (jump table 0x699D90):
// 1 calls Call2E1E70OnSlots6F8A68 (0x1D9810); 2 / 3 assign the refs obj+0x68 / +0x60 (AssignRef1FECD8 (0x1FF3D0)
// (obj+0x38, ref, data, 0)); 4 sets the name obj+0x74 (Call1FEB08Then1FE690 (0x1FF380)(obj+0x74, data, 0)); 5 the
// float obj+0x5C; 6 the volume obj+0x40, also as (int)(v * 65535) into Global6F8A64 (0x1D9908)+0x6A0; 7 / 8 / 9 the
// floats obj+0x44 / +0x48 / +0x4C, copied to Global6F8A60 (0x1D9918)+0x80 / +0x84 / +0x7C and flagged 0x20 / 0x40 /
// 0x10 in its +0x88; 10 CallGlobal6F8A64Ex_199EE8 (0x199EE8)(obj, data word); 11 the word obj+0x58. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1998D0, ReadSound_1998D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    // the jump-table targets: some callees see them in a0
    static const uint32_t kTarget[12] = {0x199A7Cu, 0x199A18u, 0x199A28u, 0x199A38u, 0x199A68u, 0x199A58u,
                                         0x19992Cu, 0x199964u, 0x199990u, 0x1999C0u, 0x1999F0u, 0x199A08u};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6F8100u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x6A0000u);
        if (type < 12)
            setReg(ctx, 4, kTarget[type]);
        // 7 / 8 / 9: the float field, where it goes in the global block, and its flag
        static const uint32_t kCopy[3][3] = {{0x44, 0x80, 0x20}, {0x48, 0x84, 0x40}, {0x4C, 0x7C, 0x10}};
        switch (type)
        {
        case 1:
            call(rdram, ctx, runtime, 0x1D9810u);
            break;
        case 2:
        case 3:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (type == 2 ? 0x68u : 0x60u), record + 8, 0});
            break;
        case 4:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x74, record + 8, 0});
            break;
        case 5:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x5C, ctx->f[0]);
            break;
        case 6:
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x40, ctx->f[0]);
            const uint32_t global = call(rdram, ctx, runtime, 0x1D9908u);
            ctx->f[0] = mul_s(g.ldf(obj + 0x40), fbits(0x477FFF00u)); // 65535.0
            const uint32_t level = static_cast<uint32_t>(cvtws(ctx->f[0]));
            ctx->f[1] = fbits(level);
            g.st32(global + 0x6A0, level);
            break;
        }
        case 7:
        case 8:
        case 9:
        {
            const uint32_t *copy = kCopy[type - 7];
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + copy[0], ctx->f[0]);
            const uint32_t global = call(rdram, ctx, runtime, 0x1D9918u);
            ctx->f[0] = g.ldf(obj + copy[0]);
            g.stf(global + copy[1], ctx->f[0]);
            const uint32_t again = call(rdram, ctx, runtime, 0x1D9918u);
            g.st32(again + 0x88, g.ld32(again + 0x88) | copy[2]);
            break;
        }
        case 10:
            call(rdram, ctx, runtime, 0x199EE8u, {obj, g.ld32(record + 8)});
            break;
        case 11:
            g.st32(obj + 0x58, g.ld32(record + 8));
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
