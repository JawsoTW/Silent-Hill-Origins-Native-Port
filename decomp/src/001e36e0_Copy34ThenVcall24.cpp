// 0x1E36E0 Copy34ThenVcall24(obj, dst): t = 0x275F30(word at (word at obj+0x14)+0x20); 0x24D6A8(dst, word at
// obj+0x14, 0x34) (copies 0x34 bytes); then the function at t+0x24 is called as fn(obj, dst).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E36E0, Copy34ThenVcall24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), dst = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t inner = g.ld32(o + 0x14u);
    setReg(ctx, 2, inner);
    const uint32_t t = call(rdram, ctx, runtime, 0x275F30u, {g.ld32(inner + 0x20u)});
    setReg(ctx, 5, g.ld32(o + 0x14u));
    setReg(ctx, 6, 0x34);
    setReg64(ctx, 4, dst);
    call(rdram, ctx, runtime, 0x24D6A8u);
    const uint32_t fn = g.ld32(t + 0x24u);
    setReg(ctx, 2, fn);
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, dst);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
