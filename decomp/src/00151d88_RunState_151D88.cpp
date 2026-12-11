// 0x151D88 RunState_151D88(obj): unless obj is already done (+0x10, returned), runs the handler for the kind of its
// state (the word at 0x338500 + 12 * obj->+8): 0 func_151940 (0x151940), 1 func_151FE0 (0x151FE0), 2 DoNothing_152278
// (0x152278), 3 DoNothing_152210 (0x152210), each as handler(obj); 4 does nothing. v0 for 4 and for unknown kinds is
// what the game leaves there (its jump table address 0x6924D0, or 0x690000).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151D88, RunState_151D88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x10);
    if (const uint32_t done = g.ld32(obj + 0x10); done != 0)
        return ret(ctx, done);
    const uint32_t kind = g.ld32(0x338500u + g.ld32(obj + 8) * 12);
    static const uint32_t kHandlers[] = {0x151940u, 0x151FE0u, 0x152278u, 0x152210u};
    if (kind >= 5)
        return ret(ctx, 0x690000u);
    if (kind == 4)
        return ret(ctx, 0x6924D0u);
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 6, objWhole);
    call(rdram, ctx, runtime, kHandlers[kind]);
    retVoid(ctx);
}
