// 0x1DCC80 PushFreeSlot33E668(obj): pushes obj on the free list whose head is the word at 0x33E668: the link word at
// obj + (offset at 0x33E664) + 0x20 = the old head, head = obj. Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCC80, PushFreeSlot33E668, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x33E664u);
    const uint32_t head = g.ld32(0x33E668u);
    g.st32(obj + offset + 0x20u, head);
    g.st32(0x33E668u, obj);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
