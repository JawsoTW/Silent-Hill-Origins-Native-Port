// 0x1B33F8 GetByKind_1B33F8(kind): the word at 0x6F8630 + k*4, where k is kind, or (when 0x1F37C0(kind) says so)
// kind 0..3 swapped to 2, 3, 0, 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B33F8, GetByKind_1B33F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    int32_t k = static_cast<int32_t>(arg(ctx, 0));
    call(rdram, ctx, runtime, 0x1F37C0u, {static_cast<uint32_t>(k)});
    if (reg64(ctx, 2) != 0)
    {
        static const int32_t kSwap[] = {2, 3, 0, 1};
        if (k >= 0 && k <= 3)
            k = kSwap[k];
    }
    const uint32_t at = static_cast<uint32_t>(k) * 4u + 0x6F8630u;
    setReg(ctx, 3, at);
    ret(ctx, g.ld32(at));
}
