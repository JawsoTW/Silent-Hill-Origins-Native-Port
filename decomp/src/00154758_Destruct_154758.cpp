// 0x154758 Destruct_154758(obj, flags): sets the vtables obj+0x34 = 0x692998 and obj+0x3C = 0x692978, releases the
// static refs 0x6B46D0 / 0x6B46D8 / 0x6B46E0 / 0x6BF050 from the holder obj+0x38 (ReleaseRef (0x1FEC30)) and clears
// them (func_1FEB08 (0x1FEB08)); when +0xA8 is set clears it and releases 0x6F8880 / 0x6F8918; destroys the object
// +0xA4 through its vtable (+0xC at this + the half +8, mode 3) and clears it; drops one use (+0x54) of each of the
// objects +0xF8 / +0x104 / +0xFC / +0x100; ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x154758, Destruct_154758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const uint32_t holder = obj + 0x38;
    g.st32(obj + 0x34, 0x692998u);
    g.st32(obj + 0x3C, 0x692978u);
    for (uint32_t ref : {0x6B46D0u, 0x6B46D8u, 0x6B46E0u, 0x6BF050u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, ref});
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    }
    if (g.ld32(obj + 0xA8) != 0)
    {
        g.st32(obj + 0xA8, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8880u});
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8918u});
    }
    const uint32_t owned = g.ld32(obj + 0xA4);
    setReg(ctx, 5, 3);
    if (owned != 0)
    {
        const uint32_t vtable = g.ld32(owned);
        const uint32_t self = owned + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 8))));
        setReg(ctx, 6, owned);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xC), {self, 3});
        g.st32(obj + 0xA4, 0);
    }
    for (uint32_t off : {0xF8u, 0x104u, 0xFCu, 0x100u})
    {
        const uint32_t user = g.ld32(obj + off);
        if (user != 0)
            g.st32(user + 0x54, g.ld32(user + 0x54) - 1);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
