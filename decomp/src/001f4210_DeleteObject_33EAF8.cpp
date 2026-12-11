// 0x1F4210 DeleteObject_33EAF8(): when the object at 0x33EAF8 exists, its virtual deleting destructor runs (gcc 2
// vtable at obj+4, entry +8: {this delta (int16), function at +0xC}, called with (obj + delta, 3)); then the
// pointer is cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4210, DeleteObject_33EAF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = ld32(rdram, 0x33EAF8u);
    setReg(ctx, 5, 3);
    setReg(ctx, 6, obj);
    if (obj != 0)
    {
        const uint32_t vtable = ld32(rdram, obj + 4u);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 8u));
        const uint32_t fn = ld32(rdram, vtable + 0xCu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u, obj});
    }
    st32(rdram, 0x33EAF8u, 0);
    retVoid(ctx);
}
