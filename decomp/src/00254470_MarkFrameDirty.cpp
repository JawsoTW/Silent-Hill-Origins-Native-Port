// 0x254470 MarkFrameDirty(object): when object's flags +0x4C have bit 1, UpdateKeyframe254B80 0x254B80(object; the
// rest as they are) first; then bit 0 of the byte +3 is set. Returns object (all of a0).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its funcs2 entry 0x254460 starts with four dead
// instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254470, MarkFrameDirty, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    if ((g.ld32(o + 0x4Cu) & 2u) != 0)
    {
        setReg64(ctx, 16, object);
        call(rdram, ctx, runtime, 0x254B80u);
    }
    const uint32_t bits = g.ld8(o + 3u) | 1u;
    setReg(ctx, 3, bits);
    g.st8(o + 3u, static_cast<uint8_t>(bits));
    setReg64(ctx, 2, object);
    setReg64(ctx, 31, g.ld64(sp));
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    retVoid(ctx);
}
