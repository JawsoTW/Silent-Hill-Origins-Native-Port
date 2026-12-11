// 0x24C608 AllBytesZero(bytes, count): 1 if the count bytes add up to 0 (all are zero), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24C608, AllBytesZero, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bytes = arg(ctx, 0);
    const uint64_t count = reg64(ctx, 5);
    uint64_t sum = 0, i = 0;
    if (count != 0)
    {
        do
        {
            sum = static_cast<uint32_t>(sum) + g.ld8(bytes + static_cast<uint32_t>(i));
            sum = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sum)));
            i = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(i) + 1u)));
            setReg(ctx, 3, g.ld8(bytes + static_cast<uint32_t>(i) - 1u));
        } while (i < count);
    }
    setReg64(ctx, 6, i);
    setReg64(ctx, 7, sum);
    return ret(ctx, sum < 1u ? 1u : 0u);
}
