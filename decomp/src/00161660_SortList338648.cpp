// 0x161660 SortList338648(): when the word at 0x33864C is set, re-sorts the list at 0x338648 (next at +0xB4) by the
// float +0x44, smallest first (insertion sort, equal ones after the ones already in), then clears 0x33864C. Returns 0
// when it was clear, else what the last step left in v0 (0x340000 for an empty list).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x161660, SortList338648, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x33864Cu) == 0)
        return ret(ctx, 0);
    uint32_t next = g.ld32(0x338648u);
    g.st32(0x338648u, 0);
    if (next == 0)
    {
        g.st32(0x33864Cu, 0);
        return ret(ctx, 0x340000u);
    }
    uint32_t v0 = 0;
    for (uint32_t cur = next;; cur = next)
    {
        const uint32_t head = g.ld32(0x338648u);
        next = g.ld32(cur + 0xB4);
        if (head == 0)
        {
            g.st32(cur + 0xB4, 0);
            g.st32(0x338648u, cur);
            v0 = 0;
        }
        else
        {
            ctx->f[0] = g.ldf(head + 0x44);
            ctx->f[1] = g.ldf(cur + 0x44);
            if (setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
            {
                g.st32(cur + 0xB4, head);
                g.st32(0x338648u, cur);
                v0 = head;
            }
            else
                for (uint32_t at = head;;)
                {
                    const uint32_t after = g.ld32(at + 0xB4);
                    if (after == 0)
                    {
                        g.st32(cur + 0xB4, 0);
                        g.st32(at + 0xB4, cur);
                        v0 = 0;
                        break;
                    }
                    ctx->f[0] = g.ldf(after + 0x44);
                    if (setCC(ctx, FPU_C_LT_S(ctx->f[0], ctx->f[1])))
                    {
                        at = after;
                        continue;
                    }
                    v0 = g.ld32(at + 0xB4);
                    g.st32(cur + 0xB4, v0);
                    g.st32(at + 0xB4, cur);
                    break;
                }
        }
        if (next == 0)
            break;
    }
    g.st32(0x33864Cu, 0);
    ret(ctx, v0);
}
