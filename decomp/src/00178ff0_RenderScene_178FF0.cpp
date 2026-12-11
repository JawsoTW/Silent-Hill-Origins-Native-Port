// 0x178FF0 RenderScene_178FF0(scene, camera): renders the scene's two worlds (+0x58 main, +0x5C second) through
// camera+0xC. With no second world: fog on (EnableFog_1795E8), ClearGlobal33E668, the main world's objects
// (WorldForAllWithStats25EA78 (world, 0x28, 0)), pass 0xD (func_25ECA0 (pass, 0, 0)), func_158D90 (0x158D90)(camera,
// 1), the hook CallHook730FE8_179660(scene) and pass 0x62. Otherwise it draws the second world first into the camera
// (render states 0xC = 0, 0x1E = 0x80 by the hook 0x730FE8; the camera moved between worlds with RwCameraEndUpdate /
// TakeFlagC / AttachToCAtGp7A08 / RwCameraBeginUpdate; ResetAll_146940, SetGlobal33E970(2), func_247F70 (0xFF000000
// then 0), pass 0x20, ResetAll_1469C8, func_1E7700 on the hud 0x33E780 when 0x3384A4 is set, func_247AA8(0)), then
// switches back to the main world (func_232918(3), fog, its objects, states 0xC = 1, 0xA = 5, 0xB = 6, 0x1E = 0,
// pass 4), gives the hud func_1E7458 the level 0x3384BC clamped to 0..2, ClearGlobal33E668, pass 3, func_158D90,
// and when func_146498 (0x146498)(camera+0xC) allows, draws pass 0x40 with render state 3 = 0x5C002 (func_2312A8)
// and ToggleRenderState20 around it (state 3 restored from 0x6B34D0), else plain pass 0x40; ends with the hook.
// Returns the last callee's answer.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178FF0, RenderScene_178FF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    const uint32_t camera = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t setState = 0x730FE8u, hud = 0x33E780u, level = 0x3384BCu;
    const auto pass = [&](uint32_t id) { return call(rdram, ctx, runtime, 0x25ECA0u, {id, 0, 0}); };
    const auto drawWorld = [&](uint32_t world) { call(rdram, ctx, runtime, 0x25EA78u, {world, 0x28, 0}); };
    const auto state = [&](uint32_t which, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(setState), {which, value});
    };
    // moves camera+0xC from one world to another
    const auto moveCamera = [&](uint32_t from, uint32_t to) {
        call(rdram, ctx, runtime, 0x224E68u, {g.ld32(camera + 0xC)}); // RwCameraEndUpdate
        call(rdram, ctx, runtime, 0x25E488u, {g.ld32(from), g.ld32(camera + 0xC)});
        call(rdram, ctx, runtime, 0x25E440u, {g.ld32(to), g.ld32(camera + 0xC)});
        call(rdram, ctx, runtime, 0x224E88u, {g.ld32(camera + 0xC)}); // RwCameraBeginUpdate
    };

    if (g.ld32(scene + 0x5C) == 0)
    {
        call(rdram, ctx, runtime, 0x1795E8u); // a0 / a1 still hold scene / camera
        call(rdram, ctx, runtime, 0x1DCFD0u);
        drawWorld(g.ld32(scene + 0x58));
        pass(0xD);
        call(rdram, ctx, runtime, 0x158D90u, {camera, 1});
        call(rdram, ctx, runtime, 0x179660u, {scene});
        return ret(ctx, pass(0x62));
    }

    // the second world
    state(0xC, 0);
    state(0x1E, 0x80);
    call(rdram, ctx, runtime, 0x1DCFD0u);
    moveCamera(scene + 0x58, scene + 0x5C);
    call(rdram, ctx, runtime, 0x146940u);
    call(rdram, ctx, runtime, 0x1F3018u, {2});
    call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
    drawWorld(g.ld32(scene + 0x5C));
    pass(0x20);
    call(rdram, ctx, runtime, 0x247F70u, {0});
    call(rdram, ctx, runtime, 0x1469C8u);
    if (g.ld32(0x3384A4u) != 0)
        call(rdram, ctx, runtime, 0x1E7700u, {g.ld32(hud)});
    call(rdram, ctx, runtime, 0x247AA8u, {0});

    // back to the main world
    moveCamera(scene + 0x5C, scene + 0x58);
    call(rdram, ctx, runtime, 0x232918u, {3});
    call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
    call(rdram, ctx, runtime, 0x1795E8u, {scene});
    drawWorld(g.ld32(scene + 0x58));
    state(0xC, 1);
    state(0xA, 5);
    state(0xB, 6);
    state(0x1E, 0);
    pass(4);
    call(rdram, ctx, runtime, 0x247F70u, {0});
    if (int32_t(g.ld32(level)) < 0)
        g.st32(level, 0);
    if (!(int32_t(g.ld32(level)) < 3))
        g.st32(level, 2);
    call(rdram, ctx, runtime, 0x1E7458u, {g.ld32(hud), g.ld32(level)});
    call(rdram, ctx, runtime, 0x1DCFD0u);
    pass(3);
    call(rdram, ctx, runtime, 0x158D90u, {camera, 1});
    if (call(rdram, ctx, runtime, 0x146498u, {g.ld32(camera + 0xC)}) != 0)
    {
        const uint32_t saved = g.ld32(0x6B34D0u); // the low word of the doubleword there
        call(rdram, ctx, runtime, 0x2312A8u, {3, 0x5C002});
        call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
        call(rdram, ctx, runtime, 0x1DCD98u, {1});
        pass(0x40);
        call(rdram, ctx, runtime, 0x1DCD98u, {0});
        call(rdram, ctx, runtime, 0x247F70u, {0});
        call(rdram, ctx, runtime, 0x2312A8u, {3, saved});
    }
    else
        pass(0x40);
    (static_cast<void>(call(rdram, ctx, runtime, 0x179660u, {scene})), retVoid(ctx));
}
