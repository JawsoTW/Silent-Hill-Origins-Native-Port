// 0x1DE4D8 GrowBoundsIfNotBase_1DE4D8(atomic, bounds): when atomic is set and GetAtBase33E7BC(atomic, bounds)
// answers below 0, grows the bounds (GrowAtomicBounds_1DDCD8(atomic, bounds), only when bounds is set). Returns
// atomic.
// (Its funcs2 start 0x1DE4A8 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE4D8, GrowBoundsIfNotBase_1DE4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t atomic = reg64(ctx, 4), bounds = reg64(ctx, 5);
    setReg64(ctx, 16, atomic);
    setReg64(ctx, 17, bounds);
    if (atomic != 0)
    {
        call(rdram, ctx, runtime, 0x1ED330u, {}); // GetAtBase33E7BC(atomic, bounds)
        // PS2RECOMP-QUIRK: bgez tests only the low 32 bits of v0 in PS2Recomp; the EE tests all 64.
        const bool atBase = static_cast<int32_t>(reg64(ctx, 2)) >= 0;
        if (!atBase)
        {
            setReg64(ctx, 5, bounds);
            if (bounds != 0)
            {
                setReg64(ctx, 4, atomic);
                call(rdram, ctx, runtime, 0x1DDCD8u, {}); // GrowAtomicBounds_1DDCD8(atomic, bounds)
            }
        }
    }
    setReg64(ctx, 2, atomic);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    retVoid(ctx);
}
