// 0x282790 PluginDataRead282790(stream, ?, object) (RenderWare plugin stream read): an object flagged 0x1000000
// (+8) is read by 0x283768(stream, object). Otherwise a 4-byte header {kind, count, extra} is read
// (0x249EF8 RwStreamRead), the plugin data is made (0x282068(object +0x14 size, kind, count, extra, 0, 0, 0)) and
// filled: count bytes at +8 (0x24D518), size*4 bytes at +0x14 (0x249EF8), size*16 at +0x18 and data[0]*64 bytes at
// +0xC (0x249EA8 RwStreamReadReal), extra stored at +0x10, then 0x283A78(stream, data). Success attaches it
// (0x282DE8(object, data)) and returns stream; any failure returns NULL.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x282790, PluginDataRead282790, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    for (int i = 0; i < 6; ++i) // s5 at +0x20 up to s0 at +0x70, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[21 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 2), header = frame.at(0);
    if ((g.ld32(object + 8u) & 0x1000000u) != 0)
    {
        const uint32_t ok = call(rdram, ctx, runtime, 0x283768u, {stream, object});
        return ret(ctx, ok != 0 ? stream : 0u);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, header, 4}) == 0)
        return ret(ctx, 0);
    const uint32_t kind = g.ld8(header), count = g.ld8(header + 1u), extra = g.ld8(header + 2u);
    const uint32_t size = g.ld32(object + 0x14u);
    const uint32_t data = call(rdram, ctx, runtime, 0x282068u, {size, kind, count, extra, 0, 0, 0});
    if (data == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(data + 8u), count}) != count)
        return ret(ctx, 0);
    const uint32_t okWeights = call(rdram, ctx, runtime, 0x249EF8u, {stream, g.ld32(data + 0x14u), size << 2});
    setReg(ctx, 6, size << 4); // the branch's delay slot
    if (okWeights == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(data + 0x18u), size << 4}) == 0)
        return ret(ctx, 0);
    g.st32(data + 0x10u, extra);
    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(data + 0xCu), g.ld32(data) << 6}) == 0)
        return ret(ctx, 0);
    const uint32_t done = call(rdram, ctx, runtime, 0x283A78u, {stream, data});
    setReg(ctx, 4, object); // the branch's delay slot
    if (done == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x282DE8u, {object, data});
    return ret(ctx, stream);
}
