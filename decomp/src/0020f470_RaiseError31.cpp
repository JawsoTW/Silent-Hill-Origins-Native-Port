// 0x20F470 RaiseError31(obj): the error code (+0x14) of obj's error manager (obj+0) = 0x31, then the manager's
// first method is called with (obj, obj, 0x31).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F470, RaiseError31, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    g.st32(g.ld32(obj) + 0x14u, 0x31u);
    const uint32_t err = g.ld32(obj);
    const uint32_t fn = g.ld32(err);
    setReg64(ctx, 5, obj64);
    setReg(ctx, 6, 0x31u);
    setReg(ctx, 2, err);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
