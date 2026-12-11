// 0x189BB0 Construct_189BB0(obj): base constructor func_1890B8 (0x1890B8)(obj), vtables +0x7C = 0x698D18,
// +0x74 = 0x698D38, +0x30 = 0x698D80, the refs +0xC4 and +0xD0 cleared (ClearRef (0x1FEF98)), +0xDC = -1,
// +0xD8 = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189BB0, Construct_189BB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x1890B8u);
    g.st32(obj + 0x7C, 0x698D18u);
    g.st32(obj + 0x74, 0x698D38u);
    g.st32(obj + 0x30, 0x698D80u);
    for (uint32_t i = 0; i < 2; ++i)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC4 + i * 0xC});
    g.st32(obj + 0xDC, 0xFFFFFFFFu);
    g.st32(obj + 0xD8, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
