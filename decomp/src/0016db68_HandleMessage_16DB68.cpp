// 0x16DB68 HandleMessage_16DB68(obj, msg): unless a message box is open (func_1AE480 0x1AE480), the message obj->+0x44
// registers 0x6F8898 on the list +0x38 (Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000), calls SetGlobal339CEC
// (0x1D75F8; +0x5C = 1) when Global339CE0 (0x1D7550) is set, and opens the box "msg_box_ok" (0x694DB0) for obj->+0x54
// (func_1AD780 0x1AD780, into +0x58; SetFloat18 0x1AE3F0 with 0.3). The message 0x6F8898 unregisters it, calls
// ClearIfZero_339CEC (0x1D75D8) when +0x5C is set and plays the sound ref +0x4C (NotifyAndRelease 0x1FF460 on the
// stack pair {ref, 0}) when it is not the empty ref 0x701A70 and is live.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16DB68, HandleMessage_16DB68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t id = g.ld32(arg(ctx, 1));
    const Frame frame(ctx, 0x50);
    const uint32_t pair = frame.at(0x10);
    constexpr uint32_t kOk = 0x6F8898u;
    setReg(ctx, 5, id);
    setReg(ctx, 3, 0x700000u);
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1AE480u);
        if (reg64(ctx, 2) != 0)
            return retVoid(ctx);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, kOk, 0, 0x8000u});
        call(rdram, ctx, runtime, 0x1D7550u);
        if (reg64(ctx, 2) != 0)
        {
            call(rdram, ctx, runtime, 0x1D75F8u);
            g.st32(obj + 0x5C, 1);
        }
        g.st32(frame.at(0), 0);
        const uint32_t box =
            call(rdram, ctx, runtime, 0x1AD780u, {g.ld32(obj + 0x54), 0x694DB0u, 0, 0, 0, 0, 0, 0}); // "msg_box_ok"
        ctx->f[12] = std::bit_cast<float>(0x3E99999Au); // 0.3
        g.st32(obj + 0x58, box);
        call(rdram, ctx, runtime, 0x1AE3F0u, {box});
        return retVoid(ctx);
    }
    const uint32_t ok = g.ld32(kOk);
    setReg(ctx, 2, ok);
    if (id != ok)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x1AE480u);
    if (reg64(ctx, 2) != 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, kOk});
    if (g.ld32(obj + 0x5C) != 0)
        call(rdram, ctx, runtime, 0x1D75D8u);
    setReg(ctx, 3, 0x700000u);
    const uint32_t ref = g.ld32(obj + 0x4C), empty = g.ld32(0x701A70u);
    setReg(ctx, 4, ref);
    setReg(ctx, 2, empty);
    if (ref == empty)
        return retVoid(ctx);
    setReg(ctx, 2, pair);
    if (g.ld32(ref) == 0)
        return retVoid(ctx);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    setReg(ctx, 4, pair);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
