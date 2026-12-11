// 0x2E9FE0 SetupStreamDevice (dev, unused, desc): with a description, copies its mode (+4) and four settings (+0x14..+0x20) into dev->+0x40..,
// the file name (+0) to dev + 0x64 for mode 1, its 16-byte key (+0xC) to dev + 0x1E4 and the second name (+0x10) to dev + 0x164
// (their IOP-side addresses dev->+0x1040 + 0x1A4 / + 0x124 are kept, or 0 when absent), then 0x2EDC80(dev + 0x2C0, desc) and
// +0x2C8 = dev->+0x1040; without one just 0x2EDC80(dev + 0x2C0, 0); returns dev
#include "decomp_d.h"

PS2X_DECOMP(0x2E9FE0, SetupStreamDevice, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dev64 = reg64(ctx, 4), desc64 = reg64(ctx, 6);
    const uint32_t dev = static_cast<uint32_t>(dev64), desc = static_cast<uint32_t>(desc64), s = dev + 0x40;
    if (desc64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2EDC80u, {dev + 0x2C0, 0u});
        setReg64(ctx, 2, dev64);
        retVoid(ctx);
        return;
    }
    g.st32(s + 4, g.ld32(desc + 4));
    g.st32(s + 0x14, g.ld32(desc + 0x14));
    g.st32(s + 0x18, g.ld32(desc + 0x18));
    g.st32(s + 0x1C, g.ld32(desc + 0x1C));
    g.st32(s + 0x20, g.ld32(desc + 0x20));
    if (g.ld32(desc + 4) == 1)
        jal(rdram, ctx, runtime, 0x3129C8u, {dev + 0x64, g.ld32(desc)});
    const uint32_t key = g.ld32(desc + 0xC);
    if (key == 0)
        g.st32(s + 0xC, 0);
    else
    {
        const uint64_t k0 = g.ldu64(key), k1 = g.ldu64(key + 8);
        g.stu64(dev + 0x1E4, k0);
        g.stu64(dev + 0x1EC, k1);
        g.st32(s + 0xC, g.ld32(dev + 0x1040) + 0x1A4);
    }
    const uint32_t name2 = g.ld32(desc + 0x10);
    if (name2 == 0)
        g.st32(s + 0x10, 0);
    else
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {s + 0x124, name2});
        g.st32(s + 0x10, g.ld32(dev + 0x1040) + 0x124);
    }
    setReg(ctx, 4, dev + 0x2C0);
    setReg64(ctx, 5, desc64);
    jal(rdram, ctx, runtime, 0x2EDC80u);
    g.st32(dev + 0x2C8, g.ld32(dev + 0x1040));
    setReg64(ctx, 2, dev64);
    retVoid(ctx);
}
