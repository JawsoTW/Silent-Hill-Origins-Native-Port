// 0x304878 PrepareGeometryBlock (blk): once (blk->+0 set afterwards): makes room for the current scene's count (0x730FC8 + *0x6B4190, +0x38) of 0xB4-byte
// records: grows existing data (ResizeGeometryBlock, then 0x303698(blk, blk)) or allocates it (alloc hook 0x7310D0, flags
// 0x1030409; error 0x80000013 when that fails); then for each entry (+4 of them, 0x28 bytes from +8) runs its type's set-up
// (type = entry+0, hook type+0x14 on the entry), drops the type's use count (+0x3C) and runs its release hook (type+0xC)
// when that reaches 0, and clears entry+0xC; returns blk, or 0 on failure
#include "decomp_d.h"

PS2X_DECOMP(0x304878, PrepareGeometryBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), blk = arg(ctx, 0);
    const uint64_t blk64 = reg64(ctx, 4);
    if (g.ld32(blk) != 0)
    {
        setReg64(ctx, 2, blk64);
        retVoid(ctx);
        return;
    }
    const uint32_t scene = 0x730FC8u + g.ld32(0x6B4190u);
    const uint32_t size = g.ld32(scene + 0x38) * 0xB4;
    setReg(ctx, 6, 0x730FC8u); // a2 still holds the scene table base in the game
    if (g.ld32(blk + 8) != 0)
    {
        if (g.ld32(blk + 0x24) < size)
        {
            jal(rdram, ctx, runtime, 0x303520u, {blk, size});
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
        }
        jal(rdram, ctx, runtime, 0x303698u, {blk, blk});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    else
    {
        jal(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x108), {size, 0x1030409u});
        const uint32_t data = reg(ctx, 2);
        g.st32(blk + 0x20, data);
        if (reg64(ctx, 2) == 0)
        {
            g.st32(sp, 1);
            g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
            jal(rdram, ctx, runtime, 0x24A068u, {sp});
            ret(ctx, 0);
            return;
        }
        g.st32(blk + 0x24, size);
        g.st32(blk + 8, data);
    }
    const uint32_t entries = g.ld32(blk + 8);
    g.st32(blk, 1);
    if (entries != 0 && g.ld32(blk + 4) != 0)
    {
        for (uint32_t i = 0, off = 0; i < g.ld32(blk + 4); i++, off += 0x28)
        {
            const uint32_t entry = g.ld32(blk + 8) + off;
            const uint32_t hooks = g.ld32(entry) + 4;
            const uint32_t setup = g.ld32(hooks + 0x10);
            if (setup != 0)
            {
                setReg(ctx, 4, entry); // (only a0 is set; the game passes the other registers on as they are)
                jal(rdram, ctx, runtime, setup);
            }
            const uint32_t type = g.ld32(g.ld32(blk + 8) + off);
            const uint32_t uses = g.ld32(type + 0x3C) - 1;
            g.st32(type + 0x3C, uses);
            if (uses == 0)
            {
                const uint32_t release = g.ld32(hooks + 8);
                if (release != 0)
                {
                    setReg(ctx, 4, g.ld32(g.ld32(blk + 8) + off));
                    jal(rdram, ctx, runtime, release);
                }
            }
            g.st32(g.ld32(blk + 8) + off + 0xC, 0);
        }
    }
    setReg64(ctx, 2, blk64);
    retVoid(ctx);
}
