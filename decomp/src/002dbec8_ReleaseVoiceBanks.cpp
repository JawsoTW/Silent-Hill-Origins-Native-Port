// 0x2DBEC8 ReleaseVoiceBanks (v): unless flag 2 of +0x1C is set (returns 2): each of the two bank blocks +0xC and +0x10 (when set) goes back on
// the pool whose id in the 5-entry table at 0x6840E8 ({pool, id}) matches 0x2DC348(v->+0x14) (0x2E07A8(pool, block))
#include "decomp_d.h"

PS2X_DECOMP(0x2DBEC8, ReleaseVoiceBanks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const uint32_t flag = g.ld32(v + 0x1C) & 2;
    if (flag != 0)
    {
        ret(ctx, flag);
        return;
    }
    uint64_t result = 0;
    for (uint32_t field = 0xC; field <= 0x10; field += 4)
    {
        const uint32_t block = g.ld32(v + field);
        if (block == 0)
            continue; // v0 keeps the last result (0 at the start: the flag test)
        jal(rdram, ctx, runtime, 0x2DC348u, {g.ld32(v + 0x14)});
        const uint64_t id = reg64(ctx, 2);
        result = 0; // the loop test left in v0 when no entry matches
        for (uint32_t i = 0; i < 5; ++i)
        {
            const uint32_t entry = 0x6840E8u + i * 8;
            if (sext(g.ld32(entry + 4)) == id)
            {
                setReg(ctx, 3, i + 1);
                jal(rdram, ctx, runtime, 0x2E07A8u, {g.ld32(entry), block});
                result = reg64(ctx, 2);
                break;
            }
        }
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
