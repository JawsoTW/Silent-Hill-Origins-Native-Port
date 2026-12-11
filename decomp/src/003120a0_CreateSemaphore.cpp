// 0x3120A0 CreateSemaphore (out, max, init): CreateSema (0x321320) with a SemaParam in a 0x40-byte stack frame (+4 init count, +8 max count);
// *out = the id; returns out, or 0 when the id is -1
#include "decomp_d.h"

PS2X_DECOMP(0x3120A0, CreateSemaphore, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t out = reg64(ctx, 4);
    const uint32_t max = arg(ctx, 1), init = arg(ctx, 2);
    g.st32(frame.at(8), max);
    g.st32(frame.at(4), init);
    jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)});
    const uint64_t id = reg64(ctx, 2);
    g.st32(static_cast<uint32_t>(out), static_cast<uint32_t>(id));
    setReg64(ctx, 2, ~id != 0 ? out : 0);
    retVoid(ctx);
}
