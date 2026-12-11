// 0x3042B0 ResizeWorkBuffer (obj, size): frees the old buffer (+0x20, with the free hook at 0x7310D4) and allocates size bytes (alloc hook
// 0x7310D0, flags 0x30409) as the new one (+0x20, size +0x24); returns it, or on failure reports error 0x80000013 (the
// record {1, 0x24A120(0x80000013, size)} to 0x24A068) and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3042B0, ResizeWorkBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t obj = arg(ctx, 0);
    const uint64_t size64 = reg64(ctx, 5);
    const uint32_t old = g.ld32(obj + 0x20);
    setReg(ctx, 4, old);
    if (old != 0)
    {
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u));
        g.st32(obj + 0x20, 0);
        g.st32(obj + 0x24, 0);
    }
    setReg64(ctx, 4, size64);
    setReg(ctx, 5, 0x30409);
    jal(rdram, ctx, runtime, g.ld32(0x7310D0u));
    const uint64_t buf = reg64(ctx, 2);
    g.st32(obj + 0x20, static_cast<uint32_t>(buf));
    if (buf != 0)
    {
        g.st32(obj + 0x24, static_cast<uint32_t>(size64));
        retVoid(ctx);
        return;
    }
    const uint32_t report = frame.at(0);
    g.st32(report, 1);
    setReg(ctx, 4, 0x80000013u);
    setReg64(ctx, 5, size64);
    jal(rdram, ctx, runtime, 0x24A120u);
    g.st32(report + 4, static_cast<uint32_t>(reg64(ctx, 2)));
    setReg(ctx, 4, report);
    jal(rdram, ctx, runtime, 0x24A068u);
    ret(ctx, 0);
}
