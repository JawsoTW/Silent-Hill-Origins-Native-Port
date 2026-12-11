// 0x1EDFA8 PairArraySize(arr): arr = {?, count +4, items +8}: 4 plus, for every item that is set, 0x1E3A70 of its
// word at +4 and of its word at +8 (sizes of the two parts). Returns the total.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EDFA8, PairArraySize, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arr = arg(ctx, 0);
    uint32_t total = 4;
    const uint32_t count = g.ld32(arr + 4u);
    setReg(ctx, 2, count);
    if (static_cast<int32_t>(count) > 0)
    {
        uint32_t item = g.ld32(arr + 8u);
        for (uint32_t left = count; left != 0; --left, item += 4u)
        {
            const uint32_t pair = g.ld32(item);
            if (pair == 0)
                continue;
            call(rdram, ctx, runtime, 0x1E3A70u, {g.ld32(pair + 4u)});
            total += reg(ctx, 2);
            setReg(ctx, 4, g.ld32(pair + 8u));
            call(rdram, ctx, runtime, 0x1E3A70u);
            total += reg(ctx, 2);
        }
    }
    ret(ctx, total);
}
