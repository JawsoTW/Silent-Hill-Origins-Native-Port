// 0x204780 ReleaseBuffersAndChild(obj): operator delete(word obj+8) (0x2022E0), obj+8 = 0; when obj+4 holds a child,
// its virtual deleting destructor runs (vtable at child+0x30, entry +8: {delta (int16), function at +0xC}, called
// with (child + delta, 3)); obj+4 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204780, ReleaseBuffersAndChild, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {ld32(rdram, obj + 8u)});
    const uint32_t child = ld32(rdram, obj + 4u);
    st32(rdram, obj + 8u, 0);
    setReg(ctx, 6, child);
    if (child != 0)
    {
        const uint32_t vtable = ld32(rdram, child + 0x30u);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 8u));
        const uint32_t fn = ld32(rdram, vtable + 0xCu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {child + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u});
    }
    st32(rdram, obj + 4u, 0);
    retVoid(ctx);
}
