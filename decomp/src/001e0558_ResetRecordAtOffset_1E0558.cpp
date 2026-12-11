// 0x1E0558 ResetRecordAtOffset_1E0558(obj): when the offset word at 0x33E6D4 is above 0, the five words at
// obj + offset get {0, 0, -1, 0, 0} (the offset is re-read before each store, as the game does). Returns obj.
// Starts past two dead instructions of the 0x1E0530 entry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E0558, ResetRecordAtOffset_1E0558, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kOffset = 0x33E6D4u;
    setReg(ctx, 6, 0x340000u);
    setReg64(ctx, 5, reg64(ctx, 4));
    const uint32_t first = g.ld32(kOffset);
    setReg(ctx, 2, first);
    if (static_cast<int32_t>(first) > 0)
    {
        setReg64(ctx, 4, 0xFFFFFFFFFFFFFFFFull); // addiu a0, zero, -1
        g.st32(obj + g.ld32(kOffset) + 0x0u, 0u);
        g.st32(obj + g.ld32(kOffset) + 0x4u, 0u);
        g.st32(obj + g.ld32(kOffset) + 0x8u, 0xFFFFFFFFu);
        const uint32_t off3 = g.ld32(kOffset);
        setReg(ctx, 2, obj + off3);
        g.st32(obj + off3 + 0xCu, 0u);
        const uint32_t off4 = g.ld32(kOffset);
        setReg(ctx, 3, obj + off4);
        g.st32(obj + off4 + 0x10u, 0u);
    }
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
