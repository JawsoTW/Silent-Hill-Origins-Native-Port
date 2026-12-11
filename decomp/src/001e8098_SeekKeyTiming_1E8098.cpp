// 0x1E8098 SeekKeyTiming_1E8098(anim, ?, state): like 0x1E7EC8 but for the key at the current time: frame =
// trunc(*(*state + 0x12C) * 24), clamped to the last key (count +0x10 - 1, also for a negative frame). Sets the
// in part +0x3C/+0x30/+0x2C (kept when the key's in time +0x24 is 1 or more, starting at +0x24; else 1/(24 t), or
// for a time under 0.001 the frames left to the key's end +0x34, or the whole count when that is -1 with +0x3C = 0)
// and the out part +0x40/+0x34 from +0x28, and +0x44/+0x48 = the key's +0x2C/+0x30 / 24.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E8098, SeekKeyTiming_1E8098, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), state = arg(ctx, 2);
    const float perFrame = asFloat(0x3D2AAAABu); // 1/24
    const float tiny = asFloat(0x3A83126Fu);      // 0.001
    const int32_t frame = cvtWS(FPU_MUL_S(g.ldf(g.ld32(state) + 0x12Cu), 24.0f));
    setReg(ctx, 7, static_cast<uint32_t>(frame));
    const int32_t lastKey = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const int32_t index = (frame < 0 || lastKey < frame) ? lastKey : frame;
    const uint32_t slot = g.ld32(anim + 0x18u) + static_cast<uint32_t>(index) * 4u;
    const uint32_t key = g.ld32(slot);
    setReg(ctx, 5, key);
    uint32_t v0 = slot;
    const float in = g.ldf(key + 0x24u);
    const float outTime = g.ldf(key + 0x28u);
    if (FPU_C_OLE_S(1.0f, in))
    {
        g.stf(state + 0x3Cu, in);
        g.stf(state + 0x2Cu, g.ldf(state + 0x24u));
        g.st32(state + 0x30u, 0);
    }
    else
    {
        g.stf(state + 0x3Cu, 1.0f);
        float speed;
        if (!FPU_C_OLT_S(in, tiny))
            speed = FPU_MUL_S(FPU_DIV_S(1.0f, in), perFrame);
        else
        {
            const int32_t end = static_cast<int32_t>(g.ld32(key + 0x34u));
            if (end == -1)
            {
                v0 = 0xFFFFFFFFu;
                g.st32(state + 0x3Cu, 0);
                speed = FPU_MUL_S(perFrame, static_cast<float>(static_cast<int32_t>(g.ld32(anim + 0x10u))));
            }
            else
            {
                g.stf(state + 0x38u, g.ldf(state + 0x24u));
                v0 = static_cast<uint32_t>(end) - static_cast<uint32_t>(frame);
                speed = FPU_MUL_S(perFrame, static_cast<float>(static_cast<int32_t>(v0)));
            }
        }
        g.stf(state + 0x30u, speed);
        g.stf(state + 0x2Cu, FPU_ADD_S(g.ldf(state + 0x38u), g.ldf(state + 0x30u)));
    }
    if (FPU_C_OLE_S(1.0f, outTime))
    {
        g.stf(state + 0x40u, outTime);
        g.st32(state + 0x34u, 0);
    }
    else
    {
        const float rate = FPU_C_OLT_S(outTime, tiny) ? 0.0f : FPU_DIV_S(1.0f, outTime);
        g.st32(state + 0x40u, 0);
        g.stf(state + 0x34u, FPU_MUL_S(rate, perFrame));
    }
    ctx->f[0] = FPU_MUL_S(g.ldf(key + 0x2Cu), perFrame);
    g.stf(state + 0x44u, ctx->f[0]);
    ctx->f[1] = FPU_MUL_S(g.ldf(key + 0x30u), perFrame);
    g.stf(state + 0x48u, ctx->f[1]);
    ctx->f[2] = perFrame;
    ctx->f[3] = 1.0f;
    ret(ctx, v0);
}
