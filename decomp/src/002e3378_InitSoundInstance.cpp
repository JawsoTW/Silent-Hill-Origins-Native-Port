// 0x2E3378 InitSoundInstance (s): s->+0x50 = 0; s->+0x4C = 0x2DC230(1, s->+0x34, 0x30806) (0 gives 0); when s->+0x30 is 0, copies the
// 28 bytes at +0x10 to +0x2C; returns s
#include "decomp_d.h"

PS2X_DECOMP(0x2E3378, InitSoundInstance, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    g.st32(s + 0x50, 0);
    const uint32_t h = jal(rdram, ctx, runtime, 0x2DC230u, {1u, g.ld32(s + 0x34), 0x30806u});
    g.st32(s + 0x4C, h);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(s + 0x30) == 0)
    {
        const uint64_t d0 = g.ldu64(s + 0x10), d1 = g.ldu64(s + 0x18), d2 = g.ldu64(s + 0x20);
        const uint32_t w = g.ld32(s + 0x28);
        g.stu64(s + 0x2C, d0);
        g.stu64(s + 0x34, d1);
        g.stu64(s + 0x3C, d2);
        g.st32(s + 0x44, w);
    }
    setReg64(ctx, 2, s64);
    retVoid(ctx);
}
