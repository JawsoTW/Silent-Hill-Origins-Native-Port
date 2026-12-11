// 0x1DFA30 Call256620Then256670(obj, ...): if the word at obj + (offset at 0x33E6D0) is set: 0x256620(obj, 8),
// then 0x256670(obj). Else returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFA30, Call256620Then256670, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t offset = g.ld32(0x33E6D0u);
    setReg(ctx, 3, static_cast<uint32_t>(obj) + offset);
    const uint32_t v = g.ld32(static_cast<uint32_t>(obj) + offset);
    setReg(ctx, 2, v);
    if (v == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, 8);
    call(rdram, ctx, runtime, 0x256620u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x256670u);
    retVoid(ctx);
}
