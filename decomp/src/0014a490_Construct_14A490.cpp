// 0x14A490 Construct_14A490(obj): names the object: the id string func_139120 (0x139120)(13) is looked up in
// the table func_1F48D0 (0x1F48D0) gives (func_1F4F58 (0x1F4F58)(table, 0x691B98, 0), then func_1F4D48
// (0x1F4D48)(entry,
// id, &n)); the name is printed with func_313F10 (0x313F10)(buf, 0x691B68, *0x3384E0, place, func_139108
// (0x139108)(n))
// where place is func_1390E8 (0x1390E8)(obj + 0x54) when +0x58 is set, else func_1391C0 (0x1391C0)(); +0x48 =
// func_206D58 (0x206D58)(buf, 0); the messages 0x6BEED0 (registered by func_1FF260 (0x1FF260) only when +0x64 is 0),
// 0x6BEED8 and 0x6BEEE0 get their names (func_1FE690 (0x1FE690)), and 0x6BEEA0 and 0x6BEEE0 are registered on obj +
// 0x38; last func_1FE088 (0x1FE088)(+0x48, 0); returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14A490, Construct_14A490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x460);
    const uint32_t buf = frame.at(0), n = frame.at(0x400);
    g.st32(n, 0);
    const uint32_t id = call(rdram, ctx, runtime, 0x139120u, {0xD});
    const uint32_t table = call(rdram, ctx, runtime, 0x1F48D0u);
    if (table != 0)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {table, 0x691B98u, 0});
        if (entry != 0)
            call(rdram, ctx, runtime, 0x1F4D48u, {entry, id, n});
    }
    const uint32_t prefix = g.ld32(0x3384E0u);
    if (g.ld32(obj + 0x58) != 0)
    {
        const uint32_t number = call(rdram, ctx, runtime, 0x139108u, {g.ld32(n)});
        const uint32_t place = call(rdram, ctx, runtime, 0x1390E8u, {obj + 0x54});
        call(rdram, ctx, runtime, 0x313F10u, {buf, 0x691B68u, prefix, place, number});
    }
    else
    {
        const uint32_t number = call(rdram, ctx, runtime, 0x139108u, {g.ld32(n)});
        const uint32_t place = call(rdram, ctx, runtime, 0x1391C0u); // a0 still holds n
        call(rdram, ctx, runtime, 0x313F10u, {buf, 0x691B68u, prefix, place, number});
    }
    g.st32(obj + 0x48, call(rdram, ctx, runtime, 0x206D58u, {buf, 0}));
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEED0u, 0x691BA8u, 0});
    if (g.ld32(obj + 0x64) == 0)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BEED0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEED8u, 0x691BC0u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BEEA0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEEE0u, 0x691BD8u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BEEE0u, 0, 0x8000});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FE088u, {g.ld32(obj + 0x48), 0})), retVoid(ctx));
}
