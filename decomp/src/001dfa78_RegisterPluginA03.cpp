// 0x1DFA78 RegisterPluginA03(): the RenderWare plugin 0xA03: if 0x256D10(0xA03) already gives its offset (kept at
// 0x33E6D0), returns 1. Else registers it: offset = 0x256C90(0x4 bytes, 0xA03, constructor 0x1DFB10, destructor
// 0x1DFB30, copy 0x1DFB38) (kept at 0x33E6D0); returns 0 if that fails, else whether the stream registration
// 0x256CD8(0xA03, read 0x1DFB58, write 0x1DFBB8, size 0x1DFC80) gave the same offset.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFA78, RegisterPluginA03, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x256D10u, {0xA03u});
    g.st32(0x33E6D0u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x256C90u, {0x4u, 0xA03u, 0x1DFB10u, 0x1DFB30u, 0x1DFB38u});
    g.st32(0x33E6D0u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x256CD8u, {0xA03u, 0x1DFB58u, 0x1DFBB8u, 0x1DFC80u});
    const uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x33E6D0u))));
    setReg(ctx, 3, static_cast<uint32_t>(offset));
    ret(ctx, reg64(ctx, 2) == offset ? 1u : 0u);
}
