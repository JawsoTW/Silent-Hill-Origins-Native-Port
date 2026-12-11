// 0x190338 SelectByName_190338(obj, name): finds the entry of the list obj->+0xB4 (nodes {entry, next}) with the
// same IdHash (0x197100)(name, -1) at +0x24 (0 for no name) and the same name (StrEqualNoCase (0x1971A0)(entry,
// name)), and passes it (or 0) to func_18D700 (0x18D700)(obj, entry)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190338, SelectByName_190338, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), name = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    uint64_t hash = 0;
    if (name != 0)
    {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x197100u);
        hash = reg64(ctx, 2);
    }
    uint32_t found = 0;
    for (uint32_t node = g.ld32(obj + 0xB4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash != sext(g.ld32(entry + 0x24)))
            continue;
        setReg(ctx, 4, entry);
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x1971A0u);
        if (reg64(ctx, 2) != 0)
        {
            found = entry;
            break;
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, found);
    call(rdram, ctx, runtime, 0x18D700u);
    retVoid(ctx);
}
