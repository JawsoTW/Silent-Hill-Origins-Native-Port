// 0x1B75B8 StartStream_1B75B8(obj, stream): +0x2AC = stream, +0x2B0 = Call18D538_1902E0(*0x338B2C, stream).
// With +0x260 set: the parts +0x29C / +0x2A0 = SendTo_1B25F0(+0x44, id +0x28C / +0x290), and the second, then the
// first, get their method at vtable +0xB8/+0xBC (this adjusted by the halfword at +0xB8) with the stream's +0x5C /
// +0x4C. Otherwise: +0x2A4 / +0x2A8 = SendTo_1B25F0(+0x44, id +0x294 / +0x298), their +4 floats are kept at
// +0x2D8 / +0x2D4, +0x268 = the hash of the stream's name +0x5C (0x1F3648(name, 0)), +0x26C = 0, +0x288 =
// GetCurrent702D34(0), and +0x280 = Start2157B8At(that, +0x268, the 16 bytes at 0x6F86A0, f12 = 14.0), +0x284 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B75B8, StartStream_1B75B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30); // the 16-byte position copy at +0
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    g.st32(obj + 0x2ACu, stream);
    g.st32(obj + 0x2B0u, call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu)}));
    auto virtualB8 = [&](uint32_t part, uint32_t value) {
        const uint32_t vt = g.ld32(part + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xBCu),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xB8u))), value});
    };
    if (g.ld32(obj + 0x260u) != 0)
    {
        g.st32(obj + 0x29Cu, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x28Cu)}));
        const uint32_t second = call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x290u)});
        g.st32(obj + 0x2A0u, second);
        setReg(ctx, 6, g.ld32(g.ld32(second + 0x258u) + 0xBCu)); // a2: the game jumps through it
        virtualB8(second, g.ld32(g.ld32(obj + 0x2B0u) + 0x5Cu));
        const uint32_t first = g.ld32(obj + 0x29Cu);
        setReg(ctx, 7, first);
        virtualB8(first, g.ld32(g.ld32(obj + 0x2B0u) + 0x4Cu));
        return retVoid(ctx);
    }
    g.st32(obj + 0x2A4u, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x294u)}));
    const uint32_t right = call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x298u)});
    g.st32(obj + 0x2A8u, right);
    g.st32(obj + 0x2D4u, g.ld32(right + 4u)); // floats copied as bits
    g.st32(obj + 0x2D8u, g.ld32(g.ld32(obj + 0x2A4u) + 4u));
    g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(g.ld32(obj + 0x2B0u) + 0x5Cu), 0u}));
    g.st32(obj + 0x26Cu, 0);
    const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0u});
    g.st32(obj + 0x288u, current);
    constexpr uint32_t kPos = 0x6F86A0u;
    const uint32_t pos = frame.at(0);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(pos + i, g.ld8(kPos + i));
    setReg64(ctx, 7, g.ldu64(kPos + 8u)); // a3 / t1: the copy's registers
    setReg(ctx, 9, kPos);
    ctx->f[12] = 14.0f;
    g.st32(obj + 0x280u, call(rdram, ctx, runtime, 0x217510u, {current, g.ld32(obj + 0x268u), pos}));
    g.st32(obj + 0x284u, 0);
    retVoid(ctx);
}
