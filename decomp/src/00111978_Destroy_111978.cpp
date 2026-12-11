// 0x111978 Destroy_111978(obj, flags): a destructor: vtables +0x3C = 0x68A7F8 and +0x34 = 0x68A818, for
// the members at +0x60, +0x68, +0x70 func_1FEC30 (0x1FEC30)(obj + 0x38, member) and func_1FEB08 (0x1FEB08)(member),
// obj removed from its list (func_112168 (0x112168)(obj->+0x4C, obj)), the member destructors func_1FEFB0 (0x1FEFB0)
// (member, 2) in reverse order, then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111978, Destroy_111978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68A7F8u);
    g.st32(obj + 0x34, 0x68A818u);
    for (const uint32_t at : {0x60u, 0x68u, 0x70u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + at});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + at});
    }
    call(rdram, ctx, runtime, 0x112168u, {g.ld32(obj + 0x4C), obj});
    for (const uint32_t at : {0x70u, 0x68u, 0x60u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + at, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
