// 0x1E7EC8 SetKeyTiming_1E7EC8(anim, ?, state, keep): from the first key (*(anim+0x18)[0]; [count - 1] when the
// count +0x10 is 0 or less) sets the state's in/out speeds at 24 frames a second: +0x3C/+0x30 from the key's in
// time +0x24 (kept when 1 or more, else 1 with speed 1/(24 t); a time under 0.001 uses the key's frame count +0x34,
// or the whole count when that is -1) and +0x40/+0x34 likewise from +0x28; +0x44/+0x48 = the key's +0x2C/+0x30 / 24.
// Clears +0x24/+0x28/+0x2C/+0x38 first. Unless keep is set it then clears +4 and starts it (0x1ECDA0(state)).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E7EC8, SetKeyTiming_1E7EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), state = arg(ctx, 2), keep = arg(ctx, 3);
    const float perFrame = asFloat(0x3D2AAAABu); // 1/24
    const float tiny = asFloat(0x3A83126Fu);      // 0.001
    g.st32(state + 0x24u, 0);
    g.st32(state + 0x28u, 0);
    g.st32(state + 0x2Cu, 0);
    g.st32(state + 0x38u, 0);
    const int32_t last = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const int32_t index = last > -1 ? 0 : last;
    const uint32_t keys = g.ld32(anim + 0x18u);
    const uint32_t slot = keys + static_cast<uint32_t>(index) * 4u;
    const uint32_t key = g.ld32(slot);
    uint32_t v0 = slot;
    const float in = g.ldf(key + 0x24u);
    float out = g.ldf(key + 0x28u);
    if (FPU_C_OLE_S(1.0f, in))
    {
        g.stf(state + 0x3Cu, in);
        g.st32(state + 0x30u, 0);
    }
    else
    {
        g.stf(state + 0x3Cu, 1.0f);
        if (!FPU_C_OLT_S(in, tiny))
        {
            const float speed = FPU_MUL_S(FPU_DIV_S(1.0f, in), perFrame);
            g.stf(state + 0x30u, speed);
            g.stf(state + 0x2Cu, FPU_ADD_S(speed, g.ldf(state + 0x24u)));
        }
        else
        {
            v0 = g.ld32(key + 0x34u);
            const float start = g.ldf(state + 0x24u);
            if (static_cast<int32_t>(v0) == -1)
            {
                g.stf(state + 0x3Cu, start);
                g.stf(state + 0x30u, FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld32(anim + 0x10u))), perFrame));
            }
            else
            {
                g.stf(state + 0x38u, start);
                const float length = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld32(key + 0x34u))), perFrame);
                g.stf(state + 0x30u, length);
                g.stf(state + 0x2Cu, FPU_ADD_S(length, start));
            }
        }
    }
    if (FPU_C_OLE_S(1.0f, out))
    {
        g.stf(state + 0x40u, out);
        g.st32(state + 0x34u, 0);
    }
    else
    {
        out = FPU_C_OLT_S(out, tiny) ? 0.0f : FPU_DIV_S(1.0f, out);
        g.st32(state + 0x40u, 0);
        g.stf(state + 0x34u, FPU_MUL_S(out, perFrame));
    }
    ctx->f[0] = FPU_MUL_S(g.ldf(key + 0x2Cu), perFrame);
    g.stf(state + 0x44u, ctx->f[0]);
    ctx->f[1] = FPU_MUL_S(g.ldf(key + 0x30u), perFrame);
    ctx->f[2] = perFrame;
    ctx->f[3] = out;
    g.stf(state + 0x48u, ctx->f[1]);
    setReg(ctx, 4, keys);
    setReg(ctx, 5, anim);
    setReg(ctx, 8, 0xFFFFFFFFu);
    if (keep != 0)
    {
        setReg(ctx, 3, key);
        ret(ctx, v0);
        return;
    }
    g.st32(state + 4u, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1ECDA0u, {state})), retVoid(ctx));
}
