// 0x3025F8 ReadSequenceHeaders (dec): with the game's table of 11 extension handlers (copied from 0x6B0AD8): starts (0x302968), syncs (0x300570(dec,
// 0x18) until it gives 1 or dec+0x878 is set, stepping with 0x302800(dec, 8)), then while the next start code
// (0x300570(dec, 0x20)) is 0x1B5 (an extension: 0x302960, its 4-bit id from 0x300488(dec, 4) picks the handler, 0 above 10)
// or 0x1B2 (user data: 0x302960) handles it, restarts and syncs again
#include "decomp_d.h"

PS2X_DECOMP(0x3025F8, ReadSequenceHeaders, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0), table = 0x6B0AD8u;
    for (uint32_t o = 0; o < 0x28; o += 8)
        g.stu64(sp + o, g.ldu64(table + o));
    g.st32(sp + 0x28, g.ld32(table + 0x28));
    setReg64(ctx, 5, g.ldu64(table + 0x20)); // a1-a3 as the copy leaves them
    setReg(ctx, 6, g.ld32(table + 0x28));
    setReg(ctx, 7, table);
    auto sync = [&] {
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x300570u, {dec, 0x18});
            if (reg64(ctx, 2) == 1 || g.ld32(dec + 0x878) != 0)
                return;
            jal(rdram, ctx, runtime, 0x302800u, {dec, 8});
        }
    };
    jal(rdram, ctx, runtime, 0x302968u, {dec});
    sync();
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x300570u, {dec, 0x20});
        const uint64_t code = reg64(ctx, 2);
        if (code == 0x1B5)
        {
            jal(rdram, ctx, runtime, 0x302960u, {dec});
            jal(rdram, ctx, runtime, 0x300488u, {dec, 4});
            uint32_t id = reg(ctx, 2);
            if (reg64(ctx, 2) > 10)
                id = 0;
            jal(rdram, ctx, runtime, g.ld32(sp + id * 4), {dec});
        }
        else if (code == 0x1B2)
            jal(rdram, ctx, runtime, 0x302960u, {dec});
        else
            break;
        jal(rdram, ctx, runtime, 0x302968u, {dec});
        sync();
    }
    retVoid(ctx);
}
