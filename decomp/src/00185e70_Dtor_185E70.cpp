// 0x185E70 Dtor_185E70(obj, flags): sets the vtable obj+4 = 0x698700, calls func_186A48 (0x186A48)(obj, flags),
// releases 0x6F8880 / 0x6F8898 / 0x6F8918 from obj when it holds them (ListHasItem (0x1FF338), ReleaseRef
// (0x1FEC30)), releases 0x6CBCC8, 0x6CBCD0, 0x6CBCD8, 0x6F86B8, 0x6F86C0, 0x6CBCF0 and 0x6CBCF8, clears the five
// 0x6CBCxx refs (func_1FEB08 (0x1FEB08)) and ends in Dtor_6A35D0 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x185E70, Dtor_185E70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    g.st32(obj + 4, 0x698700u);
    call(rdram, ctx, runtime, 0x186A48u);
    for (uint32_t ref : {0x6F8880u, 0x6F8898u, 0x6F8918u})
    {
        call(rdram, ctx, runtime, 0x1FF338u, {obj, ref});
        if (reg64(ctx, 2) != 0)
            call(rdram, ctx, runtime, 0x1FEC30u, {obj, ref});
    }
    for (uint32_t ref : {0x6CBCC8u, 0x6CBCD0u, 0x6CBCD8u, 0x6F86B8u, 0x6F86C0u, 0x6CBCF0u, 0x6CBCF8u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, ref});
    for (uint32_t ref : {0x6CBCC8u, 0x6CBCD0u, 0x6CBCD8u, 0x6CBCF0u, 0x6CBCF8u})
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
