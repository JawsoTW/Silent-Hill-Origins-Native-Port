// 0x24F9A0 ClearSlotTable(table): marks table+4's +0x10 with 1, then clears each of its count (halfword +2) slots of
// 0x1C bytes from +0x14: a slot in use (+0x14) whose data (+4) is set and not borrowed (flags halfword +0 bit 2) is
// released with 0x249518(gp-0x7AE4 value, data) first; a used slot then has +0, +4, +0xC, +0x10 and +0x14 zeroed.
// Finally the table's halfword +0 is zeroed. The loop is a do-while, as in the game: a count of 0 counts down from
// 0 and runs it 2^32 times.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F9A0, ClearSlotTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t table = arg(ctx, 0);
    g.st32(g.ld32(table + 4u) + 0x10u, 1);
    uint32_t left = g.ld16(table + 2u);
    uint32_t slot = table + 0x14u;
    do
    {
        setReg(ctx, 2, g.ld32(slot + 0x14u)); // v0 left as the game leaves it: the last test made, or the call's
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t data = g.ld32(slot + 4u);
            setReg(ctx, 5, data);
            if (data != 0)
                setReg(ctx, 2, g.ld16(slot) & 2u);
            if (data != 0 && reg64(ctx, 2) == 0)
                call(rdram, ctx, runtime, 0x249518u, {g.ld32(reg(ctx, 28) - 0x7AE4u), data});
            g.st32(slot + 0u, 0);
            g.st32(slot + 4u, 0);
            g.st32(slot + 0xCu, 0);
            g.st32(slot + 0x10u, 0);
            g.st32(slot + 0x14u, 0);
        }
        --left;
        slot += 0x1Cu;
    } while (left != 0);
    g.st16(table, 0);
    ctx->pc = reg(ctx, 31);
}
