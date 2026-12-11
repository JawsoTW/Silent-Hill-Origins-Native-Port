// 0x1A4FF0 ReadItemSettings_1A4FF0(obj, stream): reads obj's base records (ReadRecords_13BF68), then walks the
// setting chunks of the stream (InitPair_1FC320 with [0x6F8198], SkipToNextChunk; chunk +0 size, +4 kind, +8 value)
// until the end word: kinds 0-2 replace the strings +0x44 / +0x48 / +0x4C with a copy of the chunk's text
// (OperatorDeleteArray the old one, DuplicateString), 3 and 4 set the floats +0x50 / +0x54; other kinds are skipped.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4FF0, ReadItemSettings_1A4FF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t objReg = reg64(ctx, 4), streamReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 16, streamReg);
    setReg64(ctx, 17, objReg);
    call(rdram, ctx, runtime, 0x13BF68u, {}); // ReadRecords_13BF68(obj, stream)
    setReg(ctx, 2, 0x700000u);
    setReg64(ctx, 5, streamReg);
    setReg(ctx, 6, g.ld32(0x6F8198u));
    setReg(ctx, 4, sp);
    call(rdram, ctx, runtime, 0x1FC700u, {}); // InitPair_1FC320(&cursor, stream, [0x6F8198])
    setReg(ctx, 3, g.ld32(sp));
    setReg(ctx, 2, g.ld32(g.ld32(sp)));
    if (g.ld32(g.ld32(sp)) != 0)
    {
        setReg(ctx, 2, g.ld32(sp));
        uint32_t kind = g.ld32(g.ld32(sp) + 4u);
        setReg(ctx, 4, kind);
        for (;;)
        {
            setReg(ctx, 3, kind < 5u ? 1u : 0u);
            setReg(ctx, 2, 0x6A0000u);
            if (kind < 5u)
            {
                setReg(ctx, 3, (kind << 2) + 0x69B210u);
                setReg(ctx, 2, 0x69B210u);
                setReg(ctx, 4, g.ld32((kind << 2) + 0x69B210u));
                if (kind < 3u)
                {
                    // A string: free the old copy, keep a copy of the chunk's text.
                    const uint32_t field = obj + 0x44u + 4u * kind;
                    const uint32_t old = g.ld32(field);
                    setReg(ctx, 4, old);
                    if (old != 0)
                        call(rdram, ctx, runtime, 0x202350u, {}); // OperatorDeleteArray(old)
                    setReg(ctx, 5, 0u);
                    setReg(ctx, 4, g.ld32(sp) + 8u);
                    call(rdram, ctx, runtime, 0x206D58u, {}); // DuplicateString(chunk+8, 0)
                    g.st32(field, static_cast<uint32_t>(reg64(ctx, 2)));
                }
                else
                {
                    const uint32_t chunk = g.ld32(sp);
                    setReg(ctx, 2, chunk);
                    ctx->f[0] = g.ldf(chunk + 8u);
                    g.stf(obj + (kind == 3u ? 0x50u : 0x54u), ctx->f[0]);
                }
            }
            const uint32_t cur = g.ld32(sp);
            setReg(ctx, 4, sp);
            setReg(ctx, 5, 1u);
            setReg(ctx, 2, g.ld32(cur));
            setReg(ctx, 3, cur + g.ld32(cur));
            g.st32(sp, cur + g.ld32(cur));
            call(rdram, ctx, runtime, 0x1FC320u, {}); // SkipToNextChunk(&cursor, 1)
            setReg(ctx, 2, g.ld32(sp));
            setReg(ctx, 3, g.ld32(g.ld32(sp)));
            if (g.ld32(g.ld32(sp)) == 0)
                break;
            kind = g.ld32(g.ld32(sp) + 4u);
            setReg(ctx, 4, kind);
        }
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx);
}
