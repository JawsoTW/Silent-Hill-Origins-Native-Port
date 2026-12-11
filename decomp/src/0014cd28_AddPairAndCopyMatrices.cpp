// 0x14CD28 AddPairAndCopyMatrices(obj, list): with both and fewer than 8 entries in list->+0: list->+8[n] =
// obj->+4; 0x255FC0(obj passed on, list->+4[n]); the 0x40 bytes at +0x10 of list->+8[n] go to +0x10 of list->+4[n],
// then the 0x40 bytes of 0x226528(list->+8[n]) go to 0x226528(list->+4[n]); the count goes up; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14CD28, AddPairAndCopyMatrices, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0), list = arg(ctx, 1);
    // 0x20 bytes, read in full before any is written (as the game's four 64-bit loads and stores)
    auto copy20 = [&](uint32_t dst, uint32_t src) {
        uint64_t w[4];
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ldu64(src + i * 8);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + i * 8, w[i]);
    };
    auto entry = [&](uint32_t table) { return g.ld32(g.ld32(list + table) + g.ld32(list) * 4); };
    if (obj == 0 || list == 0 || !(static_cast<int32_t>(g.ld32(list)) < 8))
    {
        setReg64(ctx, 2, objWhole);
        retVoid(ctx);
        return;
    }
    g.st32(g.ld32(list) * 4 + g.ld32(list + 8), g.ld32(obj + 4));
    setReg(ctx, 5, entry(4));
    call(rdram, ctx, runtime, 0x255FC0u);
    {
        const uint32_t to = entry(4), from = entry(8);
        copy20(to + 0x10, from + 0x10);
        copy20(to + 0x30, from + 0x30);
    }
    const uint32_t to = call(rdram, ctx, runtime, 0x226528u, {entry(4)});
    const uint32_t from = call(rdram, ctx, runtime, 0x226528u, {entry(8)});
    copy20(to + 0, from + 0);
    copy20(to + 0x20, from + 0x20);
    g.st32(list, g.ld32(list) + 1);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
