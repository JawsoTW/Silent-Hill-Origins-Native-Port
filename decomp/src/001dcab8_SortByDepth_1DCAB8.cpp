// 0x1DCAB8 SortByDepth_1DCAB8(): takes the pending list *0x33E668 (each node's link block at node + *0x33E664:
// +0x20 next) and sorts it by depth (the node's +0x2C/+0x30/+0x34 dotted with the camera vector +0x30 of
// *(*0x730FC8 + 4), kept at link +0x28) into a tree (+0x20 nearer, +0x24 farther); then rebuilds *0x33E668 from
// the tree, the nearer side of each node through 0x1DD4A8(left), so that the farthest node ends up first.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1DCAB8, SortByDepth_1DCAB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kList = 0x33E668u, kLink = 0x33E664u;
    uint32_t node = g.ld32(kList);
    if (node == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const uint32_t cam = g.ld32(g.ld32(0x730FC8u) + 4u) + 0x30u;
    uint32_t root = 0;
    do
    {
        const float depth = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(cam), g.ldf(node + 0x2Cu)), FPU_MUL_S(g.ldf(cam + 4u), g.ldf(node + 0x30u))),
                                      FPU_MUL_S(g.ldf(cam + 8u), g.ldf(node + 0x34u)));
        ctx->f[0] = g.ldf(node + 0x34u);
        const uint32_t next = g.ld32(node + g.ld32(kLink) + 0x20u);
        g.stf(node + g.ld32(kLink) + 0x28u, depth);
        g.st32(node + g.ld32(kLink) + 0x20u, 0);
        g.st32(node + g.ld32(kLink) + 0x24u, 0);
        if (root == 0)
        {
            root = node;
        }
        else
        {
            const uint32_t off = g.ld32(kLink);
            setReg(ctx, 6, off);
            uint32_t parent = root;
            bool nearer;
            for (;;)
            {
                ctx->f[0] = g.ldf(parent + off + 0x28u);
                nearer = FPU_C_OLT_S(depth, ctx->f[0]);
                const uint32_t child = g.ld32(parent + off + (nearer ? 0x20u : 0x24u));
                if (child == 0)
                    break;
                parent = child;
            }
            setReg(ctx, 5, parent);
            g.st32(parent + g.ld32(kLink) + (nearer ? 0x20u : 0x24u), node);
        }
        node = next;
    } while (node != 0);
    setReg(ctx, 7, 0x340000u);
    setReg(ctx, 8, cam);
    setReg(ctx, 9, root);
    setReg(ctx, 10, 0);
    setReg(ctx, 11, 0x340000u);
    g.st32(kList, 0);
    uint32_t cur = root;
    do
    {
        const uint32_t nearer = g.ld32(cur + g.ld32(kLink) + 0x20u);
        const uint32_t farther = g.ld32(cur + g.ld32(kLink) + 0x24u);
        if (nearer != 0)
            call(rdram, ctx, runtime, 0x1DD4A8u, {nearer});
        g.st32(cur + g.ld32(kLink) + 0x20u, g.ld32(kList));
        g.st32(kList, cur);
        cur = farther;
    } while (cur != 0);
    ret(ctx, g.ld32(kLink));
}
