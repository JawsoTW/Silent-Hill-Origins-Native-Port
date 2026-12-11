// 0x101BA0 FindEntry60ByName(obj, name): h = IdHash (0x197100)(name, 0x20); returns the index of the first
// of the obj->+0xE4 entries of obj->+0xD8 (0x60 bytes each, the name at +0, its hash at +0x20, compared as whole
// 64-bit registers) with that hash and strncasecmp (0x317358)(entry, name, 0x20) == 0 (all 64 bits); else -1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101BA0, FindEntry60ByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t nameWhole = reg64(ctx, 5);
    setReg64(ctx, 4, nameWhole);
    setReg(ctx, 5, 0x20u);
    call(rdram, ctx, runtime, 0x197100u);
    const uint64_t h = reg64(ctx, 2);
    for (uint32_t i = 0; i < g.ld32(obj + 0xE4); ++i)
    {
        const uint32_t e = g.ld32(obj + 0xD8) + i * 0x60;
        if (h != sext(g.ld32(e + 0x20)))
            continue;
        setReg(ctx, 4, e);
        setReg64(ctx, 5, nameWhole);
        setReg(ctx, 6, 0x20u);
        call(rdram, ctx, runtime, 0x317358u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
