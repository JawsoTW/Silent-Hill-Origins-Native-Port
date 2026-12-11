// 0x151C28 CheckState_151C28(obj): clears obj's done flag (+0x10) and asks the checker for the kind of its state (the
// entry 0x338500 + 12 * obj->+8 {kind, arg +4}): 0 RefreshTable338558 (0x151E28)(obj), 1 ClearFieldC_Ret1 (0x151F70)
// (obj), 2 CallWithSecond_152220 (0x152220)(obj, arg), 3 RestartState13_1521C0 (0x1521C0)(obj); the flag becomes 1
// when the checker returns 0, and is returned. Kind 4 calls Init1FECD8_701A80 (0x1FF308)(obj) instead; unknown kinds
// return 0x690000 (what the game leaves in v0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151C28, CheckState_151C28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x20);
    g.st32(obj + 0x10, 0);
    const uint32_t kind = g.ld32(0x338500u + g.ld32(obj + 8) * 12);
    setReg(ctx, 6, 0x340000u); // the game keeps this address in a2 for all the calls
    if (kind >= 5)
        return ret(ctx, 0x690000u);
    setReg64(ctx, 4, objWhole);
    switch (kind)
    {
    case 0: call(rdram, ctx, runtime, 0x151E28u); break;
    case 1: call(rdram, ctx, runtime, 0x151F70u); break;
    case 3: call(rdram, ctx, runtime, 0x1521C0u); break;
    case 2:
        setReg(ctx, 5, g.ld32(0x338500u + g.ld32(obj + 8) * 12 + 4));
        call(rdram, ctx, runtime, 0x152220u);
        break;
    default:
        call(rdram, ctx, runtime, 0x1FF308u);
        return retVoid(ctx);
    }
    const uint32_t done = reg64(ctx, 2) == 0 ? 1u : 0u;
    g.st32(obj + 0x10, done);
    ret(ctx, done);
}
