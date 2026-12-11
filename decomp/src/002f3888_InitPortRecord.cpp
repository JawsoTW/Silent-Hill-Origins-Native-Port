// 0x2F3888 InitPortRecord (port): checks the port (0x2F7DE8; 0 gives 0x81010013), reads its info into a stack buffer (0x2F6518; 0 gives
// 0x8101006F), resets its 0x898-byte record at 0x71B748 (+0x800, +0x804 = -1; +0x88C, +0x890, +0x894 = 0; the 2-byte text
// at 0x6B0158 to +0x808), then sets up info+8 / info+4 slots with 0x2F7CB8(port, i) (0 gives 0x8101006F); returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F3888, InitPortRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), port = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2F7DE8u, {port});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6518u, {port, sp});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    const uint32_t slotSize = g.ld32(sp + 4), total = g.ld32(sp + 8);
    const uint32_t rec = 0x71B748u + port * 0x898;
    const uint32_t slots = divLo(ctx, total, slotSize);
    g.st32(rec + 0x894, 0);
    g.st32(rec + 0x800, 0xFFFFFFFFu);
    g.st32(rec + 0x804, 0xFFFFFFFFu);
    g.st32(rec + 0x890, 0);
    g.st32(rec + 0x88C, 0);
    const uint8_t c0 = g.ld8(0x6B0158u), c1 = g.ld8(0x6B0159u);
    g.st8(rec + 0x808, c0);
    g.st8(rec + 0x809, c1);
    if (slotSize == 0)
        divZeroBreak(rdram, ctx, runtime);
    for (int32_t i = 0; i < static_cast<int32_t>(slots); i++)
    {
        jal(rdram, ctx, runtime, 0x2F7CB8u, {port, static_cast<uint32_t>(i)});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
    }
    ret(ctx, 0);
}
