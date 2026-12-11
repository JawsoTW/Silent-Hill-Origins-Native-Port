// 0x1DA6C0 ReadEvents_1DA6C0(obj, src): a reader opened by 0x1FC700(&cursor, src, *0x701A68) walks records {size,
// type, value} until a size of 0, each step by 0x1FC320(&cursor, 1): type 1 passes the record to 0x1FE580(obj+4,
// record) when obj+4 is set; type 4 clears bit 2 of the byte at obj+2 when value is set, otherwise sets it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA6C0, ReadEvents_1DA6C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x60);
    uint64_t q[8];
    std::memcpy(q, &ctx->r[16], 64);
    g.st64(f.at(0x50u), q[0]); // the prologue's saves, which the callees see next to the cursor
    g.st64(f.at(0x58u), q[1]);
    g.st64(f.at(0x40u), q[2]);
    g.st64(f.at(0x48u), q[3]);
    g.st64(f.at(0x30u), q[4]);
    g.st64(f.at(0x38u), q[5]);
    g.st64(f.at(0x20u), q[6]);
    g.st64(f.at(0x28u), q[7]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t cursor = f.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, arg(ctx, 1), g.ld32(0x701A68u)});
    setReg(ctx, 3, g.ld32(cursor));
    setReg(ctx, 2, g.ld32(g.ld32(cursor)));
    if (g.ld32(g.ld32(cursor)) == 0)
    {
        retVoid(ctx);
        return;
    }
    do
    {
        const uint32_t rec = g.ld32(cursor);
        const uint32_t type = g.ld32(rec + 4u);
        setReg(ctx, 5, rec);
        if (type == 1)
        {
            const uint32_t target = g.ld32(obj + 4u);
            if (target != 0)
                call(rdram, ctx, runtime, 0x1FE580u, {target, rec});
        }
        else if (type == 4)
        {
            const uint8_t bits = g.ld8(obj + 2u);
            setReg(ctx, 2, g.ld32(rec + 8u));
            g.st8(obj + 2u, g.ld32(rec + 8u) != 0 ? static_cast<uint8_t>(bits & ~4u) : static_cast<uint8_t>(bits | 4u));
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        setReg(ctx, 2, g.ld32(cursor));
        setReg(ctx, 3, g.ld32(g.ld32(cursor)));
        setReg(ctx, 5, g.ld32(cursor));
    } while (g.ld32(g.ld32(cursor)) != 0);
    retVoid(ctx);
}
