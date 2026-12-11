// 0x1F6168 OpenAndStart_700080(): h = 0x2742F8(3, 2, 0x700080, 0x800, &out1, &out2, 0, 2) (two 0x10-byte stack
// slots); 0 when h is 0 or 0x273560(h) is 0; otherwise 0x2736B0(h) and 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6168, OpenAndStart_700080, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    const uint32_t handle = call(rdram, ctx, runtime, 0x2742F8u,
                                 {3u, 2u, 0x700080u, 0x800u, frame.at(0), frame.at(0x10), 0u, 2u});
    if (handle == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x273560u, {handle}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x2736B0u, {handle});
    ret(ctx, 1);
}
