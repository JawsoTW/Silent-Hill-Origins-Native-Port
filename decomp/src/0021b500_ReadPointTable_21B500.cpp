// 0x21B500 ReadPointTable(stream, _, base, offset): reads a 0x34-byte record (0x2023C0(0x34, 2): +0 1, the rest
// cleared) from the stream: a word it drops (read onto the stack), three reals at +4, three at +0x10, four at
// +0x1C and a count at +0x2C; a count above 0 gets a cleared table of count 8-byte {int, real} pairs (0x202490(..,
// 2), at +0x30) read one pair at a time. The record goes at base + offset. Returns the stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B500, ReadPointTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const uint32_t out = arg(ctx, 2) + arg(ctx, 3);
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const uint32_t rec = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
    g.st32(rec, 1u);
    g.st32(frame.at(0), 0xFFFFFFFFu);
    for (uint32_t o = 4; o <= 0x30u; o += 4)
        g.st32(rec + o, 0u);
    call(rdram, ctx, runtime, 0x249EF8u, {stream, frame.at(0), 4u}); // RwStreamReadInt32
    call(rdram, ctx, runtime, 0x249EA8u, {stream, rec + 4u, 0xCu});  // RwStreamReadReal
    call(rdram, ctx, runtime, 0x249EA8u, {stream, rec + 0x10u, 0xCu});
    call(rdram, ctx, runtime, 0x249EA8u, {stream, rec + 0x1Cu, 0x10u});
    call(rdram, ctx, runtime, 0x249EF8u, {stream, rec + 0x2Cu, 4u});
    if (static_cast<int32_t>(g.ld32(rec + 0x2Cu)) > 0)
    {
        const uint32_t table = call(rdram, ctx, runtime, 0x202490u, {g.ld32(rec + 0x2Cu) * 8u, 2u});
        g.st32(rec + 0x30u, table);
        call(rdram, ctx, runtime, 0x3124F4u, {table, 0u, g.ld32(rec + 0x2Cu) * 8u}); // memset
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(rec + 0x2Cu)); ++i)
        {
            const uint32_t at = static_cast<uint32_t>(i) * 8u;
            call(rdram, ctx, runtime, 0x249EF8u, {stream, g.ld32(rec + 0x30u) + at, 4u});
            call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(rec + 0x30u) + at + 4u, 4u});
        }
    }
    g.st32(out, rec);
    ret(ctx, stream);
}
