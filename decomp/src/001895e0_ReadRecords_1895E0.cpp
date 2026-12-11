// 0x1895E0 ReadRecords_1895E0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD30)) and walks its records {size, type, data...} until a
// size of 0: types 0 / 1 keep the data's address in obj+0x44 / +0x48 unless the check at 0x7310BC(data) says 0,
// types 2 / 3 store the data word as an unsigned float in obj+0x4C / +0x50. Each step moves the cursor by the size
// and calls SkipToNextChunk (0x1FC320)(&reader, 1). Ends with AddKey_18B3A8 (0x18B3A8)(the word 0x338ACC, obj).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1895E0, ReadRecords_1895E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD30u));
    call(rdram, ctx, runtime, 0x1FC700u);
    auto unsignedToFloat = [&](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float half = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1)));
        return add_s(half, half);
    };
    if (g.ld32(g.ld32(reader)) != 0)
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4), data = record + 8;
            if (type == 0 || type == 1)
            {
                const uint32_t slot = obj + (type == 0 ? 0x44u : 0x48u);
                g.st32(slot, data);
                setReg(ctx, 5, type);
                if (call(rdram, ctx, runtime, g.ld32(0x7310BCu), {data}) == 0)
                    g.st32(slot, 0);
            }
            else if (type == 2 || type == 3)
            {
                ctx->f[0] = unsignedToFloat(g.ld32(data));
                g.stf(obj + (type == 2 ? 0x4Cu : 0x50u), ctx->f[0]);
            }
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        } while (g.ld32(g.ld32(reader)) != 0);
    call(rdram, ctx, runtime, 0x18B3A8u, {g.ld32(0x338ACCu), obj});
    retVoid(ctx);
}
