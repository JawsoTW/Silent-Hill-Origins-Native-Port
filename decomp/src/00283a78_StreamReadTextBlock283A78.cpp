// 0x283A78 StreamReadTextBlock283A78(stream, object): reads three ints (first, count, extra) from the stream
// (0x249EF8); with count > 0 it runs 0x283C08(object), allocates object[0] + 2 * count + 2 * extra bytes (RwMalloc,
// hint 0x30116, cleared with 0x3124F4) and sets object+0x2C first, +0x30 count, +0x34 extra, +0x38 the block, +0x3C
// block + object[0], +0x40 that + 2 * count, then reads the halfwords into the block (0x24D518). A short read frees
// object+0x2C itself (not the block), as the game does. Returns the stream, or NULL on a failure.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x283A78, StreamReadTextBlock283A78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1);
    Frame frame(ctx, 0xB0);
    const int saved[] = {20, 21, 17, 16, 18, 19, 22, 23, 30};
    const uint32_t at[] = {0x60, 0x50, 0x90, 0xA0, 0x80, 0x70, 0x40, 0x30, 0x20};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t ints = frame.at(0);
    for (uint32_t i = 0; i < 3; ++i)
        if (call(rdram, ctx, runtime, 0x249EF8u, {stream, ints + 4u * i, 4u}) == 0)
            return ret(ctx, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(ints + 4u));
    if (count <= 0)
        return ret(ctx, stream);
    const uint32_t extra = g.ld32(ints + 8u), countBytes = static_cast<uint32_t>(count) << 1;
    g.st32(ints + 0xCu, g.ld32(ints));
    const uint32_t head = g.ld32(object);
    call(rdram, ctx, runtime, 0x283C08u, {object});
    const uint32_t bytes = head + countBytes + (extra << 1);
    const uint32_t info = object + 0x2Cu;
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x30116u});
    g.st32(info + 0xCu, block);
    if (block == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0u, bytes});
    const uint32_t text = g.ld32(info + 0xCu) + head;
    g.st32(object + 0x2Cu, g.ld32(ints + 0xCu));
    g.st32(info + 4u, static_cast<uint32_t>(count));
    g.st32(info + 8u, extra);
    g.st32(info + 0x14u, text + countBytes);
    g.st32(info + 0x10u, text);
    if (object == 0)
        return ret(ctx, 0);
    const uint32_t length = g.ld32(object) + (g.ld32(info + 4u) << 1) + (g.ld32(info + 8u) << 1);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(info + 0xCu), length}) != 0)
        return ret(ctx, stream);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {info});
    return ret(ctx, 0);
}
