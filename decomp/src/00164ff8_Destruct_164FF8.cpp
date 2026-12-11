// 0x164FF8 Destruct_164FF8(obj, flags): vtable +4 = 0x693EB0; takes obj off the lists 0x6BF880, 0x6BF888, 0x6BF890 and
// 0x6F8888 (func_1FEC30 (0x1FEC30)(obj, list)), func_1FEB08 (0x1FEB08)(0x6BF5E0), then the base func_1FF188
// (0x1FF188)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x164FF8, Destruct_164FF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x693EB0u);
    for (const uint32_t list : {0x6BF880u, 0x6BF888u, 0x6BF890u, 0x6F8888u})
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, list);
        call(rdram, ctx, runtime, 0x1FEC30u);
    }
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF5E0u});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
