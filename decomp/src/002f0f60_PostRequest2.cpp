// 0x2F0F60 PostRequest2 (file, x): posts request 2 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 when the
// handle h = 0x2F7F78(file) is negative; under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is
// pending already (0x70F104); else 0x70F100 = h, +0xC = x, +4 = 2, signals 0x70F624 (the thread) and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F0F60, PostRequest2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 1);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    const uint32_t thread = g.ld32(0x70F624u);
    g.st32(0x70F100u, h);
    g.st32(0x70F10Cu, x);
    g.st32(0x70F104u, 2);
    jal(rdram, ctx, runtime, 0x321340u, {thread});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
