// 0x19F630 PickTransitionByConditions(obj): walks the transition list obj->+0x844[obj->+0x80C] (cells of
// {node, next}); a node passes when each of its obj->+0x34 conditions (0x24 bytes at +0x38: a 0x14-byte name, its
// key at +0x14, two numbers at +0x18 / +0x1C, more at +0x20) holds: the condition's variable is looked up among the
// 64 of obj (0x20 bytes: kind +0, value +4, name +8, key +0x1C; key and name, strncasecmp 0x317358) and tested by
// kind (1, 2: 0x1A0BE0 with the numbers made whole; 3: 0x1A0CB0 with them as floats); the first node that passes is
// taken (SelectEntry98 (0x1A0208)(obj, node->+0x24), obj->+0x818 = node->+0x30, obj->+0x834 = node->+0x2C) and 1
// returned, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19F630, PickTransitionByConditions, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    const Frame frame(ctx, 0xB0);
    const uint32_t result = frame.at(0), cell = frame.at(4), next = frame.at(8);
    g.st32(result, 0);
    g.st32(cell, g.ld32(g.ld32(obj + 0x80C) * 4 + g.ld32(obj + 0x844)));
    uint32_t node = g.ld32(cell) != 0 ? g.ld32(g.ld32(cell)) : 0;
    while (node != 0)
    {
        uint64_t pass = 1;
        if (static_cast<int32_t>(g.ld32(node + 0x34)) > 0)
        {
            for (int32_t i = 0;;)
            {
                const uint32_t cond = g.ld32(node + 0x38) + static_cast<uint32_t>(i) * 0x24;
                pass = 0;
                g.st32(next, static_cast<uint32_t>(++i));
                const uint32_t key = g.ld32(cond + 0x14);
                uint32_t var = 0;
                for (uint32_t k = 0; k < 64; ++k)
                {
                    const uint32_t entry = obj + k * 0x20;
                    if (g.ld32(entry + 0x1C) != key)
                        continue;
                    call(rdram, ctx, runtime, 0x317358u, {entry + 8, cond, 0x14});
                    if (reg64(ctx, 2) == 0)
                    {
                        var = entry;
                        break;
                    }
                }
                if (var != 0)
                {
                    const int32_t kind = static_cast<int32_t>(g.ld32(var));
                    if (kind > 0 && kind < 3)
                    {
                        setReg64(ctx, 4, objWhole);
                        setReg(ctx, 5, static_cast<uint32_t>(cvtWS(g.ldf(cond + 0x18))));
                        setReg(ctx, 6, static_cast<uint32_t>(cvtWS(g.ldf(cond + 0x1C))));
                        setReg(ctx, 7, g.ld32(var + 4));
                        setReg(ctx, 8, cond + 0x20);
                        call(rdram, ctx, runtime, 0x1A0BE0u);
                        pass = reg64(ctx, 2);
                    }
                    else if (kind == 3)
                    {
                        ctx->f[14] = g.ldf(var + 4);
                        ctx->f[12] = g.ldf(cond + 0x18);
                        ctx->f[13] = g.ldf(cond + 0x1C);
                        setReg64(ctx, 4, objWhole);
                        setReg(ctx, 5, cond + 0x20);
                        call(rdram, ctx, runtime, 0x1A0CB0u);
                        pass = reg64(ctx, 2);
                    }
                }
                i = static_cast<int32_t>(g.ld32(next));
                if (!(i < static_cast<int32_t>(g.ld32(node + 0x34))) || pass != 1)
                    break;
            }
        }
        if (pass != 0)
        {
            g.st32(result, 1);
            g.st32(cell, 0);
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, g.ld32(node + 0x24));
            call(rdram, ctx, runtime, 0x1A0208u);
            ctx->f[0] = g.ldf(node + 0x30);
            g.stf(obj + 0x818, ctx->f[0]);
            g.st32(obj + 0x834, g.ld32(node + 0x2C));
        }
        else
            g.st32(cell, g.ld32(g.ld32(cell) + 4));
        if (g.ld32(cell) == 0)
            break;
        node = g.ld32(g.ld32(cell));
    }
    ret(ctx, g.ld32(result));
}
