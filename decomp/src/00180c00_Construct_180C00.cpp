// 0x180C00 Construct_180C00(obj): +0 = 1, +4 = 0x697E58 (vtable), +0xC = +0x10 = +0x14 = +0x24 = 0;
// func_1FE690 (0x1FE690)(0x6BFA68, 0x697DF0, 0); joins the lists 0x6F88A8 (func_1FF260 (0x1FF260)(obj, list, 0,
// 0x8000)) and 0x6F8910 (with 0x697DF8 and 0x100); +0x18 = 0x8000, +0x20 = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180C00, Construct_180C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    for (const uint32_t off : {0xCu, 0x10u, 0x14u, 0x24u})
        g.st32(obj + off, 0);
    g.st32(obj, 1);
    g.st32(obj + 4, 0x697E58u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BFA68u, 0x697DF0u, 0});
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x6F88A8u);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0x8000);
    call(rdram, ctx, runtime, 0x1FF260u);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x6F8910u);
    setReg(ctx, 6, 0x697DF8u);
    setReg(ctx, 7, 0x100);
    call(rdram, ctx, runtime, 0x1FF260u);
    g.st32(obj + 0x18, 0x8000);
    g.st32(obj + 0x20, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
