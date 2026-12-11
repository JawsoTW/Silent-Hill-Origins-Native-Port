// 0x2485B8 SetPluginFunction2485B8(fn, which) (sets one of seven function slots in an engine plugin's data at
// RwEngineInstance 0x730FC8 + *(0x6B4188)): slots 1-7 are at +0x10, +0x14, +4, +0xC, +8, +0x18, +0x1C (the game's
// jump tables, 0x6AB6B0 / 0x6AB6D0), each with its default 0x20 further on. A function is stored and returned; NULL
// puts the default back (or 0 when there is none) and returns it (read back from the slot for +4 / +8, from the
// default for the others: the same value). Any other slot number reports
// error 0x25 (0x24A120 / 0x24A068) and returns 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2485B8, SetPluginFunction2485B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t sp = frame.at(0);
    const uint64_t fn = reg64(ctx, 4);
    static const uint32_t kSlot[8] = {0, 0x10, 0x14, 4, 0xC, 8, 0x18, 0x1C};
    auto data = [&]() { return g.ld32(0x6B4188u) + 0x730FC8u; };

    setReg64(ctx, 6, fn);
    if (reg(ctx, 5) - 1u >= 7u)
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, static_cast<uint32_t>(call(rdram, ctx, runtime, 0x24A120u, {0x25u})));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        return finish(0);
    }
    if (fn != 0)
    {
        g.st32(data() + kSlot[reg(ctx, 5)], static_cast<uint32_t>(fn));
        return finish(fn);
    }
    const uint32_t slot = kSlot[reg(ctx, 5)];
    const uint32_t d = data();
    g.st32(d + slot, g.ld32(d + 0x20u + slot)); // the default, or 0
    finish(sext(g.ld32(data() + (slot <= 8u ? slot : 0x20u + slot))));
}
