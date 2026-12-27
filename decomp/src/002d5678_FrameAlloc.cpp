// 0x2D5678 AllocAlignedWorkBuffer (size, ...): takes size bytes (rounded up to 16) from the frame heap whose top is at gp-0x74F4, when it stays
// below 0x70004000; when that fails (or the top was 0) falls back to 0x2B4AD0 (a3 = the top, t0 = 0, as the game leaves them)
#include "decomp_d.h"
#include "ps2x_work_12413.h" // port 12413

PS2X_DECOMP(0x2D5678, AllocAlignedWorkBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), size = arg(ctx, 0);
    const uint32_t top = g.ld32(gp - 0x74F4);
    uint32_t block = 0;
    if (!ps2x_work_12413::heapOnly() && !(0x70004000u < top + size)) // port 12413: always the heap while 12409 is on
    {
        block = top;
        g.st32(gp - 0x74F4, top + ((size + 0xF) & ~0xFu));
    }
    if (block != 0)
    {
        ret(ctx, block);
        return;
    }
    setReg(ctx, 7, top);
    setReg64(ctx, 8, 0);
    jal(rdram, ctx, runtime, 0x2B4AD0u);
    retVoid(ctx);
}
