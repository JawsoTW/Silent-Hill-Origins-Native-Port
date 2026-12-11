// 0x1792E8 RenderSceneWithReflection(scene, view): one frame of the world render. With fog on (EnableFog_1795E8)
// and render states 12 / 30 set through the state hook at [0x730FE8], the world (scene+0x58) is drawn with stats
// (0x25EA78, 0x68) and the view's background (0x158D90, 1). If the scene has a second camera world (+0xC4) and
// [0x3384B8] is 0, the view camera (view+0xC) is moved to scene+0x5C for one reset pass (0x146940, state 15 off,
// 0x1469C8) and back. Then the classes 13 and 32, the scene hook (0x179660), the draw list (DrawAll_160468 with
// the three bytes at scene+0xF8), the states 12 / 10 / 11 / 30 and class 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1792E8, RenderSceneWithReflection, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    const uint64_t view = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {19, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    constexpr uint32_t kStateHook = 0x730FE8u;
    const auto call0 = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); };
    const auto call1 = [&](uint32_t fn, uint64_t a0) {
        setReg64(ctx, 4, a0);
        call0(fn);
    };
    const auto call2 = [&](uint32_t fn, uint64_t a0, uint64_t a1) {
        setReg64(ctx, 5, a1);
        call1(fn, a0);
    };
    const auto call3 = [&](uint32_t fn, uint64_t a0, uint64_t a1, uint64_t a2) {
        setReg64(ctx, 6, a2);
        call2(fn, a0, a1);
    };
    const auto state = [&](uint32_t which, uint32_t value) { call2(g.ld32(kStateHook), which, value); };
    const auto word = [&](uint32_t at) { return sext(g.ld32(at)); };
    const uint32_t viewAt = static_cast<uint32_t>(view);

    call0(0x1795E8u); // EnableFog_1795E8
    state(12u, 0u);
    state(30u, 0x80u);
    call0(0x1DCFD0u); // ClearGlobal33E668
    call1(0x247F70u, sext(0xFF000000u)); // SetDisplayParam247F70
    call3(0x25EA78u, word(scene + 0x58u), 0x68u, 0u); // WorldForAllWithStats25EA78
    call2(0x158D90u, view, 1u);
    state(12u, 0u);
    state(30u, 0x80u);
    if (g.ld32(scene + 0xC4u) != 0 && g.ld32(0x3384B8u) == 0)
    {
        call1(0x224E68u, word(viewAt + 0xCu)); // RwCameraEndUpdate
        call2(0x25E488u, word(scene + 0x58u), word(viewAt + 0xCu)); // TakeFlagC
        call2(0x25E440u, word(scene + 0x5Cu), word(viewAt + 0xCu)); // AttachToCAtGp7A08
        call1(0x224E88u, word(viewAt + 0xCu)); // RwCameraBeginUpdate
        call0(0x146940u); // ResetAll_146940
        state(15u, 0u);
        call0(0x1469C8u); // ResetAll_1469C8
        call1(0x224E68u, word(viewAt + 0xCu));
        call2(0x25E488u, word(scene + 0x5Cu), word(viewAt + 0xCu));
        call2(0x25E440u, word(scene + 0x58u), word(viewAt + 0xCu));
        call1(0x224E88u, word(viewAt + 0xCu));
    }
    call1(0x247F70u, 0u);
    call3(0x25ECA0u, 13u, 0u, 0u); // ForEachInClassMask25ECA0
    call1(0x179660u, sext(scene)); // CallHook730FE8_179660
    call3(0x25ECA0u, 0x20u, 0u, 0u);
    setReg(ctx, 7, g.ld8(scene + 0xFAu));
    call3(0x160468u, view, g.ld8(scene + 0xF8u), g.ld8(scene + 0xF9u)); // DrawAll_160468
    state(12u, 1u);
    state(10u, 5u);
    state(11u, 6u);
    state(30u, 0u);
    call3(0x25ECA0u, 2u, 0u, 0u);

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
