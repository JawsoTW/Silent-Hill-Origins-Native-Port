// 0x2D56F0 SetListenerObject (obj): unless obj is already the one at 0x683034: on the listener 0x297330(0) it does 0x297708(l, 0, 0),
// sets flag 0x40, 0x297618(l, obj) and 0x297708(l, 0, 0) again, then remembers obj; 1 when it changed, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2D56F0, SetListenerObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    if (sext(g.ld32(0x683034u)) == obj64)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x297330u, {0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x297708u);
    const uint32_t l = jal(rdram, ctx, runtime, 0x297330u, {0u});
    const uint32_t flags = g.ld32(l) | 0x40u;
    setReg(ctx, 4, 0);
    g.st32(l, flags);
    jal(rdram, ctx, runtime, 0x297330u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, obj64);
    jal(rdram, ctx, runtime, 0x297618u);
    jal(rdram, ctx, runtime, 0x297330u, {0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x297708u);
    g.st32(0x683034u, static_cast<uint32_t>(obj64));
    ret(ctx, 1);
}
