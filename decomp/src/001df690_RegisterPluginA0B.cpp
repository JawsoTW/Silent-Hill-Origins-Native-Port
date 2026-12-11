// 0x1DF690 RegisterPluginA0B(): the RenderWare plugin 0xA0B: if 0x2268D8(0xA0B) already gives its offset (kept at
// 0x33E6C8), returns 1. Else registers it: offset = 0x226890(0x14 bytes, 0xA0B, constructor 0x1DF778, destructor
// 0x1DF7D8, copy 0x1DF7E0) (kept at 0x33E6C8); returns 0 if that fails, else whether the stream registration
// 0x222E58(0xA0B, read 0x1DF838, write 0x1DF8F8, size 0x1DF9A8) gave the same offset.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DF690, RegisterPluginA0B, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x2268D8u, {0xA0Bu});
    g.st32(0x33E6C8u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x226890u, {0x14u, 0xA0Bu, 0x1DF778u, 0x1DF7D8u, 0x1DF7E0u});
    g.st32(0x33E6C8u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x222E58u, {0xA0Bu, 0x1DF838u, 0x1DF8F8u, 0x1DF9A8u});
    const uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x33E6C8u))));
    setReg(ctx, 3, static_cast<uint32_t>(offset));
    ret(ctx, reg64(ctx, 2) == offset ? 1u : 0u);
}
