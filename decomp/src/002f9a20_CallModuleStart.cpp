// 0x2F9A20 CallModuleStart (module): like CallModuleHandler for the fixed entry 1 (index 1 kept in the 0x40-byte stack frame):
// handler = table +0x18, gp = table +0x20 for the call, handler(module, &index, table +0x1C, handler). Returns 1 always
#include "decomp_d.h"

PS2X_DECOMP(0x2F9A20, CallModuleStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t module = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    g.st32(frame.at(0), 1);
    if (module == 0) { ret(ctx, 1); return; }
    const uint32_t table = g.ld32(module + 0x40);
    if (table == 0) { ret(ctx, 1); return; }
    const uint32_t handler = g.ld32(table + 0x18);
    if (handler == 0) { ret(ctx, 1); return; }
    const uint64_t savedGp = reg64(ctx, 28);
    setReg(ctx, 28, g.ld32(table + 0x20));
    const uint32_t index = g.ld32(frame.at(0));
    const uint32_t param = g.ld32(index * 12 + table + 0x10);
    setReg(ctx, 8, index * 12); // t0 is left as the offset, as the game does
    jal(rdram, ctx, runtime, handler, {module, frame.at(0), param, handler});
    setReg64(ctx, 28, savedGp);
    ret(ctx, 1);
}
