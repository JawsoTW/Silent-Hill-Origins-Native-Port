// 0x20CB60 CreateBuffers(obj, withData): makes the object's 0x1C-byte buffer record through its allocator
// (allocator = obj+4: rec = allocator[0](obj, 1, 0x1C)), keeps it at +0x1B0 and sets it up {+0 = 0x20CC58, +8 = 0,
// +0xC = 0}. When the object has a count (+0x54): the record's +0x10 = obj+0x138, and either (withData) +8 =
// allocator[4](obj, 1, 0, width * height (+0x70 * +0x78), RoundDownVia329360(+0x74, +0x138), +0x10), or +0xC =
// allocator[2](obj, 1, width * height). Returns what the last call or load leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20CB60, CreateBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), withData = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const auto multiply = [&](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };

    const uint32_t record = call(rdram, ctx, runtime, g.ld32(g.ld32(obj + 4u)), {obj, 1u, 0x1Cu});
    g.st32(obj + 0x1B0u, record);
    g.st32(record + 8u, 0);
    g.st32(record + 0u, 0x20CC58u);
    g.st32(record + 0xCu, 0);
    const uint32_t count = g.ld32(obj + 0x54u);
    if (count == 0)
        return ret(ctx, count);
    const uint32_t bits = g.ld32(obj + 0x138u);
    g.st32(record + 0x10u, bits);
    if (withData != 0)
    {
        const uint32_t pixels = multiply(g.ld32(obj + 0x70u), g.ld32(obj + 0x78u));
        const uint32_t allocator = g.ld32(obj + 4u);
        // the width and bits go in zero-extended (lwu, dsll32 / dsrl32)
        setReg64(ctx, 4, g.ld32(obj + 0x74u));
        setReg64(ctx, 5, bits);
        setReg64(ctx, 7, sext(bits));
        const uint32_t rowBytes = call(rdram, ctx, runtime, 0x2121A0u); // RoundDownVia329360
        const uint32_t fn = g.ld32(allocator + 0x10u);
        setReg(ctx, 3, fn);
        setReg64(ctx, 8, sext(rowBytes));
        setReg(ctx, 9, g.ld32(record + 0x10u));
        const uint32_t data = call(rdram, ctx, runtime, fn, {obj, 1u, 0u, pixels});
        g.st32(record + 8u, data);
        return ret(ctx, data);
    }
    const uint32_t pixels = multiply(g.ld32(obj + 0x70u), g.ld32(obj + 0x78u));
    const uint32_t allocator = g.ld32(obj + 4u);
    setReg(ctx, 3, allocator);
    setReg(ctx, 7, bits);
    const uint32_t extra = call(rdram, ctx, runtime, g.ld32(allocator + 8u), {obj, 1u, pixels});
    g.st32(record + 0xCu, extra);
    ret(ctx, extra);
}
