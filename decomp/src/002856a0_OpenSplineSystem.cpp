// 0x2856A0 OpenSplineSystem(context): counted open (gp-0x705C). The first open builds the spline tables (0x283D58)
// and the 7 objects 0x283F90(4) ... 0x283F90(10), kept at 0x706380 + 4 * n. When one of them can't be made, the ones
// already made are freed (*0x7310D4, newest first, each slot cleared). Any failure sets error {0x102, 0x24A120(3)}
// (0x24A068) and returns 0 without counting the open; else returns the context it was given.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2856A0, OpenSplineSystem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // error records at +0 (tables) and +0x10 (objects)
    constexpr uint32_t kSlots = 0x706380u, kFree = 0x730FC8u + 0x10Cu;
    const uint32_t context = arg(ctx, 0);
    const uint32_t openAt = reg(ctx, 28) - 0x705Cu;

    auto fail = [&](uint32_t at) {
        const uint32_t record = stackFrame.at(at);
        g.st32(record, 0x102u);
        setReg(ctx, 4, 3);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return ret(ctx, 0);
    };

    if (g.ld32(openAt) == 0)
    {
        if (call(rdram, ctx, runtime, 0x283D58u) == 0)
            return fail(0x00);
        for (int32_t n = 4; n < 11; ++n)
        {
            const uint32_t object = call(rdram, ctx, runtime, 0x283F90u, {static_cast<uint32_t>(n)});
            g.st32(kSlots + 4u * static_cast<uint32_t>(n), object);
            if (object != 0)
                continue;
            for (int32_t k = n - 1; k >= 4; --k) // free what was made, newest first
            {
                const uint32_t slot = kSlots + 4u * static_cast<uint32_t>(k);
                setReg(ctx, 4, g.ld32(slot));
                call(rdram, ctx, runtime, g.ld32(kFree));
                g.st32(slot, 0);
            }
            return fail(0x10);
        }
    }
    g.st32(openAt, g.ld32(openAt) + 1u);
    return ret(ctx, context);
}
