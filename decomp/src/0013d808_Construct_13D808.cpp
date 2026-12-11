// 0x13D808 Construct_13D808(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), vtables
// +0x3C = 0x68FB90, +0x84 = 0x68FA30, +0x34 = 0x68FBB0, +0x48 = 0x68FA70, the member at +0x4C set up (func_107C40
// (0x107C40)), then +0xD8 = func_108298 (0x108298)(func_107B60 (0x107B60)(obj + 0x4C)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D808, Construct_13D808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x68FB90u);
    g.st32(o + 0x84, 0x68FA30u);
    g.st32(o + 0x34, 0x68FBB0u);
    g.st32(o + 0x48, 0x68FA70u);
    call(rdram, ctx, runtime, 0x107C40u, {o + 0x4C, 0x68FA30u, 0x68FBB0u});
    const uint32_t r = call(rdram, ctx, runtime, 0x107B60u, {o + 0x4C});
    g.st32(o + 0xD8, call(rdram, ctx, runtime, 0x108298u, {r}));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
