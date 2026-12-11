// 0x303698 CopyBatchList (dst, src): copies src's +4 used 0x28-byte slots (+8) into dst, last first, clearing +0xC .. +0x18 and
// giving each slot with data (+0x24 bytes) its own copy (alloc hook 0x7310D0(size, 0x30409), then 0x1D7F70(copy, src data, size));
// dst->+4 = src->+4; then (also when dst == src) points each slot's +8 at its 0x80-byte block after the dst->+8 table's limit slots
// (limit at [0x6B4190] + 0x731000) and copies src's block there, and each slot's +0x1C at a cleared 12-byte entry after those blocks;
// returns 1, or reports 0x80000013 (0x24A068({1, 0x24A120(code)})) and returns 0 when a copy can't be made
#include "decomp_d.h"

PS2X_DECOMP(0x303698, CopyBatchList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = reg(ctx, 29), dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t kAllocHook = 0x7310D0u;
    const auto limit = [&] { return g.ld32(g.ld32(0x6B4190u) + 0x730FC8u + 0x38); };

    if (dst != src)
    {
        for (int32_t i = static_cast<int32_t>(g.ld32(src + 4)) - 1; i >= 0; i--)
        {
            const uint32_t off = static_cast<uint32_t>(i) * 0x28;
            const uint32_t from = g.ld32(src + 8) + off, to = g.ld32(dst + 8) + off;
            const uint64_t w0 = g.ldu64(from), w1 = g.ldu64(from + 8), w2 = g.ldu64(from + 0x10), w3 = g.ldu64(from + 0x18);
            g.stu64(to, w0);
            g.stu64(to + 8, w1);
            g.stu64(to + 0x10, w2);
            g.stu64(to + 0x18, w3);
            g.stu64(to + 0x20, g.ldu64(from + 0x20));
            g.st32(g.ld32(dst + 8) + off + 0xC, 0);
            g.st32(g.ld32(dst + 8) + off + 0x10, 0);
            g.st32(g.ld32(dst + 8) + off + 0x14, 0);
            g.st32(g.ld32(dst + 8) + off + 0x18, 0);
            const uint32_t size = g.ld32(g.ld32(dst + 8) + off + 0x24);
            if (size == 0)
                continue;
            setReg64(ctx, 6, w2); // left from the copy
            setReg64(ctx, 7, w3);
            const uint32_t copy = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {size, 0x30409u});
            g.st32(g.ld32(dst + 8) + off + 0x20, copy);
            const uint32_t slot = g.ld32(dst + 8) + off;
            if (g.ld32(slot + 0x20) == 0)
            {
                g.st32(sp, 1);
                g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(slot + 0x24)}));
                jal(rdram, ctx, runtime, 0x24A068u, {sp});
                ret(ctx, 0);
                return;
            }
            jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(slot + 0x20), g.ld32(g.ld32(src + 8) + off + 0x20), g.ld32(slot + 0x24)});
        }
        g.st32(dst + 4, g.ld32(src + 4));
    }

    // the 0x80-byte blocks after the slot table
    const uint32_t blocks = g.ld32(dst + 8) + limit() * 0x28;
    for (int32_t i = static_cast<int32_t>(g.ld32(src + 4)) - 1; i >= 0; i--)
    {
        const uint32_t off = static_cast<uint32_t>(i) * 0x28;
        g.st32(g.ld32(dst + 8) + off + 8, blocks + static_cast<uint32_t>(i) * 0x80);
        const uint32_t from = g.ld32(g.ld32(src + 8) + off + 8);
        if (from == 0)
            continue;
        const uint32_t to = g.ld32(g.ld32(dst + 8) + off + 8);
        for (uint32_t k = 0; k < 0x80; k += 0x20)
        {
            const uint64_t w0 = g.ldu64(from + k), w1 = g.ldu64(from + k + 8), w2 = g.ldu64(from + k + 0x10), w3 = g.ldu64(from + k + 0x18);
            g.stu64(to + k, w0);
            g.stu64(to + k + 8, w1);
            g.stu64(to + k + 0x10, w2);
            g.stu64(to + k + 0x18, w3);
        }
    }

    // and the cleared 12-byte entries after those
    uint32_t entry = blocks + limit() * 0x80;
    for (uint32_t i = 0; i < g.ld32(src + 4); i++, entry += 0xC)
    {
        g.st32(entry, 0);
        g.st32(entry + 4, 0);
        g.st32(entry + 8, 0);
        g.st32(g.ld32(dst + 8) + i * 0x28 + 0x1C, entry);
    }
    ret(ctx, 1);
}
