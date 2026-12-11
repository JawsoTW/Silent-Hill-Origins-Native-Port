// 0x25F1C0 ResetGsState25F1C0(): 0x2485B8(0, n) for n = 2, 1, 4, 5, 3 and 0x248558(0); then clears the words
// +0x24..+0x44 used by the engine-globals block at the offset in 0x6B4188, releases its +0x20 object (0x249198) and
// clears that too. v0 = the block's address.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25F1C0, ResetGsState25F1C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    for (const uint32_t n : {2u, 1u, 4u, 5u, 3u})
        call(rdram, ctx, runtime, 0x2485B8u, {0, n});
    call(rdram, ctx, runtime, 0x248558u, {0});
    const uint32_t block = g.ld32(0x6B4188u) + rw_engine::kGlobals;
    setReg(ctx, 3, block);
    const uint32_t object = g.ld32(block + 0x20);
    for (const uint32_t at : {0x44u, 0x40u, 0x34u, 0x30u, 0x28u, 0x2Cu, 0x24u, 0x3Cu})
        g.st32(block + at, 0);
    call(rdram, ctx, runtime, 0x249198u, {object});
    const uint32_t b2 = g.ld32(0x6B4188u) + rw_engine::kGlobals;
    g.st32(b2 + 0x20, 0);
    ret(ctx, b2);
}
