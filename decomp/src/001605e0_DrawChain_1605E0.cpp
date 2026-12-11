// 0x1605E0 DrawChain_1605E0(camera): with a chain at 0x338644 draws each entry whose +0x6C is set (next +0x44): sets
// its texture (+0x4C) as render state 1 and calls DrawEntry_15FEB8 (0x15FEB8)(entry, camera). Around the loop it keeps
// the render states 0xA / 0xB (RwEngineInstance get 0x730FEC into the stack, set 0x730FE8), sets 8 = 0, 6 = 1,
// 0xC = 1, 0xA = 0xB = 2 and calls SetWord6B3564 (0x2315D8) with 0 before / 1 after; then restores 0xA / 0xB and
// sets 8 = 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1605E0, DrawChain_1605E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    constexpr uint32_t kChain = 0x338644u, kGetState = 0x730FECu, kSetState = 0x730FE8u;
    const uint32_t saved = frame.at(0);
    if (g.ld32(kChain) == 0)
        return ret(ctx, 0u);
    const auto set = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(kSetState), {state, value});
    };
    call(rdram, ctx, runtime, g.ld32(kGetState), {0xA, saved});
    call(rdram, ctx, runtime, g.ld32(kGetState), {0xB, saved + 4});
    set(8, 0);
    set(6, 1);
    set(0xC, 1);
    set(0xA, 2);
    set(0xB, 2);
    call(rdram, ctx, runtime, 0x2315D8u, {0});
    for (uint32_t entry = g.ld32(kChain); entry != 0; entry = g.ld32(entry + 0x44))
    {
        if (g.ld32(entry + 0x6C) == 0)
            continue;
        set(1, g.ld32(entry + 0x4C));
        call(rdram, ctx, runtime, 0x15FEB8u, {entry, camera});
    }
    call(rdram, ctx, runtime, 0x2315D8u, {1});
    set(0xA, g.ld32(saved));
    set(0xB, g.ld32(saved + 4));
    set(8, 1);
    retVoid(ctx);
}
