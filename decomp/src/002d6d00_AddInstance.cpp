// 0x2D6D00 AddInstance (obj): 0 when the owner (obj->+0) is full (count +0xC not below capacity +8); else r = 0x2AE030(obj->+0x24, obj->+4,
// obj->+0x10->+8), obj->+0x10->+4 = r, the count += 1, the word at gp-0x74E0 is cleared; returns obj, or 0 when r is 0
#include "decomp_d.h"

PS2X_DECOMP(0x2D6D00, AddInstance, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t owner = g.ld32(obj);
    if (!(g.ld32(owner + 0xC) < g.ld32(owner + 8)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t r = jal(rdram, ctx, runtime, 0x2AE030u, {g.ld32(obj + 0x24), g.ld32(obj + 4), g.ld32(g.ld32(obj + 0x10) + 8)});
    const uint64_t r64 = reg64(ctx, 2);
    const uint32_t ownerAgain = g.ld32(obj);
    const uint32_t info = g.ld32(obj + 0x10);
    const uint32_t count = g.ld32(ownerAgain + 0xC);
    g.st32(info + 4, r);
    g.st32(ownerAgain + 0xC, count + 1);
    g.st32(reg(ctx, 28) - 0x74E0, 0);
    setReg64(ctx, 2, r64 != 0 ? obj64 : 0);
    retVoid(ctx);
}
