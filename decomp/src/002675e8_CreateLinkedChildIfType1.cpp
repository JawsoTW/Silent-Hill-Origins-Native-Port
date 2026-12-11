// 0x2675E8 CreateLinkedChildIfType1(obj): if obj->type (+0xC) is 1, child = 0x267A68(obj->word_0), obj->child (+0x10)
// = child and child->word_30 = obj->word_8, returning child; otherwise returns the type.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2675E8, CreateLinkedChildIfType1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t type = g.ld32(obj + 0xCu);
    setReg(ctx, 3, 1);
    if (type != 1)
        return ret(ctx, type);
    const uint32_t child = call(rdram, ctx, runtime, 0x267A68u, {g.ld32(obj)});
    const uint32_t word8 = g.ld32(obj + 8u);
    g.st32(obj + 0x10u, child);
    g.st32(child + 0x30u, word8);
    ctx->pc = reg(ctx, 31);
}
