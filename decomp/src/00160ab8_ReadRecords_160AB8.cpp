// 0x160AB8 ReadRecords_160AB8(obj, src): func_13BF68 (0x13BF68)(obj, src), then reads src's records (InitPair_1FC320
// (0x1FC700)(&reader, src, the word 0x6BF590); jump table 0x6935C0, 22 types) into obj's settings: types 0-9 and 11-16,
// 20, 21 copy their data word to obj+0x44 ... (type 0 also sets the flag 0x33864C; type 13 stores the value at +0x80
// and its square at +0x84), type 10 unpacks a colour word into r / g / b over 255 at +0x6C / +0x70 / +0x74, type 17
// stores 2 or 0 at +0xAC, types 18 / 19 assign the refs +0x94 / +0x9C (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref,
// data, 0)). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). Then the value
// at +0x80 is raised to +0x88 + 0.01 when below +0x88; f0 is left holding it. v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x160AB8, ReadRecords_160AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13BF68u);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF590u)});

    // the plain copies: type -> field (floats and words alike, moved as bits)
    static const uint32_t kField[22] = {0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0,
                                        0x78, 0x7C, 0x80, 0x88, 0x8C, 0x90, 0,    0,    0,    0xA4, 0xA8};
    uint32_t cursor = g.ld32(reader);
    if (g.ld32(cursor) != 0)
    {
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            const uint32_t data = record + 8;
            setReg(ctx, 2, 0x690000u);
            switch (type)
            {
            case 10:
            {
                // PS2RECOMP-QUIRK: cvt.s.w / div.s go through the recompiler's FPU helpers.
                const uint32_t colour = g.ld32(data);
                const float scale = fbits(0x437F0000u); // 255
                const float green = div_s(cvtsw(int32_t(colour) >> 8 & 0xFF), scale);
                const float red = div_s(cvtsw(colour & 0xFF), scale);
                const float blue = div_s(cvtsw(int32_t(colour) >> 16 & 0xFF), scale);
                g.stf(obj + 0x70, green);
                g.stf(obj + 0x6C, red);
                g.stf(obj + 0x74, blue);
                break;
            }
            case 13:
            {
                const float value = g.ldf(data);
                g.stf(obj + 0x80, value);
                g.stf(obj + 0x84, mul_s(value, value)); // PS2RECOMP-QUIRK: mul.s
                break;
            }
            case 17:
                g.st32(obj + 0xAC, g.ld32(data) != 0 ? 2 : 0);
                break;
            case 18:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x94, data, 0});
                break;
            case 19:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x9C, data, 0});
                break;
            default:
                if (type < 22)
                {
                    g.st32(obj + kField[type], g.ld32(data));
                    if (type == 0)
                        g.st32(0x33864Cu, 1);
                }
                break;
            }
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
            cursor = g.ld32(reader);
        } while (g.ld32(cursor) != 0);
    }
    else
        cursor = 0;

    ctx->f[0] = g.ldf(obj + 0x80);
    ctx->f[1] = g.ldf(obj + 0x88);
    if (lt_s(ctx->f[0], ctx->f[1]))
    {
        ctx->f[0] = add_s(ctx->f[1], fbits(0x3C23D70Au)); // + 0.01; PS2RECOMP-QUIRK: add.s
        g.stf(obj + 0x80, ctx->f[0]);
    }
    ret(ctx, cursor);
}
