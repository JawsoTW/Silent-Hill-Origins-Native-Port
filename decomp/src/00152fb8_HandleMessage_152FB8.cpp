// 0x152FB8 HandleMessage_152FB8(obj, msg): after DoNothing_13C2F0 (0x13C2F0), the message obj->+0x58 starts the
// panel (Start_153108 0x153108; with +0x48 set the game first asks the message "GameMessageActiv..." 0x692670 for
// +0x84 through FindOrCreate_6B4144 0x1F48D0 / FindOrAddByName 0x1F4F58 / Call1F5340Kind1 0x1F4D20, but starts it
// either way). While +0x44 is set: SetGlobal339CEC (0x1D75F8) unless GetWord_339CE8 (0x1D7688) is 1; the messages
// 0x6F8880 / 0x6F8898 add msg->+4->+4 to the time +0x88 and call UpdateSound_153C30 (0x153C30); 0x6F8918 calls
// func_152C98 (0x152C98)(obj, msg->+4->+0xC).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x152FB8, HandleMessage_152FB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(msg) == g.ld32(obj + 0x58))
    {
        if (g.ld32(obj + 0x48) != 0)
        {
            g.st32(frame.at(0), 0);
            const uint32_t value = g.ld32(obj + 0x84);
            if (const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u); root != 0)
            {
                if (const uint32_t message = call(rdram, ctx, runtime, 0x1F4F58u, {root, 0x692670u, 0}); message != 0)
                    call(rdram, ctx, runtime, 0x1F4D20u, {message, value, frame.at(0)});
                else
                    setReg(ctx, 4, 0);
            }
            else
                setReg(ctx, 4, 0);
        }
        call(rdram, ctx, runtime, 0x153108u, {obj});
    }
    if (g.ld32(obj + 0x44) == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x1D7688u);
    if (reg64(ctx, 2) != 1)
        call(rdram, ctx, runtime, 0x1D75F8u);
    setReg(ctx, 3, 0x700000u);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 4, id);
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        const uint32_t data = g.ld32(msg + 4);
        ctx->f[1] = g.ldf(data + 4);
        ctx->f[0] = add_s(g.ldf(obj + 0x88), ctx->f[1]);
        g.stf(obj + 0x88, ctx->f[0]);
        call(rdram, ctx, runtime, 0x153C30u, {obj});
        return retVoid(ctx);
    }
    const uint32_t other = g.ld32(0x6F8918u);
    setReg(ctx, 3, other);
    setReg(ctx, 2, 0x700000u);
    if (id != other)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x152C98u, {obj, g.ld32(g.ld32(msg + 4) + 0xC)});
    retVoid(ctx);
}
