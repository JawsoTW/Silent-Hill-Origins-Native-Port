// 0x1DA228 Dtor6A1B38FreeBlock(obj, ...): obj+0x3C = 0x6A1B38 (a table); with size = word obj+0x24: the word at
// (word obj+0x38)+0xC -= size and the total at 0x5C0160 -= size; then 0x201658(obj, ...) (a2 = size, a3 = obj+0x38's
// word, t0 = 0x5C0000, as the game leaves them).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA228, Dtor6A1B38FreeBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x3Cu, 0x6A1B38u);
    const uint32_t owner = g.ld32(obj + 0x38u);
    const uint32_t size = g.ld32(obj + 0x24u);
    const uint32_t used = g.ld32(owner + 0xCu) - size;
    g.st32(owner + 0xCu, used);
    const uint32_t total = g.ld32(0x5C0160u) - size;
    g.st32(0x5C0160u, total);
    setReg(ctx, 2, total);
    setReg(ctx, 3, used);
    setReg(ctx, 6, size);
    setReg(ctx, 7, owner);
    setReg(ctx, 8, 0x5C0000u);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
