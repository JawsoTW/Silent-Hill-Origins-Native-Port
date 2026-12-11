// 0x201FE8 InitAllocators(result): result+0 = 0; unless already busy (word 0x5C027C), sets busy and creates the two
// allocators that are still missing: the small one (word 0x5C0270) = 0x2027B8(0x202160(0x24), 0x201F58(0xC0000, 0),
// 0xC0000) and the large one (word 0x5C0274) = 0x202FE0(0x202160(0x130), 0x1F5F18(), 0x280000); then clears busy.
// Returns result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201FE8, InitAllocators, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t result = arg(ctx, 0);
    constexpr uint32_t kSmall = 0x5C0270u, kLarge = 0x5C0274u, kBusy = 0x5C027Cu;
    g.st32(result, 0);
    if (g.ld32(kBusy) != 0)
    {
        ret(ctx, result);
        return;
    }
    g.st32(kBusy, 1);
    if (g.ld32(kSmall) == 0)
    {
        const uint32_t memory = call(rdram, ctx, runtime, 0x201F58u, {0xC0000u, 0u});
        const uint32_t heap = call(rdram, ctx, runtime, 0x202160u, {0x24u});
        g.st32(kSmall, call(rdram, ctx, runtime, 0x2027B8u, {heap, memory, 0xC0000u}));
    }
    if (g.ld32(kLarge) == 0)
    {
        const uint32_t memory = call(rdram, ctx, runtime, 0x1F5F18u, {});
        const uint32_t heap = call(rdram, ctx, runtime, 0x202160u, {0x130u});
        g.st32(kLarge, call(rdram, ctx, runtime, 0x202FE0u, {heap, memory, 0x280000u}));
    }
    g.st32(kBusy, 0);
    ret(ctx, result);
}
