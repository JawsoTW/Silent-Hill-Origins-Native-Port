// 0x1BE6C0 Confirm_1BE6C0(obj): step +0x2C's kind (words at +0x1C): 4 flips +0x64; then by kind (a jump table at
// 0x69D750) the menu at +0x38 runs 0x1BBD18, 0x1BBEC0, 0x1BBF88, 0x1BC0A8 or 0x1BC1E0; kind 1 (read again) clears +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE6C0, Confirm_1BE6C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    static const uint32_t kActions[5] = {0x1BBD18u, 0x1BBEC0u, 0x1BBF88u, 0x1BC0A8u, 0x1BC1E0u};
    const uint32_t kinds = obj + 0x1Cu;
    setReg(ctx, 6, kinds);
    if (g.ld32(kinds + (g.ld32(obj + 0x2Cu) << 2)) == 4)
        g.st32(obj + 0x64u, g.ld32(obj + 0x64u) ^ 1u);
    const uint32_t kind = g.ld32(kinds + (g.ld32(obj + 0x2Cu) << 2));
    const uint32_t menu = g.ld32(obj + 0x38u);
    setReg(ctx, 4, kind);
    setReg(ctx, 5, menu);
    setReg(ctx, 3, kind < 5u ? 1u : 0u);
    if (kind < 5u)
    {
        setReg(ctx, 2, 0x69D750u);
        setReg(ctx, 3, (kind << 2) + 0x69D750u);
        call(rdram, ctx, runtime, kActions[kind], {menu});
    }
    const uint32_t at = obj + (g.ld32(obj + 0x2Cu) << 2);
    setReg(ctx, 2, at);
    setReg(ctx, 3, g.ld32(at + 0x1Cu));
    setReg(ctx, 4, 1);
    if (g.ld32(at + 0x1Cu) == 1)
        g.st32(obj, 0);
    retVoid(ctx);
}
