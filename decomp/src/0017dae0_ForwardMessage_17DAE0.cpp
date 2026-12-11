// 0x17DAE0 ForwardMessage_17DAE0(obj, msg): after the base handler func_13C2F0 (0x13C2F0), when obj->+0x58 is set
// and msg->+0 equals its first word, every item of the list obj->+0x48 (nodes {item, next}) is handed to the
// target msg->+4 through its virtual method at vtable +0x34 slot 0x80 (int16 delta at +0x80, method at +0x84) as
// (target + delta, item); then the target's method at slot 0x90 (delta +0x90, method +0x94) runs with (target +
// delta)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17DAE0, ForwardMessage_17DAE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t filter = g.ld32(obj + 0x58);
    if (filter == 0)
        return retVoid(ctx);
    const uint32_t want = g.ld32(filter), id = g.ld32(msg);
    setReg(ctx, 3, want);
    setReg(ctx, 2, id);
    if (id != want)
        return retVoid(ctx);
    const uint32_t target = g.ld32(msg + 4);
    for (uint32_t node = g.ld32(obj + 0x48); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t vtable = g.ld32(target + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x80));
        const uint32_t method = g.ld32(vtable + 0x84);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 5, g.ld32(node));
        setReg(ctx, 4, target + delta);
        call(rdram, ctx, runtime, method);
    }
    const uint32_t vtable = g.ld32(target + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x90));
    const uint32_t method = g.ld32(vtable + 0x94);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, target + delta);
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
