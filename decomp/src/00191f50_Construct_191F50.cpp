// 0x191F50 Construct_191F50(obj, src): the base Construct_189160 (0x189160)(obj, src, 0), the words +0xC0..+0xE0 and
// +0xEC..+0x110 cleared, the vtables 0x699608 (+0x74), 0x699650 (+0x30) and 0x6995E8 (+0x7C), the ref +0xE4 cleared
// (ClearRef (0x1FEF98)), and obj's list +0x78 joins 0x6BF880 and 0x6BF898 (Call1FECD8IfNot701A70 (0x1FF260)(obj +
// 0x78, list, 0, 0x8000)). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191F50, Construct_191F50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x189160u);
    for (uint32_t off = 0xC0; off <= 0xE0; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x74, 0x699608u);
    g.st32(obj + 0x30, 0x699650u);
    g.st32(obj + 0x7C, 0x6995E8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xE4});
    for (uint32_t off = 0xEC; off <= 0x110; off += 4)
        g.st32(obj + off, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x78, 0x6BF880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x78, 0x6BF898u, 0, 0x8000});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
