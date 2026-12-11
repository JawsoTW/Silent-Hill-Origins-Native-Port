// 0x2637E8 OpenEngineModule2637E8(): object = 0x265168(0x1002), stored at +0x54 of the engine-globals block at the
// offset in 0x6B4190. If it was created, calls 0x25EE58(object). If not, calls 0x2637C8() and reports error
// {2, 0x24A120(0x80000006, 0x6AB880)} with 0x24A068. Returns 1 either way.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2637E8, OpenEngineModule2637E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t object = call(rdram, ctx, runtime, 0x265168u, {0x1002});
    const uint64_t made = reg64(ctx, 2);
    const uint32_t block = g.ld32(0x6B4190u) + rw_engine::kGlobals;
    setReg64(ctx, 4, made);
    setReg(ctx, 3, block);
    g.st32(block + 0x54, object);
    if (made != 0)
    {
        setReg(ctx, 2, rw_engine::kGlobals);
        call(rdram, ctx, runtime, 0x25EE58u);
        return ret(ctx, 1);
    }
    setReg(ctx, 2, rw_engine::kGlobals);
    call(rdram, ctx, runtime, 0x2637C8u);
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 2);
    setReg(ctx, 2, 2);
    g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x80000006u, 0x6AB880u}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ret(ctx, 1);
}
