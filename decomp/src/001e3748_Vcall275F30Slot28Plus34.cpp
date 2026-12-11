// 0x1E3748 Vcall275F30Slot28Plus34(obj): t = 0x275F30(word at (word at obj+0x14)+0x20); calls the function at t+0x28
// with obj; returns its result + 0x34.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3748, Vcall275F30Slot28Plus34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t inner = g.ld32(static_cast<uint32_t>(obj) + 0x14u);
    setReg(ctx, 2, inner);
    const uint32_t t = call(rdram, ctx, runtime, 0x275F30u, {g.ld32(inner + 0x20u)});
    const uint32_t fn = g.ld32(t + 0x28u);
    setReg(ctx, 2, fn);
    setReg64(ctx, 4, obj);
    const uint32_t r = call(rdram, ctx, runtime, fn);
    ret(ctx, r + 0x34u);
}
