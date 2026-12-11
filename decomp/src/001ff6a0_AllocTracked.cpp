// 0x1FF6A0 AllocTracked(): the count at 0x5C0138 goes up by 1 (the peak at 0x5C013C goes up by 0x40 when the count
// passes it), then returns the allocate function at 0x7310E0 called with (word at 0x5C0140, 0x40000).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF6A0, AllocTracked, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t count = ld32(rdram, 0x5C0138u) + 1u;
    const uint32_t peak = ld32(rdram, 0x5C013Cu);
    st32(rdram, 0x5C0138u, count);
    if (static_cast<int32_t>(peak) < static_cast<int32_t>(count))
        st32(rdram, 0x5C013Cu, peak + 0x40u);
    const uint32_t allocFn = ld32(rdram, 0x7310E0u);
    setReg(ctx, 2, allocFn);
    setReg(ctx, 3, 0x730000u);
    call(rdram, ctx, runtime, allocFn, {ld32(rdram, 0x5C0140u), 0x40000u, 0x5C0000u});
    retVoid(ctx);
}
