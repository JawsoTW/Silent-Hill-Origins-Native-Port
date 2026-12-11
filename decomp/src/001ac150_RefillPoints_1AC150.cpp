// 0x1AC150 RefillPoints_1AC150(self): the point list at self +0x60 (16-byte slots, count at self +0x1060) is first
// overwritten slot by slot with the 12 bytes that happen to be at the bottom of its stack frame (the game copies
// an uninitialised local), and emptied; then every node of the list at [self +4] +0xC (next at +4) adds its
// point (node +0x10, 12 bytes) as a new slot.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AC150, RefillPoints_1AC150, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const uint32_t points = self + 0x60u;
    const uint32_t countAt = self + 0x1060u;
    const Frame frame(ctx, 0x10);
    const uint32_t local = frame.at(0u);
    setReg(ctx, 6, points);
    setReg(ctx, 2, g.ld32(countAt));
    uint32_t i = 0;
    if (g.ld32(countAt) != 0u)
    {
        do
        {
            const uint64_t xy = g.ldu64(local);
            const uint32_t z = g.ld32(local + 8u);
            setReg(ctx, 7, z);
            g.stu64(points + 16u * i, xy);
            ++i;
            g.st32(points + 16u * i - 8u, z);
        } while (i < g.ld32(countAt));
        setReg(ctx, 2, 0u);
    }
    setReg(ctx, 5, i);
    g.st32(countAt, 0u);
    setReg(ctx, 2, g.ld32(self + 4u));
    uint32_t node = g.ld32(g.ld32(self + 4u) + 0xCu);
    setReg(ctx, 5, node);
    if (node == 0u)
        return retVoid(ctx);
    setReg(ctx, 6, points);
    do
    {
        const uint32_t count = g.ld32(countAt);
        g.stu64(local, g.ldu64(node + 0x10u));
        g.st32(local + 8u, g.ld32(node + 0x18u));
        const uint32_t slot = (count << 4) + points;
        setReg(ctx, 3, slot);
        g.st32(countAt, count + 1u);
        const uint64_t xy = g.ldu64(local);
        const uint32_t z = g.ld32(local + 8u);
        setReg64(ctx, 2, xy);
        setReg(ctx, 7, z);
        g.stu64(slot, xy);
        g.st32(slot + 8u, z);
        node = g.ld32(node + 4u);
        setReg(ctx, 5, node);
    } while (node != 0u);
    retVoid(ctx);
}
