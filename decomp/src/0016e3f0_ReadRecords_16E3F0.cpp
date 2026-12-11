// 0x16E3F0 ReadRecords_16E3F0(obj, src): after func_13BF68 (0x13BF68)(obj, src), the chunk reader on the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x701A68)) looks for a type 1 record: the first one sets the
// box from the parts (GetPart10 0x13C350 the size, GetPart40 0x13C330 the centre): corners +0x6C = centre - size/2
// and +0x78 = centre + size/2, the size's direction +0x84 (Vec3Normalize 0x24EA20) and its opposite +0x90, half the
// lengths (Vec3Length 0x24EAA0) of GetPart20 / GetPart30 at +0xB4 / +0xB8 and their directions at +0x9C / +0xA8.
// A second reader (key 0x6BF6E4) then walks all records by type (table 0x694E90): 0 sets +0xCC to value != 0;
// 1 / 2 refs into +0xBC / +0xC4 (AssignRef1FECD8 0x1FF3D0 with +0x38); 3 / 4 Call1FEB08Then1FE690 (0x1FF380) into
// +0x48 / +0x50; 6 swaps the sound +0x44 (ReleaseRef 0x1FEC30) for 0x6BF738 + 8 * value (values 0-3) and starts it
// (Call1FECD8IfNot701A70 0x1FF260, 0, 0x8000). Each step moves the cursor by the size and calls SkipToNextChunk
// (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x16E3F0, ReadRecords_16E3F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x90);
    const uint32_t reader = frame.at(0), half = frame.at(0x10), second = frame.at(0x10);
    const uint32_t normalize = 0x24EA20u, length = 0x24EAA0u, skip = 0x1FC320u;
    const auto initReader = [&](uint32_t at, uint32_t key) {
        setReg(ctx, 4, at);
        setReg64(ctx, 5, src);
        setReg(ctx, 6, key);
        call(rdram, ctx, runtime, 0x1FC700u);
    };
    const auto step = [&](uint32_t at) {
        const uint32_t record = g.ld32(at);
        g.st32(at, record + g.ld32(record));
        call(rdram, ctx, runtime, skip, {at, 1});
    };

    call(rdram, ctx, runtime, 0x13BF68u);
    initReader(reader, g.ld32(0x701A68u));
    // the first type 1 record sets the box
    while (g.ld32(g.ld32(reader)) != 0)
    {
        if (g.ld32(g.ld32(reader) + 4) != 1)
        {
            step(reader);
            continue;
        }
        // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / neg.s go through the recompiler's FPU helpers.
        const float minusHalf = fbits(0xBF000000u), plusHalf = fbits(0x3F000000u);
        const uint32_t size = call(rdram, ctx, runtime, 0x13C350u, {obj}); // GetPart10
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(half + 4 * k, mul_s(g.ldf(size + 4 * k), minusHalf));
        const uint32_t centre = call(rdram, ctx, runtime, 0x13C330u, {obj}); // GetPart40
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(obj + 0x6C + 4 * k, add_s(g.ldf(centre + 4 * k), g.ldf(half + 4 * k)));
        call(rdram, ctx, runtime, normalize, {obj + 0x84, half});
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(obj + 0x78 + 4 * k, sub_s(g.ldf(centre + 4 * k), g.ldf(half + 4 * k)));
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(obj + 0x90 + 4 * k, neg_s(g.ldf(obj + 0x84 + 4 * k)));
        const uint32_t across = call(rdram, ctx, runtime, 0x13C388u, {obj}); // GetPart20
        const uint32_t up = call(rdram, ctx, runtime, 0x13C3C0u, {obj});     // GetPart30
        call(rdram, ctx, runtime, length, {across});
        g.stf(obj + 0xB4, mul_s(ctx->f[0], plusHalf));
        call(rdram, ctx, runtime, length, {up});
        g.stf(obj + 0xB8, mul_s(ctx->f[0], plusHalf));
        call(rdram, ctx, runtime, normalize, {obj + 0x9C, across});
        call(rdram, ctx, runtime, normalize, {obj + 0xA8, up});
        break;
    }

    // the second walk, by type
    initReader(second, g.ld32(0x6BF6E4u));
    if (g.ld32(g.ld32(second)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(second);
        const uint32_t value = record + 8;
        switch (g.ld32(record + 4))
        {
        case 0:
            g.st32(obj + 0xCC, g.ld32(value) != 0 ? 1 : 0);
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xBC, value, 0});
            break;
        case 2:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xC4, value, 0});
            break;
        case 3:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x48, value, 0});
            break;
        case 4:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x50, value, 0});
            break;
        case 6:
        {
            if (const uint32_t sound = g.ld32(obj + 0x44); sound != 0)
                call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, sound}); // ReleaseRef
            g.st32(obj + 0x44, 0);
            const uint32_t which = g.ld32(value);
            if (which <= 3)
                g.st32(obj + 0x44, 0x6BF738u + 8 * which);
            if (const uint32_t sound = g.ld32(obj + 0x44); sound != 0)
                call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, sound, 0, 0x8000});
            break;
        }
        default:
            break;
        }
        step(second);
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
