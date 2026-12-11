// 0x2EA348 IopStreamQueryB (dev, unused, req): sends the 0xC0-byte request {dev->+0x1044, 3, req->+8} at 0x70E480 to the IOP and
// stores the reply word +0xC (read uncached) in req->+0xC; the send flushes the buffer (0x321B90), then 0x2E8E00(gp-0x737C, buf, 0xC0, 0x3C,
// t0 = 0, t1 = 0x321210(), t2 = 0, t3 = 0) runs between 0x321210 and 0x321240; returns dev
#include "decomp_d.h"

PS2X_DECOMP(0x2EA348, IopStreamQueryB, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dev64 = reg64(ctx, 4);
    const uint32_t dev = static_cast<uint32_t>(dev64), out = arg(ctx, 2);
    const uint32_t buf = 0x70E480u, uncached = buf | 0x20000000u;
    g.st32(buf, g.ld32(dev + 0x1044));
    g.st32(buf + 4, 3u);
    g.st32(buf + 8, g.ld32(out + 8));
    jal(rdram, ctx, runtime, 0x321B90u, {buf, buf + 0xBF});
    jal(rdram, ctx, runtime, 0x321210u);
    setReg64(ctx, 9, reg64(ctx, 2));
    setReg(ctx, 8, 0);
    setReg(ctx, 10, 0);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {g.ld32(0x6BB070u - 0x737Cu), buf, 0xC0u, 0x3Cu});
    jal(rdram, ctx, runtime, 0x321240u);
    const uint32_t reply = g.ld32(uncached + 0xC);
    g.st32(out + 0xC, reply);
    setReg64(ctx, 2, dev64);
    retVoid(ctx);
}
