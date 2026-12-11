// 0x167138 Remove_167138(x): finds the node of the list at the word 0x338670 (node +0x20 item, +0x6C next)
// whose item is x (it must be there) and calls func_166278 (0x166278)(node); returns x
#include "ps2x_decomp.h"

PS2X_DECOMP(0x167138, Remove_167138, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    uint32_t node = g.ld32(0x338670u);
    while (sext(g.ld32(node + 0x20)) != x)
        node = g.ld32(node + 0x6C);
    call(rdram, ctx, runtime, 0x166278u, {node});
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
