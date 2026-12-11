// 0x1074A0 SetTime_1074A0(level, t): moves the animated level to time t (+0x28 = t) as its mode +0x14 says.
// With a clump +0x20 the time goes everywhere: the camera animation +0x1C (StepTowards_276498 (0x276498) on its
// +0x20,
// func_250BC8 (0x250BC8)), the player's light (func_1DEDE0 (0x1DEDE0)(clump +4, func_1D8030 (0x1D8030) +0xC +4)), the
// materials and the morphs unless +4 / +0 hold them (Call255168Float_1DB8F0 (0x1DB920), Call255168Float_1DB9E8
// (0x1DBA18)) and the tree +0x30 (SetBlendTime_1ED958 (0x1ED958)). Mode 0 and 1 then mark it shown (+0x18 = 1; mode 1
// clears the tree, ClearAllTreesFull_1ED628 (0x1ED628)); 2 and 3 mark it hidden (+0x18 = 0, ClearAllTrees_1ED5C0
// (0x1ED5C0); 3 also func_1DE5A0 (0x1DE5A0)(clump)). Last, method 0x28 of the vtable +0x38 runs (its answer
// returned).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1074A0, SetTime_1074A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t level = arg(ctx, 0);
    const float t = ctx->f[12];
    const Frame frame(ctx, 0x30);
    const uint32_t mode = g.ld32(level + 0x14);
    auto apply = [&]() {
        const uint32_t anim = g.ld32(level + 0x1C);
        if (anim != 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x276498u, {g.ld32(anim + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(level + 0x1C)});
        }
        const uint32_t player = call(rdram, ctx, runtime, 0x1D8030u);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(level + 0x20) + 4), g.ld32(g.ld32(player + 0xC) + 4)});
        if (g.ld32(level + 4) == 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1DB920u, {g.ld32(level + 0x20)});
        }
        if (g.ld32(level + 0) == 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1DBA18u, {g.ld32(level + 0x20)});
        }
    };
    auto blend = [&]() {
        const uint32_t tree = g.ld32(level + 0x30);
        setReg(ctx, 4, tree);
        if (tree == 0)
            return false;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x1ED958u, {tree});
        return true;
    };
    auto clearTree = [&](uint32_t fn) {
        const uint32_t tree = g.ld32(level + 0x30);
        setReg(ctx, 4, tree);
        if (tree != 0)
            call(rdram, ctx, runtime, fn, {tree});
    };
    if (mode <= 3)
    {
        const bool clump = g.ld32(level + 0x20) != 0;
        g.stf(level + 0x28, t);
        switch (mode)
        {
        case 0:
            if (clump)
            {
                apply();
                blend();
            }
            g.st32(level + 0x18, 1);
            break;
        case 1:
            if (clump)
            {
                apply();
                blend();
                if (g.ld32(level + 0x20) != 0)
                    clearTree(0x1ED628u);
            }
            g.st32(level + 0x18, 1);
            break;
        case 2:
            if (clump)
            {
                apply();
                if (!blend())
                {
                    g.st32(level + 0x18, 0);
                    break;
                }
            }
            clearTree(0x1ED5C0u);
            g.st32(level + 0x18, 0);
            break;
        default:
            if (clump)
            {
                apply();
                blend();
            }
            clearTree(0x1ED5C0u);
            {
                const uint32_t c = g.ld32(level + 0x20);
                setReg(ctx, 4, c);
                if (c != 0)
                    call(rdram, ctx, runtime, 0x1DE5A0u, {c});
            }
            g.st32(level + 0x18, 0);
            break;
        }
    }
    const uint32_t vtable = g.ld32(level + 0x38);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x28));
    const uint32_t method = g.ld32(vtable + 0x2C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {level + delta});
    ret(ctx, reg(ctx, 2));
}
