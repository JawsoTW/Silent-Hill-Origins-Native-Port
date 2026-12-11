// 0x168B08 Construct_168B08(obj, x): +0 = 1, vtable +4 = 0x694110, +8 = 0, +0xC = 1, +0x10 = x; then
// func_1FF260 (0x1FF260)(obj, 0x6F8878, 0, 0x8000); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x168B08, Construct_168B08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x10, arg(ctx, 1));
    g.st32(o + 8, 0);
    g.st32(o + 4, 0x694110u);
    g.st32(o + 0xC, 1);
    g.st32(o, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {o, 0x6F8878u, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
