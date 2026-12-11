// 0x165588 CopyClumpData_165588(obj, item): for an item whose name (+0x14) is not "rwID_RWS" (0x693DD0, through the
// string compare in RwEngineInstance 0x7310B0) clears item->+0x18->+8 and, when item->+0x10 is set, stores there a
// fresh copy (Alloc 0x2023C0 with 2) of the 0x668-byte block from MakeBlock_163890 (0x163890)(obj, item), copied 32
// bytes at a time as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165588, CopyClumpData_165588, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    setReg(ctx, 3, 0x730000u);
    call(rdram, ctx, runtime, g.ld32(0x7310B0u), {g.ld32(item + 0x14), 0x693DD0u});
    if (reg64(ctx, 2) != 0)
        return retVoid(ctx);
    const uint32_t target = g.ld32(item + 0x18);
    g.st32(target + 8, 0);
    setReg(ctx, 5, item);
    if (g.ld32(item + 0x10) == 0)
        return retVoid(ctx);
    const uint32_t from = call(rdram, ctx, runtime, 0x163890u, {obj, item});
    const uint32_t copy = call(rdram, ctx, runtime, 0x2023C0u, {0x668, 2});
    setReg(ctx, 4, copy);
    uint32_t s = from, d = copy;
    for (; s != from + 0x660; s += 0x20, d += 0x20)
    {
        const uint64_t a = g.ldu64(s), b = g.ldu64(s + 8), c = g.ldu64(s + 0x10), e = g.ldu64(s + 0x18);
        g.stu64(d, a);
        g.stu64(d + 8, b);
        g.stu64(d + 0x10, c);
        g.stu64(d + 0x18, e);
        setReg64(ctx, 5, a);
        setReg64(ctx, 6, b);
        setReg64(ctx, 7, c);
        setReg64(ctx, 8, e);
    }
    const uint64_t last = g.ldu64(s);
    g.stu64(d, last);
    setReg(ctx, 3, d);
    g.st32(target + 8, copy);
    setReg64(ctx, 2, last);
    retVoid(ctx);
}
