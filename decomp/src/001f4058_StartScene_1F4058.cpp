// 0x1F4058 StartScene_1F4058(scene): 0x1F35C0() and 0x1F4920(), then for each of the *(scene + 0x14) entries in
// the list at *(scene + 0x10) gets a handle (0x1F48D0()), turns it into one for the layer *0x33EAF0 (0x1F4F58(h,
// layer, 1)) and gives it the entry's first word and +4 (0x1F4BB8). Then 0x179FF8(*0x33870C, scene+4, scene+8, 0,
// 0x338710, 0x338728, 0), 0x1F4210() and sets *(*0x339168 + 0x150) = 27. Leaves 0x340000 (the global's upper half) in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4058, StartScene_1F4058, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1F35C0u, {});
    call(rdram, ctx, runtime, 0x1F4920u, {});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(scene + 0x14u)); ++i)
    {
        const uint32_t layer = g.ld32(0x33EAF0u);
        const uint32_t entry = g.ld32(g.ld32(scene + 0x10u) + static_cast<uint32_t>(i) * 4u);
        const uint32_t first = g.ld32(entry);
        const uint32_t handle = call(rdram, ctx, runtime, 0x1F48D0u, {});
        setReg(ctx, 4, handle);
        if (handle == 0)
            continue;
        const uint32_t placed = call(rdram, ctx, runtime, 0x1F4F58u, {handle, layer, 1});
        setReg(ctx, 4, placed);
        if (placed != 0)
            call(rdram, ctx, runtime, 0x1F4BB8u, {placed, first, g.ld32(entry + 4u)});
    }
    call(rdram, ctx, runtime, 0x179FF8u, {g.ld32(0x33870Cu), g.ld32(scene + 4u), g.ld32(scene + 8u), 0, 0x338710u, 0x338728u, 0});
    call(rdram, ctx, runtime, 0x1F4210u, {});
    const uint32_t game = g.ld32(0x339168u);
    setReg(ctx, 4, game);
    g.st32(game + 0x150u, 0x1Bu);
    ret(ctx, 0x340000u);
}
