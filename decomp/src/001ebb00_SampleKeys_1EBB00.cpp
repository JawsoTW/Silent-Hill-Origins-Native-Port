// 0x1EBB00 SampleKeys_1EBB00(track): +0x10 = the longest of the four key lists 4, 6, 5, 7 of the source *(+4) (at
// least 1; lengths from 0x1E3B20(src, list)), fetches them (0x1E3B98(src, list, &{values, count})) and makes a
// table of that many 16-byte rows (allocator 0x24CB50() +0 = alloc(size, 0), cleared with 0x3124F4) at +0x14: row
// i = the four lists' value i, or a list's last value past its end.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EBB00, SampleKeys_1EBB00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t track = arg(ctx, 0);
    Frame f(ctx, 0x70);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x60u), q[0]);
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), reg64(ctx, 31));
    }
    const uint32_t lists[4] = {4u, 6u, 5u, 7u};
    g.st32(track + 0x10u, 1);
    for (uint32_t k = 0; k < 4; ++k)
    {
        if (k > 0)
            setReg(ctx, 6, g.ld32(track + 0x10u));
        const int32_t n = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(track + 4u), lists[k]}));
        const int32_t longest = static_cast<int32_t>(g.ld32(track + 0x10u));
        if (k == 3)
            setReg(ctx, 7, n < longest ? 1u : 0u);
        g.st32(track + 0x10u, static_cast<uint32_t>(n < longest ? longest : n));
    }
    for (uint32_t k = 0; k < 4; ++k)
        call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(track + 4u), lists[k], f.at(k * 0x10u)});
    const uint32_t size = g.ld32(track + 0x10u) << 4;
    const uint32_t heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t rows = call(rdram, ctx, runtime, g.ld32(heap), {size, 0});
    g.st32(track + 0x14u, rows);
    call(rdram, ctx, runtime, 0x3124F4u, {rows, 0, size});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(track + 0x10u)); ++i)
    {
        for (uint32_t k = 0; k < 4; ++k)
        {
            const uint32_t list = f.at(k * 0x10u);
            const uint32_t dst = static_cast<uint32_t>(i) * 16u + g.ld32(track + 0x14u) + k * 4u;
            const int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
            const uint32_t from = i < count ? (static_cast<uint32_t>(i) << 2) + g.ld32(list)
                                            : (static_cast<uint32_t>(count) << 2) + g.ld32(list) - 4u;
            const uint32_t bits = g.ld32(from);
            std::memcpy(&ctx->f[0], &bits, 4);
            g.st32(dst, bits);
        }
    }
    if (static_cast<int32_t>(g.ld32(track + 0x10u)) > 0)
        ret(ctx, 0); // the loop's last compare
    else
        retVoid(ctx);
}
