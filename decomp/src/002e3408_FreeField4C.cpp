// 0x2E3408 FreeField4C (obj): frees obj->+0x4C with 0x2DC200 if it is set (v0 left as it was otherwise)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2E3408, FreeField4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x4C);
    setReg(ctx, 4, p);
    if (p == 0)
    {
        retVoid(ctx);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DC200u, {p})), retVoid(ctx));
}
