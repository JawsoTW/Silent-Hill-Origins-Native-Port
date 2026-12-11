// 0x1DCFE0 RegisterPluginA06(): the RenderWare plugin 0xA06: if 0x255F90(0xA06) already gives its offset (kept at
// 0x33E664), returns 1. Else registers it: offset = 0x255E78(0x30 bytes, 0xA06, constructor 0x1DD530, destructor
// 0x1DD5D8, copy 0x1DC110) (kept at 0x33E664); returns 0 if that fails, else whether the stream registration
// 0x255F08(0xA06, read 0x1DD620, write 0x1DD708, size 0x1DD788) gave the same offset.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCFE0, RegisterPluginA06, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x255F90u, {0xA06u});
    g.st32(0x33E664u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x255E78u, {0x30u, 0xA06u, 0x1DD530u, 0x1DD5D8u, 0x1DC110u});
    g.st32(0x33E664u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x255F08u, {0xA06u, 0x1DD620u, 0x1DD708u, 0x1DD788u});
    const uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x33E664u))));
    setReg(ctx, 3, static_cast<uint32_t>(offset));
    ret(ctx, reg64(ctx, 2) == offset ? 1u : 0u);
}
