// 0x266858 CallPipelineByType(obj): type = the word +0x80 of the object at (obj +0x2C -> +8) plus the offset at
// 0x6B3888, or 0 when there is none. Temporarily moves obj's +4 object's vertex pointer (+0x18) on by type * 16,
// calls the handler for that type from the table at 0x5F56B4 with (obj, that object, type), then puts the pointer
// back. Returns the handler's result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x266858, CallPipelineByType, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t source = g.ld32(g.ld32(g.ld32(obj + 0x2C) + 8) + g.ld32(0x6B3888u));
    const uint32_t type = source != 0 ? g.ld32(source + 0x80) : 0;
    const uint32_t target = g.ld32(obj + 4);
    const uint32_t saved = g.ld32(target + 0x18);
    const uint32_t entry = 0x5F56B0u + (type << 2);
    g.st32(target + 0x18, saved + (type << 4));
    const uint32_t handler = g.ld32(entry + 4);
    setReg(ctx, 3, entry);
    setReg(ctx, 2, handler);
    call(rdram, ctx, runtime, handler, {obj, target, type});
    const uint32_t back = g.ld32(obj + 4);
    g.st32(back + 0x18, saved);
    setReg(ctx, 3, back);
    ctx->pc = reg(ctx, 31);
}
