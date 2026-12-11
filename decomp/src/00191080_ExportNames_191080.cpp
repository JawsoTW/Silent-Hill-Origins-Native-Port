// 0x191080 ExportNames_191080(obj, name): finds the list `name` in the table at the word 0x338AE4 (FindOrCreate_6B4144
// (0x1F48D0)(), then func_1F4F58 (0x1F4F58)(that, table, 1) and func_1F4F58(that, name, 1)); when it exists it is
// emptied (DeleteListItems (0x1F4B28)), gets the count obj->+0x9C under the key 0x699480 (Call1F5080Mode2Ref
// (0x1F4BE0)) and then every name of the list obj->+0xA0 (nodes {entry, next}, entry->+0 = the name) by index
// (Call1F50E8Mode7 (0x1F4CD0)(list, i, name))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191080, ExportNames_191080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1F48D0u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, g.ld32(0x338AE4u));
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1F4F58u);
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1F4F58u);
    const uint64_t list = reg64(ctx, 2);
    if (list == 0)
        return retVoid(ctx);
    setReg64(ctx, 4, list);
    call(rdram, ctx, runtime, 0x1F4B28u);
    setReg64(ctx, 4, list);
    setReg(ctx, 5, 0x699480u);
    setReg(ctx, 6, g.ld32(obj + 0x9C));
    call(rdram, ctx, runtime, 0x1F4BE0u);
    uint32_t index = 0;
    for (uint32_t node = g.ld32(obj + 0xA0); node != 0; node = g.ld32(node + 4))
    {
        setReg64(ctx, 4, list);
        setReg(ctx, 5, index++);
        setReg(ctx, 6, g.ld32(g.ld32(node)));
        call(rdram, ctx, runtime, 0x1F4CD0u);
    }
    retVoid(ctx);
}
