// 0x1FF5C0 Alloc_5C0134(): the count at 0x5C012C goes up by 1 (the peak at 0x5C0130 goes up by 0x20 when the count
// passes it), then returns the function pointer at 0x7310E0 called with (word at 0x5C0134, 0x40000).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF5C0, Alloc_5C0134, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(0x5C012Cu) + 1u;
    const uint32_t peak = g.ld32(0x5C0130u);
    g.st32(0x5C012Cu, count);
    if (static_cast<int32_t>(peak) < static_cast<int32_t>(count))
        g.st32(0x5C0130u, peak + 0x20u);
    const uint32_t fn = g.ld32(0x7310E0u);
    setReg(ctx, 2, fn);
    setReg(ctx, 6, 0x5C0000u);
    call(rdram, ctx, runtime, fn, {g.ld32(0x5C0134u), 0x40000u});
    retVoid(ctx);
}
