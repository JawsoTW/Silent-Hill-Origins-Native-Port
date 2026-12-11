// 0x100698 AddEntry_100698(obj, name): the name is split (func_2018F0 (0x2018F0)(name, &key, 0, &label)); a
// known key (func_197160 (0x197160)(0x6892E8, key)) whose id e->+0x18 is not yet among the +0xE4 entries (0x60 bytes
// each at +0xD8, id at +0x24) is added: {+0x20 = -1, +0x24 = id}; with a label, the label is copied in (func_312FA8
// (0x312FA8)(entry, label, 0x20)), +0x20 = func_197100 (0x197100)(label, 0x20), and a label that func_317470
// (0x317470)
// finds 0x689300, 0x689310 or 0x689320 in marks +0x5C = 1 and obj +0x2A0 = 1; +0x58 = 0 and the count goes up. Then,
// with +0x1A0 = -1 and entries present, func_101D38 (0x101D38)(obj, 0, 1, 0, 0, 0, 0) picks one
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x100698, AddEntry_100698, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t key = frame.at(0), label = frame.at(4);
    const auto finish = [&]()
    {
        if (g.ld32(obj + 0x1A0) != 0xFFFFFFFFu)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (g.ld32(obj + 0xE4) == 0)
        {
            ret(ctx, 0);
            return;
        }
        (static_cast<void>(call(rdram, ctx, runtime, 0x101D38u, {obj, 0, 1, 0, 0, 0, 0})), retVoid(ctx));
    };
    const uint32_t entry = call(rdram, ctx, runtime, 0x2018F0u, {name, key, 0, label});
    if (entry == 0 || call(rdram, ctx, runtime, 0x197160u, {0x6892E8u, g.ld32(key)}) == 0)
    {
        finish();
        return;
    }
    const uint32_t id = g.ld32(entry + 0x18);
    for (uint32_t i = 0; i < g.ld32(obj + 0xE4); ++i)
    {
        if (g.ld32(g.ld32(obj + 0xD8) + 0x24 + i * 0x60) == id)
        {
            ret(ctx, 1);
            return;
        }
    }
    const auto slot = [&]() { return g.ld32(obj + 0xD8) + g.ld32(obj + 0xE4) * 0x60; };
    g.st32(slot() + 0x24, id);
    g.st32(slot() + 0x20, 0xFFFFFFFFu);
    if (g.ld32(label) != 0)
    {
        call(rdram, ctx, runtime, 0x312FA8u, {slot(), g.ld32(label), 0x20});
        const uint32_t hash = call(rdram, ctx, runtime, 0x197100u, {g.ld32(label), 0x20});
        g.st32(slot() + 0x20, hash);
        if (call(rdram, ctx, runtime, 0x317470u, {g.ld32(label), 0x689300u}) != 0 ||
            call(rdram, ctx, runtime, 0x317470u, {g.ld32(label), 0x689310u}) != 0 ||
            call(rdram, ctx, runtime, 0x317470u, {g.ld32(label), 0x689320u}) != 0)
        {
            g.st32(slot() + 0x5C, 1);
            g.st32(obj + 0x2A0, 1);
        }
    }
    g.st32(slot() + 0x58, 0);
    g.st32(obj + 0xE4, g.ld32(obj + 0xE4) + 1);
    finish();
}
