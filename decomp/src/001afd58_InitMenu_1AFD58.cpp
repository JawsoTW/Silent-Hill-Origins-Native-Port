// 0x1AFD58 InitMenu_1AFD58(menu): plays the sounds 0x6F8880 and 0x6F8898 (0x1FF260(menu, name, 0, 0x8000)),
// loads its 29 pages (names from 0x339170) into +0x15C.. with 0x1AFEC0(menu, name) and three more pages
// 0x69BF18 / 0x69BF20 / 0x69BF30, makes the first page current (+0x158), then runs its 19 setup steps.
// Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AFD58, InitMenu_1AFD58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {menu, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {menu, 0x6F8898u, 0, 0x8000u});
    for (uint32_t i = 0; i < 29; ++i)
        g.st32(menu + 0x15Cu + i * 4u, call(rdram, ctx, runtime, 0x1AFEC0u, {menu, g.ld32(0x339170u + i * 4u)}));
    call(rdram, ctx, runtime, 0x1AFEC0u, {menu, 0x69BF18u});
    call(rdram, ctx, runtime, 0x1AFEC0u, {menu, 0x69BF20u});
    call(rdram, ctx, runtime, 0x1AFEC0u, {menu, 0x69BF30u});
    g.st32(menu + 0x158u, g.ld32(menu + 0x15Cu));
    static const uint32_t kSteps[] = {0x1CF8E8u, 0x1D0EE0u, 0x1D1050u, 0x1CF9C8u, 0x1D03E0u, 0x1CFA90u, 0x1D0C58u,
                                      0x1D0C48u, 0x1D0C50u, 0x1D0568u, 0x1D0618u, 0x1D06C8u, 0x1D0778u, 0x1D0828u,
                                      0x1D08D8u, 0x1D0988u, 0x1D0A38u, 0x1D0AE8u, 0x1D0B98u};
    for (uint32_t fn : kSteps)
        call(rdram, ctx, runtime, fn, {menu});
    ret(ctx, 1);
}
