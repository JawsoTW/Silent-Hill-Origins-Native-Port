// 0x2D5608 AllocWorkBuffer (size): bump allocator in the scratchpad: if top (gp-0x74F4 word) + size fits below 0x70004000, top
// moves up by size rounded to 16 and the old top is returned; otherwise (or if the old top was 0) the alloc hook
// (0x7310D0)(size) is called and its result returned
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
#include "ps2x_work_12413.h" // port 12413

PS2X_DECOMP(0x2D5608, AllocWorkBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t size = arg(ctx, 0);
    const uint32_t topVar = reg(ctx, 28) - 0x74F4;
    const uint32_t top = g.ld32(topVar);
    uint32_t block = 0;
    if (!ps2x_work_12413::heapOnly() && !(0x70004000u < top + size)) // port 12413: always the heap while 12409 is on
    {
        block = top;
        g.st32(topVar, top + ((size + 0xF) & ~0xFu));
    }
    if (block != 0)
    {
        ret(ctx, block);
        return;
    }
    // the hook also sees a2 = the old top and a3 = 0, as the game leaves them
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(kAllocHook), {size, arg(ctx, 1), top, 0u})), retVoid(ctx));
}
