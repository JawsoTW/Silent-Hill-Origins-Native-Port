// 0x1EC150 FreePtrArray(arr): arr = {?, count +4, items +8}: every item that is set is freed with 0x1EBD48(item) and
// cleared (count read again each step); then the array itself goes back through the second function of the allocator
// returned by 0x24CB50(): fn(arr).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC150, FreePtrArray, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t arr64 = reg64(ctx, 4);
    const uint32_t arr = static_cast<uint32_t>(arr64);
    int32_t count = static_cast<int32_t>(g.ld32(arr + 4u));
    setReg(ctx, 2, static_cast<uint32_t>(count));
    uint32_t item = g.ld32(arr + 8u);
    if (count > 0)
    {
        for (int32_t i = 0; i < count; ++i, item += 4u)
        {
            const uint32_t p = g.ld32(item);
            setReg(ctx, 4, p);
            if (p != 0)
            {
                call(rdram, ctx, runtime, 0x1EBD48u);
                g.st32(item, 0);
            }
            count = static_cast<int32_t>(g.ld32(arr + 4u));
        }
    }
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, arr64);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
