// 0x272ED8 FileOpen272ED8(path, mode, a, b) (PS2 file layer): finds the path's device (0x273060); none gives NULL.
// Under the global lock (gp-0x7080; 0x321360 / 0x321340) the first of the device's slots (count +4, slot getter
// +0x14) in state 1 is taken (state 5). No free slot: errno-style code 8 (0x273A80 gives the record, +0x10), the
// 0x7053DC callback runs when set, NULL. Else mode bit 0x10, a slot with +0x30 set, or a device with +0x10 set store
// a and b (+0x48, +0x4C) with +0x40 = 2 (the device case also adds mode bit 0x10), and the device's open (+0x28)
// (device, slot, path, mode) runs: anything but 1 frees the slot again (state 1) and gives NULL; else the slot gets
// +0x34 = 2 and is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x272ED8, FileOpen272ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    const uint32_t path = arg(ctx, 0), mode = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3), gp = reg(ctx, 28);
    g.st32(frame.at(0), path);
    const uint32_t device = call(rdram, ctx, runtime, 0x273060u, {path, mode, a, b});
    setReg(ctx, 4, g.ld32(gp - 0x7080u)); // the branch's delay slot
    if (device == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x7080u)});
    uint32_t slot = 0;
    for (uint32_t i = 0;; ++i)
    {
        if (!(static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(device + 4u))))
        {
            setReg(ctx, 4, device);
            break;
        }
        const uint32_t s = call(rdram, ctx, runtime, g.ld32(device + 0x14u), {device, i});
        setReg(ctx, 3, s);
        if (g.ld32(s + 0x38u) == 1u)
        {
            g.st32(s + 0x38u, 5);
            slot = s;
            break;
        }
    }
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(gp - 0x7080u)});
    if (slot == 0)
    {
        const uint32_t record = call(rdram, ctx, runtime, 0x273A80u, {});
        setReg(ctx, 4, 8);
        g.st32(record + 0x10u, 8);
        const uint32_t callback = g.ld32(0x7053DCu);
        setReg(ctx, 3, callback);
        if (callback != 0)
            call(rdram, ctx, runtime, callback, {});
        return ret(ctx, 0);
    }
    uint32_t openMode = mode;
    if ((mode & 0x10u) != 0 || g.ld32(slot + 0x30u) != 0)
    {
        g.st32(slot + 0x48u, a);
        g.st32(slot + 0x40u, 2);
        g.st32(slot + 0x4Cu, b);
    }
    if (g.ld32(device + 0x10u) != 0)
    {
        g.st32(slot + 0x48u, a);
        g.st32(slot + 0x40u, 2);
        openMode = mode | 0x10u;
        g.st32(slot + 0x4Cu, b);
    }
    setReg(ctx, 2, 2);
    const uint32_t opened = call(rdram, ctx, runtime, g.ld32(device + 0x28u), {device, slot, g.ld32(frame.at(0)), openMode});
    setReg(ctx, 3, 1);
    if (opened != 1u)
    {
        g.st32(slot + 0x38u, 1);
        return ret(ctx, 0);
    }
    g.st32(slot + 0x34u, 2);
    return ret(ctx, slot);
}
