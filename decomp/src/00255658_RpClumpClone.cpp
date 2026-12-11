// 0x255658 RpClumpClone(clump) (RenderWare): makes a new clump (0x255728), gives it a copy of the clump's frame
// hierarchy (+4, 0x2260A8), clones every atomic onto it (0x255168 RpClumpForAllAtomics with the callback 0x254520
// and a record {clump, new clump, ok = 1} on the stack), brings the copied frames up to date (0x2260F0 on the old
// clump's frame), and if all went well copies the callback (+0x28) and the plugin data (0x24E658 on the clump
// registry 0x5C11F8) and returns the new clump. On a failure the new clump is destroyed (0x2557E0) and NULL returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255658, RpClumpClone, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kClumpRegistry = 0x5C11F8u;
    const uint32_t record = stackFrame.at(0), oldClump = record, newClump = record + 4u, ok = record + 8u;
    g.st32(oldClump, arg(ctx, 0));
    call(rdram, ctx, runtime, 0x255728u);
    g.st32(newClump, reg(ctx, 2));
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2260A8u, {g.ld32(g.ld32(oldClump) + 4u)});
    g.st32(g.ld32(newClump) + 4u, reg(ctx, 2));
    if (g.ld32(g.ld32(newClump) + 4u) == 0)
    {
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(newClump)});
        return ret(ctx, 0);
    }
    g.st32(ok, 1);
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(oldClump), 0x254520u, record});
    call(rdram, ctx, runtime, 0x2260F0u, {g.ld32(g.ld32(oldClump) + 4u)});
    if (g.ld32(ok) == 0)
    {
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(newClump)});
        return ret(ctx, 0);
    }
    const uint32_t clump = g.ld32(oldClump);
    g.st32(g.ld32(newClump) + 0x28u, g.ld32(clump + 0x28u));
    call(rdram, ctx, runtime, 0x24E658u, {kClumpRegistry, g.ld32(newClump), g.ld32(oldClump)});
    return ret(ctx, g.ld32(newClump));
}
