// 0x17D970 Construct_17D970(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x34 = 0x697570 and
// +0x3C = 0x697550, +0x50 = 0x6899C0, +0x44 +0x48 +0x4C +0x54 +0x58 = 0, then func_1FE690 (0x1FE690)(0x6B46A0,
// 0x697540, 0); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D970, Construct_17D970, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x34, 0x697570u);
    g.st32(obj + 0x3C, 0x697550u);
    g.st32(obj + 0x50, 0x6899C0u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x4C, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x58, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46A0u, 0x697540u, 0});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
