// 0x17B7E0 StepFade_17B7E0(obj, state): returns 0 while the fader is busy (HasNonZero10_6B4120 (0x1EF8E0)(), only
// asked when obj->+0x24 is 0). On the first step (state->+0x14 == 0) sends the trigger state->+0xC
// (Call1807D8On6BFA38 (0x180DF8)(it, 0)), resets the fader at the word 0x6B4120 (ResetSend6BF8C0 (0x1EFB90)) when that
// worked, marks the step done and returns 0; later steps return 1 (and reset the fader) once IsSet_180F90
// (0x180F90)() is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B7E0, StepFade_17B7E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), state = arg(ctx, 1);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0);
    }
    if (g.ld32(state + 0x14) == 0)
    {
        call(rdram, ctx, runtime, 0x180DF8u, {g.ld32(state + 0xC), 0});
        if (reg64(ctx, 2) != 0)
            call(rdram, ctx, runtime, 0x1EFB90u, {g.ld32(0x6B4120u)});
        g.st32(state + 0x14, 1);
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x180F90u);
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x1EFB90u, {g.ld32(0x6B4120u)});
    ret(ctx, 1);
}
