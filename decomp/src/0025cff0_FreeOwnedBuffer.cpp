// 0x25CFF0 FreeOwnedBuffer(buf): if buf->data (+0) is set, frees it with RwFree; then clears data, +4 and +8.
// Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25CFF0, FreeOwnedBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t buf = arg(ctx, 0);
    const uint32_t data = g.ld32(buf);
    setReg(ctx, 4, data);
    setReg(ctx, 3, 0x730000u);
    if (data != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree);
    }
    g.st32(buf + 8u, 0);
    g.st32(buf, 0);
    g.st32(buf + 4u, 0);
    ret(ctx, 1);
}
