// 0x1E0498 RegisterPluginA01(): the RenderWare plugin 0xA01: if 0x257EB0(0xA01) already gives its offset (kept at
// 0x33E6D4), returns 1. Else registers it: offset = 0x257E00(0x14 bytes, 0xA01, constructor 0x1E0558, destructor
// 0x1E05B0, copy 0x1E0628) (kept at 0x33E6D4); returns 0 if that fails, else whether the stream registration
// 0x257E48(0xA01, read 0x1E0708, write 0x1E0830, size 0x1E08B8) gave the same offset.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E0498, RegisterPluginA01, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x257EB0u, {0xA01u});
    g.st32(0x33E6D4u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x257E00u, {0x14u, 0xA01u, 0x1E0558u, 0x1E05B0u, 0x1E0628u});
    g.st32(0x33E6D4u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x257E48u, {0xA01u, 0x1E0708u, 0x1E0830u, 0x1E08B8u});
    const uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x33E6D4u))));
    setReg(ctx, 3, static_cast<uint32_t>(offset));
    ret(ctx, reg64(ctx, 2) == offset ? 1u : 0u);
}
