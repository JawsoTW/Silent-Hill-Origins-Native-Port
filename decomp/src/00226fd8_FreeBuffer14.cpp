// 0x226FD8 FreeBuffer14(obj): frees the buffer at +0x14 (memoryFuncs rwfree), clears +0x14 / +0x18 and flag bit 0 of
// +0; returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x226FD8, FreeBuffer14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t fn = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, 0x730000u);
    setReg(ctx, 5, fn);
    setReg(ctx, 4, g.ld32(obj + 0x14u));
    call(rdram, ctx, runtime, fn);
    const uint32_t flags = g.ld32(obj) & ~1u;
    g.st32(obj + 0x14u, 0);
    g.st32(obj + 0x18u, 0);
    g.st32(obj, flags);
    setReg(ctx, 4, 0xFFFFFFFEu);
    setReg(ctx, 3, flags);
    return ret(ctx, obj);
}
