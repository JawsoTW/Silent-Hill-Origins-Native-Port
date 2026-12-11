// 0x1B6260 AddPick_1B6260(mgr): asks 0x1B6AB8(mgr, &kind) for a target (kind starts as 2); none returns 0. Else a
// new 0x30-byte entry (0x2023C0) holds the target and kind (+0x20), is set up by 0x1B6BD0(mgr, entry), and the
// range +0x29C becomes the entry's +0x1C plus 5 / 8 / 15 / 25 by the kinds of 0x1B69A0(mgr, &mode) and the entry
// (no mode: +0x2A0 = 1 instead). +0x268 = kind, the entry is appended to the list at +0x28C (count, head +4,
// tail +8) in a 0xC-byte node (0x202160), and the new count is returned.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B6260, AddPick_1B6260, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    Frame f(ctx, 0x60);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1B6AB8 and 0x1B69A0 see next to the kinds
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x50u), q[0]);
        g.st64(f.at(0x58u), q[1]);
        g.st64(f.at(0x40u), q[2]);
        g.st64(f.at(0x48u), q[3]);
        g.st64(f.at(0x30u), q[4]);
        g.st64(f.at(0x38u), q[5]);
        g.st64(f.at(0x20u), q[6]);
        g.st64(f.at(0x28u), q[7]);
    }
    g.st32(f.at(0), 2);
    const uint32_t target = call(rdram, ctx, runtime, 0x1B6AB8u, {mgr, f.at(0)});
    if (target == 0)
    {
        setReg(ctx, 4, 0x30u);
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x30u, 2});
    g.st32(entry, target);
    g.st32(entry + 0x20u, g.ld32(f.at(0)));
    call(rdram, ctx, runtime, 0x1B6BD0u, {mgr, entry});
    g.st32(f.at(4u), 2);
    if (call(rdram, ctx, runtime, 0x1B69A0u, {mgr, f.at(4u)}) == 0)
    {
        g.st32(mgr + 0x2A0u, 1);
    }
    else
    {
        const uint32_t mode = g.ld32(f.at(4u)), kind = g.ld32(entry + 0x20u);
        float add;
        if (mode == 2)
            add = kind == 2 ? 5.0f : kind < 2 ? 8.0f : 15.0f;
        else if (mode < 2)
            add = kind == 2 ? 25.0f : 15.0f;
        else
            add = 15.0f;
        g.stf(mgr + 0x29Cu, FPU_ADD_S(g.ldf(entry + 0x1Cu), add));
    }
    g.st32(mgr + 0x268u, g.ld32(entry + 0x20u));
    const uint32_t list = mgr + 0x28Cu;
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(node, entry);
    g.st32(node + 4u, 0);
    g.st32(node + 8u, g.ld32(list + 8u));
    if (g.ld32(list + 8u) != 0)
        g.st32(g.ld32(list + 8u) + 4u, node);
    if (g.ld32(list + 4u) == 0)
        g.st32(list + 4u, node);
    g.st32(list + 8u, node);
    g.st32(mgr + 0x28Cu, g.ld32(mgr + 0x28Cu) + 1u);
    setReg(ctx, 3, node);
    ret(ctx, g.ld32(mgr + 0x28Cu));
}
