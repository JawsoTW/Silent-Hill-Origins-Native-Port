// 0x1EE030 Start33E7D0Timer(obj): r = 0x2EE808(0x33E7D0); the word at 0x730FC8 + (offset at 0x33E7C0) = r; then
// 0x24A378(word at 0x33E7E0, 0x3C, word at 0x33E7D4, that address) and the word at (word at 0x33E7E0)+4 = 0. Returns
// obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EE030, Start33E7D0Timer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t r = call(rdram, ctx, runtime, 0x2EE808u, {0x33E7D0u});
    const uint32_t slot = g.ld32(0x33E7C0u) + 0x730FC8u;
    setReg(ctx, 3, 0x730FC8u);
    setReg(ctx, 4, g.ld32(0x33E7E0u));
    setReg(ctx, 5, 0x3C);
    setReg(ctx, 7, slot);
    setReg(ctx, 6, g.ld32(0x33E7D4u));
    g.st32(slot, r);
    call(rdram, ctx, runtime, 0x24A378u);
    g.st32(g.ld32(0x33E7E0u) + 4u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
