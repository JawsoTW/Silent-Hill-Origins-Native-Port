// 0x185CB0 Construct_185CB0(obj): clears obj+8 ... +0x30, sets obj+0 = 1 and the vtable +4 = 0x698700, runs
// func_1864A8 (0x1864A8), sets the five static names 0x6CBCC8 / 0x6CBCD0 / 0x6CBCD8 (text only) and 0x6CBCF0 /
// 0x6CBCF8 (with the group 0x6986E8) (func_1FE690 (0x1FE690)(name, text, group)) and takes the refs 0x6CBCC8,
// 0x6CBCD0, 0x6CBCD8, 0x6F86B8, 0x6F86C0 and (with the group) 0x6CBCF0, 0x6CBCF8 into obj
// (Call1FECD8IfNot701A70 (0x1FF260)(obj, name, group, 0x8000)). v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x185CB0, Construct_185CB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t group = 0x6986E8u;
    for (const uint32_t off : {0x24u, 0x28u, 0x2Cu, 0x30u, 0x08u, 0x0Cu, 0x10u, 0x14u, 0x18u, 0x1Cu, 0x20u})
        g.st32(obj + off, 0);
    g.st32(obj + 0, 1);
    g.st32(obj + 4, 0x698700u);
    setReg(ctx, 2, 0x698700u);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x1864A8u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCC8u, 0x698690u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCD0u, 0x6986A8u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCD8u, 0x6986C0u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF0u, 0x6986D8u, group});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF8u, 0x6986F8u, group});
    for (const uint32_t name : {0x6CBCC8u, 0x6CBCD0u, 0x6CBCD8u, 0x6F86B8u, 0x6F86C0u})
        call(rdram, ctx, runtime, 0x1FF260u, {obj, name, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6CBCF0u, group, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6CBCF8u, group, 0x8000});
    ret(ctx, obj);
}
