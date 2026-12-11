// 0x13BA58 SetMode_13BA58(obj, p): by the mode *p: 1 -> func_25EC60 (0x25EC60)(obj, 4), 3 ->
// func_25EC60(obj, 2), others (2 too) nothing; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BA58, SetMode_13BA58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const int32_t mode = static_cast<int32_t>(g.ld32(arg(ctx, 1)));
    if (mode == 1)
        call(rdram, ctx, runtime, 0x25EC60u, {static_cast<uint32_t>(obj), 4});
    else if (mode == 3)
        call(rdram, ctx, runtime, 0x25EC60u, {static_cast<uint32_t>(obj), 2});
    else
        setReg(ctx, 5, static_cast<uint32_t>(mode));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
