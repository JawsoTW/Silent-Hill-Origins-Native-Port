// 0x17A538 Reset_17A538(obj, value): Get_180F38 (0x180F38), clears the state's (the word 0x339168) +0x248 and, when
// there is a state, resets it (func_1AFB78 (0x1AFB78)(state, 0, 0), +0x240 = +0x244 = 0). Clears obj+0x34, then
// FindOrAdd_179B20 (0x179B20)(obj, id, 0, 0, 0, 0) for ids 12, 5, 6, 11, 14 (with value as the third argument) and
// 13, appends a new 0x1C-byte entry {next, prev, 13, DuplicateString (0x206D58)(0, 0) twice, 2, 0} (func_2023C0
// (0x2023C0)(0x1C, 2)) to the list obj+0x14 {count, head, tail}, calls SetGlobal338B30_192468 (0x192468)(0) and
// ends with FindOrAdd_179B20(obj, 10, 0, 0, 0, 0). v0 = its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17A538, Reset_17A538, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x180F38u);
    g.st32(g.ld32(0x339168u) + 0x248, 0);
    const uint32_t state = g.ld32(0x339168u);
    if (state != 0)
    {
        call(rdram, ctx, runtime, 0x1AFB78u, {state, 0, 0});
        g.st32(state + 0x240, 0);
        g.st32(state + 0x244, 0);
    }
    g.st32(obj + 0x34, 0);
    for (const uint32_t id : {12u, 5u, 6u, 11u})
        call(rdram, ctx, runtime, 0x179B20u, {obj, id, 0, 0, 0, 0});
    call(rdram, ctx, runtime, 0x179B20u, {obj, 14, value, 0, 0, 0});
    call(rdram, ctx, runtime, 0x179B20u, {obj, 13, 0, 0, 0, 0});
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x1C, 2});
    g.st32(entry + 8, 13);
    g.st32(entry + 0, 0);
    g.st32(entry + 4, 0);
    g.st32(entry + 0xC, call(rdram, ctx, runtime, 0x206D58u, {0, 0}));
    g.st32(entry + 0x10, call(rdram, ctx, runtime, 0x206D58u, {0, 0}));
    const uint32_t list = obj + 0x14;
    g.st32(entry + 0x14, 2);
    g.st32(entry + 0x18, 0);
    const uint32_t tail = g.ld32(list + 8);
    g.st32(entry + 0, 0);
    g.st32(entry + 4, tail);
    const uint32_t last = g.ld32(list + 8);
    if (last != 0)
        g.st32(last + 0, entry);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, entry);
    g.st32(list + 8, entry);
    g.st32(obj + 0x14, g.ld32(obj + 0x14) + 1);
    call(rdram, ctx, runtime, 0x192468u, {0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x179B20u, {obj, 10, 0, 0, 0, 0})), retVoid(ctx));
}
