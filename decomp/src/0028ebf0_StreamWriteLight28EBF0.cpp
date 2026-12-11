// 0x28EBF0 StreamWriteLight28EBF0(object, stream): writes chunk 0x1A2 (length 0x70 + 12, plus 0x223278(extra) when
// the object has an extra block at +0x68; version 0x37002, build 0x65) with a 0x70-byte body {1, the object's first
// 0x60 bytes, +0x64, the float at +0x70, whether +0x68 is set}, then the extra block through 0x2232D8(extra,
// stream). Only a NULL object with a NULL stream gives up at once (NULL); a failed write gives NULL, else the object.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x28EBF0, StreamWriteLight28EBF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    if (object == 0 && stream == 0)
        return ret(ctx, 0);
    uint32_t length = 0x70u;
    if (g.ld32(object + 0x68u) != 0)
        length = call(rdram, ctx, runtime, 0x223278u, {g.ld32(object + 0x68u)}) + 0x70u;
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 0x1A2u, length + 0xCu, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    const uint32_t body = frame.at(0);
    const uint32_t hasExtra = g.ld32(object + 0x68u) != 0;
    g.st32(body, 1);
    uint64_t words[12];
    for (uint32_t i = 0; i < 12; ++i)
        words[i] = g.ldu64(object + 8u * i);
    for (uint32_t i = 0; i < 12; ++i)
        g.stu64(body + 4u + 8u * i, words[i]);
    g.st32(body + 0x64u, g.ld32(object + 0x64u));
    ctx->f[0] = g.ldf(object + 0x70u);
    g.stf(body + 0x68u, ctx->f[0]);
    g.st32(body + 0x6Cu, hasExtra);
    // the registers the copy goes through, as the write still sees them
    setReg64(ctx, 7, words[11]);
    setReg64(ctx, 8, words[10]);
    setReg64(ctx, 9, words[6]);
    setReg64(ctx, 10, words[7]);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, body, 0x70u}) == 0)
        return ret(ctx, 0);
    const uint32_t extra = g.ld32(object + 0x68u);
    if (extra == 0)
        return ret(ctx, object);
    if (call(rdram, ctx, runtime, 0x2232D8u, {extra, stream}) == 0)
        return ret(ctx, 0);
    return ret(ctx, object);
}
