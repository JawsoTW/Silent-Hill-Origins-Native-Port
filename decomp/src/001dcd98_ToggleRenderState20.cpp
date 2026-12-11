// 0x1DCD98 ToggleRenderState20(on): reads render state 20 (0x14) through the getter in the word at 0x730FEC
// (RwEngineInstance) into a word on the stack (0x40-byte frame: return address at +0x10, s1 at +0x20, s0 at +0x30).
// on: 0x33E640 = 3 and, if the state was 2, it is set to 3 (setter in the word at 0x730FE8); off: 0x33E640 = 2 and,
// if the state was 3, it is set to 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCD98, ToggleRenderState20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t on = reg64(ctx, 4);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t get = g.ld32(0x730FECu);
    setReg(ctx, 2, get);
    call(rdram, ctx, runtime, get, {0x14u, f.at(0)});
    setReg(ctx, 5, 0x340000u);
    const uint32_t mode = on != 0 ? 3u : 2u, from = on != 0 ? 2u : 3u;
    setReg(ctx, 3, mode);
    const uint32_t state = g.ld32(f.at(0));
    setReg(ctx, 4, state);
    setReg(ctx, 2, from);
    g.st32(0x33E640u, mode);
    if (state == from)
    {
        const uint32_t set = g.ld32(0x730FE8u);
        setReg(ctx, 2, set);
        call(rdram, ctx, runtime, set, {0x14u, mode});
    }
    retVoid(ctx);
}
