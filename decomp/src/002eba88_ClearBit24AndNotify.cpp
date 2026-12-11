// 0x2EBA88 ClearBit24AndNotify (i): clears bit 24 of the word i in the table at gp-0x6F68, then 0x2EDB80(n, &word, n, 3) with
// n = 12 for i == 1, else 3
#include "decomp_d.h"

PS2X_DECOMP(0x2EBA88, ClearBit24AndNotify, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t word = reg(ctx, 28) - 0x6F68 + (arg(ctx, 0) << 2);
    const uint32_t n = (reg64(ctx, 4) ^ 1u) != 0 ? 3u : 12u;
    g.st32(word, g.ld32(word) & 0xFEFFFFFFu);
    jal(rdram, ctx, runtime, 0x2EDB80u, {n, word, n, 3u});
    retVoid(ctx);
}
