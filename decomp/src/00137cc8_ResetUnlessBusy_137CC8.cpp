// 0x137CC8 ResetUnlessBusy_137CC8(obj): unless obj->+0x1A58 is set (then returns it), ResetTrack_19FEB8
// (0x19FEB8)(obj + 0x320) and the virtual call at slot +0xC8 of obj's vtable (obj->+0x34); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137CC8, ResetUnlessBusy_137CC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t busy = g.ld32(obj + 0x1A58);
    setReg(ctx, 2, busy);
    if (busy == 0)
    {
        call(rdram, ctx, runtime, 0x19FEB8u, {obj + 0x320});
    {
            const uint32_t vtable = g.ld32(obj + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xC8));
            const uint32_t method = g.ld32(vtable + 0xCC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            setReg(ctx, 4, obj + static_cast<uint32_t>(delta));
            call(rdram, ctx, runtime, method);
        }
    }
    retVoid(ctx);
}
