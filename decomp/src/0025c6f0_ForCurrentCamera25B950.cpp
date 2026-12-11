// 0x25C6F0 ForCurrentCamera25B950(obj): 0x25E758(RwEngineInstance's first word (the current camera), 0x25B950, obj)
// and returns obj (the whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25C6F0, ForCurrentCamera25B950, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 2, 0x730000u);
    setReg64(ctx, 6, obj);
    setReg(ctx, 5, 0x25B950u);
    setReg(ctx, 4, g.ld32(rw_engine::kGlobals));
    call(rdram, ctx, runtime, 0x25E758u);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
