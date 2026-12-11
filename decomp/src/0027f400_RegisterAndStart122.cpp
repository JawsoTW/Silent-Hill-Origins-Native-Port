// 0x27F400 RegisterAndStart122(): 0x225798(0, 0x122, 0x27F458, 0x27F498) (plugin with its add / release refs), then
// 0x27E180() and 0x27F038(); 1 when all worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F400, RegisterAndStart122, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x225798u, {0, 0x122u, 0x27F458u, 0x27F498u});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x27E180u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x27F038u);
    return ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
