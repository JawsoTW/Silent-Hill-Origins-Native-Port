// 0x25F538 NativeDataStreamRead25F538(stream, object): reads an object's PS2 native data blocks: a struct chunk
// (0x249C28 type 1, version 0x35000..0x37002 else error 0x80000004) whose first word must be 4; the object's block
// list (at the offset in 0x6B41B0) is the one already there when its first word matches +0x24, else made (0x264E90).
// For each of its count blocks: a size, a block of size + 0x247 bytes (engine malloc, hint 0x3050D) headed {0, 0,
// size + 0x22F, object, &slot, 0x263888}, an alignment flag (data at 64 bytes past the header, or 128 when the flag
// is set), the 0x1B0-byte state after the header cleared, the data read, set up (0x25F310) and flushed from the data
// cache (0x321B90). Any short read or failed malloc returns 0; else the object.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x25F538, NativeDataStreamRead25F538, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1);
    const uint32_t error = frame.at(0), version = frame.at(0x10), word = frame.at(0x14);
    const uint32_t size = frame.at(0x18), aligned = frame.at(0x1C);

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, 0, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, word, 4}) != 4 || g.ld32(word) != 4)
        return ret(ctx, 0);

    const uint32_t offset = g.ld32(0x6B41B0u);
    uint32_t slot = object + offset;
    const uint32_t list = g.ld32(slot);
    if (list == 0 || g.ld32(list) != g.ld32(object + 0x24u))
        slot = call(rdram, ctx, runtime, 0x264E90u, {object + offset, g.ld32(object + 0x24u)});
    const uint32_t blocks = g.ld32(slot);
    const int32_t count = static_cast<int32_t>(g.ld32(blocks));
    uint32_t at = blocks + 4u;
    for (int32_t i = 0; i < count; ++i, at += 4u)
    {
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, size, 4}) != 4)
            return ret(ctx, 0);
        const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {g.ld32(size) + 0x247u, 0x3050Du});
        g.st32(at, block);
        if (block == 0)
            return ret(ctx, 0);
        g.st32(block, 0);
        g.st32(g.ld32(at) + 4u, 0);
        g.st32(g.ld32(at) + 0xCu, object);
        g.st32(g.ld32(at) + 8u, g.ld32(size) + 0x22Fu);
        g.st32(g.ld32(at) + 0x10u, at);
        g.st32(g.ld32(at) + 0x14u, 0x263888u);
        const uint32_t header = g.ld32(at), state = header + 0x18u;
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, aligned, 4}) != 4)
            return ret(ctx, 0);
        g.st32(header + 0x18u, 0);
        g.st32(state + 4u, 0);
        call(rdram, ctx, runtime, 0x3124F4u, {state, 0, 0x1B0});
        uint32_t data = (header + 0x207u) & ~0x3Fu;
        g.st32(state + 8u, data);
        if (g.ld32(aligned) != 0)
        {
            data = (data + 0x7Fu) & ~0x7Fu;
            g.st32(state + 8u, data);
        }
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(state + 8u), g.ld32(size)}) != g.ld32(size))
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x25F310u, {state});
        const uint32_t written = g.ld32(at);
        call(rdram, ctx, runtime, 0x321B90u, {written, written + g.ld32(written + 8u) + 0x18u});
    }
    return ret(ctx, object);
}
