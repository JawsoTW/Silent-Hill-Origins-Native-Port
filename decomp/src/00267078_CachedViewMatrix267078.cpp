// 0x267078 CachedViewMatrix267078(camera, out, object): the object's frame (object+8) in the camera's space (NULL
// camera: the engine's current one), into out (64 bytes). Kept at 0x705370 and only worked out again when the
// frame, camera or engine frame counter (0x730FD0) changed since last time (gp-0x790C / gp-0x7910 / gp-0x7908):
// the inverse of the camera's LTM (0x226528, 0x24B9F0) times the frame's LTM (0x24B670), or just the camera's
// inverse for a frame whose first byte is 0xFF; a matrix not flagged orthonormal (+0xC & 3 != 3) gets 0x24B6F0.
// Gives the camera.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x267078, CachedViewMatrix267078, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    // the game's own frame holds what its prologue saved (callees get a pointer into it)
    const int kSaved[] = {16, 17, 18, 19, 20, 21}; // s0 at +0xA0 down to s5 at +0x50 (sq)
    for (int i = 0; i < 6; ++i)
        std::memcpy(mem(rdram, frame.at(0xA0u - 0x10u * i)), &ctx->r[kSaved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28), out = arg(ctx, 1), cached = 0x705370u;
    uint32_t camera = arg(ctx, 0);
    if (camera == 0)
        camera = g.ld32(g.ld32(rw_engine::kGlobals) + 4u);
    const uint32_t objectFrame = g.ld32(arg(ctx, 2) + 8u);
    const uint32_t stamp = g.ld16(rw_engine::kGlobals + 8u);
    if (objectFrame != g.ld32(gp - 0x790Cu) || camera != g.ld32(gp - 0x7910u) || stamp != g.ld64(gp - 0x7908u))
    {
        const uint32_t cameraLtm = call(rdram, ctx, runtime, 0x226528u, {camera});
        const uint32_t inverse = frame.at(0);
        if (g.ld8(objectFrame) != 0xFFu)
        {
            call(rdram, ctx, runtime, 0x24B9F0u, {inverse, cameraLtm});
            const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {g.ld32(objectFrame + 4u)});
            call(rdram, ctx, runtime, 0x24B670u, {cached, ltm, inverse});
        }
        else
            call(rdram, ctx, runtime, 0x24B9F0u, {cached, cameraLtm});
        if ((g.ld32(cached + 0xCu) & 3u) != 3u)
            call(rdram, ctx, runtime, 0x24B6F0u, {cached, cached});
        g.st32(gp - 0x790Cu, objectFrame);
        g.st64(gp - 0x7908u, stamp);
        g.st32(gp - 0x7910u, camera);
    }
    for (uint32_t q = 0; q < 0x40u; q += 0x10u) // lq / sq: the low 4 address bits are ignored
        std::memcpy(mem(rdram, (out + q) & ~0xFu), mem(rdram, cached + q), 16);
    return ret(ctx, camera);
}
