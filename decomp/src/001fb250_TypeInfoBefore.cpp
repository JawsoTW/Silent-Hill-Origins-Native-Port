// 0x1FB250 TypeInfoBefore(a, b): type_info::before(): 1 when strcmp(a->name, b->name) (0x31287C) is negative.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB250, TypeInfoBefore, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t diff = call(rdram, ctx, runtime, 0x31287Cu, {ld32(rdram, a), ld32(rdram, b)});
    ret(ctx, diff >> 31);
}
