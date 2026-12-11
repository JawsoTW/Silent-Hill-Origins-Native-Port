// 0x152148 SelectEntryAndRefresh_152148(item): main = the object at 0x33830C; main->+0x198 = the second word of
// entry item->+0xC of the 8-byte table at 0x338598; func_180F38 (0x180F38)(main, index * 8), then func_1F35C0
// (0x1F35C0); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x152148, SelectEntryAndRefresh_152148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(arg(ctx, 0) + 0xC) << 3;
    const uint32_t main = g.ld32(0x33830Cu);
    const uint32_t value = g.ld32(0x338598u + offset + 4);
    setReg(ctx, 2, 0x338598u + offset);
    setReg(ctx, 3, value);
    g.st32(main + 0x198, value);
    call(rdram, ctx, runtime, 0x180F38u, {main, offset});
    call(rdram, ctx, runtime, 0x1F35C0u);
    retVoid(ctx);
}
