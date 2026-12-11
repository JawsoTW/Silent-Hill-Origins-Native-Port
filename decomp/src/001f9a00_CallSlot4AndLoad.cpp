// 0x1F9A00 CallSlot4AndLoad(obj): the word at what obj's virtual function at vtable+4 returns (obj passed on).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9A00, CallSlot4AndLoad, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t vtable = ld32(rdram, arg(ctx, 0));
    const uint32_t fn = ld32(rdram, vtable + 4u);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    const uint32_t p = call(rdram, ctx, runtime, fn);
    ret(ctx, ld32(rdram, p));
}
