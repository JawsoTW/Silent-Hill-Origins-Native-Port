// 0x19B458 ReadRecords_19B458(obj, src): ReadFrameRecords_19BF60 (0x19BF60)(obj, src) first, then the chunk reader
// on the stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6F8154)) walks the records {size, type, value at
// +8} until a size of 0. By type (a table at 0x69A120 for 0-17): references through AssignRef1FECD8 (0x1FF3D0) into
// obj+0x4C ("RwMatrix*"), +0x54, +0x80, +0x78 and Call1FEB08Then1FE690 (0x1FF380) into +0x5C / +0x8C; 3 restarts
// (Restart_19BCF8); words / floats into obj+0x70, +0x74, +0x6C and the light obj->+0x40 (+0x58 / +0x5C / +0x90 /
// +0x94, positive floats +0x88 / +0x8C, flag 4 of +0x4C), telling the light's handler (+0x48) through
// CallHandlerEntryByRef (0x2D9C40) / CallHandlerEntryFloatRef (0x2D9D48); 16 looks a float up (GetTable339060Float
// 0x19BD80) for +0x68 and the light's +0x54. Each step moves the cursor by the size and calls SkipToNextChunk
// (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x19B458, ReadRecords_19B458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), src = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    const uint32_t assignRef = 0x1FF3D0u, assignOther = 0x1FF380u, tellFloat = 0x2D9D48u;

    call(rdram, ctx, runtime, 0x19BF60u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6F8154u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);

    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t value = record + 8;
        const uint32_t light = g.ld32(obj + 0x40);
        // tells the light's handler (when it has one) a float setting
        const auto tell = [&](uint32_t what, float setting) {
            const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48);
            if (handler != 0)
            {
                ctx->f[12] = setting;
                call(rdram, ctx, runtime, tellFloat, {handler, what, 1});
            }
        };
        switch (g.ld32(record + 4))
        {
        case 0:
            call(rdram, ctx, runtime, assignRef, {obj + 0x44, obj + 0x4C, value, 0x69A110u}); // "RwMatrix*"
            break;
        case 1:
            call(rdram, ctx, runtime, assignRef, {obj + 0x44, obj + 0x54, value, 0});
            break;
        case 2:
            call(rdram, ctx, runtime, assignOther, {obj + 0x5C, value, 0});
            break;
        case 3:
            setReg64(ctx, 4, objWhole); // the whole register
            setReg(ctx, 5, value);
            call(rdram, ctx, runtime, 0x19BCF8u, {});
            break;
        case 4:
            g.st32(obj + 0x70, g.ld32(value));
            break;
        case 5:
            call(rdram, ctx, runtime, assignRef, {obj + 0x44, obj + 0x80, value, 0});
            break;
        case 6:
            call(rdram, ctx, runtime, assignRef, {obj + 0x44, obj + 0x78, value, 0});
            break;
        case 7:
            call(rdram, ctx, runtime, assignOther, {obj + 0x8C, value, 0});
            break;
        case 8:
            ctx->f[0] = g.ldf(value);
            g.stf(obj + 0x74, ctx->f[0]);
            break;
        case 9:
        {
            if (g.ld32(value) != 0)
                g.st32(light + 0x4C, g.ld32(light + 0x4C) | 4);
            else
                g.st32(light + 0x4C, g.ld32(light + 0x4C) & 0xFFFFFFFBu);
            const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48);
            if (handler != 0)
                call(rdram, ctx, runtime, 0x2D9C40u, {handler, 8, 1, g.ld32(value)});
            break;
        }
        case 10:
            g.stf(light + 0x58, g.ldf(value));
            tell(5, g.ldf(value));
            ctx->f[0] = g.ldf(g.ld32(obj + 0x40) + 0x58);
            g.stf(obj + 0x64, ctx->f[0]);
            break;
        case 11:
            ctx->f[0] = g.ldf(value);
            g.stf(light + 0x5C, ctx->f[0]);
            tell(0xA, g.ldf(value));
            break;
        case 12:
            ctx->f[0] = g.ldf(value);
            g.stf(light + 0x90, ctx->f[0]);
            break;
        case 13:
            ctx->f[0] = g.ldf(value);
            g.stf(light + 0x94, ctx->f[0]);
            break;
        case 14:
        case 15:
        {
            // PS2RECOMP-QUIRK: c.lt.s goes through the recompiler's FPU compare.
            ctx->f[0] = 0.0f;
            ctx->f[12] = g.ldf(value);
            if (lt_s(0.0f, ctx->f[12]))
            {
                g.stf(light + (g.ld32(record + 4) == 14 ? 0x88 : 0x8C), ctx->f[12]);
                tell(g.ld32(record + 4) == 14 ? 2 : 3, ctx->f[12]);
            }
            break;
        }
        case 16:
        {
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, g.ld32(value));
            call(rdram, ctx, runtime, 0x19BD80u, {});
            const float looked = ctx->f[0];
            g.stf(obj + 0x68, looked);
            g.stf(g.ld32(obj + 0x40) + 0x54, looked);
            tell(4, g.ldf(obj + 0x68));
            break;
        }
        case 17:
            g.st32(obj + 0x6C, g.ld32(value));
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
