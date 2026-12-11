// 0x11F768 ConstructCharacter_11F768(ch, chunks): the constructor of a fighting character (the base under the
// player and the enemies). Base Construct_100000, the part at +0x310 (InitVtable68A2D0_10F140, later given the
// "rwID_AUDIOCUES" chunk: FindInChunks_1FE338, SetIfEmpty_10F1C8), the vtables 0x68C1C0 / 0x68C0A0 / 0x68C060 /
// 0x68C048 / 0x68C1E0; refs +0xBF0 / +0xBF8 cleared (ClearRef_1FEF98), the state fields set (most 0; 1 at +0xBD0,
// +0xBD4, +0xC8C, +0xCA4, +0xCDC, +0xD10, +0xDF0, +0xE5C, +0xE84, +0xF34; 1.0 at +0xCF8, +0xE08, +0xE24, +0xE80,
// +0xF5C, +0xF60; 100 at +0xBD8 / +0xBDC; -10 at +0xE18; -1 at +0xCA8; four {-1, -1.0, 0} at +0xF00; 16 at +0xF7C),
// the 10 slots at +0xF84 (Init10Slots_1063B8 with +0xC4) and the 23 state variable names at +0xD1C (8 apart:
// "CurrentHealth" .. "StruggleLost"). It listens (+0x38, Call1FECD8IfNot701A70_1FF260, 0x8000) to *0x6BF888,
// *0x6BF880, *0x6F86C8, *0x6F86D0, "FMASetState" (0x6BF948), "MsgGrabCancel", "MsgSetGrabSyncState" and the
// IGCInfo messages 0x6CBCF0 / 0x6CBCF8 / 0x6CBD00, names "PauseEnemies", "MsgGrabStarted", "MsgGrabFinished"
// (RefSetString_1FE690), takes a group (NewGroup_141060 into +0xF6C) and a free node for +0x44 (TakeFreeNode2
// _151360 in *0x3384FC), makes its 0x74-byte helper (_202160, Construct_165EF0 into +0xEAC; SetFloat54AtMost1
// _167328 1, SetPoint4C50_1672F0 (0.6, 0.6)) and clears +0x144C.., +0xE88 (0x20), +0x1460 (0x40), +0x14A0 (0x10).
// Returns ch.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11F768, ConstructCharacter_11F768, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ch = arg(ctx, 0), chunks = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t listener = ch + 0x38;
    auto zero = [&](std::initializer_list<uint32_t> offsets) {
        for (uint32_t o : offsets)
            g.st32(ch + o, 0);
    };
    auto listen = [&](uint32_t id, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FF260u, {listener, id, type, 0x8000});
    };
    auto name = [&](uint32_t id, uint32_t text, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FE690u, {id, text, type});
    };

    g.st32(frame.at(0), chunks);
    call(rdram, ctx, runtime, 0x100000u, {ch});
    call(rdram, ctx, runtime, 0x10F140u, {ch + 0x310});
    g.st32(ch + 0x3C, 0x68C1C0u);
    g.st32(ch + 0x48, 0x68C0A0u);
    g.st32(ch + 0x84, 0x68C060u);
    g.st32(ch + 0x314, 0x68C048u);
    g.st32(ch + 0x34, 0x68C1E0u);
    zero({0xB4C, 0xB24, 0xB2C, 0xB6C, 0xB40, 0xB3C, 0xB48});
    call(rdram, ctx, runtime, 0x1FEF98u, {ch + 0xBF0});
    call(rdram, ctx, runtime, 0x1FEF98u, {ch + 0xBF8});
    for (uint32_t o = 0xD1C; o <= 0xDD0; o += 4)
        g.st32(ch + o, 0);
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st32(ch + 0xF00 + 12 * i, 0xFFFFFFFFu);
        g.stf(ch + 0xF04 + 12 * i, -1.0f);
        g.st32(ch + 0xF08 + 12 * i, 0);
    }
    g.st32(ch + 0xF78, 0);
    g.st32(ch + 0xF7C, 0x10);
    call(rdram, ctx, runtime, 0x1063B8u, {ch + 0xF84, g.ld32(ch + 0xC4)});
    g.st32(frame.at(0xC), ch + 0x44);
    g.st32(frame.at(8), ch + 0x1460);
    g.st32(frame.at(4), ch + 0x14A0);

    // the state
    zero({0xC70, 0xC78, 0xF54, 0xF58, 0xCC4, 0xCC8, 0xCC0, 0xCF4, 0xCF8});
    g.stf(ch + 0xCF8, 1.0f);
    zero({0xCF0, 0xD04, 0xD08, 0xD00, 0xBB8, 0xCE4, 0xCE8, 0xCE0, 0xE34, 0xE38, 0xE30, 0xE44, 0xE48, 0xE40, 0xC64,
          0xC68, 0xC60, 0xEC8, 0xECC, 0xED0, 0xC7C, 0xC90, 0xC98, 0xC80, 0xC84, 0xC88, 0xE50, 0xE54, 0xE58, 0xE64,
          0xC94, 0xCD8, 0xE20, 0xE1C, 0xE14, 0xC54, 0xC58, 0xC50, 0xDEC, 0xC00, 0xD18, 0xCD4, 0xC9C, 0xE60, 0xCB4,
          0xCB8, 0xCB0, 0xCD0, 0xBE0, 0xBE4, 0xBE8, 0xBEC, 0xBC4, 0xBC0, 0x14B4, 0xF64, 0xF68});
    for (uint32_t o : {0xBD0u, 0xE84u, 0xD10u, 0xBD4u, 0xE5Cu, 0xC8Cu, 0xDF0u, 0xCDCu})
        g.st32(ch + o, 1);
    for (uint32_t o : {0xE80u, 0xE24u, 0xF5Cu, 0xF60u})
        g.stf(ch + o, 1.0f);
    g.stf(ch + 0xE18, -10.0f);
    g.stf(ch + 0xBDC, 100.0f);
    g.stf(ch + 0xBD8, 100.0f);
    g.st32(ch + 0xCA8, 0xFFFFFFFFu);

    // t0-t3 are left pointing at state fields by the game
    setReg(ctx, 8, ch + 0xCC0);
    setReg(ctx, 9, ch + 0xCF0);
    setReg(ctx, 10, ch + 0xD00);
    setReg(ctx, 11, ch + 0xCE0);
    listen(0x6BF888u, 0);
    listen(0x6BF880u, 0);
    listen(0x6F86C8u, 0);
    listen(0x6F86D0u, 0);
    name(0x6BF948u, 0x68BBC0u, 0x68BBD0u); // "FMASetState", "RwChar*"
    listen(0x6BF948u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {ch + 0xE88, 0, 0x20}); // memset

    zero({0xEA8, 0xE10, 0xE04, 0xE08, 0xE00});
    g.st32(ch + 0xF34, 1);
    const float none = g.ldf(ch + 0xE00); // 0
    g.stf(ch + 0xE08, 1.0f);
    g.st32(ch + 0xCA4, 1);
    for (uint32_t o : {0xF48u, 0xF44u, 0xF40u})
        g.stf(ch + o, none);
    zero({0xEB8, 0xEBC, 0xEC0, 0xEC4, 0xF6C, 0xBBC, 0xF80, 0xF30, 0xF50});
    const uint32_t cues = call(rdram, ctx, runtime, 0x1FE338u, {g.ld32(frame.at(0)), 0x68BBD8u}); // "rwID_AUDIOCUES"
    call(rdram, ctx, runtime, 0x10F1C8u, {ch + 0x310, cues});

    // the state variable names ("CurrentHealth" .. "StruggleLost")
    static const uint32_t kVariables[23] = {
        0x68BBE8u, 0x68BBF8u, 0x68BC08u, 0x68BC18u, 0x68BC28u, 0x68BC38u, 0x68BC50u, 0x68BC60u,
        0x68BC70u, 0x68BC80u, 0x68BC90u, 0x68BCA0u, 0x68BCB0u, 0x68BCC0u, 0x68BCD0u, 0x68BCD8u,
        0x68BCE8u, 0x68BD08u, 0x68BD28u, 0x68BD38u, 0x68BD48u, 0x68BD58u, 0x68BD68u};
    for (uint32_t i = 0; i < 23; ++i)
        g.st32(ch + 0xD1C + 8 * i, kVariables[i]);
    g.stf(ch + 0xD14, none);
    for (uint32_t o : {0xEF8u, 0xEF4u, 0xEF0u, 0xEFCu})
        g.stf(ch + o, none);
    zero({0xCA0, 0xDDC, 0xDE0, 0xDE4, 0xDE8, 0xF70});
    g.stf(ch + 0xEB4, none);
    zero({0xF74, 0xEAC, 0xBC8});
    name(0x6B45F8u, 0x68BD78u, 0);          // "PauseEnemies"
    name(0x6B4600u, 0x68BD88u, 0x68BD98u);  // "MsgGrabStarted", "CEnemyBehaviour*"
    name(0x6B4608u, 0x68BDB0u, 0);          // "MsgGrabFinished"
    name(0x6B4610u, 0x68BDC0u, 0x68BDD0u);  // "MsgGrabCancel", "CCharacterBehaviour*"
    listen(0x6B4610u, 0);
    name(0x6B4618u, 0x68BDE8u, 0x68BE00u);  // "MsgSetGrabSyncState", "RwInt32"
    listen(0x6B4618u, 0);
    g.st32(ch + 0xF6C, call(rdram, ctx, runtime, 0x141060u, {g.ld32(ch + 0xC4)}));
    listen(0x6CBCF0u, 0x68BE08u); // "IGCInfo*"
    listen(0x6CBCF8u, 0x68BE08u);
    listen(0x6CBD00u, 0);
    call(rdram, ctx, runtime, 0x151360u, {g.ld32(0x3384FCu), g.ld32(frame.at(0xC))});

    // the helper
    const uint32_t memory = call(rdram, ctx, runtime, 0x202160u, {0x74});
    const uint32_t helper = call(rdram, ctx, runtime, 0x165EF0u, {memory, g.ld32(frame.at(0)), g.ld32(ch + 0xC4)});
    g.st32(ch + 0xEAC, helper);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x167328u, {helper});
    ctx->f[12] = asFloat(0x3F19999Au); // 0.6
    ctx->f[13] = ctx->f[12];
    call(rdram, ctx, runtime, 0x1672F0u, {g.ld32(ch + 0xEAC)});
    zero({0x144C, 0x1450, 0x1454, 0x1458, 0x145C, 0x14B0});
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(frame.at(8)), 0, 0x40});
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(frame.at(4)), 0, 0x10});
    setReg(ctx, 2, ch);
    retVoid(ctx);
}
