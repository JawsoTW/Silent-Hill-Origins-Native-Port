// 0x2581B8 EnsureWordArray(array, count): array = {words (+0), ?, capacity (+8)}. If capacity < count, grows the
// word buffer to count*4 bytes (RwRealloc when there is one, else RwMalloc; hint 0x1030008) and stores count as
// the new capacity. Out of memory: reports error {2, 0x24A120(0x80000013, bytes)} via 0x24A068 and returns NULL.
// Returns array otherwise.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2581B8, EnsureWordArray2581B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0);
    const int64_t count = static_cast<int64_t>(reg64(ctx, 5));
    const int64_t capacity = static_cast<int32_t>(g.ld32(array + 8u));
    if (!(capacity < count))
        return ret(ctx, array);
    const uint32_t bytes = static_cast<uint32_t>(count) << 2;
    const uint32_t words = g.ld32(array);
    uint32_t grown;
    if (words != 0)
        grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {words, bytes, 0x1030008u}); // RwRealloc
    else
        grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x1030008u});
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
    g.st32(array + 8u, static_cast<uint32_t>(count));
    return ret(ctx, array);
}
