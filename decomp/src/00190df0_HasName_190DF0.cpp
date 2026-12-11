// 0x190DF0 HasName_190DF0(obj, name): first refreshes obj's name when +0xAC asks for it (SyncName_190FE0 (0x190FE0),
// +0xAC = 0); then looks through the list obj->+0xA0 (nodes {entry, next}, entry {name, hash}) for an entry with
// the same IdHash (0x197100)(name, -1) (0 for no name) and the same name (StrEqualNoCase (0x1971A0)); 1 if found
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190DF0, HasName_190DF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    if (g.ld32(obj + 0xAC) != 0)
    {
        call(rdram, ctx, runtime, 0x190FE0u);
        g.st32(obj + 0xAC, 0);
    }
    uint64_t hash = 0;
    setReg64(ctx, 4, name);
    if (name != 0)
    {
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x197100u);
        hash = reg64(ctx, 2);
    }
    for (uint32_t node = g.ld32(obj + 0xA0); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash != sext(g.ld32(entry + 4)))
            continue;
        setReg64(ctx, 4, name);
        setReg(ctx, 5, g.ld32(entry));
        call(rdram, ctx, runtime, 0x1971A0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 1);
    }
    ret(ctx, 0);
}
