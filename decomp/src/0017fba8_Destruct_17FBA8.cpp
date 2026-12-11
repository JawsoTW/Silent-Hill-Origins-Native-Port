// 0x17FBA8 Destruct_17FBA8(obj, flags): sets the vtables obj+0x3C = 0x697D58 and +0x34 = 0x697D78, clears the word
// 0x3389F4, releases the refs 0x6BFA20 and 0x6BFA18 from the holder obj+0x38 (ReleaseRef (0x1FEC30)) and destroys
// them (func_1FEB08 (0x1FEB08)), does the same for 0x6BF9E8 ... 0x6BFA10 and 0x6F86C8 / 0x6F86D0 (all released
// first, then all destroyed), and ends with Destroy_13C210 (0x13C210)(obj, flags). v0 = its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17FBA8, Destruct_17FBA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    static const uint32_t kRefs[8] = {0x6BF9E8u, 0x6BF9F0u, 0x6BF9F8u, 0x6BFA00u,
                                      0x6BFA08u, 0x6BFA10u, 0x6F86C8u, 0x6F86D0u};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), arg(ctx, 1));
    g.st32(obj + 0x3C, 0x697D58u);
    g.st32(obj + 0x34, 0x697D78u);
    g.st32(0x3389F4u, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BFA20u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BFA18u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BFA20u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BFA18u});
    for (const uint32_t ref : kRefs)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, ref});
    for (const uint32_t ref : kRefs)
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, g.ld32(frame.at(0))})), retVoid(ctx));
}
