// 0x160D98 ReadLightSettings_160D98(obj, stream): reads obj's base records (ReadRecords_13BF68), then walks the
// setting chunks of the stream (InitPair_1FC320 with [0x6BF59C], SkipToNextChunk; chunk +0 size, +4 kind, +8
// value) until the end word: kind 0 sets +0x44 (float), 1 sets +0x64 to 2 or 0, 2 and 4 assign the named
// references +0x48 / +0x50 (AssignRef1FECD8 from +0x38), 3 sets +0x5C (float), 5 sets +0x60 (float), 6 sets
// +0x58; other kinds are skipped.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x160D98, ReadLightSettings_160D98, ps2x_decomp::Calls)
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
    setReg(ctx, 2, 0x6C0000u);
    setReg64(ctx, 5, streamReg);
    setReg(ctx, 6, g.ld32(0x6BF59Cu));
    setReg(ctx, 4, sp);
    call(rdram, ctx, runtime, 0x1FC700u, {}); // InitPair_1FC320(&cursor, stream, [0x6BF59C])
    setReg(ctx, 3, g.ld32(sp));
    setReg(ctx, 2, g.ld32(g.ld32(sp)));
    if (g.ld32(g.ld32(sp)) != 0)
    {
        setReg(ctx, 2, g.ld32(sp));
        uint32_t kind = g.ld32(g.ld32(sp) + 4u);
        setReg(ctx, 4, kind);
        for (;;)
        {
            setReg(ctx, 3, kind < 7u ? 1u : 0u);
            setReg(ctx, 2, 0x690000u);
            bool loaded = false; // v1 already holds the cursor (the reference kinds)
            if (kind < 7u)
            {
                setReg(ctx, 3, kind << 2);
                setReg(ctx, 2, 0x693620u);
                setReg(ctx, 3, (kind << 2) + 0x693620u);
                setReg(ctx, 4, g.ld32((kind << 2) + 0x693620u));
                const uint32_t chunk = g.ld32(sp);
                switch (kind)
                {
                case 0:
                    setReg(ctx, 2, chunk);
                    ctx->f[0] = g.ldf(chunk + 8u);
                    g.stf(obj + 0x44u, ctx->f[0]);
                    break;
                case 1:
                    setReg(ctx, 2, chunk);
                    setReg(ctx, 3, g.ld32(chunk + 8u));
                    setReg(ctx, 2, 2u);
                    g.st32(obj + 0x64u, g.ld32(chunk + 8u) != 0 ? 2u : 0u);
                    break;
                case 2:
                case 4:
                    setReg(ctx, 4, obj + 0x38u);
                    setReg(ctx, 5, obj + (kind == 2 ? 0x48u : 0x50u));
                    setReg(ctx, 7, 0u);
                    setReg(ctx, 6, chunk + 8u);
                    call(rdram, ctx, runtime, 0x1FF3D0u, {}); // AssignRef1FECD8(obj+0x38, ref, name, 0)
                    setReg(ctx, 3, g.ld32(sp));
                    loaded = true;
                    break;
                case 6:
                    setReg(ctx, 2, chunk);
                    setReg(ctx, 3, g.ld32(chunk + 8u));
                    g.st32(obj + 0x58u, g.ld32(chunk + 8u));
                    break;
                case 3:
                    setReg(ctx, 2, chunk);
                    ctx->f[0] = g.ldf(chunk + 8u);
                    g.stf(obj + 0x5Cu, ctx->f[0]);
                    break;
                default: // 5
                    setReg(ctx, 2, chunk);
                    ctx->f[0] = g.ldf(chunk + 8u);
                    g.stf(obj + 0x60u, ctx->f[0]);
                    break;
                }
            }
            if (!loaded)
                setReg(ctx, 3, g.ld32(sp));
            const uint32_t cur = static_cast<uint32_t>(reg64(ctx, 3));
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
