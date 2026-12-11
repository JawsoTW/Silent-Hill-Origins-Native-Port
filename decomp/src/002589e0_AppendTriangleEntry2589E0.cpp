// 0x2589E0 AppendTriangleEntry2589E0(list, word, h0, h1, h2, h3, h4, h5, h6): appends a 20-byte entry to the list
// {capacity +0, count +4, entries +8}: the halfwords h0 ... h2 at +0 ... +4, word at +8, h3 ... h6 at +0xC ... +0x12
// (h3 ... h5 in t1 ... t3, h6 on the stack). A full list grows by one entry (0x7310D0 alloc when empty, else
// 0x7310D8 realloc, hint 0x1030502); if that fails, error 0x80000013 (size) is reported and 0 returned.
// Returns the list.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2589E0, AppendTriangleEntry2589E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t extra = g.ld16(reg(ctx, 29)); // the 9th argument
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    g.st32(frame.at(0x10), extra);

    const uint32_t list = arg(ctx, 0), word = arg(ctx, 1);
    const uint16_t h0 = static_cast<uint16_t>(arg(ctx, 2)), h1 = static_cast<uint16_t>(arg(ctx, 3));
    const uint16_t h2 = static_cast<uint16_t>(reg(ctx, 8)), h3 = static_cast<uint16_t>(reg(ctx, 9));
    const uint16_t h4 = static_cast<uint16_t>(reg(ctx, 10)), h5 = static_cast<uint16_t>(reg(ctx, 11));
    const uint32_t count = g.ld32(list + 4u);
    if (count >= g.ld32(list))
    {
        const uint32_t size = (count + 1u) * 20u;
        const uint32_t entries = count == 0
            ? call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, 0x1030502u})
            : call(rdram, ctx, runtime, g.ld32(0x7310D8u), {g.ld32(list + 8u), size, 0x1030502u});
        if (entries == 0)
        {
            const uint32_t error = frame.at(0);
            g.st32(error, 2);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        g.st32(list + 8u, entries);
        g.st32(list, g.ld32(list + 4u) + 1u);
    }
    // the game works out the entry address again for every field
    auto entry = [&]() { return g.ld32(list + 4u) * 20u + g.ld32(list + 8u); };
    g.st32(entry() + 8u, word);
    g.st16(entry(), h0);
    g.st16(entry() + 2u, h1);
    g.st16(entry() + 4u, h2);
    g.st16(entry() + 0xCu, h3);
    g.st16(entry() + 0xEu, h4);
    g.st16(entry() + 0x10u, h5);
    g.st16(entry() + 0x12u, static_cast<uint16_t>(g.ld32(frame.at(0x10))));
    g.st32(list + 4u, g.ld32(list + 4u) + 1u);
    return ret(ctx, list);
}
