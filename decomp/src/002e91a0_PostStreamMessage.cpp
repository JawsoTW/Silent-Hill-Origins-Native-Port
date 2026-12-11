// 0x2E91A0 PostStreamMessage (msg): unless the queue is full (count at gp-0x738C not below the read index at gp-0x7390 + 128; then 0),
// copies the 0x30-byte msg into slot count % 128 of the ring at 0x709400 (memcpy 0x1D7F70, a3 = 0x709400), count += 1, and
// returns 0x321350(the semaphore at gp-0x6F88) (iSignalSema)
#include "decomp_d.h"

PS2X_DECOMP(0x2E91A0, PostStreamMessage, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), msg = arg(ctx, 0);
    const int32_t limit = static_cast<int32_t>(g.ld32(gp - 0x7390)) + 0x80;
    if (!(static_cast<int32_t>(g.ld32(gp - 0x738C)) < limit))
    {
        ret(ctx, 0);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(gp - 0x738C));
    g.st32(gp - 0x738C, g.ld32(gp - 0x738C) + 1);
    const int32_t slot = count - ((count < 0 ? count + 0x7F : count) >> 7 << 7);
    setReg(ctx, 7, 0x709400u);
    jal(rdram, ctx, runtime, 0x1D7F70u, {static_cast<uint32_t>(slot) * 0x30u + 0x709400u, msg, 0x30u});
    jal(rdram, ctx, runtime, 0x321350u, {g.ld32(gp - 0x6F88)});
    retVoid(ctx);
}
