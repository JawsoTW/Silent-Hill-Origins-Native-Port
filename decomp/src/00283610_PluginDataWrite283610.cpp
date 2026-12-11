// 0x283610 PluginDataWrite283610(stream, object) (RenderWare plugin stream write): the object's plugin data (the
// word at object + the plugin offset, 0x67E6E0 +8) is sized as data[0]*64 + 0x14 + data[1] + 0x10 + 0x283D20(data),
// a chunk header written (0x249BD0(stream, 1, size - 12, 0x37002, 0x65)), then the word 4 and the packed word
// {byte data[0], byte data[1] << 8, byte data[4] << 16} (0x249E08 RwStreamWrite), data[1] bytes from +8 and
// data[0]*64 bytes from +0xC (0x24D6A8), 16 bytes from +0x1C, and the rest by 0x283C68(stream, data). Returns
// stream, or NULL when a write fails.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x283610, PluginDataWrite283610, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1), plugin = 0x67E6E0u, words = frame.at(0);
    g.st32(words, 4);
    uint32_t data = g.ld32(object + g.ld32(plugin + 8u));
    const uint32_t fixed = (g.ld32(data) << 6) + 0x14u + g.ld32(data + 4u);
    const uint32_t size = fixed + 0x10u + call(rdram, ctx, runtime, 0x283D20u, {data});
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1, size - 0xCu, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    const uint32_t okWord = call(rdram, ctx, runtime, 0x249E08u, {stream, words, 4});
    setReg(ctx, 8, 0xFF0000u); // the branch's delay slot
    if (okWord == 0)
        return ret(ctx, 0);
    data = g.ld32(object + g.ld32(plugin + 8u));
    const uint32_t low = g.ld8(data);
    g.st32(words + 4u, ((g.ld32(data + 0x10u) << 16) & 0xFF0000u) | ((g.ld32(data + 4u) << 8) & 0xFF00u) | low);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, words + 4u, 4, low}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(data + 8u), g.ld32(data + 4u)}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(data + 0xCu), g.ld32(data) << 6}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, data + 0x1Cu, 0x10}) == 0)
        return ret(ctx, 0);
    const uint32_t ok = call(rdram, ctx, runtime, 0x283C68u, {stream, data});
    return ret(ctx, ok != 0 ? stream : 0u);
}
