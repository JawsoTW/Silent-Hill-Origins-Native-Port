// 0x141108 RemoveFromTable734FE0(item): only when item->+1 (byte) is 1: removes the first entry for item from
// the table at 0x734FE0 (0x14 bytes each, the item at +0, compared as whole 64-bit registers; the count at 0x338428)
// by moving the ones after it down; returns 0 after a walk, else the byte or the count (0 or less)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141108, RemoveFromTable734FE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    const uint64_t item64 = reg64(ctx, 4);
    const uint8_t kind = g.ld8(item + 1);
    if (kind != 1)
    {
        ret(ctx, kind);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(0x338428u));
    if (count <= 0)
    {
        ret(ctx, static_cast<uint32_t>(count));
        return;
    }
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(0x338428u)); ++i)
    {
        if (sext(g.ld32(0x734FE0u + i * 0x14)) != item64)
            continue;
        const int32_t left = static_cast<int32_t>(g.ld32(0x338428u)) - 1;
        g.st32(0x338428u, static_cast<uint32_t>(left));
        for (int32_t k = i; k < left; ++k)
        {
            const uint32_t e = 0x734FE0u + k * 0x14;
            const uint64_t w0 = g.ldu64(e + 0x14), w1 = g.ldu64(e + 0x1C);
            const uint32_t w2 = g.ld32(e + 0x24);
            g.stu64(e + 0, w0);
            g.stu64(e + 8, w1);
            g.st32(e + 0x10, w2);
        }
        break;
    }
    ret(ctx, 0);
}
