// 0x3273A8 RestoreKernelHandlers (): unless timer 3 is counting (T3_MODE 0x10001810 bit 8): handler 0x327340(+0, +4) from the
// table at 0x688550, copies 0x740 bytes from 0x687DE8 to 0x80076000 and 0x28 from 0x688528 to 0x82000 (0x327350),
// 0x3215A0(0) and (2), then 0x327340(+8, +0xC) and, for the six entries from +0x10, 0x327340(entry,
// 0x327398(entry))
#include "decomp_d.h"

PS2X_DECOMP(0x3273A8, RestoreKernelHandlers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mode = g.ld32(0x10001810u);
    const Frame frame(ctx, 0x40);
    if ((mode & 0x100u) != 0)
    {
        setReg(ctx, 3, mode & 0x100u);
        setReg(ctx, 2, 0x10001810u);
        retVoid(ctx);
        return;
    }
    const uint32_t table = 0x688550u;
    jal(rdram, ctx, runtime, 0x327340u, {g.ld32(table), g.ld32(table + 4)});
    jal(rdram, ctx, runtime, 0x327350u, {0x80076000u, 0x687DE8u, 0x740});
    jal(rdram, ctx, runtime, 0x327350u, {0x82000u, 0x688528u, 0x28});
    jal(rdram, ctx, runtime, 0x3215A0u, {0});
    jal(rdram, ctx, runtime, 0x3215A0u, {2});
    jal(rdram, ctx, runtime, 0x327340u, {g.ld32(table + 8), g.ld32(table + 0xC)});
    for (uint32_t entry = table + 0x10; entry < table + 0x40; entry += 8)
    {
        jal(rdram, ctx, runtime, 0x327398u, {g.ld32(entry)});
        setReg64(ctx, 5, reg64(ctx, 2));
        jal(rdram, ctx, runtime, 0x327340u, {g.ld32(entry)});
    }
    ret(ctx, 0);
}
