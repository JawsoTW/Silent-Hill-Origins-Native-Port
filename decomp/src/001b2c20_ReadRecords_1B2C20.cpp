// 0x1B2C20 ReadRecords_1B2C20(obj, chunk): ReadRecords_13BF68(obj, chunk) first, then walks the chunk's records
// (the iterator {current, id *0x6F8620} on the stack, InitPair_1FC320 / SkipToNextChunk; record: +0 size, +4 kind,
// +8 value). Kinds 0-2 assign the named refs +0x44 / +0x4C / +0x54 (AssignRef1FECD8(obj+0x38, ref, value, 0)),
// 3 hashes the name (+0x5C = 0x1F3648(value, 0)), 4-7 are whole numbers kept as floats +0x60..+0x6C, 8 a word
// +0x70, 9 a float +0x78, 10-12 three floats a, b, c (start 0). At the end +0x7C = a, +0x84 = a + c, +0x80 = a + c + b.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1B2C20, ReadRecords_1B2C20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60); // the iterator at +0
    const float saved20 = ctx->f[20], saved21 = ctx->f[21], saved22 = ctx->f[22];
    const uint32_t obj = arg(ctx, 0), chunk = arg(ctx, 1), it = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    // the game keeps a, b, c in f21, f22, f20 while its callees run
    float &a = ctx->f[21], &b = ctx->f[22], &c = ctx->f[20];
    a = b = c = 0.0f;
    call(rdram, ctx, runtime, 0x1FC700u, {it, chunk, g.ld32(0x6F8620u)});
    uint32_t lastValue = 0; // v0 at the end: the first record's size (0), or the last record pointer read
    for (uint32_t rec = g.ld32(it); g.ld32(rec) != 0; rec = g.ld32(it), lastValue = rec)
    {
        const uint32_t kind = g.ld32(rec + 4u), value = rec + 8u;
        static const uint32_t kRef[3] = {0x44u, 0x4Cu, 0x54u};
        switch (kind)
        {
        case 0: case 1: case 2:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38u, obj + kRef[kind], value, 0u});
            break;
        case 3:
            g.st32(obj + 0x5Cu, call(rdram, ctx, runtime, 0x1F3648u, {value, 0u}));
            break;
        case 4: case 5: case 6: case 7:
            ctx->f[0] = cvtsw(static_cast<int32_t>(g.ld32(value)));
            g.stf(obj + 0x60u + (kind - 4u) * 4u, ctx->f[0]);
            break;
        case 8:
            g.st32(obj + 0x70u, g.ld32(value));
            break;
        case 9:
        {
            const uint32_t bits = g.ld32(value); // copied as bits (lwc1 / swc1)
            std::memcpy(&ctx->f[0], &bits, 4);
            g.st32(obj + 0x78u, bits);
        }
            break;
        case 10: a = g.ldf(value); break;
        case 11: b = g.ldf(value); break;
        case 12: c = g.ldf(value); break;
        default: break;
        }
        const uint32_t current = g.ld32(it);
        g.st32(it, current + g.ld32(current));
        call(rdram, ctx, runtime, 0x1FC320u, {it, 1u});
    }
    const float ac = add_s(a, c);
    g.stf(obj + 0x7Cu, a);
    g.stf(obj + 0x84u, ac);
    g.stf(obj + 0x80u, add_s(ac, b));
    ctx->f[0] = ac;
    ctx->f[1] = add_s(ac, b);
    ctx->f[20] = saved20;
    ctx->f[21] = saved21;
    ctx->f[22] = saved22;
    ret(ctx, lastValue);
}
