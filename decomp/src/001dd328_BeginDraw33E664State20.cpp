// 0x1DD328 BeginDraw33E664State20(obj): sets render states (20, word at 0x33E640), (10, 2) and (11, 1) through the
// function in the word at 0x730FE8 (RwEngineInstance); then if obj is set, calls the hook in the word at 0x33E670
// with obj and sets the word at +0x1C of its slot (obj + word at 0x33E664) to 1, returning 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD328, BeginDraw33E664State20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t states[3][2] = {{0x14u, g.ld32(0x33E640u)}, {0xAu, 2u}, {0xBu, 1u}};
    for (const auto &s : states)
    {
        const uint32_t fn = g.ld32(0x730FE8u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {s[0], s[1]});
    }
    if (obj64 == 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    const uint32_t slot = obj + g.ld32(0x33E664u);
    setReg(ctx, 3, 0x340000u);
    const uint32_t hook = g.ld32(0x33E670u);
    setReg(ctx, 2, hook);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, hook);
    g.st32(slot + 0x1Cu, 1);
    ret(ctx, 1);
}
