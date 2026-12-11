// 0x127D80 Destruct_127D80(obj, flags): the player's destructor. It puts back its vtables (0x68CA28, 0x68CB88,
// 0x68CA68, 0x68CA10, 0x68CBA8, 0x68CE68), stops the action entry (SetMode_1A1768 (0x1A1768) on +0x1510), lets go of
// its held count (+0x2860's +0x58, not below 0), drops its refs (ReleaseRef_1FEC30 (0x1FEC30) from +0x78: +0x2D74,
// 0x6B45F8, 0x6F8188, 0x6F8888; ClearRef_1FEB08 (0x1FEB08) on the sixteen refs from +0x29BC), leaves the global list
// (GetGlobal_1A47B0 (0x1A47B0), RemoveValue_At8_1A48C0 (0x1A48C0)), saves itself (SavePlayer_128428 (0x128428)),
// frees
// its three arrays (+0x2C30, +0x28C4, +0x28C8, OperatorDeleteArray_202350 (0x202350)), deletes +0x2AA8 (its method +8
// with 3), counts itself out of 0x338348 (SetFlag33849C_178A68 (0x178A68) on the scene's world), destroys its members
// (DeletingDtor_1FEFB0 (0x1FEFB0) with 2, +0x2C54 by Construct_168B60 (0x168B60), +0x1510 by Destroy_1A2400
// (0x1A2400),
// +0x40 by Destruct_11FF30 (0x11FF30)) and last its base (Destroy_188358 (0x188358) with flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x127D80, Destruct_127D80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    g.st32(frame.at(0), flags);
    g.st32(obj + 0xC4, 0x68CA28u);
    g.st32(obj + 0x7C, 0x68CB88u);
    g.st32(obj + 0x88, 0x68CA68u);
    g.st32(obj + 0x354, 0x68CA10u);
    g.st32(obj + 0x74, 0x68CBA8u);
    g.st32(obj + 0x30, 0x68CE68u);
    setReg(ctx, 7, 0x68CA10u);
    setReg(ctx, 8, 0x68CBA8u);
    setReg(ctx, 9, 0x68CE68u);
    call(rdram, ctx, runtime, 0x1A1768u, {obj + 0x1510, 0, 0});
    const uint32_t held = g.ld32(obj + 0x2860);
    if (held != 0)
    {
        const int32_t left = static_cast<int32_t>(g.ld32(held + 0x58)) - 1;
        g.st32(held + 0x58, static_cast<uint32_t>(left));
        if (left < 0)
            g.st32(held + 0x58, 0);
    }
    g.st32(obj + 0x2860, 0);
    // the refs, in the order the game keeps their addresses on its stack (sp+4 .. sp+0x24)
    static const uint16_t kSaved[9] = {0x29BC, 0x29CC, 0x29D4, 0x29DC, 0x29E4, 0x29EC, 0x29FC, 0x2A04, 0x2A0C};
    for (uint32_t i = 0; i < 9; ++i)
        g.st32(frame.at(4 + 4 * i), obj + kSaved[i]);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, obj + 0x2D74});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x2D74});
    const uint32_t list = call(rdram, ctx, runtime, 0x1A47B0u);
    call(rdram, ctx, runtime, 0x1A48C0u, {list, obj});
    call(rdram, ctx, runtime, 0x128428u, {obj});
    for (uint32_t name : {0x6B45F8u, 0x6F8188u, 0x6F8888u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, name});
    for (uint32_t ref : {0x29BCu, 0x29CCu, 0x29D4u, 0x29DCu, 0x29E4u, 0x29ECu, 0x29FCu, 0x2A04u, 0x2A0Cu,
                         0x2A14u, 0x2A1Cu, 0x2CDCu, 0x2CE4u, 0x2CECu, 0x2D48u, 0x2D50u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + ref});
    for (uint32_t array : {0x2C30u, 0x28C4u, 0x28C8u})
        if (g.ld32(obj + array) != 0)
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + array)});
    const uint32_t extra = g.ld32(obj + 0x2AA8);
    setReg(ctx, 5, 3);
    if (extra != 0)
    {
        const uint32_t vtable = g.ld32(extra + 0x4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x8));
        const uint32_t method = g.ld32(vtable + 0xC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {extra + delta, 3, extra});
    }
    const uint32_t count = g.ld32(0x338348u) - 1;
    g.st32(0x338348u, count);
    const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (world != 0)
        call(rdram, ctx, runtime, 0x178A68u, {world, count});
    for (uint32_t member : {0x2D74u, 0x2D50u, 0x2D48u, 0x2CECu, 0x2CE4u, 0x2CDCu})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + member, 2});
    call(rdram, ctx, runtime, 0x168B60u, {obj + 0x2C54, 2});
    for (uint32_t member : {0x2A1Cu, 0x2A14u, 0x2A0Cu, 0x2A04u, 0x29FCu, 0x29F4u, 0x29ECu, 0x29E4u,
                            0x29DCu, 0x29D4u, 0x29CCu, 0x29C4u, 0x29BCu})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + member, 2});
    call(rdram, ctx, runtime, 0x1A2400u, {obj + 0x1510, 2});
    call(rdram, ctx, runtime, 0x11FF30u, {obj + 0x40, 0});
    call(rdram, ctx, runtime, 0x188358u, {obj, g.ld32(frame.at(0))});
    retVoid(ctx);
}
