// 0x127718 Construct_127718(obj, info): the player's constructor (Destruct_127D80 undoes it). It builds the
// bases (Call1883B8Ex_188320 (0x188320) with 0, _11F768 (0x11F768) on +0x40), puts in the vtables (0x68CA28,
// 0x68CB88,
// 0x68CA68, 0x68CA10, 0x68CBA8, 0x68CE68), the action entry (InitPlayer_1A1430 (0x1A1430) on +0x1510) and +0x28CC
// (CallMemset_12B610 (0x12B610)); clears the 24 event refs at +0x28F8 (ClearRef_1FEF98 (0x1FEF98) on the 13 at
// +0x29BC) and the rest, +0x2A98 = 0xDEADFACE, the list at +0x2C54 (Construct_168B08 (0x168B08) with 0x6BF740), the
// refs at +0x2CDC, +0x2D48 and +0x2D74 and the tuning values at +0x2D00 (ClearFields_12B918 (0x12B918)); makes a
// 0x138
// object (_2023C0 (0x2023C0) with 2, Construct1947B0 (0x1947B0)) for +0x2AA8, clears +0x2A24 (0x40) and +0x2A80
// (0x10)
// (memset_3124F4), names the events ("HeavyAttacked" ... "Aggressive"), adds four handlers to +0x78 (Call1FECD8IfNot
// 701A70_1FF260 (0x1FF260) with 0x6F8880, 0x6F8888, 0x6F8188 and 0x6B45F8, 0, 0x8000), counts it in *0x338348 (told
// to
// SetFlag33849C_178A68 (0x178A68) when *0x33870C has +0xC), sets three (0, 0, 1) vectors at +0x2C00 and +0x0 = the
// +0x40 part's +0x40 + 0x10. Gives back obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x127718, Construct_127718, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xD0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1);
    const uint32_t body = obj + 0x40, handlers = obj + 0x78, list = obj + 0x2C54;
    call(rdram, ctx, runtime, 0x188320u, {obj, info, 0u});
    call(rdram, ctx, runtime, 0x11F768u, {body, info});
    g.st32(obj + 0x1500, 0);
    g.st32(obj + 0x1504, 0);
    // the vtables
    g.st32(obj + 0x88, 0x68CA68u);
    g.st32(obj + 0x7C, 0x68CB88u);
    g.st32(obj + 0x354, 0x68CA10u);
    g.st32(obj + 0x74, 0x68CBA8u);
    g.st32(obj + 0x30, 0x68CE68u);
    g.st32(obj + 0xC4, 0x68CA28u);
    call(rdram, ctx, runtime, 0x1A1430u, {obj + 0x1510, obj});
    call(rdram, ctx, runtime, 0x12B610u, {obj + 0x28CC});
    // the 24 event refs (8 bytes each from +0x28F8): their name words now, the refs after
    for (uint32_t o = 0x28FC; o <= 0x29B8; o += 4)
        g.st32(obj + o, 0);
    for (uint32_t o = 0x29BC; o <= 0x2A1C; o += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + o});
    for (uint32_t o = 0x2A64; o <= 0x2A74; o += 4)
        g.st32(obj + o, 0);
    g.st32(obj + 0x2A98, 0xDEADFACEu);
    g.st32(obj + 0x2BBC, 3);
    g.st32(obj + 0x2BC0, 3);
    for (const uint32_t o : {0x2A90u, 0x2A9Cu, 0x2AA0u, 0x2AA4u, 0x2BB0u, 0x2BB4u, 0x2BB8u,
                             0x2C40u, 0x2C44u, 0x2C48u, 0x2C50u})
        g.st32(obj + o, 0);
    call(rdram, ctx, runtime, 0x168B08u, {list, 0x6BF740u});
    g.st32(obj + 0x2CD0, 3);
    for (const uint32_t o : {0x2C68u, 0x2C6Cu, 0x2C70u, 0x2C74u, 0x2CD4u, 0x2CD8u})
        g.st32(obj + o, 0);
    for (const uint32_t o : {0x2CDCu, 0x2CE4u, 0x2CECu})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + o});
    // tuning values
    for (const uint32_t o : {0x2CF4u, 0x2D04u, 0x2D08u, 0x2D00u, 0x2D10u, 0x2D14u, 0x2D20u, 0x2D28u, 0x2D30u})
        g.st32(obj + o, 0);
    g.st32(obj + 0x2D1C, 1);
    g.stf(obj + 0x2D3C, 1.0f);
    g.stf(obj + 0x2D34, 2.0f);
    g.stf(obj + 0x2D38, 0.5f);
    g.st32(obj + 0x2D40, 0x3F99999Au); // 1.2
    g.st32(obj + 0x2D44, 0x3F333333u); // 0.7
    g.st32(obj + 0x2D2C, 0xFF);
    g.st32(obj + 0x2D24, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x2D48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x2D50});
    g.stf(obj + 0x2D58, 1.0f);
    g.st32(obj + 0x2D5C, 0);
    g.st32(obj + 0x2D60, 0);
    g.stf(obj + 0x2D64, 1.0f);
    g.st32(obj + 0x2D68, 0);
    g.stf(obj + 0x2D6C, 1.0f);
    g.stf(obj + 0x2D70, 1.0f);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x2D74});
    g.st32(obj + 0x2D84, 1);
    g.st32(obj + 0x2D7C, 0);
    g.st32(obj + 0x2D80, 0);
    g.st32(obj + 0x2D88, 0);
    call(rdram, ctx, runtime, 0x12B918u, {obj});
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x138u, 2u});
    g.st32(obj + 0x2AA8, call(rdram, ctx, runtime, 0x1947B0u, {mem}));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2A24, 0u, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2A80, 0u, 0x10u});
    g.st32(obj + 0xC10, 0);
    g.st32(obj + 0x84, 2);
    g.st32(list + 0xC, 0);
    g.st32(list + 8, body);
    // the events' names
    static const uint32_t kEventNames[24] = {
        0x68C5F8u, // "HeavyAttacked"
        0x68C608u, // "LightAttacked"
        0x68C618u, // "SpecialAttacked"
        0x68C628u, // "Blocking"
        0x68C638u, // "Walking"
        0x68C640u, // "SideSteppingLeft"
        0x68C658u, // "SideSteppingRight"
        0x68C670u, // "SteppingBack"
        0x68C680u, // "BeingHit"
        0x68C690u, // "WalkingRelease"
        0x68C6A0u, // "HeavyAttackedRelease"
        0x68C6B8u, // "LightAttackedRelease"
        0x68C6D0u, // "SpecialAttackedRelease"
        0x68C6E8u, // "BlockingRelease"
        0x68C6F8u, // "SideSteppingLeftRelease"
        0x68C710u, // "SideSteppingRightRelease"
        0x68C730u, // "SteppingBackRelease"
        0x68C748u, // "HasLanded"
        0x68C758u, // "SpiritShielded"
        0x68C768u, // "TurnBig"
        0x68C770u, // "TurnSmall"
        0x68C780u, // "KnockDown"
        0x68C790u, // "KnockDownFlinch"
        0x68C7A0u, // "Aggressive"
    };
    for (uint32_t k = 0; k < 24; ++k)
        g.st32(obj + 0x28FC + 8 * k, kEventNames[k]);
    // the handlers (t0..t3 still hold names 5 to 8 from the stores above)
    setReg(ctx, 8, kEventNames[4]);
    setReg(ctx, 9, kEventNames[5]);
    setReg(ctx, 10, kEventNames[6]);
    setReg(ctx, 11, kEventNames[7]);
    for (const uint32_t handler : {0x6F8880u, 0x6F8888u, 0x6F8188u, 0x6B45F8u})
        call(rdram, ctx, runtime, 0x1FF260u, {handlers, handler, 0u, 0x8000u});
    // count the players
    const uint32_t players = g.ld32(0x338348u) + 1;
    g.st32(0x338348u, players);
    const uint32_t flagged = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (flagged != 0)
        call(rdram, ctx, runtime, 0x178A68u, {flagged, players});
    for (uint32_t o = 0x2BC4; o <= 0x2BFC; o += 4)
        g.st32(obj + o, 0);
    g.st32(obj + 0x28C0, 0);
    // three (0, 0, 1) vectors
    for (const uint32_t o : {0x2C00u, 0x2C10u, 0x2C20u})
    {
        g.st32(obj + o, 0);
        g.st32(obj + o + 4, 0);
        g.stf(obj + o + 8, 1.0f);
    }
    g.st32(obj + 0x28C4, 0);
    g.st32(obj + 0x28C8, 0);
    g.st32(obj + 0x28F4, obj);
    g.st32(obj + 0x28F0, 0);
    g.st32(obj + 0, g.ld32(body + 0x40) + 0x10);
    setReg(ctx, 2, obj);
    retVoid(ctx);
}
