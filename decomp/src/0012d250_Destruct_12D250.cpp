// 0x12D250 Destruct_12D250(player, flags): the player's destructor (the other half of Construct_127718). The
// vtables go back to the player's own (0x68E008 / 0x68DFC8 / 0x68DFB0 / 0x68E128 / 0x68E148); its part is let go
// (ClearFieldE0E4_191380 in *0x338B2C), its sound stopped (StopSound_137C40), *0x6F8948 +0x14 cleared, the fixed
// float (SetFloat3386B0Fixed_168A90) and flicker (Flicker_133238) set to 0 and its target dropped (DropTarget
// _138D58); handles *0x6B4780 / *0x6B4770 are told +0xC4 and *0x6B46A8 the player (NotifyAndRelease_1FF460) and
// the player's data published (PublishPlayerData_1342A8). Its listener (+0x38) lets go of 30 message ids
// (ReleaseRef_1FEC30) and those and its own refs (+0x14C4, +0x196C, +0x1974, 18 at +0x1630) are cleared
// (ClearRef_1FEB08). The buffers +0x1AA0 / +0x1AA4 are freed (RwFreeWrapper276428), the objects +0x1B98 (handles
// told first) and +0x1B9C taken out of the world *0x33870C and destroyed (FindThenApply_17BA68, DestroyPluginObject
// 2557E0), +0x1B94 given back (FindAndUse_1903E8 in *0x338B2C); then SetGlobal33E704_1E4908 (0), ClearAll_13A1C0,
// *0x6F8948 +0x14 = 0, *0x338B48 = 0, the arrays *0x338378 / *0x33837C deleted (OperatorDeleteArray_202350), the
// members destroyed (DeletingDtor_1FEFB0 / Construct_168B60 / Destroy_14CFC0 with 2, the 18 at +0x1630 from the
// last) and the base destructor run (Destruct_11FF30 with flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12D250, Destruct_12D250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xF0);
    const uint32_t note = frame.at(0);
    const uint32_t refA = player + 0x14C4, refB = player + 0x196C, refC = player + 0x1974;
    const uint32_t refs = player + 0x1630, refsEnd = player + 0x16C0, member = player + 0x1958;
    auto tell = [&](uint32_t handle, uint32_t data) {
        // NotifyAndRelease unless the handle is empty (*0x701A70) or has nothing behind it
        if (handle == g.ld32(0x701A70u) || g.ld32(handle) == 0)
            return;
        g.st32(note, handle);
        g.st32(note + 4, data);
        call(rdram, ctx, runtime, 0x1FF460u, {note});
    };

    g.st32(player + 0x48, 0x68E008u);
    g.st32(player + 0x84, 0x68DFC8u);
    g.st32(player + 0x314, 0x68DFB0u);
    g.st32(player + 0x3C, 0x68E128u);
    g.st32(frame.at(0x10), flags);
    g.st32(player + 0x34, 0x68E148u);
    call(rdram, ctx, runtime, 0x191380u, {g.ld32(0x338B2Cu)});
    call(rdram, ctx, runtime, 0x137C40u, {player});
    g.st32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14, 0);
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x168A90u);
    ctx->f[12] = 0.0f;
    ctx->f[13] = 0.0f;
    call(rdram, ctx, runtime, 0x133238u, {player});
    call(rdram, ctx, runtime, 0x138D58u, {player});
    tell(g.ld32(0x6B4780u), g.ld32(player + 0xC4));
    tell(g.ld32(0x6B4770u), g.ld32(player + 0xC4));
    tell(g.ld32(0x6B46A8u), player);
    call(rdram, ctx, runtime, 0x1342A8u, {player});

    // the message ids the listener (+0x38) let go of
    const uint32_t listener = player + 0x38;
    auto release = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FEC30u, {listener, id}); };
    auto clear = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEB08u, {ref}); };
    g.st32(frame.at(0x14), refA);
    g.st32(frame.at(0x30), refA);
    release(0x6F8868u);
    g.st32(frame.at(0x18), refB);
    g.st32(frame.at(0x34), refB);
    release(0x6F8898u);
    g.st32(frame.at(0x1C), refC);
    g.st32(frame.at(0x38), refC);
    release(0x6F86B8u);
    g.st32(frame.at(0x28), refs);
    release(0x6F86C0u);
    release(0x6B4600u);
    g.st32(frame.at(0x2C), member);
    g.st32(frame.at(0x24), refsEnd);
    release(0x6B4608u);
    g.st32(frame.at(0x20), 0x11);
    release(0x6BEEA8u);
    clear(0x6BEEA8u);
    release(0x6BF950u);
    clear(0x6BF950u);
    for (uint32_t id : {0x6B45E0u, 0x6B46B0u, 0x6B46B8u, 0x6B46C8u, 0x6B46C0u, 0x6B46E8u, 0x6B46F0u, 0x6B46F8u,
                        0x6B4700u, 0x6B4708u, 0x6B4720u, 0x6B4728u, 0x6B4730u, 0x6B4738u, 0x6B4740u, 0x6CBD80u,
                        0x6CBD88u, 0x6B4710u, 0x6B4718u, 0x6BF8E8u, 0x6BF8F0u, 0x6BF8F8u, 0x6BF900u, 0x6BF910u})
        release(id);
    for (uint32_t ref : {0x6B46D0u, 0x6B46D8u, 0x6B46E0u, 0x6B46A0u, 0x6B46A8u, 0x6B4710u, 0x6B4718u, 0x6B45E0u,
                         0x6B46B0u, 0x6B46B8u, 0x6B46C8u, 0x6B46C0u, 0x6B46E8u, 0x6B46F0u, 0x6B46F8u, 0x6B4700u,
                         0x6B4708u, 0x6B4720u, 0x6B4728u, 0x6B4730u, 0x6B4738u, 0x6B4740u, 0x6B4620u, 0x6B4628u,
                         0x6B4630u, 0x6B4638u, 0x6B4640u, 0x6B4648u, 0x6B4650u, 0x6B4658u, refA, refB, refC})
        clear(ref);
    // the 18 refs at +0x1630 (the count kept on the stack runs from 0x11 down to -1)
    int32_t left = 0x11;
    uint32_t ref = refs;
    do
    {
        --left;
        g.st32(frame.at(0x20), static_cast<uint32_t>(left));
        clear(ref);
        ref += 8;
    } while (left >= 0);

    // buffers and world objects
    for (uint32_t o : {0x1AA0u, 0x1AA4u})
        if (g.ld32(player + o) != 0)
        {
            call(rdram, ctx, runtime, 0x276428u, {g.ld32(player + o)});
            g.st32(player + o, 0);
        }
    if (g.ld32(player + 0x1B98) != 0)
    {
        tell(g.ld32(0x6B4780u), g.ld32(player + 0x1B98));
        tell(g.ld32(0x6B4770u), g.ld32(player + 0x1B98));
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(player + 0x1B98)});
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(player + 0x1B98)});
        g.st32(player + 0x1B98, 0);
    }
    if (const uint32_t obj = g.ld32(player + 0x1B9C); obj != 0)
    {
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), obj});
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(player + 0x1B9C)});
        g.st32(player + 0x1B9C, 0);
    }
    if (const uint32_t part = g.ld32(player + 0x1B94); part != 0)
    {
        call(rdram, ctx, runtime, 0x1903E8u, {g.ld32(0x338B2Cu), part});
        g.st32(player + 0x1B94, 0);
    }
    call(rdram, ctx, runtime, 0x1E4908u, {0});
    call(rdram, ctx, runtime, 0x13A1C0u);
    g.st32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14, 0);
    const uint32_t first = g.ld32(0x338378u);
    g.st32(0x338B48u, 0);
    if (first != 0)
        call(rdram, ctx, runtime, 0x202350u, {first});
    const uint32_t second = g.ld32(0x33837Cu);
    g.st32(0x338378u, 0);
    if (second != 0)
        call(rdram, ctx, runtime, 0x202350u, {second});
    g.st32(0x33837Cu, 0);

    // the members
    call(rdram, ctx, runtime, 0x1FEFB0u, {refC, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {refB, 2});
    call(rdram, ctx, runtime, 0x168B60u, {member, 2});
    call(rdram, ctx, runtime, 0x14CFC0u, {refsEnd, 2});
    if (refs != 0 && refs != refsEnd)
    {
        // the 18 at +0x1630, last first
        for (uint32_t at = refsEnd - 8;; at -= 8)
        {
            call(rdram, ctx, runtime, 0x1FEFB0u, {at, 2});
            if (at == refs)
                break;
        }
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {refA, 2});
    call(rdram, ctx, runtime, 0x11FF30u, {player, flags});
    retVoid(ctx);
}
