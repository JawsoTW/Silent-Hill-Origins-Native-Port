// 0x1924C0 CreateHandler_1924C0(): when the handler 0x338B40 is not made yet and 0x338B3C is set, makes it: with
// IsGlobal33EABCSet (0x1F3638) by Create_1AD780 (0x1AD780)(0x6996F0, 0x699700, 0...), else by Create_1ADB30
// (0x1ADB30)(CurEntry14_33EA30 (0x1F35A0)->+0x10, 0x699708, 0...). A made handler gets callback 0x194410
// (SetFieldC4_1AE3E8 0x1AE3E8); then with 0x338B48 set: IsSet_180F90 (0x180F90) ? Set_180E70 (0x180E70) : clear
// 0x338B48; else func_1B07B8 (0x1B07B8)(0x339168). A failed make sets 0x338B44 = -1. Always sets 0x338B38 = 1 and
// returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1924C0, CreateHandler_1924C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    constexpr uint32_t kHandler = 0x338B40u, kWanted = 0x338B3Cu, kFailed = 0x338B44u, kFlag = 0x338B48u,
                       kDone = 0x338B38u;
    setReg(ctx, 3, 0x340000u);
    if (g.ld32(kHandler) == 0 && g.ld32(kWanted) != 0)
    {
        if (call(rdram, ctx, runtime, 0x1F3638u) != 0)
        {
            g.st32(frame.at(0), 0);
            g.st32(kHandler, call(rdram, ctx, runtime, 0x1AD780u, {0x6996F0u, 0x699700u, 0, 0, 0, 0, 0, 0}));
        }
        else
        {
            const uint32_t entry = call(rdram, ctx, runtime, 0x1F35A0u);
            g.st32(frame.at(0), 0);
            g.st32(kHandler,
                   call(rdram, ctx, runtime, 0x1ADB30u, {g.ld32(entry + 0x10), 0x699708u, 0, 0, 0, 0, 0, 0}));
        }
        if (const uint32_t handler = g.ld32(kHandler); handler != 0)
        {
            call(rdram, ctx, runtime, 0x1AE3E8u, {handler, 0x194410u});
            if (g.ld32(kFlag) == 0)
                call(rdram, ctx, runtime, 0x1B07B8u, {g.ld32(0x339168u)});
            else if (call(rdram, ctx, runtime, 0x180F90u) == 0)
                g.st32(kFlag, 0);
            else
                call(rdram, ctx, runtime, 0x180E70u);
        }
        else
        {
            setReg(ctx, 5, 0x190000u);
            g.st32(kFailed, 0xFFFFFFFFu);
        }
        setReg(ctx, 3, 0x340000u);
    }
    g.st32(kDone, 1);
    ret(ctx, 1u);
}
