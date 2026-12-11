// 0x17F758 SetGlobal338980Call178A00(value): the word at 0x338980 = value; p = (the word at 0x33870C)->+0xC;
// none: returns 0x340000 (an address's upper half, as the code leaves it); else returns 0x178A00(p, 0x340000)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F758, SetGlobal338980Call178A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338980u, value);
    const uint32_t p = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (p == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    call(rdram, ctx, runtime, 0x178A00u, {p, 0x340000u}); // a1: left from building the addresses
    retVoid(ctx);
}
