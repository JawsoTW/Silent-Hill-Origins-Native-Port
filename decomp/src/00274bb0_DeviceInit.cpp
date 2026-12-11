// 0x274BB0 DeviceInit(device, count, name, argument): 2 when 0x273760(device) fails, 6 when 0x2737B8(name) says the
// name is taken. Else copies the name to +0x50 (RwEngineInstance strcpy +0xCC), sets count (+4), clears +0x10, and
// for each of the count files (the device's +0x14 gives file i) sets the file's +0x38 = 1 and +0x30 = the device's
// +0x10. Clears +0xC, then 0x2750B0(device, argument); when that gives 1: +0x24 = 0, state +8 = 2, +0x20 = 0.
// Returns what 0x2750B0 gave.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274BB0, DeviceInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t device = arg(ctx, 0), name = arg(ctx, 2), argument = arg(ctx, 3);
    const int32_t count = static_cast<int32_t>(arg(ctx, 1));
    if (call(rdram, ctx, runtime, 0x273760u, {device}) == 0)
        return ret(ctx, 2);
    if (call(rdram, ctx, runtime, 0x2737B8u, {name}) != 0)
        return ret(ctx, 6);
    call(rdram, ctx, runtime, g.ld32(0x731094u), {device + 0x50u, name});
    g.st32(device + 4u, static_cast<uint32_t>(count));
    g.st32(device + 0x10u, 0);
    // the game unrolls this by four, which sets the order of its loads and stores (a file can sit on the device):
    // a lone call (the count % 4 first ones) reads +0x10, then stores +0x38 and +0x30; in a group of four the
    // 2nd-4th calls jump through a2 (the function, read before the previous file's +0x30 / +0x38 stores)
    auto open = [&](int32_t i, uint32_t fn) {
        return call(rdram, ctx, runtime, fn, {device, static_cast<uint32_t>(i)});
    };
    auto finish = [&](uint32_t file) {
        const uint32_t owner = g.ld32(device + 0x10u);
        g.st32(file + 0x38u, 1);
        g.st32(file + 0x30u, owner);
    };
    int32_t i = 0;
    if (count > 0)
    {
        for (const int32_t extra = count & 3; i < extra; ++i)
            finish(open(i, g.ld32(device + 0x14u)));
        while (i < count)
        {
            uint32_t file = open(i, g.ld32(device + 0x14u));
            for (int32_t k = 1; k < 4; ++k)
            {
                const uint32_t owner = g.ld32(device + 0x10u), fn = g.ld32(device + 0x14u);
                g.st32(file + 0x30u, owner);
                g.st32(file + 0x38u, 1);
                setReg(ctx, 6, fn);
                file = open(i + k, fn);
            }
            finish(file);
            i += 4;
        }
    }
    g.st32(device + 0xCu, 0);
    const uint32_t result = call(rdram, ctx, runtime, 0x2750B0u, {device, argument});
    if (result == 1)
    {
        g.st32(device + 0x24u, 0);
        g.st32(device + 8u, 2);
        g.st32(device + 0x20u, 0);
    }
    return ret(ctx, result);
}
