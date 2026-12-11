// 0x19B268 Destruct_19B268(obj, flags): sets the vtables obj+0x48 = 0x69A168 and +0x34 = 0x69A188, releases from the
// holder obj+0x44 (ReleaseRef (0x1FEC30)) and destroys (func_1FEB08 (0x1FEB08)) the refs +0x4C / +0x54 / +0x5C /
// +0x80 / +0x78 / +0x8C and the static names 0x6F8110 / 0x6F8118 / 0x6F8128 / 0x6F8120, releases 0x6F8880, runs
// the ref destructors (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)) for +0x8C / +0x80 / +0x78 / +0x5C / +0x54 / +0x4C,
// then Dtor_6A35D0 (0x1FF188)(holder, 0) and Destruct_19C030 (0x19C030)(obj, flags). v0 = its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19B268, Destruct_19B268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t holder = obj + 0x44;
    g.st32(frame.at(0), arg(ctx, 1));
    g.st32(obj + 0x48, 0x69A168u);
    g.st32(obj + 0x34, 0x69A188u);
    for (const uint32_t ref : {obj + 0x4C, obj + 0x54, obj + 0x5C, obj + 0x80, obj + 0x78, obj + 0x8C, 0x6F8110u,
                               0x6F8118u, 0x6F8128u, 0x6F8120u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, ref});
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8880u});
    for (const uint32_t off : {0x8Cu, 0x80u, 0x78u, 0x5Cu, 0x54u, 0x4Cu})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1FF188u, {holder, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x19C030u, {obj, g.ld32(frame.at(0))})), retVoid(ctx));
}
