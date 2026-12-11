// 0x10FD58 ConstructUiSounds_10FD58(obj, chunks): the constructor of the UI sound player (it plays the
// sounds for the menu messages). Base Construct_13C168, the part at +0x44 (InitVtable68A2D0_10F140), the vtables
// 0x68A6C8 / 0x68A6B0 / 0x68A6E8; the first one made is kept at *0x6B4388 (*0x6B438C = 1). +0x4C..+0xC4 are
// cleared. Only when no other is live (*0x338304) it becomes the live one, names the 33 UI message ids at 0x6B4390..
// 0x6B4490 ("MsgUiNavigateUp" .. "MsgUiKonamiCode", RefSetString_1FE690), listens to each (+0x38,
// Call1FECD8IfNot701A70_1FF260 with 0x8000) and gives its part the "rwID_AUDIOCUES" chunk (FindInChunks_1FE338,
// SetIfEmpty_10F1C8). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10FD58, ConstructUiSounds_10FD58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), chunks = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t part = obj + 0x44;
    g.st32(frame.at(0), chunks);
    g.st32(frame.at(4), part);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    call(rdram, ctx, runtime, 0x10F140u, {part});
    g.st32(obj + 0x3C, 0x68A6C8u);
    g.st32(obj + 0x48, 0x68A6B0u);
    g.st32(obj + 0x34, 0x68A6E8u);
    if (g.ld32(0x6B438Cu) == 0)
    {
        g.st32(0x6B438Cu, 1);
        g.st32(0x6B4388u, obj);
    }
    for (uint32_t o = 0x4C; o <= 0xC4; o += 4)
        g.st32(obj + o, 0);
    if (g.ld32(0x338304u) != 0)
    {
        setReg(ctx, 2, obj);
        retVoid(ctx);
        return;
    }
    g.st32(0x338304u, obj);

    // the UI messages, by name ("MsgUiNavigateUp" .. "MsgUiKonamiCode")
    static const uint32_t kNames[33] = {
        0x68A3A0u, 0x68A3B0u, 0x68A3C8u, 0x68A3E0u, 0x68A3F8u, 0x68A410u, 0x68A420u, 0x68A430u, 0x68A448u,
        0x68A458u, 0x68A470u, 0x68A480u, 0x68A490u, 0x68A4A8u, 0x68A4B8u, 0x68A4D0u, 0x68A4E8u, 0x68A500u,
        0x68A518u, 0x68A538u, 0x68A548u, 0x68A558u, 0x68A568u, 0x68A578u, 0x68A588u, 0x68A598u, 0x68A5A8u,
        0x68A5B8u, 0x68A5C8u, 0x68A5E0u, 0x68A5F0u, 0x68A600u, 0x68A610u};
    const uint32_t kIds = 0x6B4390u; // 33 ids, 8 bytes apart
    for (uint32_t i = 0; i < 33; ++i)
        call(rdram, ctx, runtime, 0x1FE690u, {kIds + i * 8, kNames[i], 0});
    for (uint32_t i = 0; i < 33; ++i)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, kIds + i * 8, 0, 0x8000});
    const uint32_t cues = call(rdram, ctx, runtime, 0x1FE338u, {g.ld32(frame.at(0)), 0x68A620u}); // "rwID_AUDIOCUES"
    call(rdram, ctx, runtime, 0x10F1C8u, {g.ld32(frame.at(4)), cues});
    setReg(ctx, 2, obj);
    retVoid(ctx);
}
