// 0x21B478 CopySlotAndAttach(dst, src, offset): e = word src+offset is copied to dst+offset; when e is not 0,
// 0x21B788(e, src+offset, dst+offset). Returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B478, CopySlotAndAttach, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t dst = arg(ctx, 0);
    const uint32_t from = arg(ctx, 1) + arg(ctx, 2), to = dst + arg(ctx, 2);
    const uint32_t entry = ld32(rdram, from);
    st32(rdram, to, entry);
    setReg(ctx, 4, entry);
    setReg(ctx, 5, from);
    setReg(ctx, 6, to);
    if (entry != 0)
        call(rdram, ctx, runtime, 0x21B788u);
    ret(ctx, dst);
}
