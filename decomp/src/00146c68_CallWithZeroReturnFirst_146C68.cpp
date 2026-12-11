// 0x146C68 CallWithZeroReturnFirst_146C68(obj): func_25EDD0 (0x25EDD0)(obj, 0); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146C68, CallWithZeroReturnFirst_146C68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x25EDD0u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
