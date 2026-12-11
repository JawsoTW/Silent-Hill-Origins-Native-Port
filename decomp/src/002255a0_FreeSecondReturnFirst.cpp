// 0x2255A0 FreeSecondReturnFirst(obj, block): frees block (memoryFuncs rwfree) and returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2255A0, FreeSecondReturnFirst, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t fn = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, 0x730000u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, fn);
    return ret(ctx, obj);
}
