// 0x2F1B98 GetOrCreate2F0F60 (...): r = 0x2F0F60 (same arguments), kept in the 0x20-byte stack frame; when it is 0 calls 0x2F1AA0(0, 0,
// &r) to make one; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x2F1B98, GetOrCreate2F0F60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t r = jal(rdram, ctx, runtime, 0x2F0F60u);
    g.st32(frame.at(0), r);
    if (r == 0)
        jal(rdram, ctx, runtime, 0x2F1AA0u, {0u, 0u, frame.at(0)});
    ret(ctx, g.ld32(frame.at(0)));
}
