// 0x25F820 StreamWriteItemList25F820(stream, object): writes an object's item-list extension (the twin of 0x25F3A8 for another object type). Only when the flags word
// (+8 of 0x25C620(object)) has bit 24 set: every item in the object's list (object + [gp-0x6EBC]: a count, then pointers) is first
// prepared (0x263888); then a chunk header is written (0x249BD0: type 1, length 0x25FC28(object) - 12, version 0x37002,
// build 0x65) and the word at [gp-0x79B4], and for each item its data length, 0x25F280(item + 0x18), the data
// itself, 0x25F310(item + 0x18) and 0x321B90(item, the end of its data). Returns the stream (also when the flag is
// clear), NULL when a write fails.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x25F820, StreamWriteItemList25F820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1), gp = reg(ctx, 28);
    Frame frame(ctx, 0x80);
    const int saved[] = {19, 20, 16, 17, 18, 21};
    const uint32_t at[] = {0x40, 0x30, 0x70, 0x60, 0x50, 0x20};
    for (int i = 0; i < 6; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t flags = g.ld32(call(rdram, ctx, runtime, 0x25C620u, {object}) + 8u);
    const uint32_t offset = g.ld32(gp - 0x6EBCu);
    if ((flags & 0x1000000u) == 0)
        return ret(ctx, stream);
    const uint32_t list = g.ld32(object + offset);
    const uint32_t sizeFn = 0x25FC28u, word = gp - 0x79B4u;
    const uint32_t count = g.ld32(list);
    for (uint32_t i = 0; i < count; ++i)
        call(rdram, ctx, runtime, 0x263888u, {g.ld32(list + 4u + 4u * i)});
    const uint32_t size = call(rdram, ctx, runtime, sizeFn, {object});
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1u, size - 12u, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, word, 4u}) == 0)
        return ret(ctx, 0);
    const uint32_t length = frame.at(0), tag = frame.at(4);
    for (uint32_t i = 0; i < g.ld32(list); ++i)
    {
        const uint32_t item = g.ld32(list + 4u + 4u * i), body = item + 0x18u;
        g.st32(length, g.ld32(item + 8u) - (g.ld32(body + 8u) - item));
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, length, 4u}) == 0)
            return ret(ctx, 0);
        g.st32(tag, call(rdram, ctx, runtime, 0x25F280u, {body}));
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, tag, 4u}) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(body + 8u), g.ld32(length)}) == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x25F310u, {body});
        call(rdram, ctx, runtime, 0x321B90u, {item, item + g.ld32(item + 8u) + 0x18u});
    }
    return ret(ctx, stream);
}
