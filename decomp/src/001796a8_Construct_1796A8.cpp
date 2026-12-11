// 0x1796A8 Construct_1796A8(obj): obj+0 = 1, the vtable +4 = 0x696F10, an empty list at +0x14 (vtable +0x20 =
// 0x696F30), sets the eleven static names 0x6BF880 ... 0x6BF8D0 (func_1FE690 (0x1FE690)(name, text, 0)), takes the
// refs 0x6F8910, 0x6F8880, 0x6F8908 and 0x701A90 into obj (Call1FECD8IfNot701A70 (0x1FF260)(obj, name, 0, 0x8000))
// and initialises the fields: +0x28 = +0x2C = 1, +0xC0 = +0xC4 = -1, the rest 0. v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1796A8, Construct_1796A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    static const uint32_t kText[11] = {0x696D48u, 0x696D58u, 0x696D68u, 0x696D78u, 0x696D88u, 0x696D98u,
                                       0x696DB0u, 0x696DC8u, 0x696DE0u, 0x696DF8u, 0x696E08u};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 4, 0x696F10u);
    g.st32(obj + 0, 1);
    const uint32_t list = obj + 0x14;
    g.st32(list + 0xC, 0x696F30u);
    g.st32(obj + 0x14, 0);
    g.st32(list + 8, 0);
    g.st32(list + 4, 0);
    for (uint32_t k = 0; k < 11; ++k)
        call(rdram, ctx, runtime, 0x1FE690u, {0x6BF880u + 8 * k, kText[k], 0});
    for (const uint32_t name : {0x6F8910u, 0x6F8880u, 0x6F8908u, 0x701A90u})
        call(rdram, ctx, runtime, 0x1FF260u, {obj, name, 0, 0x8000});
    g.st32(obj + 0x2C, 1);
    g.st32(obj + 0x28, 1);
    g.st32(obj + 0xC4, 0xFFFFFFFFu);
    for (const uint32_t off : {0xCu, 0x10u, 0x8u, 0xC8u, 0xCCu})
        g.st32(obj + off, 0);
    g.st32(obj + 0xC0, 0xFFFFFFFFu);
    for (const uint32_t off : {0x7Cu, 0x24u, 0x30u, 0x34u, 0x38u})
        g.st32(obj + off, 0);
    setReg(ctx, 3, 0xFFFFFFFFu);
    ret(ctx, obj);
}
