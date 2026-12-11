// 0x136A08 StaticInit_136A08(init, priority): the file's static constructor and destructor (priority 0xFFFF
// only). Constructing clears the 21 references at 0x6B46A0 .. 0x6B4740 (ClearRef_1FEF98 (0x1FEF98)), interns the name
// at
// 0x68E418 into 0x6B4748 (InternString_1FC9A8 (0x1FC9A8)) and registers the named set at 0x6B4750
// (NewNodeAndInsert_1FE1A8
// (0x1FE1A8)(set, name, 0x136CC8, 0x1BF0)). Destroying frees the set (DestroyNamedSet_1FD730 (0x1FD730)(set, 2)),
// then
// the references from the last back (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x136A08, StaticInit_136A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0), priority = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    if (priority != 0xFFFF)
    {
        ret(ctx, 0xFFFF);
        return;
    }
    const uint32_t refs = 0x6B46A0u, name = 0x68E418u, set = 0x6B4750u;
    if (init != 0)
    {
        for (uint32_t ref = refs; ref <= refs + 0xA0; ref += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
        g.st32(0x6B4748u, call(rdram, ctx, runtime, 0x1FC9A8u, {name}));
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FE1A8u, {set, name, 0x136CC8u, 0x1BF0})), retVoid(ctx));
        return;
    }
    call(rdram, ctx, runtime, 0x1FD730u, {set, 2});
    uint32_t v0 = 0;
    for (uint32_t ref = refs + 0xA0; ref >= refs; ref -= 8)
        v0 = call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    ret(ctx, v0);
}
