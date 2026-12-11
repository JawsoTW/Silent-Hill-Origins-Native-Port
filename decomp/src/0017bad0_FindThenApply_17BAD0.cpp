// 0x17BAD0 FindThenApply_17BAD0(unused, key): found = GetAtGpOffset_25E8F8 (0x25E8F8)(key); when found, func_25E898
// (0x25E898)(found, key) and returns what that returns; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17BAD0, FindThenApply_17BAD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t key = reg64(ctx, 5);
    setReg64(ctx, 4, key);
    call(rdram, ctx, runtime, 0x25E8F8u);
    const uint64_t found = reg64(ctx, 2);
    setReg64(ctx, 4, found);
    if (found != 0)
    {
        setReg64(ctx, 5, key);
        call(rdram, ctx, runtime, 0x25E898u);
    }
    else
    {
        setReg64(ctx, 2, 0);
    }
    retVoid(ctx);
}
