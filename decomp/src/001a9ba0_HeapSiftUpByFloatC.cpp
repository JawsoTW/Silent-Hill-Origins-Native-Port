// 0x1A9BA0 HeapSiftUpByFloatC(arr, i, top, item): binary-heap insert: while top < i and item's float +0xC < that of
// arr[parent] (parent = (i - 1) / 2, rounding toward 0), arr[i] = arr[parent] and i = parent; then arr[i] = item.
// Returns &arr[i]. (i and top compared as whole registers, as the EE's slt.)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A9BA0, HeapSiftUpByFloatC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arr = arg(ctx, 0), item = arg(ctx, 3);
    const int64_t top = static_cast<int64_t>(reg64(ctx, 6));
    int64_t i = static_cast<int64_t>(reg64(ctx, 5));
    for (;;)
    {
        const uint32_t parent = static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(i) - 1u) / 2);
        if (!(top < i))
            break;
        const float key = g.ldf(item + 0xCu);
        const uint32_t up = g.ld32((parent << 2) + arr);
        const float upKey = g.ldf(up + 0xCu);
        ctx->f[1] = key;
        ctx->f[0] = upKey;
        if (!FPU_C_OLT_S(key, upKey))
            break;
        g.st32((static_cast<uint32_t>(i) << 2) + arr, up);
        i = static_cast<int64_t>(sext(parent));
    }
    const uint32_t slot = (static_cast<uint32_t>(i) << 2) + arr;
    g.st32(slot, item);
    ret(ctx, slot);
}
