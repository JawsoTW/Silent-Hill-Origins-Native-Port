// 0x1CA198 MatchesSlotPattern(obj): when obj's slots are in use (+0x2F8), checks slots 1-4 (0x28 bytes from +0x2C4)
// against the table at 0x69FA48 ({id, float} pairs): each slot's id (+8) must equal the table's, and its float
// (+0x24) must be within 0.0001 of the previous pair's float (difference to double with 0x1F8150, made positive
// with 0x1F7660 when 0x1F7BF0 says it is below 0, then compared with 0x1F7BF0); a slot after the first needs its
// +0xC set to be looked at. When all four match, obj+0x268's object is told 4 (virtual method at vtable (+0x34)
// +0x54, this adjusted by the short at +0x50). Returns 1 for a match, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1CA198, MatchesSlotPattern, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kTable = 0x69FA48u;
    constexpr uint64_t kTolerance = 0x3F1A36E2E0000000ull; // 0.0001 as a double
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1)
    {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    bool match = g.ld32(obj + 0x2F8u) != 0;
    for (uint32_t i = 1; match; )
    {
        const uint32_t slot = obj + 0x28u * i;
        const uint32_t id = g.ld32(kTable + 8u * i);
        if (g.ld32(slot + 0x2CCu) != id)
        {
            match = false;
            break;
        }
        ctx->f[0] = g.ldf(kTable + 8u * (i - 1u) + 0xCu);
        ctx->f[12] = FPU_SUB_S(g.ldf(slot + 0x2E8u), ctx->f[0]);
        setReg(ctx, 4, id); // what the game leaves in a0-a2 for the conversion
        setReg(ctx, 5, slot);
        setReg(ctx, 6, kTable);
        call(rdram, ctx, runtime, 0x1F8150u, {});
        uint64_t difference = reg64(ctx, 2);
        if (static_cast<int32_t>(callWith(0x1F7BF0u, difference, 0)) < 0)
            difference = callWith(0x1F7660u, 0, difference);
        else
            setReg64(ctx, 5, difference); // (a delay slot)
        if (static_cast<int32_t>(callWith(0x1F7BF0u, difference, kTolerance)) > 0)
        {
            match = false;
            break;
        }
        if (++i >= 5)
            break;
        if (g.ld32(obj + 0x28u * i + 0x2D0u) == 0)
            match = false;
    }
    if (match)
    {
        const uint32_t target = g.ld32(obj + 0x268u);
        const uint32_t vtable = g.ld32(target + 0x34u);
        setReg(ctx, 6, target);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x54u),
             {target + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x50u))), 4u});
    }
    ret(ctx, match ? 1u : 0u);
}
