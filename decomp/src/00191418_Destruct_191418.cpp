// 0x191418 Destruct_191418(obj, flags): sets the vtables obj+0x7C = 0x6995E8, +0x74 = 0x699608, +0x30 = 0x699650,
// releases the refs 0x6BF898 / 0x6BF880 from the holder obj+0x78 (ReleaseRef (0x1FEC30)), removes the clump +0xDC
// from the world +0xD8 (WorldRemoveClump25E668 (0x25E668)) when both are set and then the world's frame
// (FrameRemoveChild226668 (0x226668)(world+4)) and the world itself (func_2557E0 (0x2557E0)), drops the model +0xD4
// (+0x80 = 0, FindThenApply_17BA68 (0x17BA68)(the word 0x33870C, model), func_2557E0), deletes +0xCC / +0xD0
// (OperatorDelete (0x2022E0)), releases 0x6F8880 when +0x100 is set, stops and destroys +0xF4 (Stop_153238
// (0x153238), then its vtable +0x34: +0xC at +4 + the half +8, with 3), deletes +0xF8, deselects +0xC4 when +0xC8
// is set (SelectByName_190338 (0x190338)(the word 0x338B2C, +0xC4)), releases, destroys and runs the destructor of
// the ref obj+0xE4 (func_1FEB08 (0x1FEB08), DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)) and ends with Destruct_189208
// (0x189208)(obj, flags). Each pointer is cleared after use. v0 = the last call's result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191418, Destruct_191418, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t holder = obj + 0x78;
    g.st32(obj + 0x7C, 0x6995E8u);
    g.st32(obj + 0x74, 0x699608u);
    g.st32(obj + 0x30, 0x699650u);
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6BF898u, 0x699650u});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6BF880u});
    const uint32_t world = g.ld32(obj + 0xD8);
    if (world != 0)
    {
        const uint32_t clump = g.ld32(obj + 0xDC);
        if (clump != 0)
        {
            call(rdram, ctx, runtime, 0x25E668u, {clump, world});
            g.st32(obj + 0xDC, 0);
        }
        call(rdram, ctx, runtime, 0x226668u, {g.ld32(g.ld32(obj + 0xD8) + 4)});
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0xD8)});
        g.st32(obj + 0xD8, 0);
    }
    if (g.ld32(obj + 0xD4) != 0)
    {
        g.st32(obj + 0x80, 0);
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0xD4)});
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0xD4)});
        g.st32(obj + 0xD4, 0);
    }
    for (const uint32_t off : {0xCCu, 0xD0u})
    {
        const uint32_t block = g.ld32(obj + off);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {block});
            g.st32(obj + off, 0);
        }
    }
    if (g.ld32(obj + 0x100) != 0)
    {
        g.st32(obj + 0x100, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8880u});
    }
    const uint32_t sound = g.ld32(obj + 0xF4);
    if (sound != 0)
    {
        call(rdram, ctx, runtime, 0x153238u, {sound});
        const uint32_t again = g.ld32(obj + 0xF4);
        if (again != 0)
        {
            const uint32_t vtable = g.ld32(again + 0x34);
            const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 8));
            const uint32_t fn = g.ld32(vtable + 0xC);
            setReg(ctx, 2, fn);
            setReg(ctx, 3, vtable);
            call(rdram, ctx, runtime, fn,
                 {again + 4 + static_cast<uint32_t>(static_cast<int32_t>(adjust)), 3, again + 4});
        }
        g.st32(obj + 0xF4, 0);
    }
    const uint32_t block = g.ld32(obj + 0xF8);
    if (block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0xF8, 0);
    }
    if (g.ld32(obj + 0xC8) != 0)
    {
        call(rdram, ctx, runtime, 0x190338u, {g.ld32(0x338B2Cu), g.ld32(obj + 0xC4)});
        g.st32(obj + 0xC8, 0);
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + 0xE4});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE4});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xE4, 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x189208u, {obj, flags})), retVoid(ctx));
}
