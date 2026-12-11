// 0x258758 OpenDefaultStates(x, slot): stores slot at gp-0x6EC8. The first opener (count 0x6B41AC == 0) runs
// 0x258688 and, if that fails, 0x258660 and returns 0. Then fills the default state block at the engine globals
// + offset (the offset is *0x6B41A8, or on the first open the slot word just stored, as the game reads it) and
// counts the open. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x258758, OpenDefaultStates258758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x6EC8u, arg(ctx, 1));
    uint32_t offset;
    if (g.ld32(0x6B41ACu) == 0) {
        if (call(rdram, ctx, runtime, 0x258688u) == 0) {
            call(rdram, ctx, runtime, 0x258660u);
            return ret(ctx, 0);
        }
        offset = g.ld32(gp - 0x6EC8u);
    } else {
        offset = g.ld32(0x6B41A8u);
    }
    const uint32_t block = offset + rw_engine::kGlobals;
    g.st8(block + 0x4Eu, 0x20);
    g.st32(0x6B41ACu, g.ld32(0x6B41ACu) + 1u);
    g.st8(block + 0x08u, 3);
    g.st8(block + 0x0Au, 5);
    g.st8(block + 0x18u, 6);
    g.st8(block + 0x28u, 7);
    g.st8(block + 0x48u, 4);
    g.st8(block + 0x49u, 8);
    g.st8(block + 0x4Bu, 1);
    g.st8(block + 0x4Cu, 2);
    g.st8(block + 0x4Du, 0x10);
    g.st16(block, 1);
    g.st8(block + 0x09u, 4);
    g.st8(block + 0x0Cu, 1);
    g.st8(block + 0x10u, 2);
    g.st8(block + 0x4Au, 0);
    setReg(ctx, 3, block);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
