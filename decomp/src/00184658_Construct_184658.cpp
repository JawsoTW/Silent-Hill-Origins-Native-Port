// 0x184658 Construct_184658(obj): base constructor func_11F768 (0x11F768)(obj), +0x14C0 .. +0x14CC = 0, vtables
// +0x3C = 0x698290, +0x48 = 0x698170, +0x84 = 0x698130, +0x314 = 0x698118, +0x34 = 0x6982B0, +0x14D0 = 1, joins the
// per-frame list: func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x184658, Construct_184658, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x11F768u);
    for (uint32_t off = 0x14C0; off <= 0x14CC; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x698290u);
    g.st32(obj + 0x48, 0x698170u);
    g.st32(obj + 0x84, 0x698130u);
    g.st32(obj + 0x314, 0x698118u);
    g.st32(obj + 0x34, 0x6982B0u);
    g.st32(obj + 0x14D0, 1);
    setReg(ctx, 8, 0x698130u);
    setReg(ctx, 9, 0x698118u);
    setReg(ctx, 10, 0x6982B0u);
    setReg(ctx, 11, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
