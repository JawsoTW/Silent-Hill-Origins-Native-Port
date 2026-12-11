// 0x2F9878 StartCommand2F9010 (obj, addr, value): cmd = obj->+0x40: cmd->+0xC4 = 1, +0xEC = (addr & 0x0FFFFFFF) | 0x20000000 (an
// uncached address), +0xF8 = value, +0xF0 = +0xF4 = 0; then 0x2F9010(obj, that address, value, cmd)
#include "decomp_d.h"

PS2X_DECOMP(0x2F9878, StartCommand2F9010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    const uint32_t cmd = g.ld32(obj + 0x40);
    const uint32_t uncached = (arg(ctx, 1) & 0x0FFFFFFFu) | 0x20000000u;
    g.st32(cmd + 0xC4, 1);
    g.st32(cmd + 0xEC, uncached);
    g.st32(cmd + 0xF8, value);
    g.st32(cmd + 0xF0, 0);
    g.st32(cmd + 0xF4, 0);
    jal(rdram, ctx, runtime, 0x2F9010u, {obj, uncached, value, cmd});
    retVoid(ctx);
}
