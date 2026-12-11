// 0x1C4CE0 Event_1C4CE0(obj, kind): kinds other than 0, 6 and 7 go to the base 0x1AE9B0(obj, kind). Kind 0 with
// +0x2DC set goes to 0x1AE9B0(obj, 0). Otherwise: on = 0x1C4DB0(obj) ^ 1, 0x1C4E80(obj, on), 0x1C4F48(obj, on),
// and when the list at 0x6B43E0 is not the one at 0x701A70 and its first word is set, 0x1FF460(&{list, 0}).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4CE0, Event_1C4CE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31)); // the prologue's saves (a callee gets frame.at(0))
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    const uint32_t obj = arg(ctx, 0);
    const uint64_t kind = reg64(ctx, 5);
    if (kind != 0 && kind != 6)
    {
        setReg(ctx, 2, 7);
        if (kind != 7)
        {
            call(rdram, ctx, runtime, 0x1AE9B0u, {obj});
            retVoid(ctx);
            return;
        }
    }
    const uint32_t started = g.ld32(obj + 0x2DCu);
    setReg(ctx, 2, started);
    if (started != 0 && kind == 0)
    {
        call(rdram, ctx, runtime, 0x1AE9B0u, {obj, 0u});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1C4DB0u, {obj});
    const uint64_t on = reg64(ctx, 2) ^ 1u; // xori on the whole register
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, on);
    call(rdram, ctx, runtime, 0x1C4E80u, {});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, on);
    call(rdram, ctx, runtime, 0x1C4F48u, {});
    const uint32_t list = g.ld32(0x6B43E0u);
    const uint32_t empty = g.ld32(0x701A70u);
    setReg(ctx, 3, list);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 2, empty);
    if (list == empty)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t first = g.ld32(list);
    setReg(ctx, 2, first);
    if (first == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(frame.at(0), list);
    g.st32(frame.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    retVoid(ctx);
}
