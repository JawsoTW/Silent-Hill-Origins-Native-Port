// 0x325428 GetSemaphore75E4 (): the semaphore id at 0x6875E4, made on first use (when it is -1) by 0x321320 (CreateSema) with
// {count 1 at +4, max 1 at +8, 0x6B2818 at +0x14} at the bottom of a 0x40-byte stack frame
#include "decomp_d.h"

PS2X_DECOMP(0x325428, GetSemaphore75E4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = g.ld32(0x6875E4u);
    if (id != 0xFFFFFFFFu)
    {
        ret(ctx, id);
        return;
    }
    const Frame frame(ctx, 0x40);
    g.st32(frame.at(4), 1);
    g.st32(frame.at(0x14), 0x6B2818u);
    g.st32(frame.at(8), 1);
    const uint32_t made = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)});
    g.st32(0x6875E4u, made);
    retVoid(ctx);
}
