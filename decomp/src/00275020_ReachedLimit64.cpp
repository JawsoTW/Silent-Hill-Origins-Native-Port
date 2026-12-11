// 0x275020 ReachedLimit64(p): with p+0x10 (64-bit) of -1 returns 1; otherwise returns 1 if it is not below the
// 64-bit value at p+0 (signed), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x275020, ReachedLimit64, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const int64_t value = static_cast<int64_t>(g.ld64(p + 0x10u));
    setReg64(ctx, 3, static_cast<uint64_t>(value));
    if (value == -1)
        return ret(ctx, 1);
    return ret(ctx, value < static_cast<int64_t>(g.ld64(p)) ? 0u : 1u);
}
