// 0x15E6F0 ReadRecords_15E6F0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF100)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6933A0): types 0-4 / 6 / 8 / 10 copy the data float to obj+0x50 / +0x54 / +0x5C / +0x60 /
// +0x64 / +0x78 / +0x84 / +0x8C, types 7 / 9 the data word to obj+0x80 / +0x88, type 5 turns the data colour bytes
// (r, g, b, a) into floats / 255 at obj+0x68 / +0x6C / +0x70 / +0x74, type 11 stores 3 (data word set) or 2 in obj+0x4C
// and types 12 / 13 assign the refs obj+0x90 / +0x98 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)). Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). Then sets obj+0x7C and returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15E6F0, ReadRecords_15E6F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF100u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        // the float field per type (0 = not a float record)
        static const uint32_t kFloat[11] = {0x50, 0x54, 0x5C, 0x60, 0x64, 0, 0x78, 0, 0x84, 0, 0x8C};
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            const uint32_t data = record + 8;
            setReg(ctx, 2, 0x690000u);
            switch (type)
            {
            case 5:
            {
                // the colour, copied through the stack byte by byte, then each byte / 255
                const uint32_t colour = g.ldu32(data);
                g.st32(frame.at(0x20), colour);
                g.st32(frame.at(0x10), colour);
                const float k = fbits(0x3B808081u); // 1 / 255
                // PS2RECOMP-QUIRK: cvt.s.w / mul.s go through the recompiler's FPU helpers.
                const float r = mul_s(cvtsw(int32_t(colour & 0xFF)), k);
                const float gr = mul_s(cvtsw(int32_t(colour >> 8 & 0xFF)), k);
                const float a = mul_s(cvtsw(int32_t(colour >> 24)), k);
                const float b = mul_s(cvtsw(int32_t(colour >> 16 & 0xFF)), k);
                g.stf(obj + 0x68, r);
                g.stf(obj + 0x6C, gr);
                g.stf(obj + 0x74, a);
                g.stf(obj + 0x70, b);
                break;
            }
            case 7: g.st32(obj + 0x80, g.ld32(data)); break;
            case 9: g.st32(obj + 0x88, g.ld32(data)); break;
            case 11: g.st32(obj + 0x4C, g.ld32(data) != 0 ? 3 : 2); break;
            case 12: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x90, data, 0}); break;
            case 13: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x98, data, 0}); break;
            default:
                if (type < 11 && kFloat[type] != 0)
                {
                    ctx->f[0] = g.ldf(data);
                    g.stf(obj + kFloat[type], ctx->f[0]);
                }
                break;
            }
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        } while (g.ld32(g.ld32(reader)) != 0);
    }
    g.st32(obj + 0x7C, 1);
    ret(ctx, 1);
}
