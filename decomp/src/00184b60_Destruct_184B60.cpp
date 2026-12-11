// 0x184B60 Destruct_184B60(obj, flags): vtable 0x6985B0 (+4). When obj->+0x68 is set it shuts the movie player down
// (func_181530 0x181530 with 0x6CBC40, Forward326798To326720 0x326798 on 0x338A2C and 0x338A28, Free 0x315218 of
// 0x338A20, the globals 0x338A20..0x338A2C cleared, Shutdown_182E80 0x182E80, Run2E8E00Mode46 0x2EB9A8 and
// ClearBit24AndNotify 0x2EBA88 with 1, Open_10E340 0x10E340 and SetFieldCOnce 0x10E398 on 0x3382F0). Then
// unregisters 0x6F8880 / 0x6F8898 (ReleaseRef 0x1FEC30), clears 0x338A30 when it is obj, destroys +0x2C, +0x1C and
// +8 through the RwEngineInstance function 0x7310D4 and ends with Dtor_6A35D0 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x184B60, Destruct_184B60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int64_t obj64 = static_cast<int64_t>(reg64(ctx, 4));
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    g.st32(obj + 4, 0x6985B0u);
    setReg(ctx, 2, 0x6985B0u);
    if (g.ld32(obj + 0x68) != 0)
    {
        call(rdram, ctx, runtime, 0x181530u, {0x6CBC40u});
        call(rdram, ctx, runtime, 0x326798u, {g.ld32(0x338A2Cu)});
        call(rdram, ctx, runtime, 0x326798u, {g.ld32(0x338A28u)});
        g.st32(0x338A24u, 0);
        g.st32(0x338A2Cu, 0);
        call(rdram, ctx, runtime, 0x315218u, {0});
        call(rdram, ctx, runtime, 0x315218u, {g.ld32(0x338A20u)});
        g.st32(0x338A28u, 0);
        g.st32(0x338A20u, 0);
        call(rdram, ctx, runtime, 0x182E80u);
        call(rdram, ctx, runtime, 0x2EB9A8u, {1});
        call(rdram, ctx, runtime, 0x2EBA88u, {1});
        call(rdram, ctx, runtime, 0x10E340u, {g.ld32(0x3382F0u)});
        call(rdram, ctx, runtime, 0x10E398u, {g.ld32(0x3382F0u)});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8898u});
    setReg(ctx, 3, 0x340000u);
    if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x338A30u))) == obj64)
        g.st32(0x338A30u, 0);
    for (uint32_t off : {0x2Cu, 0x1Cu, 0x8u})
        call(rdram, ctx, runtime, g.ld32(0x7310D4u), {g.ld32(obj + off)});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
