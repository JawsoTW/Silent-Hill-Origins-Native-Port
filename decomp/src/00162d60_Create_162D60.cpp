// 0x162D60 Create_162D60(): makes the 0x6B24-byte manager (func_2023C0 (0x2023C0)(0x6B24, 2)): +0 = 1, vtable
// 0x693EB0 at +4, clears byte +0x1008 and +0x648C / +0x6490, registers it for 0x6F8888 (flags 0) and 0x6BF888,
// 0x6BF890, 0x6BF880 (0x8000) (Call1FECD8IfNot701A70 0x1FF260), calls func_1FE690 (0x1FE690)(0x6BF5E0, 0x693E18,
// 0x693E38), clears its 96 slots (+0x3C0C, 0x6C bytes each) and +0x6B20, and becomes 0x338668. Returns 0x338668.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162D60, Create_162D60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x6B24, 2});
    g.st32(obj + 0, 1);
    g.st32(obj + 4, 0x693EB0u);
    setReg(ctx, 3, 1);
    setReg(ctx, 2, 0x693EB0u);
    g.st8(obj + 0x1008, 0);
    g.st32(obj + 0x648C, 0);
    g.st32(obj + 0x6490, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8888u, 0, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF888u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF890u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF5E0u, 0x693E18u, 0x693E38u});
    for (uint32_t k = 0; k < 96; ++k)
        g.st32(obj + 0x3C0C + k * 0x6C, 0);
    setReg(ctx, 4, 96);
    g.st32(0x338668u, obj);
    g.st32(obj + 0x6B20, 0);
    const uint32_t made = g.ld32(0x338668u);
    g.st32(made + 0x648C, 0);
    const uint32_t again = g.ld32(0x338668u);
    setReg(ctx, 3, again);
    g.st8(again + 0x1008, 0);
    ret(ctx, made);
}
