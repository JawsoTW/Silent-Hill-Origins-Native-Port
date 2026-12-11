// 0x170540 HandleMessage_170540(obj, msg): after DoNothing_13C2F0 (0x13C2F0): for the message (+0xEC)->+0 with a
// receiver +0xD0 and data msg->+4, works out a value by the data's kind (+0x1C: 1 or 2 call obj's virtual +0x48 / +0x40
// (through obj->+0x34) with data + 4, else 0) and passes (data->+0, value) to the receiver's virtual +0x10. The
// messages +0xD4 / +0xDC log 0x6952D8 / 0x6952F0 (VarArgsStub16A060 0x16A060) and set / clear +0xE4; the names
// 0x6BF880 / 0x6BF888 set / clear +0xE8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170540, HandleMessage_170540, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    // a virtual call: this = base + the halfword at vtable + entry, the function at vtable + entry + 4
    const auto virtualCall = [&](uint32_t base, uint32_t vtable, uint32_t entry) {
        const uint32_t self = base + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + entry))));
        setReg(ctx, 3, vtable);
        setReg(ctx, 4, self);
        return call(rdram, ctx, runtime, g.ld32(vtable + entry + 4));
    };
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (const uint32_t key = g.ld32(obj + 0xEC); key != 0 && g.ld32(msg) == g.ld32(key))
    {
        const uint32_t receiver = g.ld32(obj + 0xD0), data = g.ld32(msg + 4);
        setReg(ctx, 2, 1);
        if (receiver != 0 && data != 0)
        {
            const int32_t kind = static_cast<int32_t>(g.ld32(data + 0x1C));
            uint32_t value = 0;
            if (kind == 1 || kind == 2)
            {
                setReg(ctx, 5, data + 4);
                value = virtualCall(obj, g.ld32(obj + 0x34), kind == 1 ? 0x48u : 0x40u);
            }
            const uint32_t target = g.ld32(obj + 0xD0);
            setReg(ctx, 5, g.ld32(data));
            setReg(ctx, 6, value);
            setReg(ctx, 7, target);
            virtualCall(target, g.ld32(target + 4), 0x10);
        }
    }
    if (g.ld32(msg) == g.ld32(obj + 0xD4))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x6952D8u, 0});
        g.st32(obj + 0xE4, 1);
    }
    if (g.ld32(msg) == g.ld32(obj + 0xDC))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x6952F0u, 0});
        g.st32(obj + 0xE4, 0);
    }
    if (g.ld32(msg) == g.ld32(0x6BF880u))
        g.st32(obj + 0xE8, 1);
    const uint32_t id = g.ld32(msg), off = g.ld32(0x6BF888u);
    setReg(ctx, 3, off);
    setReg(ctx, 4, id);
    if (id == off)
        g.st32(obj + 0xE8, 0);
    ret(ctx, 0x6C0000u);
}
