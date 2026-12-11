// 0x21B1E0 SortListByKey_21A130(list): every node (head at list+0, next +0xC) gets key (+0x10) = -0x21A130(node);
// then the nodes are put back one by one: on an empty list as the head, before the head when its key is smaller,
// else right after the head (the game compares the head's key with itself there, so it never goes further).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x21B1E0, SortListByKey_21A130, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kNext = 0xC, kKey = 0x10;
    const uint32_t list = arg(ctx, 0);
    for (uint32_t n = g.ld32(list); n != 0; n = g.ld32(n + kNext))
    {
        setReg(ctx, 4, n);
        call(rdram, ctx, runtime, 0x21A130u);
        const float k = FPU_NEG_S(ctx->f[0]);
        ctx->f[0] = k;
        g.stf(n + kKey, k);
    }
    uint32_t node = g.ld32(list);
    setReg(ctx, 6, node);
    g.st32(list, 0);
    while (node != 0)
    {
        const uint32_t head = g.ld32(list);
        const uint32_t next = g.ld32(node + kNext);
        setReg(ctx, 2, head);
        if (head == 0)
        {
            g.st32(node + kNext, 0);
            g.st32(list, node);
        }
        else
        {
            const float kn = g.ldf(node + kKey), kh = g.ldf(head + kKey);
            ctx->f[0] = kn;
            ctx->f[1] = kh;
            if (FPU_C_OLT_S(kn, kh))
            {
                g.st32(node + kNext, head);
                g.st32(list, node);
            }
            else
            {
                const uint32_t second = g.ld32(head + kNext);
                setReg(ctx, 2, second);
                g.st32(node + kNext, second);
                g.st32(head + kNext, node);
            }
        }
        node = next;
        setReg(ctx, 6, next);
        setReg(ctx, 4, next);
    }
    retVoid(ctx);
}
