// 0x19A8E0 ReadRecords_19A8E0(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src,
// the word 0x6F8140)) and walks its records {size, type, data...} until a size of 0 (jump table 0x699F80): types 0 / 1
// / 4 / 5 assign the refs obj+0x7C / +0x84 / +0x9C / +0x94 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)), type
// 6 names the ref obj+0xA8 (Call1FEB08Then1FE690 (0x1FF380)), type 2 sets the preset obj+0x40 (ApplyPreset_19AFA0
// (0x19AFA0)(obj, preset, obj+0x44) when +0x74 is 0 and +0x8C set), type 3 sets obj+0xB0 (Apply_19AF40 (0x19AF40)),
// type 8 sets obj+0x74 (RestorePreset_19AE70 (0x19AE70)), type 7 / 20 copy the data word to obj+0x90 / +0x78, and
// types 9-19 the sound settings obj+0x54 / +0x50 / +0x6C / +0x68 / +0x70 / +0x58 / +0x5C / +0x60 / +0x64 / +0x48 /
// +0x4C, after which, with +0x8C and +0x74 set, func_2EAD20 (0x2EAD20)(Global6F8A64 (0x1D9908)(), obj+0x44) applies
// them. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor
// (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19A8E0, ReadRecords_19A8E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6F8140u)});
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    // the sound settings (types 9-19): the field and whether it is a float
    struct Setting
    {
        uint32_t field;
        bool isFloat;
    };
    static const Setting kSettings[11] = {{0x54, true},  {0x50, true}, {0x6C, true},  {0x68, true},
                                          {0x70, true},  {0x58, false}, {0x5C, true}, {0x60, false},
                                          {0x64, true},  {0x48, false}, {0x4C, true}};
    const auto assign = [&](uint32_t field, uint32_t data) {
        call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + field, data, 0});
    };
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x6A0000u);
        switch (type)
        {
        case 0: assign(0x7C, data); break;
        case 1: assign(0x84, data); break;
        case 4: assign(0x9C, data); break;
        case 5: assign(0x94, data); break;
        case 6: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xA8, data, 0}); break;
        case 2:
        {
            const uint32_t preset = g.ld32(data);
            g.st32(obj + 0x40, preset);
            if (g.ld32(obj + 0x74) == 0 && g.ld32(obj + 0x8C) != 0)
                call(rdram, ctx, runtime, 0x19AFA0u, {obj, preset, g.ld32(obj + 0x44)});
            break;
        }
        case 3:
            g.st32(obj + 0xB0, g.ld32(data));
            call(rdram, ctx, runtime, 0x19AF40u, {obj});
            break;
        case 8:
            g.st32(obj + 0x74, g.ld32(data));
            call(rdram, ctx, runtime, 0x19AE70u, {obj});
            break;
        case 7: g.st32(obj + 0x90, g.ld32(data)); break;
        case 20: g.st32(obj + 0x78, g.ld32(data)); break;
        default:
            if (type >= 9 && type <= 19)
            {
                const Setting &s = kSettings[type - 9];
                if (s.isFloat)
                {
                    ctx->f[0] = g.ldf(data);
                    g.stf(obj + s.field, ctx->f[0]);
                }
                else
                    g.st32(obj + s.field, g.ld32(data));
                if (g.ld32(obj + 0x8C) != 0 && g.ld32(obj + 0x74) != 0)
                    call(rdram, ctx, runtime, 0x2EAD20u, {call(rdram, ctx, runtime, 0x1D9908u), obj + 0x44});
            }
            break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
