// 0x25D038 GrowWordArray(array, extra): array = {words (+0), count (+4)}. Resizes the word buffer to
// (count + extra)*4 bytes (RwRealloc when there is one, else RwMalloc; hint 0x1030507) and adds extra to count.
// Returns 1, or on out of memory reports error {2, 0x24A120(0x80000013, bytes)} via 0x24A068 and returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25D038, GrowWordArray25D038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0);
    const uint32_t extra = reg(ctx, 5);
    const uint32_t bytes = (g.ld32(array + 4u) + extra) << 2;
    const uint32_t words = g.ld32(array);
    uint32_t grown;
    if (words != 0)
        grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {words, bytes, 0x1030507u}); // RwRealloc
    else
        grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x1030507u});
    if (grown == 0) {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 2);
        setReg(ctx, 2, 2);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st32(array, grown);
    g.st32(array + 4u, g.ld32(array + 4u) + extra);
    return ret(ctx, 1);
}
