// 0x24C9C8 SumPositiveResults24C758(): adds up 0x24C758(entry) over the list at 0x6B3F68 (entries 0x1C before their
// links), counting only positive results (each multiplied by result > 0, as the original does).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24C9C8, SumPositiveResults24C758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kHead = 0x6B3F68u;
    uint32_t total = 0;
    uint32_t link = g.ld32(kHead);
    while (link != kHead)
    {
        call(rdram, ctx, runtime, 0x24C758u, {link - 0x1Cu});
        const int64_t v = static_cast<int64_t>(reg64(ctx, 2));
        const uint32_t positive = v > 0 ? 1u : 0u;
        link = g.ld32(link);
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(positive)) * static_cast<int32_t>(v);
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        setReg(ctx, 3, positive);
        setReg(ctx, 4, static_cast<uint32_t>(product));
        total += static_cast<uint32_t>(product);
    }
    return ret(ctx, total);
}
