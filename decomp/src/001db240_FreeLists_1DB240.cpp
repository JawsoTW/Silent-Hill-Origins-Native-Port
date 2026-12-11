// 0x1DB240 FreeLists_1DB240(lists): frees (0x276428) and clears every entry of the three arrays at +8/+0xC/+0x10
// (count +0) and the three at +0x14/+0x18/+0x1C (count +4), then the block +0x24 (cleared after) and the lists
// themselves with the allocator's free *0x7310D4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DB240, FreeLists_1DB240, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t lists = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t rows = static_cast<int32_t>(g.ld32(lists)), cols = static_cast<int32_t>(g.ld32(lists + 4u));
    auto freeArrays = [&](uint32_t arrays, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t off = static_cast<uint32_t>(i) * 4u;
            for (uint32_t k = 0; k < 3; ++k)
            {
                const uint32_t p = g.ld32(g.ld32(arrays + k * 4u) + off);
                if (p == 0)
                    continue;
                call(rdram, ctx, runtime, 0x276428u, {p});
                g.st32(g.ld32(arrays + k * 4u) + off, 0);
            }
        }
    };
    freeArrays(lists + 8u, rows);
    freeArrays(lists + 0x14u, cols);
    const uint32_t kFree = 0x7310D4u;
    const uint32_t block = g.ld32(lists + 0x24u);
    if (block != 0)
    {
        call(rdram, ctx, runtime, g.ld32(kFree), {block});
        g.st32(lists + 0x24u, 0);
    }
    call(rdram, ctx, runtime, g.ld32(kFree), {lists});
    retVoid(ctx);
}
