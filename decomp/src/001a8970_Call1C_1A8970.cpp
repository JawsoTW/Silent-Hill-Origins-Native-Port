// 0x1A8970 Call1C_1A8970(obj): obj's method 0x1C (vtable at +0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8970, Call1C_1A8970, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vt = g.ld32(obj);
    const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))));
    const uint32_t fn = g.ld32(vt + 0x1Cu);
    setReg(ctx, 3, vt);
    setReg(ctx, 6, off);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {obj + off});
    retVoid(ctx);
}
