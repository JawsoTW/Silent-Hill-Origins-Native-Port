// 0x1F68B0 RunGlobalConstructors(): gcc's __do_global_ctors: the list at 0x688C04 starts with its count, or -1 when
// the entries up to the first 0 are to be counted; the constructors are then called from the last to the first.
// v0 is 0x690000 when there are none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F68B0, RunGlobalConstructors, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCtorList = 0x688C04u;
    setReg(ctx, 7, 0x690000u); // the game keeps the list's base in a3
    int32_t count = static_cast<int32_t>(g.ld32(kCtorList));
    if (count == -1)
    {
        count = 0;
        if (g.ld32(kCtorList + 4u) != 0)
        {
            while (g.ld32(kCtorList + static_cast<uint32_t>(count + 1) * 4u) != 0)
                ++count;
            setReg(ctx, 4, kCtorList); // a0 = the list, a2 = the index of the closing 0 (seen by the first call)
            setReg(ctx, 6, static_cast<uint32_t>(count + 1));
        }
    }
    setReg(ctx, 5, static_cast<uint32_t>(count));
    setReg(ctx, 2, 0x690000u);
    for (int32_t i = count; i != 0; --i)
        call(rdram, ctx, runtime, g.ld32(kCtorList + static_cast<uint32_t>(i) * 4u), {});
    retVoid(ctx);
}
