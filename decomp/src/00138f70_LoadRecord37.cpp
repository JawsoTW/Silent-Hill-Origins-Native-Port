// 0x138F70 LoadRecord37(dst, src): i = CallFindIndex16_101A20 (0x101A20)(src, 0x37); GetRecord64
// (0x101AF0)(src, i, dst); then 0x24BE90(dst, src->+0x40 + 0x10, 2) (dst and src as whole registers); returns what
// that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x138F70, LoadRecord37, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dstWhole = reg64(ctx, 4), srcWhole = reg64(ctx, 5);
    const uint32_t src = arg(ctx, 1);
    setReg64(ctx, 4, srcWhole);
    setReg(ctx, 5, 0x37u);
    const uint64_t i = (call(rdram, ctx, runtime, 0x101A20u), reg64(ctx, 2));
    setReg64(ctx, 4, srcWhole);
    setReg64(ctx, 5, i);
    setReg64(ctx, 6, dstWhole);
    call(rdram, ctx, runtime, 0x101AF0u);
    const uint32_t name = g.ld32(src + 0x40) + 0x10;
    setReg64(ctx, 4, dstWhole);
    setReg(ctx, 5, name);
    setReg(ctx, 6, 2);
    call(rdram, ctx, runtime, 0x24BE90u);
    retVoid(ctx);
}
