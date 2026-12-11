// 0x14BC58 UpdateFalling_14BC58(obj, f12 = dt): moves a thrown or dropped model (+8, its frame at model +4) while
// it falls (+0x150 set). On the first step (+0x154) it starts from the player's position (Addr6F8948_1D8030
// (0x1D8030)
// +0x14, GetPart40Vec40_13C308 (0x13C308)) at its own height. Gravity: velocity +0x144 += dt * -10, then the frame
// moves by velocity * dt, as a ray through the scene's world (GetField80_178E58 (0x178E58), QuerySegmentBsp_218558
// (0x218558)). On a hit it stops at the hit point and breaks apart away from the hit normal (ScatterPieces_14C110
// (0x14C110)); when something else takes it (AnyAccepts_13D660 (0x13D660)) it goes back and breaks apart against its
// velocity (made unit length: Dot3_1190B0 (0x1190B0)); either way it sends the 0x6B4780 notice (+0x20) and the
// 0x6B4740
// notice (+0x34, then cleared). It also breaks apart when it is more than the limit at 0x3384F0 above or below the
// player. Then the frame is updated (LinkIntoList731084_2264B8 (0x2264B8)) and the 0x6B4788 notice carries the model.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14BC58, UpdateFalling_14BC58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const uint32_t model = g.ld32(obj + 0x8);
    if (model == 0)
    {
        retVoid(ctx); // v0: as it came in
        return;
    }
    const Frame frame(ctx, 0xD0);
    if (g.ld32(obj + 0x150) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t old = frame.at(0), step = frame.at(0x10), hit = frame.at(0x20), dir = frame.at(0x50);
    const uint32_t pair = frame.at(0x60);
    const uint32_t modelFrame = g.ld32(model + 4), matrix = modelFrame + 0x10, pos = matrix + 0x30;
    const uint32_t kNone = 0x701A70u; // the empty handle
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    copy3(old, pos);
    if (g.ld32(obj + 0x154) != 0)
    {
        // the first step starts at the player, at its own height
        const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
        const float height = g.ldf(old + 4);
        if (player != 0)
        {
            call(rdram, ctx, runtime, 0x13C308u, {player, old});
            g.stf(old + 4, height);
        }
        g.st32(obj + 0x154, 0);
    }
    g.stf(obj + 0x144, FPU_ADD_S(g.ldf(obj + 0x144), FPU_MUL_S(dt, -10.0f)));
    copy3(step, obj + 0x140);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(step + o, FPU_MUL_S(g.ldf(step + o), dt));
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(pos + o, FPU_ADD_S(g.ldf(pos + o), g.ldf(step + o)));
    setReg64(ctx, 7, g.ld64(obj + 0x140)); // a3: left by the copy
    const uint32_t world = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xC)});
    // sends the notice through the handle at `handleAt` with data
    auto notice = [&](uint32_t handleAt, uint32_t data) {
        const uint32_t handle = g.ld32(handleAt);
        if (handle == g.ld32(kNone) || g.ld32(handle) == 0)
            return false;
        g.st32(pair + 0, handle);
        g.st32(pair + 4, data);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
        return true;
    };
    // the 0x6B4740 notice with +0x34, which is cleared
    auto dropNotice = [&]() {
        notice(0x6B4740u, g.ld32(obj + 0x34));
        g.st32(obj + 0x34, 0);
    };
    // breaks apart against the velocity
    auto breakAgainstVelocity = [&]() {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dir + o, -g.ldf(obj + 0x140 + o));
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        const float len = FPU_SQRT_S(ctx->f[0]);
        ctx->f[3] = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            ctx->f[3] = FPU_DIV_S(1.0f, len);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dir + o, FPU_MUL_S(g.ldf(dir + o), ctx->f[3]));
        call(rdram, ctx, runtime, 0x14C110u, {obj, dir});
    };
    if (call(rdram, ctx, runtime, 0x218558u, {world, old, pos, hit}) == 1)
    {
        copy3(pos, hit);
        copy3(dir, hit + 0x10); // away from the hit normal
        setReg(ctx, 6, g.ld32(hit + 0x18)); // a2: left by the copy
        call(rdram, ctx, runtime, 0x14C110u, {obj, dir});
        notice(0x6B4780u, g.ld32(obj + 0x20));
        dropNotice();
    }
    else
    {
        setReg(ctx, 5, pos);
        if (call(rdram, ctx, runtime, 0x13D660u, {old}) != 0)
        {
            copy3(pos, old);
            setReg64(ctx, 7, g.ld64(obj + 0x140)); // a3: left by the copy
            breakAgainstVelocity();
            setReg(ctx, 6, g.ld32(obj + 0x20)); // a2: left
            notice(0x6B4780u, g.ld32(obj + 0x20));
            dropNotice();
        }
    }
    // too far above or below the player: break apart
    if (g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14) != 0)
    {
        const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
        const uint32_t playerPos = call(rdram, ctx, runtime, 0x13C330u, {player});
        const float gap = FPU_ABS_S(FPU_SUB_S(g.ldf(playerPos + 4), g.ldf(pos + 4)));
        if (setCC(ctx, FPU_C_LT_S(g.ldf(0x3384F0u), gap)))
        {
            setReg(ctx, 6, g.ld32(obj + 0x148)); // a2: left by the copy
            breakAgainstVelocity();
            notice(0x6B4780u, g.ld32(obj + 0x20));
            dropNotice();
        }
    }
    call(rdram, ctx, runtime, 0x2264B8u, {modelFrame});
    const uint32_t last = g.ld32(0x6B4788u);
    if (last == g.ld32(kNone))
    {
        ret(ctx, 0x6B0000u); // v0: left from a lui
        return;
    }
    if (g.ld32(last) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(dir + 0, last);
    g.st32(dir + 4, g.ld32(obj + 0x8));
    call(rdram, ctx, runtime, 0x1FF460u, {dir});
    retVoid(ctx);
}
