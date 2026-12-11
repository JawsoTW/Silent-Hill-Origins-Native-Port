// 0x27CE68 StreamWriteSplineHeader27CE68(object, stream): writes chunk 0x2C with a struct chunk (type 1, version
// 0x37002, build 0x65) of 0x24 bytes {+0 flags, +0x10..+0x1B, +4..+0xF, the halfwords +0x1C and +0x1E widened},
// then +0x1E 16-byte records from [+0x20] and, when flags bit 0 is set, +0x1C halfwords from [+0x24] (0x249E30).
// The chunk length is 0x30 + 16 per record (+ 2 per halfword). Returns the object, or NULL when a write fails.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x27CE68, StreamWriteSplineHeader27CE68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    uint32_t length = (static_cast<uint32_t>(g.ld16(object + 0x1Eu)) << 4) + 0x30u;
    if (g.ld32(object) & 1u)
        length += static_cast<uint32_t>(g.ld16(object + 0x1Cu)) << 1;
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 0x2Cu, length, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1u, length - 0xCu, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    const uint32_t header = frame.at(0), record = frame.at(0x30);
    const uint32_t flags = g.ld32(object);
    const uint64_t a = g.ldu64(object + 0x10u), b = g.ldu64(object + 4u);
    const uint32_t a2 = g.ld32(object + 0x18u), b2 = g.ld32(object + 0xCu);
    g.stu64(header + 4u, a);
    g.st32(header + 0xCu, a2);
    g.st64(header + 0x10u, b);
    g.st32(header + 0x18u, b2);
    g.st32(header, flags);
    g.st32(header + 0x1Cu, g.ld16(object + 0x1Cu));
    g.st32(header + 0x20u, g.ld16(object + 0x1Eu));
    setReg(ctx, 7, flags); // the registers the copy goes through
    setReg64(ctx, 8, b);
    setReg(ctx, 9, b2);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 0x24u}) == 0)
        return ret(ctx, 0);
    for (uint32_t i = 0; i < g.ld16(object + 0x1Eu); ++i)
    {
        const uint32_t from = g.ld32(object + 0x20u) + 16u * i;
        const uint64_t lo = g.ldu64(from), hi = g.ldu64(from + 8u);
        g.st64(record, lo);
        g.st64(record + 8u, hi);
        setReg64(ctx, 7, hi);
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, record, 0x10u}) == 0)
            return ret(ctx, 0);
    }
    if ((g.ld32(object) & 1u) == 0)
        return ret(ctx, object);
    if (call(rdram, ctx, runtime, 0x249E30u, {stream, g.ld32(object + 0x24u), static_cast<uint32_t>(g.ld16(object + 0x1Cu)) << 1}) == 0)
        return ret(ctx, 0);
    return ret(ctx, object);
}
