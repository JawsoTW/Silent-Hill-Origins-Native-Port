// 0x1DC868 DrawWithBlend(object): draws an object with its own blend settings. Render states 2 and 3 are read
// (GetEngineInfo2314C0) and kept; state 2 = 0x7F00006A and the device call at [0x730FE8] gets (8, 1) before the
// object is drawn ([0x33E670](object), its extension at [0x33E664] marked +0x1C = 1) and (8, 0) after. Then state 2
// = the extension's first word's low 9 bits at bit 23 (masked to the top byte) | 0x64, state 3 = 3 when the
// extension's +4 half is 4 (else 0x80B), the object is drawn again the same way, and both states are put back.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DC868, DrawWithBlend, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {19, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto renderState = [&](uint32_t state, uint32_t value) {
        setReg(ctx, 4, state);
        setReg(ctx, 5, value);
        callAt(0x2312A8u); // SetRenderState2312A8
    };
    const uint32_t saved = frame.at(0u);
    setReg(ctx, 17, object);
    setReg(ctx, 16, 0x730000u);
    setReg(ctx, 19, 0x730000u);
    setReg(ctx, 4, 2u);
    setReg(ctx, 5, saved);
    callAt(0x2314C0u); // GetEngineInfo2314C0 (2, &saved[0])
    setReg(ctx, 18, 0x340000u);
    setReg(ctx, 4, 3u);
    setReg(ctx, 5, saved | 4u);
    callAt(0x2314C0u); // GetEngineInfo2314C0 (3, &saved[1])
    renderState(2u, 0x7F00006Au);
    const auto device = [&](uint32_t on) {
        setReg(ctx, 3, 0x730FD8u);
        setReg(ctx, 4, 8u);
        setReg(ctx, 5, on);
        callAt(g.ld32(0x730FE8u));
    };
    setReg(ctx, 16, 0x730FD8u);
    device(1u);
    const auto drawObject = [&]() {
        const uint32_t ext = g.ld32(0x33E664u);
        setReg(ctx, 3, ext);
        setReg(ctx, 2, ext);
        if (object == 0)
            return;
        setReg(ctx, 16, object + ext);
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 4, object);
        callAt(g.ld32(0x33E670u));
        g.st32(object + ext + 0x1Cu, 1u);
        setReg(ctx, 2, 1u);
    };
    drawObject();
    setReg(ctx, 2, g.ld32(0x730FE8u));
    device(0u);
    const uint32_t ext = g.ld32(0x33E664u);
    renderState(2u, ((g.ld32(object + ext) << 23) & 0xFF000000u) | 0x64u);
    const uint32_t ext2 = g.ld32(0x33E664u);
    renderState(3u, g.ld16(object + ext2 + 4u) == 4u ? 3u : 0x80Bu);
    drawObject();
    renderState(2u, g.ld32(saved));
    renderState(3u, g.ld32(saved + 4u));
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
