// 0x16BCE8 PollFlags74(obj): asks the sound handle at the word 0x6CBDA8 for its current flags (func_1FF460
// (0x1FF460)(&{handle, 0}) fills in the second word; skipped for the "none" handle at 0x701A70 or when handle->+0
// is 0, then the flags are 0). Stores them at obj->+0x74 and returns 1 when a flag that was not set before is set
// now and also in the mask obj->+0x88.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16BCE8, PollFlags74, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t handle = g.ld32(0x6CBDA8u);
    g.st32(frame.at(0), handle);
    g.st32(frame.at(4), 0);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    const uint32_t before = g.ld32(obj + 0x74);
    const uint32_t now = g.ld32(frame.at(4));
    const uint32_t mask = g.ld32(obj + 0x88);
    g.st32(obj + 0x74, now);
    setReg(ctx, 3, ~before);
    ret(ctx, (now & ~before & mask) != 0 ? 1u : 0u);
}
