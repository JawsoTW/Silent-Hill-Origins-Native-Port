// 0x2F99A8 CallModuleHandler (module, &index): calls a loaded module's handler with the module's own gp: table = module->+0x40,
// entry = table + *index * 12; returns 0 for no module, no table or no handler (entry +0xC); else gp = entry +0x14 for the
// call, handler(module, &index, entry +0x10 (index read again), handler) and gp is put back; returns its v0
#include "decomp_d.h"

PS2X_DECOMP(0x2F99A8, CallModuleHandler, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t module = arg(ctx, 0), index = arg(ctx, 1);
    if (module == 0) { ret(ctx, 0); return; }
    const uint32_t table = g.ld32(module + 0x40);
    if (table == 0) { ret(ctx, 0); return; }
    const uint32_t entry = table + g.ld32(index) * 12;
    const uint32_t handler = g.ld32(entry + 0xC);
    if (handler == 0) { ret(ctx, 0); return; }
    const uint64_t savedGp = reg64(ctx, 28);
    setReg(ctx, 28, g.ld32(entry + 0x14));
    const uint32_t param = g.ld32(table + g.ld32(index) * 12 + 0x10);
    setReg(ctx, 8, 12); // the handler also sees t0 = 12 (the entry size) and t1 = 0, as the game leaves them
    setReg(ctx, 9, 0);
    const uint32_t r = jal(rdram, ctx, runtime, handler, {module, index, param, handler});
    setReg64(ctx, 28, savedGp);
    ret(ctx, r);
}
