// 0x12C3B0 ConstructPlayer_12C3B0(player): the player's constructor. After the character constructor
// ConstructCharacter_11F768 it
// sets the player vtables (+0x34, +0x3C, +0x48, +0x84, +0x314), clears its refs and tables, builds the weapon
// +0x16C0 (Construct_14B938) and +0x1958 (Construct_168B08), then names the player's messages (RefSetString_1FE690:
// "PlayerActivate", "GetPlayer", "EnablePlayerCombat", "PlayerTorchOn", "TutorialBeenHit", "RespotPlayer" and the
// rest, at *0x6B45E0..*0x6B4740, *0x6BEEA8, *0x6BF950) and listens for them on +0x38 (Call1FECD8IfNot701A70_1FF260,
// priority 0x8000), names its input flags ("HasBlocked".."HasAmmo" at +0x1540..+0x1628 and "SwitchWeapon" at
// +0x1BC8) and sets its defaults: angles 30 degrees with their cosines (+0x1928..+0x1934), limits at FLT_MAX
// (+0x152C, +0x1530), the camera and aim values +0x19A8..+0x1A58, the tables 2 and 3 of GetTable338658Entry44_1620A8
// (+0x26C, +0x270), the frame updates *0x6F8880 / *0x6F8898 (priority 0xFFFF), and registers itself as the player
// (Addr6F8948_1D8030's +0x14). Returns the player.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12C3B0, ConstructPlayer_12C3B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const Frame frame(ctx, 0xF0);
    const uint32_t listener = self + 0x38;
    auto zero = [&](uint32_t from, uint32_t to) { // the words from..to (inclusive)
        for (uint32_t o = from; o <= to; o += 4)
            g.st32(self + o, 0);
    };
    auto name = [&](uint32_t ref, uint32_t text, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FE690u, {ref, text, type});
    };
    auto listen = [&](uint32_t ref, uint32_t priority) {
        call(rdram, ctx, runtime, 0x1FF260u, {listener, ref, 0, priority});
    };

    call(rdram, ctx, runtime, 0x11F768u, {self});
    g.st32(self + 0x48, 0x68E008u); // the player's vtables
    g.st32(self + 0x34, 0x68E148u);
    g.st32(self + 0x84, 0x68DFC8u);
    g.st32(self + 0x314, 0x68DFB0u);
    g.st32(self + 0x3C, 0x68E128u);
    call(rdram, ctx, runtime, 0x1FEF98u, {self + 0x14C4});
    call(rdram, ctx, runtime, 0x3124F4u, {self + 0x1504, 0, 0x10});
    call(rdram, ctx, runtime, 0x3124F4u, {self + 0x1514, 0, 0x10});
    zero(0x1540, 0x162C);
    for (uint32_t i = 0; i < 18; ++i)
        call(rdram, ctx, runtime, 0x1FEF98u, {self + 0x1630 + i * 8});
    const uint32_t partsAt = frame.at(0x10);
    g.st32(partsAt, self + 0x1958);
    call(rdram, ctx, runtime, 0x14B938u, {self + 0x16C0});
    call(rdram, ctx, runtime, 0x168B08u, {g.ld32(partsAt), 0x6BF738u});
    call(rdram, ctx, runtime, 0x1FEF98u, {self + 0x196C});
    call(rdram, ctx, runtime, 0x1FEF98u, {self + 0x1974});
    call(rdram, ctx, runtime, 0x12B610u, {self + 0x1B2C});
    g.st32(self + 0x1BC8, 0);
    g.st32(self + 0x1BCC, 0);
    call(rdram, ctx, runtime, 0x139268u, {});

    // the player's messages, by name (and the type of their data)
    const uint32_t kBool = 0x68D618u, kNone = 0x68D5E0u; // "bool*", ""
    static const uint32_t kNames[][3] = {
        {0x6B46A0u, 0x68D578u, 0}, // PlayerActivate
        {0x6B46A8u, 0x68D588u, 0}, // PlayerDeactivate
        {0x6B45E0u, 0x68D5A0u, 0x68D5B0u}, // GetPlayer, CCharacterBehaviour*
        {0x6B46B0u, 0x68D5C8u, kNone}, // EnablePlayerCombat
        {0x6B46B8u, 0x68D5E8u, kNone}, // DisablePlayerCombat
        {0x6B46C8u, 0x68D600u, kBool}, // EnablePlayerControl
        {0x6B46C0u, 0x68D620u, kBool}, // EnablePlayerRender
        {0x6B46E8u, 0x68D638u, 0x68D650u}, // GetPlayerAttackAnim, RwUInt32
        {0x6B46F0u, 0x68D660u, 0}, // KillPlayerWithExplosion
        {0x6B46F8u, 0x68D678u, 0}, // PlayerTorchOn
        {0x6B4700u, 0x68D688u, 0}, // PlayerTorchOff
        {0x6B4708u, 0x68D698u, 0}, // PlayerTorchCreated
        {0x6B4710u, 0x68D6B0u, 0}, // PlayerHeartBeat1
        {0x6B4718u, 0x68D6C8u, 0}, // PlayerHeartBeat2
        {0x6B4720u, 0x68D6E0u, 0}, // RadioStaticEnable
        {0x6B4728u, 0x68D6F8u, 0}, // RadioStaticDisable
        {0x6B4730u, 0x68D710u, 0}, // ScreenStaticEnable
        {0x6B4738u, 0x68D728u, 0}, // ScreenStaticDisable
        {0x6B4740u, 0x68D740u, 0}, // OneShotDestroyed
        {0x6B4620u, 0x68D758u, 0}, // TutorialBeenHit
        {0x6B4628u, 0x68D768u, 0}, // TutorialComboLevel1
        {0x6B4630u, 0x68D780u, 0}, // TutorialPickedUpEssence
        {0x6B4638u, 0x68D798u, 0}, // TutorialPenanceGaugeHalf
        {0x6B4640u, 0x68D7B8u, 0}, // TutorialLowEssenceReached
        {0x6B4648u, 0x68D7D8u, 0}, // TutorialLinkGaugeFull
        {0x6B4650u, 0x68D7F0u, 0}, // TutorialHasGrabbed
        {0x6B4658u, 0x68D808u, 0}, // TutorialEnemyDazed
        {0x6B46D0u, 0x68D820u, kBool}, // PlayerSwitchedWeaponLeft
        {0x6B46D8u, 0x68D840u, kBool}, // PlayerSwitchedWeaponRight
        {0x6B46E0u, 0x68D860u, kBool}, // PlayerSwitchedWeaponType
    };
    for (const auto &n : kNames)
        name(n[0], n[1], n[2]);
    static const uint32_t kHeard[] = {0x6B45E0u, 0x6B46B0u, 0x6B46B8u, 0x6B46C8u, 0x6B46C0u, 0x6B46E8u, 0x6B46F0u,
                                      0x6B46F8u, 0x6B4700u, 0x6B4708u, 0x6B4720u, 0x6B4728u, 0x6B4730u, 0x6B4738u,
                                      0x6B4740u, 0x6B4710u, 0x6B4718u, 0x6CBD80u, 0x6CBD88u, 0x6B4600u, 0x6B4608u,
                                      0x6BF8E8u, 0x6BF8F0u, 0x6BF8F8u, 0x6BF900u, 0x6BF910u};
    for (const uint32_t ref : kHeard)
        listen(ref, 0x8000);
    name(0x6BEEA8u, 0x68D880u, 0); // RespotPlayer
    listen(0x6BEEA8u, 0x8000);
    name(0x6BF950u, 0x68D890u, 0x68D8A0u); // FMARespotPlayer, RwMatrix*
    listen(0x6BF950u, 0x8000);
    listen(0x6F8868u, 0x8000);

    for (const uint32_t o : {0x1860u, 0x1864u, 0x1868u, 0x1870u, 0x1874u, 0x1878u})
        g.st32(self + o, 1);
    g.st32(self + 0x14C0, 0);
    zero(0x1830, 0x185C);
    zero(0x1BBC, 0x1BC4);
    g.st32(self + 0x1B5C, 0);
    g.st32(self + 0x186C, 0);
    // two angles of 30 degrees, with their cosines
    const float kDegToRad = asFloat(0x3C8EFA33u); // pi / 180
    g.stf(self + 0x1928, 30.0f);
    ctx->f[12] = asFloat(0x3F060A90u); // 30 degrees in radians
    call(rdram, ctx, runtime, 0x26C3A0u, {});
    ctx->f[12] = FPU_MUL_S(g.ldf(self + 0x1928), kDegToRad);
    g.stf(self + 0x1930, 30.0f);
    g.stf(self + 0x192C, ctx->f[0]);
    call(rdram, ctx, runtime, 0x26C3A0u, {});
    g.stf(self + 0x1934, ctx->f[0]);

    g.stf(self + 0x1B20, asFloat(0x3D23D70Au)); // 0.04
    g.stf(self + 0x1B24, 0.5f);
    g.stf(self + 0x1B1C, 0.75f);
    zero(0x1938, 0x1940);
    for (const uint32_t o : {0x1880u, 0x1890u, 0x18A0u, 0x18B0u})
        zero(o, o + 8);
    for (const uint32_t o : {0x18D0u, 0x1950u, 0x1954u, 0x18DCu, 0x18F0u, 0x18F4u})
        g.st32(self + o, 0);
    g.stf(self + 0x18F8, 1.0f);
    g.stf(self + 0x1900, 1.0f);
    g.st32(self + 0x1904, 0);
    g.st32(self + 0x1908, 0);
    {
        const uint64_t first = g.ldu64(self + 0x18F0);
        const uint32_t last = g.ld32(self + 0x18F8);
        g.stu64(self + 0x1910, first);
        g.st32(self + 0x1918, last);
    }
    zero(0x18E0, 0x18E8);
    for (const uint32_t o : {0x1A64u, 0x1A68u, 0x1A6Cu})
        g.st32(self + o, 0xFFFFFFFFu);
    g.st32(self + 0x1924, 0);
    g.st32(self + 0x44, 1);
    g.st32(self + 0x1920, 0);
    g.stf(self + 0x18D4, asFloat(0x3ECCCCCDu)); // 0.4
    zero(0x1B04, 0x1B18);
    zero(0x1A70, 0x1A7C);
    zero(0x1AA0, 0x1AB0);
    g.st32(self + 0x18D8, 0);
    g.st32(self + 0x187C, 0);
    const uint32_t parts = g.ld32(partsAt);
    g.st32(parts + 0xC, 1);
    g.st32(parts + 8, self);

    // the input flags, by name
    static const uint32_t kFlags[][2] = {
        {0x1540, 0x68D8B0u}, {0x1548, 0x68D8C0u}, {0x1558, 0x68D8C8u}, {0x1560, 0x68D8D8u}, {0x1568, 0x68D8E8u},
        {0x1570, 0x68D8F8u}, {0x1578, 0x68D908u}, {0x1BC8, 0x68D918u}, {0x1580, 0x68D928u}, {0x1588, 0x68D940u},
        {0x1598, 0x68D950u}, {0x15A0, 0x68D968u}, {0x15A8, 0x68D980u}, {0x15B0, 0x68D998u}, {0x15B8, 0x68D9B0u},
        {0x15C0, 0x68D9C8u}, {0x15C8, 0x68D9D8u}, {0x15D0, 0x68D9E8u}, {0x15D8, 0x68D9F8u}, {0x15E0, 0x68DA08u},
        {0x15E8, 0x68DA18u}, {0x15F0, 0x68DA28u}, {0x15F8, 0x68DA38u}, {0x1600, 0x68DA40u}, {0x1608, 0x68DA58u},
        {0x1618, 0x68DA70u}, {0x1610, 0x68DA88u}, {0x1620, 0x68DAA0u}, {0x1628, 0x68DAB0u}};
        // HasBlocked .. HasToggled, SwitchWeapon, HasBlockedReleased .. HasToggledReleased, HeldWeaponClass,
        // LockedToEnemy, PickupFloor .. PickupNoAnim, Fatigued, Injured, StrafeForwardValue, StrafeSidewaysValue,
        // ForwardMovementValue, EnableFinishingMove, HasBullets, HasAmmo
    for (const auto &fl : kFlags)
        g.st32(self + fl[0], fl[1]);
    const float most = g.ldf(0x68DAB8u); // FLT_MAX
    g.stf(self + 0x1530, most);
    g.stf(self + 0x152C, most);
    g.stf(self + 0x1B28, 1.0f);
    for (const uint32_t o : {0x14E8u, 0x14D4u, 0x14D8u, 0x14DCu, 0x1534u, 0x1538u, 0x153Cu, 0x14E0u, 0x14E4u})
        g.st32(self + o, 0);

    if (const uint32_t table = call(rdram, ctx, runtime, 0x1620A8u, {2}))
        g.st32(self + 0x26C, table);
    if (const uint32_t table = call(rdram, ctx, runtime, 0x1620A8u, {3}))
        g.st32(self + 0x270, table);
    g.st32(self + 0x1A98, 0);
    g.st32(self + 0x1A9C, 0);
    // the frame updates, heard first
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    listen(0x6F8880u, 0xFFFF);
    listen(0x6F8898u, 0xFFFF);
    listen(0x6F86B8u, 0x8000);
    listen(0x6F86C0u, 0x8000);
    call(rdram, ctx, runtime, 0x1EF940u, {g.ld32(0x6B4120u), 0});

    // the camera and aim defaults
    for (const uint32_t o : {0x19ECu, 0x19D4u, 0x19D8u, 0x19DCu, 0x19E8u})
        g.st32(self + o, 0xFFFFFFFFu);
    g.stf(self + 0x19B0, 4.0f);
    g.stf(self + 0x19B4, 5.0f);
    g.stf(self + 0x19BC, 100.0f);
    g.stf(self + 0x19C0, 64.0f);
    g.stf(self + 0x1A20, asFloat(0x3E99999Au)); // 0.3
    g.stf(self + 0x19B8, 90.0f);
    g.stf(self + 0x19A8, 0.75f);
    g.st32(self + 0x197C, 1);
    g.st32(self + 0x1524, 1);
    g.st32(self + 0x1528, 1);
    g.stf(self + 0x19AC, 2.0f);
    for (const uint32_t o : {0x1A28u, 0x1A24u, 0x19F8u, 0x19FCu, 0x1A00u, 0x1980u, 0x14CCu, 0x1988u, 0x198Cu, 0x19C4u,
                             0x19C8u, 0x19CCu, 0x19D0u, 0x19E0u, 0x19E4u, 0x19F0u, 0x19F4u, 0x1A04u})
        g.st32(self + o, 0);
    const uint32_t origin = frame.at(0);
    g.stf(origin, 0.0f);
    g.stf(origin + 4, 0.0f);
    g.stf(origin + 8, 0.0f);
    g.stf(self + 0x1A08, 90.0f);
    g.stf(self + 0x1A0C, 180.0f);
    g.stf(self + 0x1A14, -60.0f);
    g.stf(self + 0x1A18, 30.0f);
    g.stf(self + 0x1A1C, -20.0f);
    g.stf(self + 0x1A10, 60.0f);
    zero(0x1A2C, 0x1A34);
    g.stu64(self + 0x1A40, g.ldu64(origin));
    g.st32(self + 0x1A48, g.ld32(origin + 8));
    zero(0x1A50, 0x1A58);
    g.st32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14, self); // this is the player

    g.stf(self + 0x1BD0, 3.0f);
    g.stf(self + 0x1BD8, 1.0f);
    g.stf(self + 0x1BDC, asFloat(0x3DCCCCCDu)); // 0.1
    g.stf(self + 0x1BE0, 2.0f);
    g.stf(self + 0x1BD4, 2.0f);
    zero(0x1ABC, 0x1AF8);
    zero(0x1AFC, 0x1B00);
    g.st32(self + 0x1B58, 1);
    g.st32(self + 0x1AB8, 0);
    g.st32(self + 0x1B50, self);
    g.st32(self + 0x1B54, 0);
    zero(0x14F0, 0x14F8);
    zero(0x1B60, 0x1B68);
    g.stf(self + 0x1BAC, asFloat(0x3ECCCCCDu)); // 0.4
    g.stf(self + 0x1BA4, asFloat(0x3ECCCCCDu));
    for (const uint32_t o : {0x1BB4u, 0x1AB4u, 0x1B7Cu, 0x1BA0u, 0x1BA8u})
        g.st32(self + o, 0);
    g.st32(self + 0x1458, 1);
    zero(0x1B70, 0x1B9C);
    for (const uint32_t o : {0x1BB0u, 0x1BB8u, 0x1BE4u})
        g.st32(self + o, 0);
    ctx->f[0] = 3.0f;
    ret(ctx, self);
}
