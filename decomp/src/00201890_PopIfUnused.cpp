// 0x201890 PopIfUnused(holder): with top = word holder+0: 0 when top+0x20 is set (in use); otherwise, when top is
// not 0, holder+0 = top+0 (its next) and top's virtual deleting destructor runs (vtable at top+0x3C, entry +8:
// {delta (int16), function at +0xC}, called with (top + delta, 3)). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201890, PopIfUnused, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t holder = arg(ctx, 0);
    const uint32_t top = ld32(rdram, holder);
    setReg(ctx, 6, top);
    if (ld32(rdram, top + 0x20u) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (top != 0)
    {
        const uint32_t vtable = ld32(rdram, top + 0x3Cu);
        const uint32_t next = ld32(rdram, top);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 8u));
        const uint32_t fn = ld32(rdram, vtable + 0xCu);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {top + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u});
        st32(rdram, holder, next);
    }
    ret(ctx, 1);
}
