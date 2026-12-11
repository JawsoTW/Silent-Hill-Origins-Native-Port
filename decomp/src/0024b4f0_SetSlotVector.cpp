// 0x24B4F0 SetSlotVector(obj): copies 12 bytes from p to the slot (block 0x730FC8, offset at 0x6B3F60) +0xC; returns
// 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24B4F0, SetSlotVector, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = 0x730FD4u + g.ld32(0x6B3F60u);
    const uint64_t t2 = g.ldu64(obj);
    const uint32_t t3 = g.ld32(obj + 8);
    g.stu64(t1, t2);
    g.st32(t1 + 8, t3);
    ret(ctx, 1);
}
