// 0x19C338 Construct_19C338(obj): layer by layer (each layer's vtables overwrite the last): +4..+0x1C and +0x24..+0x30
// cleared, +0x20 = 0x68F7A8, +0x34 = 0x6A32D0 then 0x69A250, +0x3C = 0x6A35D0 then 0x69A230, +0x38 = 1; the refs +0x40
// and +0x48 cleared (ClearRef (0x1FEF98)), +0x50 = +0x54 = 0, and the list +0x38 joins 0x6F8880 (Call1FECD8IfNot701A70
// (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000)). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19C338, Construct_19C338, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 0x34, 0x6A32D0u);
    for (const uint32_t off : {0x04u, 0x10u, 0x08u, 0x0Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    for (const uint32_t off : {0x14u, 0x1Cu, 0x18u, 0x24u, 0x30u, 0x28u, 0x2Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x6A35D0u);
    g.st32(obj + 0x34, 0x69A250u);
    g.st32(obj + 0x3C, 0x69A230u);
    g.st32(obj + 0x38, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x40});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
