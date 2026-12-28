// Hand-written game functions 0x1915F0 to 0x196A98 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1915F0 ReadRecords_1915F0
//   0x191720 HandleMessage_191720
//   0x1918C0 CollectItem_1918C0
//   0x191B50 SetupItem_191B50
//   0x191E60 FileStatics_191E60
//   0x191ED8 New191F50_191ED8
//   0x191F20 HasFieldEC
//   0x191F30 MarkIfOwner_191F30
//   0x191F50 Construct_191F50
//   0x192030 InitOnceF0
//   0x192070 Shutdown_192070
//   0x1920F0 RemoveFromSceneList_1920F0
//   0x192130 ClearFieldB8_192130
//   0x192138 SetHighByte62To10
//   0x192168 StaticConstructors_192168
//   0x192188 StaticDestructors_192188
//   0x1921A8 StaticRefs_1921A8
//   0x1922D0 StepTowardTarget
//   0x192380 SetFadeTarget
//   0x192468 SetGlobal338B30_192468
//   0x192480 DestroyStatics_192480
//   0x1924A0 StaticDestructors_1924A0
//   0x1924C0 CreateHandler_1924C0
//   0x1925E8 WaitPad_1925E8
//   0x192738 PollPad_192738
//   0x192870 Construct_192870
//   0x192990 InitPadInput_192990
//   0x192CD8 Dtor_192CD8
//   0x193230 HandlePadMessage_193230
//   0x193A30 ReadRecords_193A30
//   0x193E90 MapPadButtons
//   0x194018 FeedPadToHud_194018
//   0x194330 FileStatics_194330
//   0x1943A8 CallMemset_1943A8
//   0x1943C8 New192870_1943C8
//   0x194410 ClearPendingFlags_194410
//   0x194458 ReadPad_194458
//   0x194528 StaticConstructors_194528
//   0x194548 StaticDestructors_194548
//   0x194568 Construct_194568
//   0x1947B0 Construct1947B0
//   0x1948E0 Destruct_1948E0
//   0x194A90 LoadRefs_194A90
//   0x194BB8 LookupFloatById
//   0x194C68 FileStatics_194C68
//   0x194CE0 New194568_194CE0
//   0x194D28 ClearBlock_194D28
//   0x194D78 StaticConstructors_194D78
//   0x194D98 StaticDestructors_194D98
//   0x194DB8 ReadMeshSection_194DB8
//   0x194FC8 FreeBuffersAndDelete_194FC8
//   0x195040 MatchTaggedPlugin_195040
//   0x195160 QueryWithCallback_195160
//   0x1951A0 AddIfType_1951A0
//   0x1952D0 QueryWithCallback_1952D0
//   0x195310 MatchKeyword4
//   0x1953C8 ReadKeyTable_1953C8
//   0x195780 DeleteArrayAndObject_195780
//   0x1957F8 FlushQuadBuffer_1957F8
//   0x1958D0 AddSprite_1958D0
//   0x195C18 DrawMapView_195C18
//   0x196470 CreateTexture4Bit_196470
//   0x196660 ClearFields_196660
//   0x196698 LoadFont_196698
//   0x196780 InitTextures_196780
//   0x196838 DestroyRasters338B98
//   0x1968A8 ReadTable_1968A8
//   0x196938 FreeWithBuffer_196938
//   0x196978 CallSetBothVectorsEx_196978
//   0x1969C0 Delete_1969C0
//   0x1969E8 SetupFromKey_1969E8
//   0x196A80 GetField0_196A80
//   0x196A88 AddressOfField4
//   0x196A90 DoNothing_196A90
//   0x196A98 ReadArray_196A98

// ===== 0x1915F0 ReadRecords_1915F0 (was 001915f0_ReadRecords_1915F0.cpp) =====
// 0x1915F0 ReadRecords_1915F0(obj, src): func_188CF8 (0x188CF8)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD98)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6995A0): type 0 keeps the data address in obj+0xC0, 1 in obj+0xC4 (0 for an empty
// string), 2 sets obj+0xE0 = (first data word != 0), 3 AssignRef1FECD8 (0x1FF3D0)(obj + 0x78, obj + 0xE4, data, 0),
// 4 copies the word to obj+0x110. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader,
// 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_001915f0 {
PS2X_DECOMP(0x1915F0, ReadRecords_1915F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x188CF8u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD98u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x6A0000u);
        switch (type)
        {
        case 0: g.st32(obj + 0xC0, record + 8); break;
        case 1:
            g.st32(obj + 0xC4, record + 8);
            if (record + 8 != 0 && g.ld8(record + 8) == 0)
                g.st32(obj + 0xC4, 0);
            break;
        case 2: g.st32(obj + 0xE0, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 3: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x78, obj + 0xE4, record + 8, 0}); break;
        case 4: g.st32(obj + 0x110, g.ld32(record + 8)); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001915f0

// ===== 0x191720 HandleMessage_191720 (was 00191720_HandleMessage_191720.cpp) =====
// 0x191720 HandleMessage_191720(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj+0x40, msg), then by the message id:
// - obj+0xE4's while +0xE0 is set: calls obj's handler (vtable obj+0x30: +0x54 at obj + the half +0x50).
// - 0x6F8880's: Shutdown_192070 (0x192070)(obj) when +0x100 is set; else, when +0x104 is set, removes the clump +0xDC
//   from the world +0xD8 (WorldRemoveClump25E668 (0x25E668), then +0xDC = 0) when both are set, calls
//   FindThenApply_17BA68 (0x17BA68)(the word 0x33870C, +0xD4), clears +0x104 and releases the ref obj+0x78
//   (ReleaseRef (0x1FEC30)(obj+0x78, 0x6F8880)).
// - 0x6F8898's: when +0x104 or +0x100 is set, releases obj+0x78 from 0x6F8898 and takes 0x6F8880 into it
//   (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x78, 0x6F8880, 0, 0x8000)).
// - 0x6BF898's: with +0xC4 set, obj+0xC8 = func_18D538 (0x18D538)(the word 0x338B2C, +0xC4).
// - 0x6BF880's while +0xE0 is clear: calls obj's handler as above.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00191720 {
PS2X_DECOMP(0x191720, HandleMessage_191720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const auto callHandler = [&]() {
        const uint32_t vtable = g.ld32(obj + 0x30);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x50));
        const uint32_t fn = g.ld32(vtable + 0x54);
        setReg(ctx, 3, fn);
        return call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(adjust))});
    };
    call(rdram, ctx, runtime, 0x13C2F0u, {obj + 0x40});
    if (g.ld32(msg) == g.ld32(obj + 0xE4) && g.ld32(obj + 0xE0) != 0)
        return ret(ctx, callHandler());
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    if (id == g.ld32(0x6F8880u))
    {
        if (g.ld32(obj + 0x100) != 0)
            return (static_cast<void>(call(rdram, ctx, runtime, 0x192070u, {obj})), retVoid(ctx));
        if (g.ld32(obj + 0x104) == 0)
            return ret(ctx, 0);
        const uint32_t world = g.ld32(obj + 0xD8);
        if (world != 0)
        {
            const uint32_t clump = g.ld32(obj + 0xDC);
            if (clump != 0)
            {
                call(rdram, ctx, runtime, 0x25E668u, {clump, world});
                g.st32(obj + 0xDC, 0);
            }
        }
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0xD4)});
        g.st32(obj + 0x104, 0);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, 0x6F8880u})), retVoid(ctx));
    }
    if (id == g.ld32(0x6F8898u))
    {
        if (g.ld32(obj + 0x104) == 0 && g.ld32(obj + 0x100) == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, 0x6F8898u});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x78, 0x6F8880u, 0, 0x8000})), retVoid(ctx));
    }
    if (id == g.ld32(0x6BF898u))
    {
        const uint32_t key = g.ld32(obj + 0xC4);
        if (key == 0)
            return ret(ctx, 0x340000u);
        g.st32(obj + 0xC8, call(rdram, ctx, runtime, 0x18D538u, {g.ld32(0x338B2Cu), key}));
        return ret(ctx, g.ld32(obj + 0xC8));
    }
    if (id != g.ld32(0x6BF880u))
        return ret(ctx, 0x6C0000u);
    const uint32_t busy = g.ld32(obj + 0xE0);
    if (busy != 0)
        return ret(ctx, busy);
    ret(ctx, callHandler());
}
} // namespace fn_00191720

// ===== 0x1918C0 CollectItem_1918C0 (was 001918c0_CollectItem_1918C0.cpp) =====
// 0x1918C0 CollectItem_1918C0(item, owner, equip): picks up an item in the world (nothing without its clump name
// +0xD4). A scripted item (+0x108) holds +0x104 = 1 and sends the ref 0x6F8898 from item+0x78 (0x1FF260); else the
// clump is found and handled (FindThenApply_17BA68 (0x17BA68)(*0x33870C, name)). A placed clump (+0xD8, +0xDC) is
// taken out of the world (0x25E668) and +0xDC cleared. The settings object 0x338B2C gets the item
// (CallWithFieldsC0C4_190440 (0x190440)) and, with equip, it is set as the held one (SetFieldE0 0x191370); +0xFC =
// owner. A scripted item fires its vtable entry +0x58/+0x5C (vtable +0x30) and, with the hud 0x339168, asks it to
// show event 6 (0x1B0930). Otherwise the message "msg_item_collected" / "msg_item_equipped" and the item's name
// (+0xD0 when equipping and set, else +0xCC) are looked up (0x1F3648), joined into a new wide string +0xF8
// (StrLen16, func_202490, sprintfWide), and either shown by the hud (event 8 with {result, text} on the stack; item
// +0x10C, which also sets +0x100 and sends 0x6F8898) or put in a new text box +0xF4 (0x2023C0(0xCC), Construct_153738,
// ResetBuffer_153ED0, SetPairC4 with the callback 0x191F30, Start_153108; ref 0x6F8880 sent, +0x100 = 0). Ends by
// reading the ref 0x6B4488 when it is live; v0 is what the game leaves there.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001918c0 {
PS2X_DECOMP(0x1918C0, CollectItem_1918C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    const uint32_t owner = arg(ctx, 1);
    const uint32_t equip = arg(ctx, 2);
    const Frame frame(ctx, 0x90);
    const uint32_t refs = item + 0x78;
    const uint32_t hud = 0x339168u;

    const uint32_t clumpName = g.ld32(item + 0xD4);
    if (clumpName == 0)
        return retVoid(ctx); // v0 as the caller left it
    uint32_t message = 0x6995B8u; // "msg_item_collected"
    if (g.ld32(item + 0x108) != 0)
    {
        g.st32(item + 0x104, 1);
        call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8898u, 0, 0x8000});
    }
    else
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), clumpName});
    const uint32_t placed = g.ld32(item + 0xD8);
    if (placed != 0)
    {
        const uint32_t clump = g.ld32(item + 0xDC);
        if (clump != 0)
        {
            call(rdram, ctx, runtime, 0x25E668u, {clump, placed});
            g.st32(item + 0xDC, 0);
        }
    }
    const uint32_t settings = g.ld32(0x338B2Cu);
    const uint32_t entry = call(rdram, ctx, runtime, 0x190440u, {settings, item, 0});
    if (equip != 0)
    {
        call(rdram, ctx, runtime, 0x191370u, {settings, entry});
        message = 0x6995D0u; // "msg_item_equipped"
    }
    g.st32(item + 0xFC, owner);

    if (g.ld32(item + 0x108) != 0)
    {
        const uint32_t vtable = g.ld32(item + 0x30);
        const int16_t adjust = int16_t(g.ld16(vtable + 0x58));
        call(rdram, ctx, runtime, g.ld32(vtable + 0x5C), {item + uint32_t(int32_t(adjust))});
        const uint32_t hudObj = g.ld32(hud);
        if (hudObj != 0)
        {
            setReg(ctx, 8, 1);
            call(rdram, ctx, runtime, 0x1B0930u, {hudObj, 6, entry, 1});
        }
    }
    else
    {
        const uint32_t text = call(rdram, ctx, runtime, 0x1F3648u, {message, 0});
        uint32_t namePtr = 0;
        if (equip != 0)
            namePtr = g.ld32(item + 0xD0);
        if (namePtr == 0)
            namePtr = g.ld32(item + 0xCC);
        const uint32_t name = call(rdram, ctx, runtime, 0x1F3648u, {namePtr, 0});
        uint32_t length = call(rdram, ctx, runtime, 0x317700u, {text});
        length += call(rdram, ctx, runtime, 0x317700u, {name});
        length += 2;
        const uint32_t joined = call(rdram, ctx, runtime, 0x202490u, {length << 1, 2});
        g.st32(item + 0xF8, joined);
        call(rdram, ctx, runtime, 0x314E00u, {joined, text, name}); // sprintfWide(joined, message, name)
        if (g.ld32(item + 0x10C) != 0)
        {
            g.st32(item + 0x100, 1);
            call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8898u, 0, 0x8000});
            const uint32_t hudObj = g.ld32(hud);
            if (hudObj != 0)
            {
                const uint32_t pair = frame.at(0);
                g.st32(pair, entry);
                g.st32(pair + 4, g.ld32(item + 0xF8));
                setReg(ctx, 8, 1);
                call(rdram, ctx, runtime, 0x1B0930u, {hudObj, 8, pair, 0});
            }
        }
        else
        {
            const uint32_t box = call(rdram, ctx, runtime, 0x153738u, {call(rdram, ctx, runtime, 0x2023C0u, {0xCC, 2})});
            g.st32(item + 0xF4, box);
            call(rdram, ctx, runtime, 0x153ED0u, {box, g.ld32(item + 0xF8), 0});
            call(rdram, ctx, runtime, 0x153F18u, {g.ld32(item + 0xF4), 0x191F30u, item});
            call(rdram, ctx, runtime, 0x153108u, {g.ld32(item + 0xF4)});
            call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8880u, 0, 0x8000});
            g.st32(item + 0x100, 0);
        }
    }

    const uint32_t ref = g.ld32(0x6B4488u);
    if (ref == g.ld32(0x701A70u))
        return ret(ctx, 0x6B0000u); // the lui left in v0
    const uint32_t pair = frame.at(0x10);
    if (g.ld32(ref) == 0)
        return ret(ctx, pair);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {pair})), retVoid(ctx));
}
} // namespace fn_001918c0

// ===== 0x191B50 SetupItem_191B50 (was 00191b50_SetupItem_191B50.cpp) =====
// 0x191B50 SetupItem_191B50(item): places an item from its definition item+0xC8 unless the settings object 0x338B2C
// already has its name (HasName_190DF0 (0x190DF0)(settings, item+0xC0)). Kinds 2 / 3 are held (+0xEC = 1); the part
// CallIfField64_18C978 (def, held) goes to +0xD4; with a world (the scene *0x33870C, its +0xC, +0x5C -> +0xDC) the
// clump CallIfField68_18C9A8 (def) goes to +0xD8 and its atomics get the callback 0x192138 (RpClumpForAllAtomics).
// The two names def+0x50 / +0x54 are copied into new blocks +0xCC / +0xD0 (strlen hook 0x7310BC, func_202490,
// TerminateThenHook731098). +0x108 / +0x10C = kind is 4 / 0. The frame +0x80 is replaced by the part's
// (ReplaceField40_13C2A8 (item+0x40, part+4)) keeping its 0x40-byte matrix (saved on the stack, RwFrameSetIdentity,
// restored, LinkIntoList731084), item+0 = frame+0x10; then AddUnless188BD8 (0x188B10)(*0x338AC0, item),
// CallOnOwnerList_17BA40 (0x17BA40)(scene, part, scene+0xC) and, with a clump, its frame is reset and made a child of
// the item's (RwFrameAddChild) and the clump added to the world (WorldAddClump25E578). v0 = the last answer.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00191b50 {
PS2X_DECOMP(0x191B50, SetupItem_191B50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t strlenHook = 0x7310BCu;

    const uint32_t known = call(rdram, ctx, runtime, 0x190DF0u, {g.ld32(0x338B2Cu), g.ld32(item + 0xC0)});
    if (known != 0)
        return ret(ctx, known);
    const uint32_t def = g.ld32(item + 0xC8);
    if (def == 0)
        return ret(ctx, 0x340000u); // the lui left in v0
    const uint32_t kind = g.ld32(def + 0x44);
    const uint32_t scene = g.ld32(0x33870Cu);
    const uint32_t sceneInfo = g.ld32(scene + 0xC);
    const uint32_t held = kind == 2 || kind == 3 ? 1 : 0;
    g.st32(item + 0xEC, held);
    g.st32(item + 0xD4, call(rdram, ctx, runtime, 0x18C978u, {g.ld32(item + 0xC8), held}));
    const uint32_t world = g.ld32(sceneInfo + 0x5C);
    g.st32(item + 0xDC, world);
    if (world != 0)
    {
        const uint32_t clump = call(rdram, ctx, runtime, 0x18C9A8u, {g.ld32(item + 0xC8)});
        g.st32(item + 0xD8, clump);
        if (clump != 0)
            call(rdram, ctx, runtime, 0x255168u, {clump, 0x192138u, 0});
    }

    // copies a name into a new block
    const auto copyName = [&](uint32_t name, uint32_t field) {
        if (name == 0 || int8_t(g.ld8(name)) == 0)
            return;
        const uint32_t size = call(rdram, ctx, runtime, g.ld32(strlenHook), {name}) + 1;
        const uint32_t block = call(rdram, ctx, runtime, 0x202490u, {size, 2});
        g.st32(field, block);
        call(rdram, ctx, runtime, 0x206E68u, {block, name, size});
    };
    copyName(g.ld32(g.ld32(item + 0xC8) + 0x50), item + 0xCC);
    copyName(g.ld32(g.ld32(item + 0xC8) + 0x54), item + 0xD0);

    const uint32_t definition = g.ld32(item + 0xC8);
    const uint32_t holder = item + 0x40;
    const uint32_t part = g.ld32(item + 0xD4);
    g.st32(item + 0x108, g.ld32(definition + 0x44) == 4 ? 1 : 0);
    g.st32(item + 0x10C, g.ld32(definition + 0x44) == 0 ? 1 : 0);
    // the frame's matrix (+0x10, 0x40 bytes) saved on the stack, two halves of four doublewords
    const uint32_t saved = frame.at(0);
    uint64_t half[4];
    const uint32_t oldFrame = g.ld32(holder + 0x40);
    for (uint32_t h = 0; h < 0x40; h += 0x20)
    {
        for (uint32_t k = 0; k < 4; ++k)
            half[k] = g.ldu64(oldFrame + 0x10 + h + 8 * k);
        for (uint32_t k = 0; k < 4; ++k)
            g.stu64(saved + h + 8 * k, half[k]);
    }
    setReg64(ctx, 7, half[2]); // a3 / t0 still hold copied doublewords, a2 the part
    setReg64(ctx, 8, half[3]);
    setReg(ctx, 6, part);
    call(rdram, ctx, runtime, 0x13C2A8u, {holder, g.ld32(part + 4)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(holder + 0x40)}); // RwFrameSetIdentity
    const uint32_t newFrame = g.ld32(holder + 0x40);
    for (uint32_t h = 0; h < 0x40; h += 0x20)
    {
        for (uint32_t k = 0; k < 4; ++k)
            half[k] = g.ldu64(saved + h + 8 * k);
        for (uint32_t k = 0; k < 4; ++k)
            g.stu64(newFrame + 0x10 + h + 8 * k, half[k]);
    }
    setReg64(ctx, 5, half[2]); // a1 / a2 still hold copied doublewords
    setReg64(ctx, 6, half[3]);
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(holder + 0x40)});
    g.st32(item, g.ld32(holder + 0x40) + 0x10);
    call(rdram, ctx, runtime, 0x188B10u, {g.ld32(0x338AC0u), item});
    call(rdram, ctx, runtime, 0x17BA40u, {g.ld32(0x33870Cu), g.ld32(item + 0xD4), sceneInfo});
    const uint32_t clump = g.ld32(item + 0xD8);
    if (clump == 0)
        return ret(ctx, 0);
    const uint32_t clumpFrame = g.ld32(clump + 4);
    call(rdram, ctx, runtime, 0x226810u, {clumpFrame});
    call(rdram, ctx, runtime, 0x2265D0u, {g.ld32(holder + 0x40), clumpFrame}); // RwFrameAddChild
    (static_cast<void>(call(rdram, ctx, runtime, 0x25E578u, {g.ld32(item + 0xDC), g.ld32(item + 0xD8)})), retVoid(ctx));
}
} // namespace fn_00191b50

// ===== 0x191E60 FileStatics_191E60 (was 00191e60_FileStatics_191E60.cpp) =====
// 0x191E60 FileStatics_191E60(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBD98 = func_1FC9A8 (0x1FC9A8)(0x6996B8) and the
// pool
// at 0x6CBDA0 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6996B8, New191F50_191ED8 (0x191ED8), 0x120));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00191e60 {
PS2X_DECOMP(0x191E60, FileStatics_191E60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBD98u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6996B8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBDA0u, 0x6996B8u, 0x191ED8u, 0x120});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBDA0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00191e60

// ===== 0x191ED8 New191F50_191ED8 (was 00191ed8_New191F50_191ED8.cpp) =====
// 0x191ED8 New191F50_191ED8(owner): allocates 0x120 bytes (func_2023C0 (0x2023C0)(0x120, 2)),
// constructs it with func_191F50 (0x191F50)(it, owner) and returns a pointer to its base part (+0x44), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00191ed8 {
PS2X_DECOMP(0x191ED8, New191F50_191ED8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x120, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x191F50u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x44u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00191ed8

// ===== 0x191F20 HasFieldEC (was 00191f20_HasFieldEC.cpp) =====
// 0x191F20 HasFieldEC(obj): 1 if obj+0xEC is set, else 0.
#include "ps2x_decomp.h"
namespace fn_00191f20 {
PS2X_DECOMP(0x191F20, HasFieldEC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xEC) != 0 ? 1u : 0u);
}
} // namespace fn_00191f20

// ===== 0x191F30 MarkIfOwner_191F30 (was 00191f30_MarkIfOwner_191F30.cpp) =====
// 0x191F30 MarkIfOwner_191F30(owner, obj): when obj is set: obj->+0x100 = 1 if obj->+0xF4 is owner, and
// returns 1; when obj is 0, v0 is left as it was
#include "ps2x_decomp.h"
namespace fn_00191f30 {
PS2X_DECOMP(0x191F30, MarkIfOwner_191F30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    if (reg64(ctx, 5) != 0)
    {
        const uint64_t current = static_cast<uint64_t>(sext(g.ld32(obj + 0xF4)));
        if (current == reg64(ctx, 4))
            g.st32(obj + 0x100, 1);
        setReg(ctx, 2, 1);
    }
    retVoid(ctx);
}
} // namespace fn_00191f30

// ===== 0x191F50 Construct_191F50 (was 00191f50_Construct_191F50.cpp) =====
// 0x191F50 Construct_191F50(obj, src): the base Construct_189160 (0x189160)(obj, src, 0), the words +0xC0..+0xE0 and
// +0xEC..+0x110 cleared, the vtables 0x699608 (+0x74), 0x699650 (+0x30) and 0x6995E8 (+0x7C), the ref +0xE4 cleared
// (ClearRef (0x1FEF98)), and obj's list +0x78 joins 0x6BF880 and 0x6BF898 (Call1FECD8IfNot701A70 (0x1FF260)(obj +
// 0x78, list, 0, 0x8000)). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00191f50 {
PS2X_DECOMP(0x191F50, Construct_191F50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x189160u);
    for (uint32_t off = 0xC0; off <= 0xE0; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x74, 0x699608u);
    g.st32(obj + 0x30, 0x699650u);
    g.st32(obj + 0x7C, 0x6995E8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xE4});
    for (uint32_t off = 0xEC; off <= 0x110; off += 4)
        g.st32(obj + off, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x78, 0x6BF880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x78, 0x6BF898u, 0, 0x8000});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00191f50

// ===== 0x192030 InitOnceF0 (was 00192030_InitOnceF0.cpp) =====
// 0x192030 InitOnceF0(obj, x): obj->+0xF0 set: returns it; else 0x134DB0(x, obj), obj->+0xF0 = 1 and
// returns 1
#include "ps2x_decomp.h"
namespace fn_00192030 {
PS2X_DECOMP(0x192030, InitOnceF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t done = g.ld32(obj + 0xF0);
    if (done != 0)
    {
        ret(ctx, done);
        return;
    }
    call(rdram, ctx, runtime, 0x134DB0u, {x, obj});
    g.st32(obj + 0xF0, 1);
    ret(ctx, 1);
}
} // namespace fn_00192030

// ===== 0x192070 Shutdown_192070 (was 00192070_Shutdown_192070.cpp) =====
// 0x192070 Shutdown_192070(obj): +0x100 = 0; func_1FEC30 (0x1FEC30)(obj + 0x78, 0x6F8880); when obj->+0xF4 (an
// object) is set, its virtual method at vtable +0x34 slot 8 (int16 delta at +8, method at +0xC) runs with (it + 4 +
// delta, 3, it + 4); +0xF4 = 0; frees obj->+0xF8 (func_2022E0 (0x2022E0)), +0xF8 = 0; then obj's own virtual method
// at vtable +0x30 slot 0x58 (delta at +0x58, method at +0x5C)
#include "ps2x_decomp.h"
namespace fn_00192070 {
PS2X_DECOMP(0x192070, Shutdown_192070, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x100, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, 0x6F8880u});
    const uint32_t child = g.ld32(obj + 0xF4);
    setReg(ctx, 5, 3);
    if (child != 0)
    {
        const uint32_t vtable = g.ld32(child + 0x34);
        const uint32_t base = child + 4;
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 8));
        const uint32_t method = g.ld32(vtable + 0xC);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {base + delta, 3, base});
    }
    const uint32_t buffer = g.ld32(obj + 0xF8);
    g.st32(obj + 0xF4, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    const uint32_t vtable = g.ld32(obj + 0x30);
    g.st32(obj + 0xF8, 0);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
    const uint32_t method = g.ld32(vtable + 0x5C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, obj + delta);
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
} // namespace fn_00192070

// ===== 0x1920F0 RemoveFromSceneList_1920F0 (was 001920f0_RemoveFromSceneList_1920F0.cpp) =====
// 0x1920F0 RemoveFromSceneList_1920F0(obj): RemoveAt188BD8_188B68 (0x188B68)(the list at 0x338AC0, obj),
// AimOrIdle_1892E8 (0x1892E8)(obj, obj->+0xFC), then obj->+0xFC = 0; returns what the second call returned
#include "ps2x_decomp.h"
namespace fn_001920f0 {
PS2X_DECOMP(0x1920F0, RemoveFromSceneList_1920F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 2, 0x340000u);
    setReg64(ctx, 5, obj);
    call(rdram, ctx, runtime, 0x188B68u, {g.ld32(0x338AC0u)});
    setReg(ctx, 5, g.ld32(static_cast<uint32_t>(obj) + 0xFC));
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1892E8u);
    g.st32(static_cast<uint32_t>(obj) + 0xFC, 0);
    retVoid(ctx);
}
} // namespace fn_001920f0

// ===== 0x192130 ClearFieldB8_192130 (was 00192130_ClearFieldB8_192130.cpp) =====
// 0x192130 ClearFieldB8_192130(obj): the word at +0xB8 of the object = 0.
#include "ps2x_decomp.h"
namespace fn_00192130 {
PS2X_DECOMP(0x192130, ClearFieldB8_192130, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xB8, 0);
    retVoid(ctx);
}
} // namespace fn_00192130

// ===== 0x192138 SetHighByte62To10 (was 00192138_SetHighByte62To10.cpp) =====
// 0x192138 SetHighByte62To10(obj): SetHighByte62 (0x25EC60)(obj, 0x10); returns obj (the whole register)
#include "ps2x_decomp.h"
namespace fn_00192138 {
PS2X_DECOMP(0x192138, SetHighByte62To10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t objWhole = reg64(ctx, 4);
    setReg(ctx, 5, 0x10u);
    call(rdram, ctx, runtime, 0x25EC60u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00192138

// ===== 0x192168 StaticConstructors_192168 (was 00192168_StaticConstructors_192168.cpp) =====
// 0x192168 StaticConstructors_192168(): runs the static constructors of one source file: func_191E60 (0x191E60)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00192168 {
PS2X_DECOMP(0x192168, StaticConstructors_192168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x191E60u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00192168

// ===== 0x192188 StaticDestructors_192188 (was 00192188_StaticDestructors_192188.cpp) =====
// 0x192188 StaticDestructors_192188(): runs the static destructors of one source file: func_191E60 (0x191E60)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00192188 {
PS2X_DECOMP(0x192188, StaticDestructors_192188, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x191E60u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00192188

// ===== 0x1921A8 StaticRefs_1921A8 (was 001921a8_StaticRefs_1921A8.cpp) =====
// 0x1921A8 StaticRefs_1921A8(initialize, priority): the static init / destroy of the nine refs 0x6CBDA8..0x6CBDE8
// (8 bytes each). Only for priority 0xFFFF: initialize != 0 clears them (ClearRef 0x1FEF98, first to last), else
// deletes them (DeletingDtor_1FEFB0 0x1FEFB0 with 2, last to first).
#include "ps2x_decomp.h"
namespace fn_001921a8 {
PS2X_DECOMP(0x1921A8, StaticRefs_1921A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    const uint32_t initialize = arg(ctx, 0);
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) != 0xFFFFu)
        return retVoid(ctx);
    if (initialize != 0)
    {
        for (uint32_t ref = 0x6CBDA8u; ref <= 0x6CBDE8u; ref += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (uint32_t ref = 0x6CBDE8u; ref >= 0x6CBDA8u; ref -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
} // namespace fn_001921a8

// ===== 0x1922D0 StepTowardTarget (was 001922d0_StepTowardTarget.cpp) =====
// 0x1922D0 StepTowardTarget(t, dt f12): t = {+0 target, +4 value, +8 length, +0xC speed, +0x10 time}:
// time += dt; once the length is 0 or more and the time has reached it, memset (0x3124F4)(t, 0, 0x14) and returns
// what that returns; else, unless value is already the target, value moves by speed * dt toward the target without
// passing it (f0 = the new value)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001922d0 {
PS2X_DECOMP(0x1922D0, StepTowardTarget, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0);
    float dt = farg(ctx, 0);
    const float time = FPU_ADD_S(g.ldf(t + 0x10), dt);
    const float len = g.ldf(t + 8);
    g.stf(t + 0x10, time);
    ctx->f[0] = time;
    if (setCC(ctx, FPU_C_LE_S(0.0f, len)) && setCC(ctx, FPU_C_LE_S(len, time)))
    {
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0x14u);
        call(rdram, ctx, runtime, 0x3124F4u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, 0);
    const float value = g.ldf(t + 4), target = g.ldf(t + 0);
    if (setCC(ctx, FPU_C_EQ_S(value, target)))
    {
        retVoid(ctx);
        return;
    }
    const float step = FPU_MUL_S(dt, g.ldf(t + 0xC));
    float out = target;
    if (setCC(ctx, FPU_C_LT_S(step, 0.0f)))
    {
        const float next = FPU_ADD_S(value, step);
        if (setCC(ctx, FPU_C_LT_S(target, next)))
            out = next;
    }
    else
    {
        const float next = FPU_ADD_S(value, step);
        if (setCC(ctx, FPU_C_LT_S(next, target)))
            out = next;
    }
    g.stf(t + 4, out);
    ctx->f[0] = out;
    retVoid(ctx);
}
} // namespace fn_001922d0

// ===== 0x192380 SetFadeTarget (was 00192380_SetFadeTarget.cpp) =====
// 0x192380 SetFadeTarget(t, x f12, y f13, len f14): nothing when Global338988_17F638 (0x17F638) returns 0
// (all 64 bits) and x is not 0; else t->+0 = x clamped to 0 .. 1, t->+0x10 = 0, t->+8 = y, and when 0 < len: t->+0xC
// = (t->+0 - t->+4) / len, else t->+0xC = 0 and t->+4 = t->+0; returns what Global338988_17F638 returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00192380 {
PS2X_DECOMP(0x192380, SetFadeTarget, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0);
    const float x = farg(ctx, 0), y = farg(ctx, 1), len = farg(ctx, 2);
    call(rdram, ctx, runtime, 0x17F638u);
    if (reg64(ctx, 2) == 0 && !setCC(ctx, FPU_C_EQ_S(x, 0.0f)))
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    if (setCC(ctx, FPU_C_LT_S(x, 0.0f)))
        g.stf(t, 0.0f);
    else if (setCC(ctx, FPU_C_LT_S(1.0f, x)))
        g.stf(t, 1.0f);
    else if (!setCC(ctx, FPU_C_LT_S(x, 0.0f)))
        g.stf(t, x);
    g.st32(t + 0x10, 0);
    g.stf(t + 8, y);
    const float zero = g.ldf(t + 0x10);
    const float target = g.ldf(t + 0);
    if (setCC(ctx, FPU_C_LT_S(zero, len)))
    {
        const float step = FPU_DIV_S(FPU_SUB_S(target, g.ldf(t + 4)), len);
        g.stf(t + 0xC, step);
        ctx->f[0] = step;
    }
    else
    {
        g.stf(t + 0xC, zero);
        g.stf(t + 4, target);
        ctx->f[0] = target;
    }
    retVoid(ctx);
}
} // namespace fn_00192380

// ===== 0x192468 SetGlobal338B30_192468 (was 00192468_SetGlobal338B30_192468.cpp) =====
// 0x192468 SetGlobal338B30_192468(value): the word at 0x338B30 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_00192468 {
PS2X_DECOMP(0x192468, SetGlobal338B30_192468, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338B30u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_00192468

// ===== 0x192480 DestroyStatics_192480 (was 00192480_DestroyStatics_192480.cpp) =====
// 0x192480 DestroyStatics_192480(): the file's static destructor (called from the .dtors list): StaticRefs_1921A8(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"
namespace fn_00192480 {
PS2X_DECOMP(0x192480, DestroyStatics_192480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x1921A8u, {}); // StaticRefs_1921A8(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_00192480

// ===== 0x1924A0 StaticDestructors_1924A0 (was 001924a0_StaticDestructors_1924A0.cpp) =====
// 0x1924A0 StaticDestructors_1924A0(): runs the static destructors of one source file: func_1921A8 (0x1921A8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001924a0 {
PS2X_DECOMP(0x1924A0, StaticDestructors_1924A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1921A8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001924a0

// ===== 0x1924C0 CreateHandler_1924C0 (was 001924c0_CreateHandler_1924C0.cpp) =====
// 0x1924C0 CreateHandler_1924C0(): when the handler 0x338B40 is not made yet and 0x338B3C is set, makes it: with
// IsGlobal33EABCSet (0x1F3638) by Create_1AD780 (0x1AD780)(0x6996F0, 0x699700, 0...), else by Create_1ADB30
// (0x1ADB30)(CurEntry14_33EA30 (0x1F35A0)->+0x10, 0x699708, 0...). A made handler gets callback 0x194410
// (SetFieldC4_1AE3E8 0x1AE3E8); then with 0x338B48 set: IsSet_180F90 (0x180F90) ? Set_180E70 (0x180E70) : clear
// 0x338B48; else func_1B07B8 (0x1B07B8)(0x339168). A failed make sets 0x338B44 = -1. Always sets 0x338B38 = 1 and
// returns 1.
#include "ps2x_decomp.h"
namespace fn_001924c0 {
PS2X_DECOMP(0x1924C0, CreateHandler_1924C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    constexpr uint32_t kHandler = 0x338B40u, kWanted = 0x338B3Cu, kFailed = 0x338B44u, kFlag = 0x338B48u,
                       kDone = 0x338B38u;
    setReg(ctx, 3, 0x340000u);
    if (g.ld32(kHandler) == 0 && g.ld32(kWanted) != 0)
    {
        if (call(rdram, ctx, runtime, 0x1F3638u) != 0)
        {
            g.st32(frame.at(0), 0);
            g.st32(kHandler, call(rdram, ctx, runtime, 0x1AD780u, {0x6996F0u, 0x699700u, 0, 0, 0, 0, 0, 0}));
        }
        else
        {
            const uint32_t entry = call(rdram, ctx, runtime, 0x1F35A0u);
            g.st32(frame.at(0), 0);
            g.st32(kHandler,
                   call(rdram, ctx, runtime, 0x1ADB30u, {g.ld32(entry + 0x10), 0x699708u, 0, 0, 0, 0, 0, 0}));
        }
        if (const uint32_t handler = g.ld32(kHandler); handler != 0)
        {
            call(rdram, ctx, runtime, 0x1AE3E8u, {handler, 0x194410u});
            if (g.ld32(kFlag) == 0)
                call(rdram, ctx, runtime, 0x1B07B8u, {g.ld32(0x339168u)});
            else if (call(rdram, ctx, runtime, 0x180F90u) == 0)
                g.st32(kFlag, 0);
            else
                call(rdram, ctx, runtime, 0x180E70u);
        }
        else
        {
            setReg(ctx, 5, 0x190000u);
            g.st32(kFailed, 0xFFFFFFFFu);
        }
        setReg(ctx, 3, 0x340000u);
    }
    g.st32(kDone, 1);
    ret(ctx, 1u);
}
} // namespace fn_001924c0

// ===== 0x1925E8 WaitPad_1925E8 (was 001925e8_WaitPad_1925E8.cpp) =====
// 0x1925E8 WaitPad_1925E8(port, slot): polls the pad state (PadGetState 0x293E90) until it is ready (6 or 2), going
// on while it is 5 or for up to 50 reads (returns 0 if it never gets ready). A ready pad whose mode (func_294030
// 0x294030 with 1, then 2, the later one kept when it is at least 1) is 4 and that has a second mode is put into
// main mode 1 / lock 3 (PadSetMainMode 0x294168, again while PortSlotStatus 0x293FC8 is 1) and 0x338B38 is cleared;
// one without remakes the handler (CreateHandler_1924C0 0x1924C0).
#include "ps2x_decomp.h"
namespace fn_001925e8 {
PS2X_DECOMP(0x1925E8, WaitPad_1925E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t port = reg64(ctx, 4), slot = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    const auto pad = [&](uint32_t fn) {
        setReg64(ctx, 4, port);
        setReg64(ctx, 5, slot);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const auto mode = [&](uint32_t which) {
        setReg(ctx, 6, which);
        setReg(ctx, 7, 0);
        return static_cast<int64_t>(pad(0x294030u));
    };
    uint32_t tries = 0;
    for (;;)
    {
        const uint64_t state = pad(0x293E90u);
        ++tries;
        const bool ready = state == 6 || state == 2;
        const bool again = state == 5 || tries < 50;
        setReg64(ctx, 4, port);
        if (ready)
            break;
        if (!again)
        {
            setReg(ctx, 2, 0);
            return retVoid(ctx);
        }
    }
    int64_t kind = mode(1);
    if (const int64_t second = mode(2); !(second < 1))
        kind = second;
    if (kind != 4)
        return retVoid(ctx);
    if (mode(2) == 0)
    {
        call(rdram, ctx, runtime, 0x1924C0u);
        return retVoid(ctx);
    }
    do
    {
        setReg(ctx, 6, 1);
        setReg(ctx, 7, 3);
        pad(0x294168u);
    } while (pad(0x293FC8u) == 1);
    setReg64(ctx, 4, port);
    g.st32(0x338B38u, 0);
    ret(ctx, 0x340000u);
}
} // namespace fn_001925e8

// ===== 0x192738 PollPad_192738 (was 00192738_PollPad_192738.cpp) =====
// 0x192738 PollPad_192738(port, slot): with no pad system yet (Global339DA0_1D8800 0x1D8800 is 0) it drops the
// handler 0x338B40 (func_1AE070 0x1AE070 with 3, Clear_180ED8 0x180ED8 while 0x338B48 is set, func_1AFB78 0x1AFB78
// (0x339168, 0, 1); 0x338B38 = 1), sets 0x338B44 = -1 and returns 1. Else reads the pad state (PadGetState
// 0x293E90); a changed state is kept in 0x338B44 and a new state of 0 remakes the handler (CreateHandler_1924C0
// 0x1924C0). Returns 1 for the states 2 and 6, but 0 (after func_1925E8 0x1925E8 (0, 0)) while 0x338B38 is set or
// Addr6F8948 (0x1D8030)->+0 is above 2.0.

// PS2RECOMP-QUIRK: the c.lt.s compare follows IEEE rules (NaN, Inf, denormals) where the EE has none (see upper_fpu.h
// and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00192738 {
PS2X_DECOMP(0x192738, PollPad_192738, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t port = reg64(ctx, 4), slot = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    constexpr uint32_t kHandler = 0x338B40u, kState = 0x338B44u, kFlag = 0x338B48u, kDone = 0x338B38u;
    call(rdram, ctx, runtime, 0x1D8800u);
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 5, 3);
        if (const uint32_t handler = g.ld32(kHandler); handler != 0)
        {
            call(rdram, ctx, runtime, 0x1AE070u, {handler, 3});
            if (g.ld32(kFlag) != 0)
                call(rdram, ctx, runtime, 0x180ED8u);
            g.st32(kFlag, 0);
            const uint32_t owner = g.ld32(0x339168u);
            g.st32(kHandler, 0);
            call(rdram, ctx, runtime, 0x1AFB78u, {owner, 0, 1});
            g.st32(kDone, 1);
        }
        g.st32(kState, 0xFFFFFFFFu);
        setReg(ctx, 3, 0x340000u);
        return ret(ctx, 1u);
    }
    setReg64(ctx, 4, port);
    setReg64(ctx, 5, slot);
    call(rdram, ctx, runtime, 0x293E90u);
    const int64_t state = static_cast<int64_t>(reg64(ctx, 2));
    if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(kState))) != state)
    {
        g.st32(kState, static_cast<uint32_t>(state));
        if (state == 0)
            call(rdram, ctx, runtime, 0x1924C0u);
    }
    uint32_t result = (state == 6 || state == 2) ? 1u : 0u;
    const uint32_t holder = call(rdram, ctx, runtime, 0x1D8030u);
    bool reset = g.ld32(kDone) != 0;
    if (!reset)
    {
        ctx->f[1] = g.ldf(holder);
        ctx->f[0] = 2.0f;
        reset = lt_s(2.0f, ctx->f[1]);
    }
    if (reset)
    {
        call(rdram, ctx, runtime, 0x1925E8u, {0, 0});
        result = 0;
    }
    setReg(ctx, 4, 0);
    ret(ctx, result);
}
} // namespace fn_00192738

// ===== 0x192870 Construct_192870 (was 00192870_Construct_192870.cpp) =====
// 0x192870 Construct_192870(obj): base constructor Construct_13C168 (0x13C168), vtables 0x699928 (+0x3C) / 0x6998E0
// (+0x34), clears its 25 refs +0x74..+0x134 (ClearRef 0x1FEF98), the two blocks +0x140 / +0x154 (CallMemset_1943A8
// 0x1943A8) and sets the rest up (func_192990 (0x192990)(obj)). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00192870 {
PS2X_DECOMP(0x192870, Construct_192870, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x699928u);
    g.st32(obj + 0x34, 0x6998E0u);
    setReg(ctx, 3, 0x699928u);
    setReg(ctx, 2, 0x6998E0u);
    for (uint32_t ref = obj + 0x74; ref <= obj + 0x134; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    call(rdram, ctx, runtime, 0x1943A8u, {obj + 0x140});
    call(rdram, ctx, runtime, 0x1943A8u, {obj + 0x154});
    call(rdram, ctx, runtime, 0x192990u, {obj});
    ret(ctx, obj);
}
} // namespace fn_00192870

// ===== 0x192990 InitPadInput_192990 (was 00192990_InitPadInput_192990.cpp) =====
// 0x192990 InitPadInput(input): resets a pad-input block and sets up its button names. Clears +0x68 / +0x6C, sets
// +0x70 to 0.25 and the six bytes at +0x168 to 0 (memset 0x3124F4). The first time ([0x338B4C] set) it opens pad
// port 0 (0x293728, PadPortOpen 0x293AD8 with the buffer 0x6CBE40, PadSetActDirect 0x2942E8 with 0x338B50, WaitPad
// 0x1925E8) and clears the flag; then it reads the pad (ReadPad_194458). The name table at +0x38 gets the strings
// 0x6F8880 / 0x6F8898 (Call1FECD8IfNot701A70 0x1FF260, flags 0x8000), the references +0x84 +0xD4 +0x104 +0x10C
// +0x11C +0x8C from 0x699710.. with 0x699720 (AssignRef1FECD8 0x1FF3D0), and the eight global strings 0x6CBDA8..
// 0x6CBDE8 set from 0x699788.. (RefSetString_1FE690) and added in the same way. Last +0x170 and +0x13C are cleared.
// Returns what the last call returned.
#include "ps2x_decomp.h"
namespace fn_00192990 {
PS2X_DECOMP(0x192990, InitPadInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t input = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const int saves[10][2] = {{30, 0x10}, {16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60},
                              {20, 0x50}, {21, 0x40}, {22, 0x30}, {23, 0x20}, {31, 0x0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kFirstTime = 0x338B4Cu;
    constexpr uint32_t kAddName = 0x1FF260u, kAssign = 0x1FF3D0u, kSetString = 0x1FE690u;
    const uint32_t names = input + 0x38u;

    g.st32(input + 0x68u, 0u);
    g.st32(input + 0x6Cu, 0u);
    g.stf(input + 0x70u, 0.25f);
    ctx->f[0] = 0.25f;
    args({input + 0x168u, 0u, 6u});
    callAt(0x3124F4u); // memset
    if (g.ld32(kFirstTime) != 0)
    {
        args({0u});
        callAt(0x293728u);
        args({0u, 0u, 0x6CBE40u});
        callAt(0x293AD8u); // PadPortOpen
        args({0u, 0u, 0x338B50u});
        callAt(0x2942E8u); // PadSetActDirect
        args({0u, 0u});
        callAt(0x1925E8u); // WaitPad_1925E8
        g.st32(kFirstTime, 0u);
    }
    args({input});
    callAt(0x194458u); // ReadPad_194458
    for (uint32_t text : {0x6F8880u, 0x6F8898u})
    {
        args({names, text, 0u, 0x8000u});
        callAt(kAddName);
    }
    const uint32_t refs[6][2] = {{0x84u, 0x699710u}, {0xD4u, 0x699730u}, {0x104u, 0x699740u},
                                 {0x10Cu, 0x699750u}, {0x11Cu, 0x699760u}, {0x8Cu, 0x699778u}};
    for (const auto &rf : refs)
    {
        args({names, input + rf[0], rf[1], 0x699720u});
        callAt(kAssign);
    }
    const uint32_t strings[7][3] = {{0x6CBDB8u, 0x699788u, 0x6997A0u}, {0x6CBDC0u, 0x6997B8u, 0x6997A0u},
                                    {0x6CBDC8u, 0x6997D0u, 0x6997A0u}, {0x6CBDD0u, 0x6997E8u, 0x6997A0u},
                                    {0x6CBDD8u, 0x699800u, 0x699818u}, {0x6CBDE0u, 0x699820u, 0x699818u},
                                    {0x6CBDE8u, 0x699838u, 0x699818u}};
    for (const auto &st : strings)
    {
        args({st[0], st[1], st[2]});
        callAt(kSetString);
    }
    for (const auto &st : strings)
    {
        args({names, st[0], 0u, 0x8000u});
        callAt(kAddName);
    }
    args({0x6CBDA8u, 0x699848u, 0x699860u});
    callAt(kSetString);
    args({names, 0x6CBDA8u, 0x699860u, 0x8000u});
    const uint32_t v0 = callAt(kAddName);
    g.st32(input + 0x170u, 0u);
    g.st32(input + 0x13Cu, 0u);
    return finish(v0);
}
} // namespace fn_00192990

// ===== 0x192CD8 Dtor_192CD8 (was 00192cd8_Dtor_192CD8.cpp) =====
// 0x192CD8 Dtor_192CD8(obj, flags): an object's destructor. Sets the vtables (+0x34 = 0x6998E0, +0x3C = 0x699928),
// releases from its ref list (+0x38, ReleaseRef) the globals 0x6F8880, 0x6F8898 and 0x6CBDB8..0x6CBDE8 (clearing
// the last seven with 0x1FEB08), then its 23 own refs (+0x74..+0x12C, kept in a stack table) and +0x134, clearing
// each, then 0x6CBDA8 (released and cleared). Its refs are destroyed (DeletingDtor_1FEFB0(.., 2)) in reverse order
// of declaration, +0xDC among them, and the base destructor Destroy_13C210(obj, flags) finishes; returns what it
// leaves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00192cd8 {
PS2X_DECOMP(0x192CD8, Dtor_192CD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x100);
    const uint32_t refs = obj + 0x38, last = obj + 0x134;
    // the own refs in the order the stack table keeps them
    static const uint32_t kOwn[23] = {0x74, 0x7C, 0x84, 0x8C, 0x94, 0x9C, 0xA4, 0xAC, 0xB4, 0xBC, 0xC4, 0xCC,
                                      0xE4, 0xEC, 0xF4, 0xFC, 0x104, 0x10C, 0x114, 0x11C, 0xD4, 0x124, 0x12C};
    const auto release = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEC30u, {refs, ref}); }; // ReleaseRef
    const auto clear = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEB08u, {ref}); };
    const auto destroy = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2}); }; // DeletingDtor_1FEFB0

    g.st32(frame.at(0), flags);
    for (uint32_t k = 0; k < 23; ++k)
        g.st32(frame.at(4 + 4 * k), obj + kOwn[k]);
    g.st32(obj + 0x34, 0x6998E0u);
    g.st32(obj + 0x3C, 0x699928u);
    release(0x6F8880u);
    release(0x6F8898u);
    for (uint32_t global = 0x6CBDB8u; global <= 0x6CBDE8u; global += 8)
        release(global);
    for (uint32_t global = 0x6CBDB8u; global <= 0x6CBDE8u; global += 8)
        clear(global);
    for (uint32_t k = 0; k < 23; ++k)
        release(obj + kOwn[k]);
    release(last);
    for (uint32_t k = 0; k < 23; ++k)
        clear(obj + kOwn[k]);
    clear(last);
    release(0x6CBDA8u);
    clear(0x6CBDA8u);

    destroy(last);
    for (const uint32_t off : {0x12Cu, 0x124u, 0x11Cu, 0x114u, 0x10Cu, 0x104u, 0xFCu, 0xF4u, 0xECu, 0xE4u, 0xDCu,
                               0xD4u, 0xCCu, 0xC4u, 0xBCu, 0xB4u, 0xACu, 0xA4u, 0x9Cu, 0x94u, 0x8Cu, 0x84u, 0x7Cu, 0x74u})
        destroy(obj + off);
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, flags})), retVoid(ctx)); // Destroy_13C210
}
} // namespace fn_00192cd8

// ===== 0x193230 HandlePadMessage_193230 (was 00193230_HandlePadMessage_193230.cpp) =====
// 0x193230 HandlePadMessage_193230(self, msg): the pad object's message handler; msg = {+0 id, +4 value}.
//  - The two update ids [0x6F8880] / [0x6F8898] (msg+4 -> the frame time): unless rumble is held (+0x170), steps
//    the two rumble motors (+0x140, +0x154) toward their targets and works out the actuator bytes (+0x168 on when
//    motor 2's level is above 0, +0x169 = motor 1's level * 255), sends them (PadSetActAlign(+0x68, +0x6C,
//    self+0x168)), reads the pad (ReadPad_194458) and maps its buttons (MapPadButtons). When the menu HUD
//    [0x33EAF8] is up (+0x24) it hands it the buttons (bits of +0x44) and the left stick (HandleMenuInput 2..10)
//    and is done; otherwise it feeds the HUD (FeedPadToHud_194018, unless Busy_1AE480) and goes on below.
//  - [0x6CBDA8] asks for the pad's port (+0x13C).
//  - Unless Busy_1AE480: an id that is one of the button query ids (+0x74..+0x134) gets the button's state in
//    msg+4: any button (+0x124: 1 or 0), a button (+1.0 / -1.0), a pair of buttons as an axis (1.0, 0 or -1.0) or a
//    stick axis (+0x104..+0x11C: bytes +0x4C..+0x4F as a curve, (128 - b) / 128 squared, sign kept).
//  - [0x6CBDB8] / [0x6CBDC0] (msg+4 -> {port, a, b, c}) set motor 1 / 2's fade (SetFadeTarget(motor, a, b, c));
//    [0x6CBDC8] / [0x6CBDD0] the same with (0, a, 0); [0x6CBDD8] stops both; [0x6CBDE0] / [0x6CBDE8] hold or free
//    the rumble (+0x170). The fade messages are only for this pad's port (+0x68).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00193230 {
namespace
{
struct ButtonQuery_193230
{
    enum Kind { Any, Button, Axis, Stick } kind;
    uint32_t field; // the query id's field in self
    uint32_t a, b;  // Button: the bit; Axis: the plus and minus bits; Stick: the byte
};

const ButtonQuery_193230 kQueries_193230[] = {
    {ButtonQuery_193230::Any, 0x124u, 0xF9FCu, 0},
    {ButtonQuery_193230::Button, 0x74u, 0x800u, 0},
    {ButtonQuery_193230::Button, 0x7Cu, 0x100u, 0},
    {ButtonQuery_193230::Button, 0x84u, 0x10u, 0},
    {ButtonQuery_193230::Button, 0x8Cu, 0x40u, 0},
    {ButtonQuery_193230::Button, 0x94u, 0x80u, 0},
    {ButtonQuery_193230::Button, 0x9Cu, 0x20u, 0},
    {ButtonQuery_193230::Button, 0xA4u, 0x1000u, 0},
    {ButtonQuery_193230::Button, 0xACu, 0x4000u, 0},
    {ButtonQuery_193230::Button, 0xB4u, 0x8000u, 0},
    {ButtonQuery_193230::Button, 0xBCu, 0x2000u, 0},
    {ButtonQuery_193230::Axis, 0xC4u, 0x2000u, 0x8000u},
    {ButtonQuery_193230::Axis, 0xCCu, 0x1000u, 0x4000u},
    {ButtonQuery_193230::Axis, 0xD4u, 0x4u, 0x8u},
    {ButtonQuery_193230::Axis, 0xDCu, 0x1u, 0x2u},
    {ButtonQuery_193230::Button, 0xE4u, 0x4u, 0},
    {ButtonQuery_193230::Button, 0xECu, 0x1u, 0},
    {ButtonQuery_193230::Button, 0x12Cu, 0x200u, 0},
    {ButtonQuery_193230::Button, 0x134u, 0x400u, 0},
    {ButtonQuery_193230::Button, 0xF4u, 0x8u, 0},
    {ButtonQuery_193230::Button, 0xFCu, 0x2u, 0},
    {ButtonQuery_193230::Stick, 0x104u, 0x4Eu, 0},
    {ButtonQuery_193230::Stick, 0x10Cu, 0x4Fu, 0},
    {ButtonQuery_193230::Stick, 0x114u, 0x4Cu, 0},
    {ButtonQuery_193230::Stick, 0x11Cu, 0x4Du, 0},
};

// A stick byte as a curve: s = (128 - b) / 128, then s * s with s's sign. Leaves f0..f2 as the game does.
float stickCurve_193230(R5900Context *ctx, uint8_t b)
{
    using namespace ps2x_decomp_fpu;
    ctx->f[0] = fbits(0x43000000u); // 128.0
    const float v = cvtsw(b);
    ctx->f[1] = fbits(0x3C000000u); // 1 / 128
    ctx->f[2] = 0.0f;
    ctx->f[0] = sub_s(ctx->f[0], v);
    const float s = mul_s(ctx->f[0], ctx->f[1]);
    if (lt_s(ctx->f[2], s))
        return mul_s(s, s);
    ctx->f[0] = mul_s(s, s);
    return neg_s(ctx->f[0]);
}
} // namespace

PS2X_DECOMP(0x193230, HandlePadMessage_193230, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x40}, {18, 0x30}, {16, 0x50}, {19, 0x20}, {20, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    g.stf(frame.at(0x68u), ctx->f[21]);
    g.stf(frame.at(0x60u), ctx->f[20]);
    const uint64_t selfReg = reg64(ctx, 4), msgReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    setReg64(ctx, 18, msgReg);
    setReg64(ctx, 17, selfReg);
    const auto finish = [&]() {
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ctx->f[21] = g.ldf(frame.at(0x68u));
        ctx->f[20] = g.ldf(frame.at(0x60u));
        retVoid(ctx);
    };
    const uint32_t buttons = self + 0x44u;

    const uint32_t id = g.ld32(msg);
    setReg(ctx, 2, g.ld32(0x6F8880u));
    setReg(ctx, 5, id);
    bool update = id == g.ld32(0x6F8880u);
    if (!update)
    {
        setReg(ctx, 3, g.ld32(0x6F8898u));
        update = id == g.ld32(0x6F8898u);
        if (!update)
            setReg(ctx, 2, 0x6D0000u);
    }
    if (update)
    {
        const uint32_t time = g.ld32(msg + 4u);
        setReg(ctx, 19, time);
        setReg(ctx, 2, g.ld32(self + 0x170u));
        g.st8(self + 0x168u, 0);
        g.st8(self + 0x169u, 0);
        if (g.ld32(self + 0x170u) == 0)
        {
            // Rumble: step both motors, then the actuator bytes.
            ctx->f[12] = g.ldf(time);
            setReg(ctx, 20, self + 0x140u);
            setReg(ctx, 4, self + 0x140u);
            setReg(ctx, 16, self + 0x154u);
            call(rdram, ctx, runtime, 0x1922D0u, {}); // StepTowardTarget(motor 1, time)
            ctx->f[12] = g.ldf(time);
            setReg(ctx, 4, self + 0x154u);
            call(rdram, ctx, runtime, 0x1922D0u, {}); // StepTowardTarget(motor 2, time)
            ctx->f[1] = g.ldf(self + 0x158u);
            ctx->f[0] = 0.0f;
            const bool on = lt_s(ctx->f[0], ctx->f[1]);
            setReg(ctx, 2, on ? 1u : 0u);
            g.st8(self + 0x168u, on ? 1u : 0u);
            ctx->f[0] = fbits(0x437F0000u); // 255.0
            ctx->f[1] = mul_s(g.ldf(self + 0x144u), ctx->f[0]);
            const int32_t level = cvtws(ctx->f[1]);
            ctx->f[0] = std::bit_cast<float>(level);
            setReg(ctx, 2, static_cast<uint32_t>(level));
            g.st8(self + 0x169u, static_cast<uint8_t>(level));
        }
        setReg(ctx, 5, g.ld32(self + 0x6Cu));
        setReg(ctx, 6, self + 0x168u);
        setReg(ctx, 4, g.ld32(self + 0x68u));
        call(rdram, ctx, runtime, 0x294220u, {}); // PadSetActAlign(port, slot, self+0x168)
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x194458u, {}); // ReadPad_194458(self)
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x193E90u, {}); // MapPadButtons(self)
        setReg(ctx, 2, 0x340000u);
        const uint32_t hud = g.ld32(0x33EAF8u);
        setReg(ctx, 16, hud);
        if (hud != 0)
            setReg(ctx, 2, g.ld32(hud + 0x24u));
        if (hud != 0 && g.ld32(hud + 0x24u) != 0)
        {
            // The menu HUD is up: hand it the buttons and the left stick.
            ctx->f[21] = stickCurve_193230(ctx, g.ld8(self + 0x4Cu));
            setReg(ctx, 2, g.ld8(self + 0x4Du));
            ctx->f[20] = stickCurve_193230(ctx, g.ld8(self + 0x4Du));
            const auto input = [&](uint32_t n, float value, bool fromButton, uint32_t bit) {
                if (fromButton)
                    setReg(ctx, 2, g.ld32(buttons) & bit);
                setReg(ctx, 4, hud);
                ctx->f[12] = value;
                setReg(ctx, 5, n);
                call(rdram, ctx, runtime, 0x1F3BC8u, {}); // HandleMenuInput_1F3BC8(hud, n, value)
            };
            const auto button = [&](uint32_t bit) { return cvtsw(static_cast<int32_t>(g.ld32(buttons) & bit)); };
            input(2, button(0x800u), true, 0x800u);
            input(3, ctx->f[21], false, 0);
            input(4, ctx->f[20], false, 0);
            input(5, button(0x40u), true, 0x40u);
            input(7, button(0x8000u), true, 0x8000u);
            input(8, button(0x2000u), true, 0x2000u);
            input(9, button(0x1000u), true, 0x1000u);
            input(10, button(0x4000u), true, 0x4000u);
            return finish();
        }
        call(rdram, ctx, runtime, 0x1AE480u, {}); // Busy_1AE480()
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 4, selfReg);
            call(rdram, ctx, runtime, 0x194018u, {}); // FeedPadToHud_194018(self)
        }
        setReg(ctx, 2, 0x6D0000u);
    }

    // The port query.
    setReg(ctx, 4, g.ld32(msg));
    setReg(ctx, 3, g.ld32(0x6CBDA8u));
    if (g.ld32(msg) == g.ld32(0x6CBDA8u))
    {
        setReg(ctx, 2, g.ld32(self + 0x13Cu));
        g.st32(msg + 4u, g.ld32(self + 0x13Cu));
    }

    // The button queries.
    call(rdram, ctx, runtime, 0x1AE480u, {}); // Busy_1AE480()
    if (reg64(ctx, 2) == 0)
    {
        const uint32_t query = g.ld32(msg);
        setReg(ctx, 3, query);
        for (const auto &q : kQueries_193230)
        {
            setReg(ctx, 2, g.ld32(self + q.field));
            if (query != g.ld32(self + q.field))
                continue;
            const uint32_t held = g.ld32(buttons);
            switch (q.kind)
            {
            case ButtonQuery_193230::Any:
                setReg(ctx, 2, (held & q.a) != 0 ? 1u : 0u);
                g.st32(msg + 4u, (held & q.a) != 0 ? 1u : 0u);
                break;
            case ButtonQuery_193230::Button:
                setReg(ctx, 2, held & q.a);
                ctx->f[0] = fbits((held & q.a) != 0 ? 0x3F800000u : 0xBF800000u); // 1.0 or -1.0
                g.stf(msg + 4u, ctx->f[0]);
                break;
            case ButtonQuery_193230::Axis:
                setReg(ctx, 3, held);
                ctx->f[1] = (held & q.a) != 0 ? fbits(0x3F800000u) : 0.0f;
                setReg(ctx, 2, held & q.b);
                if ((held & q.b) != 0)
                {
                    ctx->f[0] = fbits(0x3F800000u);
                    ctx->f[1] = sub_s(ctx->f[1], ctx->f[0]);
                }
                g.stf(msg + 4u, ctx->f[1]);
                break;
            case ButtonQuery_193230::Stick:
                setReg(ctx, 2, g.ld8(self + q.a));
                ctx->f[3] = stickCurve_193230(ctx, g.ld8(self + q.a));
                g.stf(msg + 4u, ctx->f[3]);
                break;
            }
            break;
        }
    }
    setReg(ctx, 3, 0x6D0000u);

    // The rumble messages.
    const uint32_t port = g.ld32(self + 0x68u);
    const uint32_t which = g.ld32(msg);
    setReg(ctx, 4, which);
    setReg(ctx, 2, g.ld32(0x6CBDB8u));
    // The fade value msg+4 -> {port, ...}, when it is for this pad.
    const auto fadeFor = [&]() -> uint32_t {
        setReg(ctx, 2, 0x6D0000u);
        const uint32_t value = g.ld32(msg + 4u);
        setReg(ctx, 5, value);
        if (value == 0)
            return 0;
        setReg(ctx, 3, g.ld32(value));
        setReg(ctx, 2, port);
        return g.ld32(value) == port ? value : 0u;
    };
    const auto fade = [&](uint32_t motor, float a, float b, float c) {
        setReg(ctx, 4, motor);
        ctx->f[12] = a;
        ctx->f[13] = b;
        ctx->f[14] = c;
        call(rdram, ctx, runtime, 0x192380u, {}); // SetFadeTarget(motor, a, b, c)
    };
    const uint32_t fullIds[] = {0x6CBDB8u, 0x6CBDC0u}, halfIds[] = {0x6CBDC8u, 0x6CBDD0u};
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (i != 0)
            setReg(ctx, 3, g.ld32(fullIds[i])); // (the first id was loaded into v0 above)
        if (which != g.ld32(fullIds[i]))
        {
            setReg(ctx, 2, 0x6D0000u);
            continue;
        }
        if (const uint32_t value = fadeFor())
        {
            ctx->f[14] = g.ldf(value + 0xCu);
            fade(self + 0x140u + 0x14u * i, g.ldf(value + 4u), g.ldf(value + 8u), ctx->f[14]);
        }
        return finish();
    }
    for (uint32_t i = 0; i < 2; ++i)
    {
        setReg(ctx, 3, g.ld32(halfIds[i]));
        if (which != g.ld32(halfIds[i]))
        {
            setReg(ctx, 2, 0x6D0000u);
            continue;
        }
        if (const uint32_t value = fadeFor())
            fade(self + 0x140u + 0x14u * i, 0.0f, g.ldf(value + 4u), 0.0f);
        return finish();
    }
    setReg(ctx, 3, g.ld32(0x6CBDD8u));
    if (which == g.ld32(0x6CBDD8u))
    {
        ctx->f[20] = 0.0f;
        fade(self + 0x140u, ctx->f[20], ctx->f[20], ctx->f[20]);
        ctx->f[12] = ctx->f[20];
        fade(self + 0x154u, ctx->f[12], ctx->f[12], ctx->f[12]);
        return finish();
    }
    setReg(ctx, 2, 0x6D0000u);
    setReg(ctx, 3, g.ld32(0x6CBDE0u));
    if (which == g.ld32(0x6CBDE0u))
    {
        setReg(ctx, 2, 1u);
        g.st32(self + 0x170u, 1u);
        return finish();
    }
    setReg(ctx, 3, g.ld32(0x6CBDE8u));
    if (which == g.ld32(0x6CBDE8u))
        g.st32(self + 0x170u, 0u);
    finish();
}
} // namespace fn_00193230

// ===== 0x193A30 ReadRecords_193A30 (was 00193a30_ReadRecords_193A30.cpp) =====
// 0x193A30 ReadRecords_193A30(obj, chunk): after the base reader (func_13BF68), walks the chunk's records
// ({size, kind, value...}, InitPair_1FC320 with the type 0x6CBE00, SkipToNextChunk after each): kind 0 / 1 store the
// value word at +0x68 / +0x6C, kind 2 the value float at +0x70 and in 0x33836C, kinds 3..27 assign the named ref at
// rec+8 to one of the object's ref slots (AssignRef1FECD8 on its list +0x38, type 0x699720; slots by the table
// below, jump table 0x699870); other kinds are skipped. Returns 0 for an empty chunk, else the cursor it ends on.
#include "ps2x_decomp.h"
namespace fn_00193a30 {
PS2X_DECOMP(0x193A30, ReadRecords_193A30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), chunk = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    // the ref slot of each kind from 3 on
    static constexpr uint16_t kSlots[25] = {0x74,  0x7C,  0x84,  0x8C,  0x94,  0x9C,  0xA4,  0xAC,  0xB4,
                                            0xBC,  0xCC,  0xC4,  0xE4,  0xEC,  0xF4,  0xFC,  0xD4,  0xDC,
                                            0x104, 0x10C, 0x114, 0x11C, 0x124, 0x12C, 0x134};

    call(rdram, ctx, runtime, 0x13BF68u, {obj, chunk});
    call(rdram, ctx, runtime, 0x1FC700u, {reader, chunk, g.ld32(0x6CBE00u)}); // InitPair_1FC320
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    do
    {
        const uint32_t rec = g.ld32(reader);
        const uint32_t kind = g.ld32(rec + 4);
        if (kind == 0)
            g.st32(obj + 0x68, g.ld32(rec + 8));
        else if (kind == 1)
            g.st32(obj + 0x6C, g.ld32(rec + 8));
        else if (kind == 2)
        {
            const uint32_t value = g.ld32(rec + 8);
            g.st32(obj + 0x70, value);
            g.st32(0x33836Cu, value);
        }
        else if (kind < 0x1C)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + kSlots[kind - 3], rec + 8, 0x699720u}); // AssignRef1FECD8
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1}); // SkipToNextChunk
    } while (g.ld32(g.ld32(reader)) != 0);
    ret(ctx, g.ld32(reader));
}
} // namespace fn_00193a30

// ===== 0x193E90 MapPadButtons (was 00193e90_MapPadButtons.cpp) =====
// 0x193E90 MapPadButtons(pad): pad->+0x13C = the buttons in pad->+0x44 put in another order (0x1000 ->
// 1, 0x4000 -> 2, 0x8000 -> 4, 0x2000 -> 8, 0x10 -> 0x10, 0x40 -> 0x20, 0x80 -> 0x40, 0x20 -> 0x80, 0x800 -> 0x100,
// 0x100 -> 0x200, 4 -> 0x400, 8 -> 0x800); then works out (128 - the byte pad->+0x4F) / 128 and compares it with 0
// without using it (returns the byte, f0 = 128 - the byte)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00193e90 {
PS2X_DECOMP(0x193E90, MapPadButtons, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pad = arg(ctx, 0);
    static const uint32_t kMap[][2] = {{0x4000u, 2},   {0x8000u, 4},   {0x2000u, 8},   {0x10u, 0x10},
                                       {0x40u, 0x20},  {0x80u, 0x40},  {0x20u, 0x80},  {0x800u, 0x100},
                                       {0x100u, 0x200}, {0x4u, 0x400}, {0x8u, 0x800}};
    const bool first = (g.ld32(pad + 0x44) & 0x1000u) != 0;
    g.st32(pad + 0x13C, 0);
    if (first)
        g.st32(pad + 0x13C, 1);
    for (const auto &m : kMap)
        if (g.ld32(pad + 0x44) & m[0])
            g.st32(pad + 0x13C, g.ld32(pad + 0x13C) | m[1]);
    const uint8_t b = g.ld8(pad + 0x4F);
    const float centred = FPU_SUB_S(128.0f, FPU_CVT_S_W(static_cast<uint32_t>(b)));
    setCC(ctx, FPU_C_LT_S(0.0f, FPU_MUL_S(centred, asFloat(0x3C000000u))));
    ctx->f[0] = centred;
    ret(ctx, b);
}
} // namespace fn_00193e90

// ===== 0x194018 FeedPadToHud_194018 (was 00194018_FeedPadToHud_194018.cpp) =====
// 0x194018 FeedPadToHud_194018(pad): with the hud 0x339168, passes the pad state to it as inputs (func_1B14E8
// (0x1B14E8)(hud, input) with the value in f12): the button word pad+0x44 masked by 0x40 / 0x10 / 0x80 / 0x20 /
// 0x1000 / 0x4000 / 0x8000 / 0x2000 / 0x800 / 0x100 / 4 / 8 as inputs 0-11 (as floats), then each stick's two bytes
// (pad+0x4C / +0x4D, then +0x4E / +0x4F) as (128 - b) / 128 squared with its sign kept, x as input 0xD and y as 0xC.
// Returns the last answer (0x340000 without a hud, the lui left in v0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00194018 {
PS2X_DECOMP(0x194018, FeedPadToHud_194018, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pad = arg(ctx, 0);
    const uint32_t hud = g.ld32(0x339168u);
    if (hud == 0)
        return ret(ctx, 0x340000u);
    const Frame frame(ctx, 0x40);
    const auto input = [&](uint32_t which, float value) {
        ctx->f[12] = value;
        return call(rdram, ctx, runtime, 0x1B14E8u, {hud, which});
    };

    // PS2RECOMP-QUIRK: cvt.s.w / sub.s / mul.s / neg.s and c.lt.s go through the recompiler's FPU helpers.
    static const uint32_t kButtons[12] = {0x40, 0x10, 0x80, 0x20, 0x1000, 0x4000, 0x8000, 0x2000, 0x800, 0x100, 4, 8};
    for (uint32_t k = 0; k < 12; ++k)
        input(k, cvtsw(int32_t(g.ld32(pad + 0x44) & kButtons[k])));

    // a stick byte as (128 - b) / 128, squared with its sign kept
    const auto axis = [&](uint32_t at) {
        const float centred = mul_s(sub_s(fbits(0x43000000u), cvtsw(int32_t(g.ld8(at)))), fbits(0x3C000000u));
        return lt_s(0.0f, centred) ? mul_s(centred, centred) : neg_s(mul_s(centred, centred));
    };
    uint32_t answer = 0;
    for (uint32_t stick = pad + 0x4C; stick <= pad + 0x4E; stick += 2)
    {
        const float x = axis(stick);
        const float y = axis(stick + 1);
        input(0xD, x);
        answer = input(0xC, y);
    }
    ret(ctx, answer);
}
} // namespace fn_00194018

// ===== 0x194330 FileStatics_194330 (was 00194330_FileStatics_194330.cpp) =====
// 0x194330 FileStatics_194330(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBE00 = func_1FC9A8 (0x1FC9A8)(0x699948) and the
// pool
// at 0x6CBE08 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x699948, New192870_1943C8 (0x1943C8), 0x174));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00194330 {
PS2X_DECOMP(0x194330, FileStatics_194330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBE00u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x699948u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBE08u, 0x699948u, 0x1943C8u, 0x174});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBE08u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00194330

// ===== 0x1943A8 CallMemset_1943A8 (was 001943a8_CallMemset_1943A8.cpp) =====
// 0x1943A8 CallMemset_1943A8(): memset (0x3124F4)(a0 as it came, 0, 20); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001943a8 {
PS2X_DECOMP(0x1943A8, CallMemset_1943A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 20u);
    call(rdram, ctx, runtime, 0x3124F4u);
    retVoid(ctx);
}
} // namespace fn_001943a8

// ===== 0x1943C8 New192870_1943C8 (was 001943c8_New192870_1943C8.cpp) =====
// 0x1943C8 New192870_1943C8(owner): allocates 0x174 bytes (func_2023C0 (0x2023C0)(0x174, 2)),
// constructs it with func_192870 (0x192870)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001943c8 {
PS2X_DECOMP(0x1943C8, New192870_1943C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x174, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x192870u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001943c8

// ===== 0x194410 ClearPendingFlags_194410 (was 00194410_ClearPendingFlags_194410.cpp) =====
// 0x194410 ClearPendingFlags_194410(): when the flag at 0x338B48 is set, func_180ED8 (0x180ED8); the flags at
// 0x338B48 and 0x338B40 are cleared
#include "ps2x_decomp.h"
namespace fn_00194410 {
PS2X_DECOMP(0x194410, ClearPendingFlags_194410, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x338B48u) != 0)
        call(rdram, ctx, runtime, 0x180ED8u);
    g.st32(0x338B48u, 0);
    g.st32(0x338B40u, 0);
    setReg(ctx, 2, 0x340000u);
    retVoid(ctx);
}
} // namespace fn_00194410

// ===== 0x194458 ReadPad_194458 (was 00194458_ReadPad_194458.cpp) =====
// 0x194458 ReadPad_194458(pad): when func_192738 (0x192738)(0, 0) says the port is there and ReadPortSlotData
// (0x293E18)(0, 0, pad + 0x48) reads something, the buttons +0x44 = ~(byte +0x4A << 8 | byte +0x4B) & 0xFFFF;
// otherwise the buttons are 0 and the four sticks +0x4C..+0x4F are centred (0x80). With Get33EAEC (0x1F37C0)() set,
// the buttons 0x20 and 0x40 are swapped.
#include "ps2x_decomp.h"
namespace fn_00194458 {
PS2X_DECOMP(0x194458, ReadPad_194458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pad = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x192738u, {0, 0});
    bool read = false;
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x293E18u, {0, 0, pad + 0x48});
        read = static_cast<int32_t>(reg(ctx, 2)) > 0;
    }
    if (read)
    {
        g.st32(pad + 0x44, ((static_cast<uint32_t>(g.ld8(pad + 0x4A)) << 8) | g.ld8(pad + 0x4B)) ^ 0xFFFFu);
    }
    else
    {
        g.st32(pad + 0x44, 0);
        for (const uint32_t stick : {0x4Fu, 0x4Cu, 0x4Du, 0x4Eu})
            g.st8(pad + stick, 0x80);
    }
    call(rdram, ctx, runtime, 0x1F37C0u);
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    const uint32_t buttons = g.ld32(pad + 0x44);
    if ((buttons & 0x60) == 0)
        return ret(ctx, 0u);
    uint32_t swapped = buttons & 0xFFFFFF9Fu;
    g.st32(pad + 0x44, swapped);
    if (buttons & 0x20)
        g.st32(pad + 0x44, swapped | 0x40);
    if ((buttons & 0x40) == 0)
        return ret(ctx, 0u);
    swapped = g.ld32(pad + 0x44) | 0x20;
    g.st32(pad + 0x44, swapped);
    ret(ctx, swapped);
}
} // namespace fn_00194458

// ===== 0x194528 StaticConstructors_194528 (was 00194528_StaticConstructors_194528.cpp) =====
// 0x194528 StaticConstructors_194528(): runs the static constructors of one source file: func_194330 (0x194330)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00194528 {
PS2X_DECOMP(0x194528, StaticConstructors_194528, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x194330u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00194528

// ===== 0x194548 StaticDestructors_194548 (was 00194548_StaticDestructors_194548.cpp) =====
// 0x194548 StaticDestructors_194548(): runs the static destructors of one source file: func_194330 (0x194330)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00194548 {
PS2X_DECOMP(0x194548, StaticDestructors_194548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x194330u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00194548

// ===== 0x194568 Construct_194568 (was 00194568_Construct_194568.cpp) =====
// 0x194568 Construct_194568(obj): sets obj+0 = 1 and the tables (+4 = 0x6A35D0 then 0x699A40, +0x38 = 0x6A32D0 then
// 0x699A60, +0x24 = 0x68F7A8), clears the words +0x08..+0x34 (but +0x24), clears the refs +0x90, +0x98, +0xA0,
// +0xA8, the 16 at +0xB0..+0x128 and +0x130 (ClearRef (0x1FEF98)), zeroes the floats +0x3C..+0x4C and the block
// +0x50 (memset (0x3124F4), 0x40 bytes), then names the refs +0xA0..+0xC8 and +0x100..+0x118 with the names
// 0x699960, 0x699980..0x699A00 (AssignRef1FECD8 (0x1FF3D0)(obj, ref, name, 0x699970)) and +0x130 with 0x699A10 (group
// 0x699A28). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00194568 {
PS2X_DECOMP(0x194568, Construct_194568, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x04, 0x6A35D0u);
    g.st32(obj + 0x00, 1);
    g.st32(obj + 0x38, 0x6A32D0u);
    g.st32(obj + 0x08, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x0C, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x24, 0x68F7A8u);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x38, 0x699A60u);
    g.st32(obj + 0x04, 0x699A40u);
    for (uint32_t off : {0x90u, 0x98u, 0xA0u, 0xA8u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    for (uint32_t k = 0; k < 16; ++k)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xB0 + 8 * k});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x130});
    for (uint32_t off : {0x4Cu, 0x40u, 0x3Cu, 0x48u, 0x44u})
        g.stf(obj + off, 0.0f);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x50, 0, 0x40});
    static const uint32_t kRefs[10] = {0xA0, 0xA8, 0xB0, 0xB8, 0xC0, 0xC8, 0x100, 0x108, 0x110, 0x118};
    for (uint32_t k = 0; k < 10; ++k)
        call(rdram, ctx, runtime, 0x1FF3D0u, {obj, obj + kRefs[k], k == 0 ? 0x699960u : 0x699970u + 0x10 * k, 0x699970u});
    call(rdram, ctx, runtime, 0x1FF3D0u, {obj, obj + 0x130, 0x699A10u, 0x699A28u});
    ret(ctx, obj);
}
} // namespace fn_00194568

// ===== 0x1947B0 Construct1947B0 (was 001947b0_Construct1947B0.cpp) =====
// 0x1947B0 Construct1947B0(obj): sets up obj: +0 = 1, +4 = 0x699A40 (0x6A35D0 first), +0x24 = 0x68F7A8,
// +0x38 = 0x699A60 (0x6A32D0 first), the words +8 .. +0x34 0; ClearRef (0x1FEF98) on obj + 0x90, 0x98, 0xA0, 0xA8,
// the 16 at 0xB0 .. 0x128 and 0x130; the floats +0x3C .. +0x4C 0.0; memset (0x3124F4)(obj + 0x50, 0, 0x40); returns
// obj (the whole register)
#include "ps2x_decomp.h"
namespace fn_001947b0 {
PS2X_DECOMP(0x1947B0, Construct1947B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    g.st32(obj + 4, 0x6A35D0u);
    g.st32(obj + 0, 1);
    g.st32(obj + 0x38, 0x6A32D0u);
    for (uint32_t off : {0x08u, 0x14u, 0x0Cu, 0x10u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x24, 0x68F7A8u);
    for (uint32_t off : {0x18u, 0x20u, 0x1Cu, 0x28u, 0x34u, 0x2Cu, 0x30u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x38, 0x699A60u);
    g.st32(obj + 4, 0x699A40u);
    for (uint32_t off : {0x90u, 0x98u, 0xA0u, 0xA8u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    for (uint32_t off = 0xB0u; off <= 0x128u; off += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x130});
    for (uint32_t off : {0x4Cu, 0x40u, 0x3Cu, 0x48u, 0x44u})
        g.stf(obj + off, 0.0f);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x50, 0, 0x40});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_001947b0

// ===== 0x1948E0 Destruct_1948E0 (was 001948e0_Destruct_1948E0.cpp) =====
// 0x1948E0 Destruct_1948E0(obj, flags): sets the vtables obj+0x38 = 0x699A60 and +4 = 0x699A40, releases and
// destroys the refs obj+0x90 / +0x98 / +0xA0 / +0xA8, the sixteen refs obj+0xB0 ... +0x128 and obj+0x130 (ReleaseRef
// (0x1FEC30)(obj, ref), func_1FEB08 (0x1FEB08)(ref)), then runs the ref destructors (DeletingDtor_1FEFB0 (0x1FEFB0)):
// obj+0x130 with 2, the array from +0x128 down to +0xB0 with 0, +0xA8 / +0xA0 / +0x98 / +0x90 with 2. Ends with
// func_1FC470 (0x1FC470)(obj+8, 0) and Dtor_6A35D0 (0x1FF188)(obj, flags). v0 = its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001948e0 {
PS2X_DECOMP(0x1948E0, Destruct_1948E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const auto releaseRef = [&](uint32_t ref) {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, ref});
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    };
    g.st32(obj + 0x38, 0x699A60u);
    g.st32(obj + 4, 0x699A40u);
    for (const uint32_t off : {0x90u, 0x98u, 0xA0u, 0xA8u})
        releaseRef(obj + off);
    for (uint32_t k = 0; k < 16; ++k)
        releaseRef(obj + 0xB0 + k * 8);
    releaseRef(obj + 0x130);
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x130, 2});
    const uint32_t first = obj + 0xB0;
    if (first != 0)
    {
        for (uint32_t ref = obj + 0x130; ref != first;)
        {
            ref -= 8;
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 0});
        }
    }
    for (const uint32_t off : {0xA8u, 0xA0u, 0x98u, 0x90u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 8, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF188u, {obj, flags})), retVoid(ctx));
}
} // namespace fn_001948e0

// ===== 0x194A90 LoadRefs_194A90 (was 00194a90_LoadRefs_194A90.cpp) =====
// 0x194A90 LoadRefs_194A90(obj, data): walks the chunks of data (InitPair_1FC320 0x1FC700 with the table 0x6CBF40;
// each chunk: size +0, type +4, payload +8; next by size, SkipToNextChunk 0x1FC320) until one with size 0. Types 0, 1,
// 3, 4 set the refs +0x90, +0x98, +0xA0, +0xA8; other types set +0xB0 + 8 * i where i is the type's index in the
// table of 16 ids at 0x338B58 (unknown types are skipped). Each set is AssignRef1FECD8 (0x1FF3D0)(obj, ref, payload,
// 0x699970).
#include "ps2x_decomp.h"
namespace fn_00194a90 {
PS2X_DECOMP(0x194A90, LoadRefs_194A90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    setReg(ctx, 4, cursor);
    setReg(ctx, 6, g.ld32(0x6CBF40u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(cursor)) == 0)
    {
        setReg(ctx, 3, g.ld32(cursor));
        return ret(ctx, 0u);
    }
    do
    {
        const uint32_t chunk = g.ld32(cursor);
        const int32_t type = static_cast<int32_t>(g.ld32(chunk + 4));
        uint32_t ref = 0;
        bool found = true;
        switch (type)
        {
        case 0: ref = obj + 0x90; break;
        case 1: ref = obj + 0x98; break;
        case 3: ref = obj + 0xA0; break;
        case 4: ref = obj + 0xA8; break;
        default:
            found = false;
            for (uint32_t i = 0; i < 16; ++i)
            {
                if (static_cast<int32_t>(g.ld32(0x338B58u + i * 4)) == type)
                {
                    ref = obj + 0xB0 + i * 8;
                    found = true;
                    break;
                }
            }
            break;
        }
        if (found)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj, ref, g.ld32(cursor) + 8, 0x699970u});
        const uint32_t current = g.ld32(cursor);
        g.st32(cursor, current + g.ld32(current));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    } while (g.ld32(g.ld32(cursor)) != 0);
    setReg(ctx, 3, 0);
    ret(ctx, g.ld32(cursor));
}
} // namespace fn_00194a90

// ===== 0x194BB8 LookupFloatById (was 00194bb8_LookupFloatById.cpp) =====
// 0x194BB8 LookupFloatById(obj, p): p = {id, float out}. Ids at obj+0x90, +0x98, +0xA0, +0xA8 go with the floats at
// obj+0x3C, +0x40, +0x44, +0x48 (returns the id); ids at obj+0xB0 + 8k (k = 0..15) with the float at obj+0x50 + 4k
// (returns obj + 4k, or the id for k = 0). The float of the first match goes to p+4; none: returns 0x80.
#include "ps2x_decomp.h"
namespace fn_00194bb8 {
PS2X_DECOMP(0x194BB8, LookupFloatById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t id = g.ld32(p);
    static const uint32_t kPairs[][2] = {{0x90, 0x3C}, {0x98, 0x40}, {0xA0, 0x44}, {0xA8, 0x48}, {0xB0, 0x50}};
    for (const auto &pr : kPairs)
    {
        const uint32_t v = g.ld32(obj + pr[0]);
        if (v == id)
        {
            ctx->f[0] = g.ldf(obj + pr[1]);
            g.stf(p + 4, ctx->f[0]);
            return ret(ctx, v);
        }
    }
    for (uint32_t k = 1; k < 16; ++k)
        if (g.ld32(p) == g.ld32(obj + (k << 3) + 0xB0))
        {
            ctx->f[0] = g.ldf(obj + (k << 2) + 0x50);
            g.stf(p + 4, ctx->f[0]);
            return ret(ctx, obj + (k << 2));
        }
    ret(ctx, 16u << 3);
}
} // namespace fn_00194bb8

// ===== 0x194C68 FileStatics_194C68 (was 00194c68_FileStatics_194C68.cpp) =====
// 0x194C68 FileStatics_194C68(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBF40 = func_1FC9A8 (0x1FC9A8)(0x699AB8) and the
// pool
// at 0x6CBF48 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x699AB8, New194568_194CE0 (0x194CE0), 0x138));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00194c68 {
PS2X_DECOMP(0x194C68, FileStatics_194C68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBF40u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x699AB8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBF48u, 0x699AB8u, 0x194CE0u, 0x138});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBF48u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00194c68

// ===== 0x194CE0 New194568_194CE0 (was 00194ce0_New194568_194CE0.cpp) =====
// 0x194CE0 New194568_194CE0(owner): allocates 0x138 bytes (func_2023C0 (0x2023C0)(0x138, 2)),
// constructs it with func_194568 (0x194568)(it, owner) and returns a pointer to its base part (+0x8), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00194ce0 {
PS2X_DECOMP(0x194CE0, New194568_194CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x138, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x194568u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x8u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00194ce0

// ===== 0x194D28 ClearBlock_194D28 (was 00194d28_ClearBlock_194D28.cpp) =====
// 0x194D28 ClearBlock_194D28(value): memset (0x3124F4)(value + 0x3C, 0, 8), then memset (0x3124F4)(value + 0x44, 0,
// 8), then memset (0x3124F4)(value + 0x50, 0, 64); returns what the last call returns
#include "ps2x_decomp.h"
namespace fn_00194d28 {
PS2X_DECOMP(0x194D28, ClearBlock_194D28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {value + 0x3C, 0, 8});
    call(rdram, ctx, runtime, 0x3124F4u, {value + 0x44, 0, 8});
    call(rdram, ctx, runtime, 0x3124F4u, {value + 0x50, 0, 64u});
    retVoid(ctx);
}
} // namespace fn_00194d28

// ===== 0x194D78 StaticConstructors_194D78 (was 00194d78_StaticConstructors_194D78.cpp) =====
// 0x194D78 StaticConstructors_194D78(): runs the static constructors of one source file: func_194C68 (0x194C68)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00194d78 {
PS2X_DECOMP(0x194D78, StaticConstructors_194D78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x194C68u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00194d78

// ===== 0x194D98 StaticDestructors_194D98 (was 00194d98_StaticDestructors_194D98.cpp) =====
// 0x194D98 StaticDestructors_194D98(): runs the static destructors of one source file: func_194C68 (0x194C68)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00194d98 {
PS2X_DECOMP(0x194D98, StaticDestructors_194D98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x194C68u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00194d98

// ===== 0x194DB8 ReadMeshSection_194DB8 (was 00194db8_ReadMeshSection_194DB8.cpp) =====
// 0x194DB8 ReadMeshSection(stream, size): reads one section of size bytes into a fresh 0x2C-byte record
// (0x2023C0 (0x2C, 2), cleared): two header words (skipped into the stack), the vertex count at +0, 8 bytes
// skipped (StreamSkip24D880), the vertices (0x30 bytes each) into memory from the allocator at [0x7310D0] (+4).
// When at least 13 bytes are left after that, also two 12-byte vectors (+8, +0x14), two 16-bit sizes (+0x20,
// +0x22), a count, a w * h grid of 16-bit values (+0x24) and count 16-bit values (+0x28), each padded to an even
// count. [0x6F81C0] says whether the extra part was there. Answers the record; leaves lo / hi from the last mult.
#include "ps2x_decomp.h"
namespace fn_00194db8 {
PS2X_DECOMP(0x194DB8, ReadMeshSection, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t size = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    const int saves[9][2] = {{17, 0x80}, {20, 0x50}, {16, 0x90}, {19, 0x60}, {22, 0x30}, {23, 0x20}, {18, 0x70},
                             {21, 0x40}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1, uint64_t a2) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    constexpr uint32_t kRead = 0x24D518u, kAllocAt = 0x730FC8u + 0x108u, kExtra = 0x6F81C0u;
    const auto read = [&](uint32_t to, uint32_t n) { callWith(kRead, stream, sext(to), sext(n)); };
    const auto alloc = [&](uint32_t n) {
        setReg(ctx, 5, 0u);
        setReg64(ctx, 4, sext(n));
        call(rdram, ctx, runtime, g.ld32(kAllocAt), {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    read(sp + 4u, 4u);
    read(sp + 8u, 4u);
    setReg(ctx, 5, 2u);
    setReg(ctx, 4, 0x2Cu);
    call(rdram, ctx, runtime, 0x2023C0u, {});
    const uint32_t record = static_cast<uint32_t>(reg64(ctx, 2));
    callWith(0x3124F4u, sext(record), 0u, 0x2Cu); // memset
    read(record, 4u);
    callWith(0x24D880u, stream, 8u, reg64(ctx, 6)); // StreamSkip24D880
    const uint32_t vertexBytes = mult(g.ld32(record), 0x30u);
    const uint32_t left = size - 0x14u - vertexBytes;
    const uint32_t vertices = alloc(vertexBytes);
    g.st32(record + 4u, vertices);
    read(vertices, vertexBytes);
    uint32_t extra = 0;
    if (!(static_cast<int32_t>(left) < 0xD))
    {
        extra = 1;
        read(record + 8u, 0xCu);
        read(record + 0x14u, 0xCu);
        read(record + 0x20u, 2u);
        read(record + 0x22u, 2u);
        read(sp + 0xCu, 4u);
        const uint32_t cells = mult(g.ld16(record + 0x20u), g.ld16(record + 0x22u));
        const uint32_t count = g.ld32(sp + 0xCu), countEven = count + (count & 1u);
        const uint32_t cellsEven = cells + (cells & 1u);
        const uint32_t grid = alloc(cells << 1);
        g.st32(record + 0x24u, grid);
        read(grid, cells << 1);
        if (cells < cellsEven)
            read(sp, 2u);
        const uint32_t valueBytes = g.ld32(sp + 0xCu) << 1;
        const uint32_t values = alloc(valueBytes);
        g.st32(record + 0x28u, values);
        read(values, valueBytes);
        if (g.ld32(sp + 0xCu) < countEven)
            read(sp + 2u, 2u);
    }
    g.st32(kExtra, extra);

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, record);
}
} // namespace fn_00194db8

// ===== 0x194FC8 FreeBuffersAndDelete_194FC8 (was 00194fc8_FreeBuffersAndDelete_194FC8.cpp) =====
// 0x194FC8 FreeBuffersAndDelete_194FC8(obj): frees obj->+4, +0x24 and +0x28 when set (the free hook at the word
// 0x7310D4), then func_2022E0 (0x2022E0)(obj)
#include "ps2x_decomp.h"
namespace fn_00194fc8 {
PS2X_DECOMP(0x194FC8, FreeBuffersAndDelete_194FC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    for (const uint32_t field : {4u, 0x24u, 0x28u})
    {
        const uint32_t buffer = g.ld32(obj + field);
        setReg(ctx, 3, 0x730000u);
        if (buffer != 0)
        {
            const uint32_t freeFn = g.ld32(0x7310D4u);
            setReg(ctx, 2, freeFn);
            call(rdram, ctx, runtime, freeFn, {buffer});
        }
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00194fc8

// ===== 0x195040 MatchTaggedPlugin_195040 (was 00195040_MatchTaggedPlugin_195040.cpp) =====
// 0x195040 MatchTaggedPlugin_195040(obj, query): query = {+0 wanted level, +4 found}. Goes through the used plugin
// entries of obj+0x18 (CountUsedPluginEntries_286D88 / GetTableEntry16_286D58) for the first one of kind 1
// (GetField4_287088) whose name (GetField0_287080) contains the text at 0x699AD0 (strstr); its level is its first
// array entry (GetArrayEntry_287090(entry, 0)) when that is 3 or less, else 1 (also 1 when nothing is found).
// When the level is the wanted one, query+4 = obj and it returns 0; otherwise it returns obj (also for a null obj
// or query).
#include "ps2x_decomp.h"
namespace fn_00195040 {
PS2X_DECOMP(0x195040, MatchTaggedPlugin_195040, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    static const struct { int reg; uint32_t at; } saves[] = {{20, 0x50}, {21, 0x40}, {16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {22, 0x30}, {23, 0x20}, {30, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), queryReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), query = arg(ctx, 1);
    setReg64(ctx, 20, objReg);
    setReg64(ctx, 21, queryReg);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    if (objReg == 0 || queryReg == 0)
        return finish(objReg);
    const uint32_t table = g.ld32(obj + 0x18u);
    setReg(ctx, 19, table);
    uint64_t level = 1;
    setReg(ctx, 22, 1u);
    if (table != 0)
    {
        setReg(ctx, 4, table);
        setReg(ctx, 18, 0u);
        call(rdram, ctx, runtime, 0x286D88u, {}); // CountUsedPluginEntries_286D88(table)
        const uint64_t count = reg64(ctx, 2);
        setReg(ctx, 30, 0x6A0000u);
        setReg64(ctx, 23, count);
        for (uint64_t i = 0;; ++i)
        {
            setReg64(ctx, 18, i);
            const bool more = static_cast<int64_t>(i) < static_cast<int64_t>(count);
            setReg(ctx, 2, more ? 1u : 0u);
            if (!more)
                break;
            setReg64(ctx, 5, i);
            setReg(ctx, 4, table);
            call(rdram, ctx, runtime, 0x286D58u, {}); // GetTableEntry16_286D58(table, i)
            const uint64_t entry = reg64(ctx, 2);
            setReg64(ctx, 17, entry);
            setReg64(ctx, 4, entry);
            call(rdram, ctx, runtime, 0x287088u, {}); // GetField4_287088(entry): its kind
            const uint64_t kind = reg64(ctx, 2);
            setReg64(ctx, 16, kind);
            setReg64(ctx, 4, entry);
            call(rdram, ctx, runtime, 0x287080u, {}); // GetField0_287080(entry): its name
            setReg(ctx, 3, 1u);
            if (kind != 1u)
                continue;
            setReg64(ctx, 4, reg64(ctx, 2));
            setReg(ctx, 5, 0x699AD0u);
            call(rdram, ctx, runtime, 0x317470u, {}); // strstr(name, 0x699AD0)
            setReg64(ctx, 4, entry);
            if (reg64(ctx, 2) == 0)
                continue;
            setReg(ctx, 5, 0u);
            call(rdram, ctx, runtime, 0x287090u, {}); // GetArrayEntry_287090(entry, 0)
            const uint64_t first = reg64(ctx, 2);
            setReg(ctx, 4, 3u);
            const bool big = 3 < static_cast<int64_t>(first);
            setReg(ctx, 3, big ? 1u : 0u);
            if (!big)
                level = first;
            setReg64(ctx, 22, level);
            break;
        }
    }
    setReg(ctx, 2, g.ld32(query));
    if (level != sext(g.ld32(query)))
        return finish(objReg);
    g.st32(query + 4u, obj);
    finish(0);
}
} // namespace fn_00195040

// ===== 0x195160 QueryWithCallback_195160 (was 00195160_QueryWithCallback_195160.cpp) =====
// 0x195160 QueryWithCallback_195160(list, key): when list is set, runs func_255168 (0x255168)(list, 0x195040,
// &{key, 0}) and returns the second word the callback left; else returns 0
#include "ps2x_decomp.h"
namespace fn_00195160 {
PS2X_DECOMP(0x195160, QueryWithCallback_195160, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 5);
    const Frame frame(ctx, 0x20);
    setReg64(ctx, 2, 0);
    setReg64(ctx, 3, key);
    if (reg64(ctx, 4) != 0)
    {
        g.st32(frame.at(0), static_cast<uint32_t>(key));
        g.st32(frame.at(4), 0);
        setReg(ctx, 5, 0x195040u);
        setReg(ctx, 6, frame.at(0));
        call(rdram, ctx, runtime, 0x255168u);
        setReg(ctx, 2, g.ld32(frame.at(4)));
    }
    retVoid(ctx);
}
} // namespace fn_00195160

// ===== 0x1951A0 AddIfType_1951A0 (was 001951a0_AddIfType_1951A0.cpp) =====
// 0x1951A0 AddIfType_1951A0(atomic, list): finds the atomic's type: among the plugin entries of atomic->+0x18
// (CountUsedPluginEntries_286D88 0x286D88, GetTableEntry16_286D58 0x286D58) the first of kind 1 (GetField4_287088
// 0x287088) whose name (GetField0_287080 0x287080) contains "atomicType" (strstr 0x317470, 0x699AD0) gives its first
// value (GetArrayEntry_287090 0x287090 with 0) when that is at most 3; else the type is 1. When it equals list->+0 the
// atomic is pushed onto the list's chain +4 (an 8-byte node {atomic, next}, Alloc 0x2023C0 with 2). Returns atomic.
#include "ps2x_decomp.h"
namespace fn_001951a0 {
PS2X_DECOMP(0x1951A0, AddIfType_1951A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t atomic = arg(ctx, 0), list = arg(ctx, 1);
    const uint64_t atomic64 = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    if (atomic64 == 0)
        return ret(ctx, atomic);
    if (list64 == 0)
        return ret(ctx, atomic);
    int64_t type = 1;
    if (const uint32_t entries = g.ld32(atomic + 0x18); entries != 0)
    {
        call(rdram, ctx, runtime, 0x286D88u, {entries});
        const int64_t count = static_cast<int64_t>(reg64(ctx, 2));
        for (int64_t i = 0; i < count; ++i)
        {
            const uint32_t entry = call(rdram, ctx, runtime, 0x286D58u, {entries, static_cast<uint32_t>(i)});
            call(rdram, ctx, runtime, 0x287088u, {entry});
            const uint64_t kind = reg64(ctx, 2);
            call(rdram, ctx, runtime, 0x287080u, {entry});
            if (kind != 1)
                continue;
            setReg64(ctx, 4, reg64(ctx, 2));
            setReg(ctx, 5, 0x699AD0u); // "atomicType"
            call(rdram, ctx, runtime, 0x317470u);
            if (reg64(ctx, 2) == 0)
                continue;
            call(rdram, ctx, runtime, 0x287090u, {entry, 0});
            const int64_t value = static_cast<int64_t>(reg64(ctx, 2));
            setReg(ctx, 4, 3);
            if (!(3 < value))
                type = value;
            break;
        }
    }
    if (type != static_cast<int64_t>(static_cast<int32_t>(g.ld32(list))))
        return ret(ctx, atomic);
    const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    const uint32_t chain = g.ld32(list + 4);
    g.st32(list + 4, node);
    g.st32(node + 4, chain);
    g.st32(node, atomic);
    ret(ctx, atomic);
}
} // namespace fn_001951a0

// ===== 0x1952D0 QueryWithCallback_1952D0 (was 001952d0_QueryWithCallback_1952D0.cpp) =====
// 0x1952D0 QueryWithCallback_1952D0(list, key): when list is set, runs func_255168 (0x255168)(list, 0x1951A0,
// &{key, 0}) and returns the second word the callback left; else returns 0
#include "ps2x_decomp.h"
namespace fn_001952d0 {
PS2X_DECOMP(0x1952D0, QueryWithCallback_1952D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 5);
    const Frame frame(ctx, 0x20);
    setReg64(ctx, 2, 0);
    setReg64(ctx, 3, key);
    if (reg64(ctx, 4) != 0)
    {
        g.st32(frame.at(0), static_cast<uint32_t>(key));
        g.st32(frame.at(4), 0);
        setReg(ctx, 5, 0x1951A0u);
        setReg(ctx, 6, frame.at(0));
        call(rdram, ctx, runtime, 0x255168u);
        setReg(ctx, 2, g.ld32(frame.at(4)));
    }
    retVoid(ctx);
}
} // namespace fn_001952d0

// ===== 0x195310 MatchKeyword4 (was 00195310_MatchKeyword4.cpp) =====
// 0x195310 MatchKeyword4(s, n): which of the 4 words at 0x699AE0, 0x699AE8, 0x699AF0, 0x699AF8 s is
// (StrEqualNoCaseN (0x1971F0)(s, word, n) non-zero, all 64 bits): 0 .. 3, or 4 for none
#include "ps2x_decomp.h"
namespace fn_00195310 {
PS2X_DECOMP(0x195310, MatchKeyword4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t sWhole = reg64(ctx, 4), nWhole = reg64(ctx, 5);
    static const uint32_t kWords[4] = {0x699AE0u, 0x699AE8u, 0x699AF0u, 0x699AF8u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        setReg64(ctx, 4, sWhole);
        setReg(ctx, 5, kWords[k]);
        setReg64(ctx, 6, nWhole);
        call(rdram, ctx, runtime, 0x1971F0u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, k);
            return;
        }
    }
    ret(ctx, 4);
}
} // namespace fn_00195310

// ===== 0x1953C8 ReadKeyTable_1953C8 (was 001953c8_ReadKeyTable_1953C8.cpp) =====
// 0x1953C8 ReadKeyTable_1953C8(stream): reads a key table (RwStreamRead 0x24D518 for every field): two header words,
// a version at +4 (0 or more: it is the count, and the 3 keyed words are 1 byte each; else the count follows and
// they are 4 bytes), the table {count, entries} (func_2023C0(8, 2), cleared), below -1 a name (length, then the
// text with a 0 added, func_202490(n + 1, 2)), and count entries of 0x38 bytes (func_202490(count * 0x38 + 0x10, 2)
// with the count before them, each through ClearFields_10AFE0, then cleared): a name, below -2 a word at +4, words
// +8..+0x1C, the three keyed words +0x20..+0x28, words +0x2C and the count +0x30 of names listed at +0x34. A
// non-empty table name is registered (func_203F88(stream, 0), AddNamedEntry_702D18 with 0x1D9DB0) and freed.
// Returns the table.
#include "ps2x_decomp.h"
namespace fn_001953c8 {
PS2X_DECOMP(0x1953C8, ReadKeyTable_1953C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const Frame frame(ctx, 0xC0);
    const uint32_t header = frame.at(0), version = frame.at(4), countAt = frame.at(8), nameLength = frame.at(0xC);
    const uint32_t textLength = frame.at(0x10), extra = frame.at(0x14), listLength = frame.at(0x18);
    const uint32_t alloc = 0x202490u, memset = 0x3124F4u;
    // RwStreamRead(stream, to, size), with the whole stream register
    const auto read = [&](uint32_t to, uint32_t size) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x24D518u);
    };
    // a string: its length at `length`, then the text, ended with a 0
    const auto readString = [&](uint32_t length) {
        read(length, 4);
        const uint32_t text = call(rdram, ctx, runtime, alloc, {g.ld32(length) + 1, 2});
        return text;
    };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };

    read(header, 4);
    read(header, 4);
    read(version, 4);
    uint32_t keyedSize = 4;
    // PS2RECOMP-QUIRK: bltz / blez test the low 32 bits.
    if (int32_t(g.ld32(version)) >= 0)
    {
        g.st32(countAt, g.ld32(version));
        keyedSize = 1;
    }
    else
        read(countAt, 4);
    const uint32_t table = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    call(rdram, ctx, runtime, memset, {table, 0, 8});

    uint32_t name = 0;
    if (int32_t(g.ld32(version)) < -1)
    {
        read(nameLength, 4);
        if (int32_t(g.ld32(nameLength)) > 0)
        {
            name = call(rdram, ctx, runtime, alloc, {g.ld32(nameLength) + 1, 2});
            read(name, g.ld32(nameLength));
            g.st8(name + g.ld32(nameLength), 0);
        }
    }

    // the entries
    const uint32_t count = g.ld32(countAt);
    g.st32(table, count);
    const uint32_t block = call(rdram, ctx, runtime, alloc, {mult(count, 0x38) + 0x10, 2});
    const uint32_t entries = block + 0x10;
    g.st32(block, count);
    if (count != 0)
        for (uint32_t k = 0, at = entries; k != count; ++k, at += 0x38)
            call(rdram, ctx, runtime, 0x10AFE0u, {at}); // ClearFields_10AFE0
    g.st32(table + 4, entries);
    call(rdram, ctx, runtime, memset, {entries, 0, mult(g.ld32(countAt), 0x38)});
    for (int32_t k = 0; k < int32_t(g.ld32(countAt)); ++k)
    {
        const uint32_t entry = g.ld32(table + 4) + mult(uint32_t(k), 0x38);
        const uint32_t text = readString(textLength);
        g.st32(entry, text);
        read(text, g.ld32(textLength));
        g.st8(g.ld32(entry) + g.ld32(textLength), 0);
        if (int32_t(g.ld32(version)) < -2)
        {
            read(extra, 4);
            g.st32(entry + 4, g.ld32(extra));
        }
        for (uint32_t off = 8; off <= 0x1C; off += 4)
            read(entry + off, 4);
        for (uint32_t off = 0x20; off <= 0x28; off += 4)
            read(entry + off, keyedSize);
        read(entry + 0x2C, 4);
        read(entry + 0x30, 4);
        g.st32(entry + 0x34, call(rdram, ctx, runtime, alloc, {g.ld32(entry + 0x30) << 2, 2}));
        for (int32_t i = 0; i < int32_t(g.ld32(entry + 0x30)); ++i)
        {
            read(listLength, 4);
            const uint32_t slot = g.ld32(entry + 0x34) + 4 * uint32_t(i);
            g.st32(slot, call(rdram, ctx, runtime, alloc, {g.ld32(listLength) + 1, 2}));
            read(g.ld32(g.ld32(entry + 0x34) + 4 * uint32_t(i)), g.ld32(listLength));
            g.st8(g.ld32(g.ld32(entry + 0x34) + 4 * uint32_t(i)) + g.ld32(listLength), 0);
        }
    }

    if (name != 0)
    {
        if (int8_t(g.ld8(name)) != 0)
        {
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, 0);
            const uint32_t key = call(rdram, ctx, runtime, 0x203F88u);
            call(rdram, ctx, runtime, 0x206178u, {name, key, 0x1D9DB0u}); // AddNamedEntry_702D18
        }
        call(rdram, ctx, runtime, 0x2022E0u, {name}); // OperatorDelete
    }
    ret(ctx, table);
}
} // namespace fn_001953c8

// ===== 0x195780 DeleteArrayAndObject_195780 (was 00195780_DeleteArrayAndObject_195780.cpp) =====
// 0x195780 DeleteArrayAndObject_195780(obj): when obj->+4 holds an array (its element count is at -0x10, the
// elements are 0x38 bytes), destroys the elements from the last to the first (func_10B010 (0x10B010)(element, 0)),
// frees the block (func_202350 (0x202350)(array - 0x10)); then frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_00195780 {
PS2X_DECOMP(0x195780, DeleteArrayAndObject_195780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t array = g.ld32(obj + 4);
    setReg(ctx, 2, 0x38);
    if (array != 0)
    {
        const uint32_t count = g.ld32(array - 0x10);
        const uint32_t end = array + count * 0x38u;
        if (array != end)
        {
            uint32_t element = end - 0x38;
            bool more;
            do
            {
                call(rdram, ctx, runtime, 0x10B010u, {element, 0});
                more = g.ld32(obj + 4) != element;
                element -= 0x38;
            } while (more);
        }
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 4) - 0x10});
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00195780

// ===== 0x1957F8 FlushQuadBuffer_1957F8 (was 001957f8_FlushQuadBuffer_1957F8.cpp) =====
// 0x1957F8 FlushQuadBuffer(): sends the queued pairs of quadwords at [0x338BB8] (0xFE minus the free count
// [0x338BB4] of them) into the packet at [0x6B412C]: 0x22EF58 (0x80000000, 2n + 1) first, then a tag quadword
// (low dword 0x2400000000000000 | 0x8000 | 2n, high dword 0x53) and the 2n quadwords (lq / sq, so 16-byte aligned).
// A negative n still writes the tag. The free count becomes 0. Nothing happens without a buffer or with n == 0.
#include "ps2x_decomp.h"
namespace fn_001957f8 {
PS2X_DECOMP(0x1957F8, FlushQuadBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{18, 0x20}, {16, 0x40}, {17, 0x30}, {19, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    constexpr uint32_t kBuffer = 0x338BB8u, kFree = 0x338BB4u, kPacket = 0x6B412Cu;
    // lq / sq: 16 bytes at the address rounded down to 16
    const auto copyQuad = [&](uint32_t to, uint32_t from) {
        std::memcpy(mem(rdram, to & ~15u), mem(rdram, from & ~15u), 16);
    };

    if (g.ld32(kBuffer) == 0)
        return finish(0u);
    const int32_t n = 0xFE - static_cast<int32_t>(g.ld32(kFree));
    if (n == 0)
        return finish(0x340000u);
    const uint64_t twice = sext(static_cast<uint32_t>(n) << 1);
    setReg64(ctx, 4, sext(0x80000000u));
    setReg64(ctx, 5, twice | 1u);
    call(rdram, ctx, runtime, 0x22EF58u, {});
    const uint64_t tag[2] = {(twice | 0x8000u) | 0x9000ull << 46, 0x53u};
    uint32_t out = g.ld32(kPacket);
    std::memcpy(mem(rdram, out & ~15u), tag, 16);
    out += 0x10u;
    g.st32(kPacket, out);
    uint32_t from = g.ld32(kBuffer);
    for (int32_t k = n; k > 0; --k, from += 0x20u)
    {
        out = g.ld32(kPacket);
        copyQuad(out, from);
        out += 0x10u;
        g.st32(kPacket, out);
        copyQuad(out, from + 0x10u);
        out += 0x10u;
        g.st32(kPacket, out);
    }
    g.st32(kFree, 0u);
    finish(out);
}
} // namespace fn_001957f8

// ===== 0x1958D0 AddSprite_1958D0 (was 001958d0_AddSprite_1958D0.cpp) =====
// 0x1958D0 AddSprite_1958D0(x, y, u, v, twice; f12 = scale): adds a 16x16 sprite to the packet at the cursor
// 0x338BBC (restarted at 0x338BB8 with room for 0xFE when the count 0x338BB4 is 0): texture corners (u, v) and
// (u + 16, v + 16) times 16 at +0 / +0x10, screen corners ((x, y) and (x + 1, y + 1) times scale, less the offset
// 0x338BA4 / 0x338BA8, times 0x338BAC / 0x338BB0, as integers) at +8 / +0x18. With `twice` a second copy follows,
// moved 8 down and right (a shadow). Each sprite takes 0x20 bytes and one from the count; at 0 the packet is sent
// (func_1957F8). Returns the count left (or the send's answer).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001958d0 {
PS2X_DECOMP(0x1958D0, AddSprite_1958D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const int32_t x = int32_t(arg(ctx, 0)), y = int32_t(arg(ctx, 1));
    const uint32_t u = arg(ctx, 2), v = arg(ctx, 3), twice = arg(ctx, 4);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x10);
    const uint32_t count = 0x338BB4u, base = 0x338BB8u, cursor = 0x338BBCu;
    const uint32_t offX = 0x338BA4u, offY = 0x338BA8u, scaleX = 0x338BACu, scaleY = 0x338BB0u;

    if (g.ld32(count) == 0)
    {
        g.st32(count, 0xFE);
        g.st32(cursor, g.ld32(base));
    }
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / sub.s / add.s / cvt.w.s go through the recompiler's FPU helpers.
    const float one = fbits(0x3F800000u);
    const float left = mul_s(cvtsw(x), scale), top = mul_s(cvtsw(y), scale);
    const float right = mul_s(add_s(cvtsw(x), one), scale), bottom = mul_s(add_s(cvtsw(y), one), scale);
    // a screen coordinate, as the game converts it (the integer is also left in f0)
    const auto screen = [&](float at, uint32_t offset, uint32_t factor) {
        const int32_t i = cvtws(mul_s(sub_s(at, g.ldf(offset)), g.ldf(factor)));
        ctx->f[0] = fbits(uint32_t(i));
        return uint32_t(i);
    };
    // one sprite at the cursor, its screen corners moved by `shift`
    const auto sprite = [&](uint32_t shift) {
        g.st16(g.ld32(cursor) + 8, uint16_t(screen(left, offX, scaleX) + shift));
        g.st16(g.ld32(cursor) + 0xA, uint16_t(screen(top, offY, scaleY) + shift));
        g.st16(g.ld32(cursor) + 0, uint16_t(u << 4));
        g.st16(g.ld32(cursor) + 2, uint16_t(v << 4));
        g.st16(g.ld32(cursor) + 0x18, uint16_t(screen(right, offX, scaleX) + shift));
        g.st16(g.ld32(cursor) + 0x1A, uint16_t(screen(bottom, offY, scaleY) + shift));
        g.st16(g.ld32(cursor) + 0x10, uint16_t((u + 0x10) << 4));
        g.st16(g.ld32(cursor) + 0x12, uint16_t((v + 0x10) << 4));
    };
    const auto next = [&] {
        g.st32(count, g.ld32(count) - 1);
        g.st32(cursor, g.ld32(cursor) + 0x20);
    };

    sprite(0);
    // the registers the send sees
    if (twice != 0)
    {
        next();
        sprite(8);
        setReg(ctx, 4, g.ld32(cursor));
        for (int r = 5; r <= 8; ++r)
            setReg(ctx, r, 0x340000u);
        setReg(ctx, 9, (v + 0x10) << 4);
        setReg(ctx, 10, (u + 0x10) << 4);
        setReg(ctx, 11, v << 4);
    }
    else
    {
        setReg(ctx, 4, g.ld32(cursor));
        setReg(ctx, 5, (v + 0x10) << 4);
        setReg(ctx, 6, (u + 0x10) << 4);
        setReg(ctx, 7, v << 4);
        setReg(ctx, 8, u << 4);
        for (int r = 9; r <= 11; ++r)
            setReg(ctx, r, 0x340000u);
    }
    next();
    const uint32_t left_ = g.ld32(count);
    if (left_ == 0)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1957F8u, {})), retVoid(ctx));
    ret(ctx, left_);
}
} // namespace fn_001958d0

// ===== 0x195C18 DrawMapView_195C18 (was 00195c18_DrawMapView_195C18.cpp) =====
// 0x195C18 DrawMapView(x f12, y f13, zoomX f14, zoomY f15): draws the map ('CMI1' at 0x6CBF80, width +4 and height
// +8 in pixels) around (x, y). With a 0x1FC0-byte quad buffer on the stack ([0x338BB8] / [0x338BBC], free count
// [0x338BB4]) and the map textures made once (InitTextures_196780 when [0x338B98] is 0), it keeps the view in
// [0x338BA4] / [0x338BA8] / [0x338BAC] (zoomX * 16) / [0x338BB0] (zoomY * 16), sets the render states through the
// hook at [0x730FE8] and sends a background packet (PacketBegin / PacketAddQword / FlushPacket_1E7280): two
// sprites with the texture [0x338BA0] scrolled by the view (UVs from FixunsSfDi of a stack table, the screen rect
// from the word at 0x6B34D8), the second faded by the zoom. Then the 32-pixel tiles (0x6D6060) and the 16-pixel
// tiles (0x6CE060, faded when zoomX * 16 < 5.6) in view go through AddSprite_1958D0 with the textures [0x338B98] /
// [0x338B9C] and are flushed (FlushQuadBuffer_1957F8). A tile word of -1 is empty, else it holds two 9-bit
// texture cells. Leaves the registers and lo / hi as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00195c18 {
PS2X_DECOMP(0x195C18, DrawMapView, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float x = ctx->f[12], y = ctx->f[13], zoomX = ctx->f[14], zoomY = ctx->f[15];
    const Frame frame(ctx, 0x20D0);
    const uint32_t sp = frame.at(0);
    const auto saveArea = [&](int r) { return frame.at(r == 31 ? 0x2010u : r == 30 ? 0x2020u : 0x20A0u - static_cast<uint32_t>(r - 16) * 0x10u); };
    for (int r : {16, 17, 18, 19, 20, 21, 22, 23, 30})
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);
    for (int k = 20; k <= 23; ++k)
        g.stf(frame.at(0x20B0u + static_cast<uint32_t>(k - 20) * 8u), ctx->f[k]);
    const auto finish = [&]() {
        for (int r : {16, 17, 18, 19, 20, 21, 22, 23, 30})
            std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
        for (int k = 20; k <= 23; ++k)
            ctx->f[k] = g.ldf(frame.at(0x20B0u + static_cast<uint32_t>(k - 20) * 8u));
        retVoid(ctx);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    const auto s32 = [](int32_t v) { return sext(static_cast<uint32_t>(v)); };
    const auto lt = [](int32_t a, int32_t b) { return a < b; };
    constexpr uint32_t kFree = 0x338BB4u, kBuffer = 0x338BB8u, kCursor = 0x338BBCu, kMap = 0x6CBF80u;
    constexpr uint32_t kViewX = 0x338BA4u, kViewY = 0x338BA8u, kScaleX = 0x338BACu, kScaleY = 0x338BB0u;
    constexpr uint32_t kHook = 0x730FE8u, kAdd = 0x1E7438u, kFixuns = 0x1F69B0u, kSprite = 0x1958D0u;
    reload();

    g.st32(kFree, 0u);
    g.st32(kBuffer, sp);
    g.st32(kCursor, sp);
    a0 = sext(sp);
    a1 = 0;
    a2 = 0x1FC0u;
    callAt(0x3124F4u); // memset
    if (g.ld32(kMap) != 0x31494D43u) // 'CMI1'
    {
        setReg(ctx, 2, 0x31494D43u);
        return finish();
    }
    if (g.ld32(0x338B98u) == 0)
        callAt(0x196780u); // InitTextures_196780
    if (g.ld32(0x338B98u) == 0)
    {
        setReg(ctx, 2, 0u);
        return finish();
    }

    // PS2RECOMP-QUIRK: mul.s / div.s / add.s / sub.s / cvt.w.s / cvt.s.w / c.lt.s with host float rules
    g.stf(kViewX, x);
    g.stf(kViewY, y);
    g.stf(kScaleY, mul_s(zoomY, 16.0f));
    g.stf(kScaleX, mul_s(zoomX, 16.0f));
    callAt(0x1D8340u); // ResetPad_1D8340
    g.st32(sp + 0x1FF0u, 0u);
    const auto state = [&](uint32_t which, uint64_t value) {
        a0 = which;
        a1 = value;
        callAt(g.ld32(kHook));
    };
    state(14u, 0u);
    state(6u, 0u);
    state(8u, 0u);
    state(12u, 1u);
    state(20u, 2u);
    state(21u, 1u);
    a2 = sext(g.ld32(kBuffer));
    t3 = 0x340000u;
    g.st32(kCursor, static_cast<uint32_t>(a2));
    g.st32(kFree, 0xFEu);
    state(2u, 1u);
    state(9u, 2u);
    state(1u, sext(g.ld32(0x338BA0u)));

    // the background: texture offsets of the view (kept within 2048) and the screen rect
    const uint64_t rect = g.ldu64(0x6B34D8u);
    const float y12 = mul_s(y, 12.0f), x12 = mul_s(x, 12.0f), y4 = mul_s(y, 4.0f), x4 = mul_s(x, 4.0f);
    const int32_t iy12 = cvtws(y12), ix12 = cvtws(x12), iy4 = cvtws(y4), ix4 = cvtws(x4);
    const auto floor2048 = [](int32_t v) { return ((v > -1 ? v : v + 0x7FF) >> 11) << 11; };
    const int32_t left = static_cast<int32_t>(static_cast<uint32_t>(rect) & 0x7FFFu);
    const int32_t top = static_cast<int32_t>(static_cast<uint32_t>(rect >> 32) & 0x7FFFu);
    const float stepY = div_s(448.0f, zoomY), stepX = div_s(512.0f, zoomX);
    const float u0 = sub_s(x12, cvtsw(floor2048(ix12))); // 0x1FC0
    const float v0 = add_s(sub_s(y12, cvtsw(floor2048(iy12))), 2048.0f); // 0x1FC4
    const float u1 = sub_s(x4, cvtsw(floor2048(ix4))); // 0x1FD8
    const float v1 = add_s(sub_s(y4, cvtsw(floor2048(iy4))), 2048.0f); // 0x1FDC
    a0 = 1;
    a1 = s32(floor2048(ix4));
    a2 = ix4 > -1 ? 1 : 0;
    a3 = s32(floor2048(ix12));
    t0 = ix12 > -1 ? 1 : 0;
    t1 = s32(ix4);
    t2 = s32(ix12);
    g.st64(sp + 0x1FF8u, sext(static_cast<uint32_t>(left + 0x2000)));
    g.stf(kViewX, sub_s(g.ldf(kViewX), div_s(cvtsw(left), g.ldf(kScaleX))));
    g.stf(kViewY, sub_s(g.ldf(kViewY), div_s(cvtsw(top), g.ldf(kScaleY))));
    g.stf(sp + 0x1FC0u, u0);
    g.stf(sp + 0x1FD8u, u1);
    g.stf(sp + 0x1FDCu, v1);
    g.stf(sp + 0x1FC4u, v0);
    g.stf(sp + 0x1FE8u, add_s(v1, mul_s(stepY, 4.0f)));
    g.stf(sp + 0x1FD0u, add_s(v0, mul_s(stepY, 12.0f)));
    g.stf(sp + 0x1FE4u, add_s(u1, mul_s(stepX, 4.0f)));
    g.stf(sp + 0x1FCCu, add_s(u0, mul_s(stepX, 12.0f)));
    ctx->f[12] = g.ldf(kScaleX);
    ctx->f[13] = mul_s(stepX, 12.0f);
    ctx->f[14] = mul_s(stepX, 4.0f);
    ctx->f[15] = g.ldf(kScaleY);
    ctx->f[16] = 12.0f;
    callAt(0x1E73E8u); // PacketBegin
    const auto add = [&](uint64_t reg, uint64_t value) {
        a0 = reg;
        a1 = value;
        callAt(kAdd); // PacketAddQword
    };
    add(0x42u, 0x44u);
    add(0x47u, 0x30002u);
    add(8u, 0u);
    add(0x14u, 0x241u);
    add(0u, 0x156u);
    add(1u, 0x80808080u);
    int32_t fade = cvtws(mul_s(div_s(sub_s(zoomX, 0.25f), 0.75f), 255.0f));
    if (!(-1 < fade))
        fade = 0;
    if (!(fade < 0x100))
        fade = 0xFF;
    const uint64_t xy0 = static_cast<uint64_t>(left) | static_cast<uint64_t>(static_cast<int64_t>(top)) << 16;
    const uint64_t xy1 = g.ldu64(sp + 0x1FF8u) | static_cast<uint64_t>(static_cast<int64_t>(top + 0x1C00)) << 16;
    uint32_t uvAt = sp + 0x1FC0u;
    const auto uv = [&](uint32_t at) {
        ctx->f[12] = g.ldf(at);
        const uint64_t u = callAt(kFixuns); // FixunsSfDi
        ctx->f[12] = g.ldf(at + 4u);
        const uint64_t v = callAt(kFixuns);
        add(3u, u | v << 16);
    };
    for (int32_t k = 0; k < 2; ++k, uvAt += 0x18u)
    {
        const int32_t alpha = (k != 0 ? 0xFF - fade : 0xFF) >> 1;
        add(1u, static_cast<uint64_t>(s32(alpha)) << 24 | 0x808080u);
        uv(uvAt);
        add(5u, xy0);
        uv(uvAt + 0xCu);
        add(5u, xy1 | g.ldu64(sp + 0x1FF8u));
    }
    add(1u, 0x80808080u);
    a0 = 0;
    callAt(0x1E7280u); // FlushPacket_1E7280
    state(9u, 1u);
    t3 = 0x340000u;
    state(1u, sext(g.ld32(0x338B98u)));

    // the tiles in view: rows first..last, columns from..to, clamped to the map
    const auto tiles = [&](int32_t shift, float size, uint32_t table, bool faded) {
        const int32_t mask = (1 << shift) - 1;
        const int32_t iy = cvtws(y), ix = cvtws(x);
        const float scale = shift == 5 ? 0.03125f : 0.0625f;
        const int32_t rows = cvtws(mul_s(div_s(448.0f, zoomY), scale));
        const int32_t cols = cvtws(mul_s(div_s(512.0f, zoomX), scale));
        int32_t first = (iy > -1 ? iy : iy + mask) >> shift;
        int32_t from = (ix > -1 ? ix : ix + mask) >> shift;
        const int32_t mapRows = static_cast<int32_t>(g.ld32(kMap + 8u)) >> shift;
        const int32_t stride = static_cast<int32_t>(g.ld32(kMap + 4u)) >> shift;
        const int32_t extra = shift == 5 ? 1 : 0; // the 32-pixel pass takes one more row and column
        int32_t last = first + rows + extra, to = from + cols + extra;
        if (shift == 5)
        {
            a0 = s32(first + rows);
            a1 = s32(stride);
            a3 = s32(stride - 1);
            t0 = first > -1 ? 1 : 0;
            t1 = s32(mapRows - 1);
            a2 = from > -1 ? 1 : 0;
        }
        else
        {
            a0 = s32(mapRows - 1);
            a1 = s32(iy > -1 ? iy : iy + mask);
            a2 = lt(last, mapRows) ? 1 : 0;
            a3 = from > -1 ? 1 : 0;
            t0 = s32(stride);
            t1 = sext(kMap);
        }
        const int32_t row0 = first > -1 ? first : 0;
        t2 = s32(shift == 5 ? row0 : first);
        t3 = s32(cols);
        if (!lt(last, mapRows))
            last = mapRows - 1;
        if (!lt(to, stride))
            to = stride - 1;
        if (!(from > -1))
            from = 0;
        first = row0;
        if (lt(last, first))
            return;
        const bool noColumns = lt(to, from);
        if (shift == 5)
            g.st32(sp + 0x2000u, noColumns ? 1u : 0u);
        for (int32_t row = first;;)
        {
            const int64_t p = static_cast<int64_t>(row) * stride;
            ctx->lo = sext(static_cast<uint32_t>(p));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
            const int32_t next = row + 1;
            uint32_t at = static_cast<uint32_t>(p) + static_cast<uint32_t>(from);
            at = (at << 2) + table;
            a0 = table;
            if (shift == 5)
                a1 = noColumns ? 1 : 0;
            if (!noColumns)
                for (int32_t col = from; !lt(to, col); ++col, at += 4u)
                {
                    const uint32_t cell = g.ld32(at);
                    a2 = sext(cell);
                    a3 = cell >> 9;
                    if (cell == 0xFFFFFFFFu)
                        continue;
                    ctx->f[12] = size;
                    if (faded)
                        t0 = sext(g.ld32(sp + 0x1FF0u));
                    a2 = cell & 0x1FFu;
                    a3 = (cell >> 9) & 0x1FFu;
                    a0 = s32(col);
                    a1 = s32(row);
                    if (!faded)
                        t0 = 0;
                    callAt(kSprite); // AddSprite_1958D0
                }
            row = next;
            if (lt(last, row))
            {
                const int64_t q = static_cast<int64_t>(row) * stride; // the delay slot's mult
                ctx->lo = sext(static_cast<uint32_t>(q));
                ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(q) >> 32));
                break;
            }
        }
    };
    tiles(5, 32.0f, 0x6D6060u, false);
    callAt(0x1957F8u); // FlushQuadBuffer_1957F8
    if (lt_s(g.ldf(kScaleX), fbits(0x40B33333u))) // 5.6
        g.st32(sp + 0x1FF0u, 1u);
    t3 = 0x340000u;
    state(1u, sext(g.ld32(0x338B9Cu)));
    tiles(4, 16.0f, 0x6CE060u, true);
    callAt(0x1957F8u);
    finish();
}
} // namespace fn_00195c18

// ===== 0x196470 CreateTexture4Bit_196470 (was 00196470_CreateTexture4Bit_196470.cpp) =====
// 0x196470 CreateTexture4Bit(pixels, width, height, alphaFromColour, palette): makes a 4-bit palettised raster
// (RasterCreate2286C0 (width, height, 4, 0x4504)) and fills its pixels (QueryDeviceWord (raster, 0, 1)) from
// pixels stored in 32 x 8 blocks of 16-byte rows. The 16-colour palette (RwRasterLockPalette) is copied from
// palette (MemCopy1D7F70, 0x40 bytes) and its alphas set to -0x80 - min(r, g, b) / 2 with alphaFromColour, else
// 0x80. Then the palette is unlocked and the texture made (RwTextureCreate). Answers the raster; leaves the
// registers and lo / hi as the game does.
#include "ps2x_decomp.h"
namespace fn_00196470 {
PS2X_DECOMP(0x196470, CreateTexture4Bit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t pixels = reg64(ctx, 4), width = reg64(ctx, 5), height = reg64(ctx, 6);
    const uint64_t alphaFromColour = reg64(ctx, 7), palette = reg64(ctx, 8);
    const Frame frame(ctx, 0x70);
    const int saves[7][2] = {{16, 0x60}, {17, 0x50}, {18, 0x40}, {21, 0x10}, {20, 0x20}, {19, 0x30}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    const auto low = [](uint64_t v) { return static_cast<uint32_t>(v); };
    reload();

    a0 = width;
    a1 = height;
    a2 = 4;
    a3 = 0x4504;
    const uint64_t raster = callAt(0x2286C0u); // RasterCreate2286C0
    a0 = raster;
    a1 = 0;
    a2 = 1;
    const uint32_t dest = low(callAt(0x2287C8u)); // QueryDeviceWord
    // blocks across / down, rounded toward 0 as sra does
    a1 = static_cast<int64_t>(height) > -1 ? 1 : 0;
    const uint32_t wAdj = static_cast<int64_t>(width) > -1 ? low(width) : low(width) + 0x1Fu;
    const uint32_t hAdj = static_cast<int64_t>(height) > -1 ? low(height) : low(height) + 7u;
    const int32_t across = static_cast<int32_t>(wAdj) >> 5, down = static_cast<int32_t>(hAdj) >> 3;
    a0 = sext(static_cast<uint32_t>(across));
    uint32_t src = low(pixels);
    if (down > 0)
    {
        a1 = sext(low(width) + (low(width) >> 31));
        const uint32_t pitch = static_cast<uint32_t>(static_cast<int32_t>(low(a1)) >> 1);
        for (int32_t by = 0; by < down; ++by)
        {
            a2 = 0;
            t3 = sext(static_cast<uint32_t>(by + 1));
            if (across <= 0)
                continue;
            t2 = sext(static_cast<uint32_t>(by) << 3);
            t1 = sext(pitch);
            for (int32_t bx = 0; bx < across; ++bx)
            {
                t0 = sext(static_cast<uint32_t>(bx + 1));
                for (uint32_t row = 0; row < 8; ++row)
                {
                    a3 = row + 1u;
                    const int64_t p = static_cast<int64_t>(static_cast<int32_t>((static_cast<uint32_t>(by) << 3) + row)) *
                                      static_cast<int32_t>(pitch);
                    ctx->lo = sext(static_cast<uint32_t>(p));
                    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
                    const uint32_t to = static_cast<uint32_t>(p) + static_cast<uint32_t>(bx) * 16u + dest;
                    for (uint32_t k = 0; k < 16; ++k)
                        g.st8(to + k, g.ld8(src + k));
                    src += 16u;
                }
                a2 = sext(static_cast<uint32_t>(bx + 1));
            }
            a2 = 0;
        }
    }
    a2 = down > 0 ? 0 : a2;

    a0 = raster;
    callAt(0x2282C0u); // RwRasterUnlock
    a0 = raster;
    a1 = 1;
    const uint64_t colours = callAt(0x2284C0u); // RwRasterLockPalette
    a0 = colours;
    a1 = palette;
    a2 = 0x40;
    callAt(0x1D7F70u); // MemCopy1D7F70
    a3 = colours;
    if (alphaFromColour != 0)
    {
        t1 = sext(0xFFFFFF80u);
        uint32_t at = low(colours);
        for (int32_t k = 15; k >= 0; --k, at += 4u)
        {
            t0 = sext(static_cast<uint32_t>(k - 1));
            uint32_t red = g.ld8(at);
            const uint32_t green = g.ld8(at + 1u), blue = g.ld8(at + 2u);
            if (green < red)
                red = green;
            const bool less = blue < red;
            a1 = red;
            a2 = green;
            a0 = less ? 1 : 0;
            const uint32_t least = less ? blue : red;
            g.st8(at + 3u, static_cast<uint8_t>(0xFFFFFF80u - (least >> 1)));
        }
        a3 = sext(at);
    }
    else
    {
        a0 = 0x80;
        for (uint32_t k = 0; k < 16; ++k)
            g.st8(low(colours) + 0x3Fu - k * 4u, 0x80u);
    }
    a0 = raster;
    callAt(0x228340u); // RwRasterUnlockPalette
    a0 = raster;
    callAt(0x22AD40u); // RwTextureCreate
    setReg64(ctx, 2, raster);

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
} // namespace fn_00196470

// ===== 0x196660 ClearFields_196660 (was 00196660_ClearFields_196660.cpp) =====
// 0x196660 ClearFields_196660(): memset (0x3124F4)(0x6CBF80, 0, 0x2C0E0), then *0x6F8060 (byte) = 0; returns what
// that returns
#include "ps2x_decomp.h"
namespace fn_00196660 {
PS2X_DECOMP(0x196660, ClearFields_196660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x3124F4u, {0x6CBF80u, 0, 0x2C0E0u});
    g.st8(0x6F8060u, 0);
    retVoid(ctx);
}
} // namespace fn_00196660

// ===== 0x196698 LoadFont_196698 (was 00196698_LoadFont_196698.cpp) =====
// 0x196698 LoadFont_196698(name): unless the name is the one already loaded (strcmp (0x31287C) with the string at
// 0x6F8060), opens the file sprintf (0x313F10)(buffer, 0x699B20, name) with func_205110 (0x205110)(buffer, &size, 0).
// A file of exactly 0x2C0E0 bytes is read to 0x6CBF80 (func_24D518 (0x24D518)(file, 0x6CBF80, 0x2C0E0)) and the name
// is kept (strcpy (0x3129C8)); the file is closed (func_24D9A8 (0x24D9A8)(file, 0)). After a load, made textures are
// remade (DestroyRasters338B98 (0x196838), InitTextures_196780 (0x196780)) when 0x338B98 has some.
#include "ps2x_decomp.h"
namespace fn_00196698 {
PS2X_DECOMP(0x196698, LoadFont_196698, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4);
    const Frame frame(ctx, 0x90);
    const uint32_t current = 0x6F8060u, buffer = frame.at(0), size = frame.at(0x40);
    setReg(ctx, 5, current);
    call(rdram, ctx, runtime, 0x31287Cu);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0u);
    setReg(ctx, 4, buffer);
    setReg(ctx, 5, 0x699B20u);
    setReg64(ctx, 6, name);
    call(rdram, ctx, runtime, 0x313F10u);
    g.st32(size, 0);
    call(rdram, ctx, runtime, 0x205110u, {buffer, size, 0});
    const uint64_t file = reg64(ctx, 2);
    if (file == 0)
        return ret(ctx, 0x20000u); // the high half of 0x2C0E0, loaded in the branch delay slot
    if (g.ld32(size) != 0x2C0E0u)
    {
        setReg64(ctx, 4, file);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x24D9A8u);
        return retVoid(ctx);
    }
    setReg64(ctx, 4, file);
    setReg(ctx, 5, 0x6CBF80u);
    setReg(ctx, 6, 0x2C0E0);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg(ctx, 4, current);
    setReg64(ctx, 5, name);
    call(rdram, ctx, runtime, 0x3129C8u);
    setReg64(ctx, 4, file);
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x24D9A8u);
    if (const uint32_t made = g.ld32(0x338B98u); made == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x196838u);
    call(rdram, ctx, runtime, 0x196780u);
    retVoid(ctx);
}
} // namespace fn_00196698

// ===== 0x196780 InitTextures_196780 (was 00196780_InitTextures_196780.cpp) =====
// 0x196780 InitTextures_196780(): when the data at 0x6CBF80 starts with 'CMI1' (0x31494D43) and it has not been done
// (the word 0x338B98 is 0): makes three textures with func_196470 (0x196470)(pixels, width, height, flag, palette):
// 0x338B98 = (0x6D8060, 512, 512, 1, 0x6CBFA0), 0x338B9C = (0x6D8060, 512, 512, 1, 0x6CBFE0) and 0x338BA0 =
// (0x6CC060, 128, 128, 0, 0x6CC020)
#include "ps2x_decomp.h"
namespace fn_00196780 {
PS2X_DECOMP(0x196780, InitTextures_196780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6CBF80u) != 0x31494D43u)
        return ret(ctx, 0x6D0000u);
    if (const uint32_t made = g.ld32(0x338B98u); made != 0)
        return ret(ctx, made);
    call(rdram, ctx, runtime, 0x196470u, {0x6D8060u, 0x200, 0x200, 1, 0x6CBFA0u});
    g.st32(0x338B98u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x196470u, {0x6D8060u, 0x200, 0x200, 1, 0x6CBFE0u});
    g.st32(0x338B9Cu, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x196470u, {0x6CC060u, 0x80, 0x80, 0, 0x6CC020u});
    g.st32(0x338BA0u, reg(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_00196780

// ===== 0x196838 DestroyRasters338B98 (was 00196838_DestroyRasters338B98.cpp) =====
// 0x196838 DestroyRasters338B98(): destroys the rasters held in the words 0x338B98, 0x338B9C and 0x338BA0
// (RwRasterDestroy (0x228388)) and clears each one
#include "ps2x_decomp.h"
namespace fn_00196838 {
PS2X_DECOMP(0x196838, DestroyRasters338B98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (const uint32_t slot : {0x338B98u, 0x338B9Cu, 0x338BA0u})
    {
        const uint32_t raster = g.ld32(slot);
        if (raster != 0)
        {
            call(rdram, ctx, runtime, 0x228388u, {raster});
            g.st32(slot, 0);
        }
    }
    retVoid(ctx);
}
} // namespace fn_00196838

// ===== 0x1968A8 ReadTable_1968A8 (was 001968a8_ReadTable_1968A8.cpp) =====
// 0x1968A8 ReadTable_1968A8(stream): reads two header words into the stack (func_24D518 (0x24D518)(stream, dst, 4)
// each), allocates the 8-byte table {count, entries} (func_2023C0 (0x2023C0)(8, 2)), reads its count, allocates the
// 32-byte entries (func_202490 (0x202490)(count << 5, 2)) and reads them; returns the table
#include "ps2x_decomp.h"
namespace fn_001968a8 {
PS2X_DECOMP(0x1968A8, ReadTable_1968A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const Frame frame(ctx, 0x40);
    for (const uint32_t header : {frame.at(0), frame.at(4)})
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, header);
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x24D518u);
    }
    call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    const uint64_t table = reg64(ctx, 2);
    setReg64(ctx, 4, stream);
    setReg64(ctx, 5, table);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x24D518u);
    const uint32_t t = static_cast<uint32_t>(table);
    call(rdram, ctx, runtime, 0x202490u, {g.ld32(t) << 5, 2});
    const uint64_t entries = reg64(ctx, 2);
    g.st32(t + 4, static_cast<uint32_t>(entries));
    setReg64(ctx, 4, stream);
    setReg64(ctx, 5, entries);
    setReg(ctx, 6, g.ld32(t) << 5);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg64(ctx, 2, table);
    retVoid(ctx);
}
} // namespace fn_001968a8

// ===== 0x196938 FreeWithBuffer_196938 (was 00196938_FreeWithBuffer_196938.cpp) =====
// 0x196938 FreeWithBuffer_196938(obj): func_202350 (0x202350)(obj->+0x4) when that is set, then func_2022E0
// (0x2022E0)(obj) (frees it); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00196938 {
PS2X_DECOMP(0x196938, FreeWithBuffer_196938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t buffer = g.ld32(static_cast<uint32_t>(obj) + 4);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
        call(rdram, ctx, runtime, 0x202350u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00196938

// ===== 0x196978 CallSetBothVectorsEx_196978 (was 00196978_CallSetBothVectorsEx_196978.cpp) =====
// 0x196978 CallSetBothVectorsEx_196978(obj): obj->+0x20 (byte) = 0, then obj->+0x22 (byte) = 0, then obj->+0x21
// (byte) = 0xFF, then SetBothVectors (0x222E18)(obj + 4, buf, a2 as it came, a3 as it came, t0 as it came), then
// obj->+0x1C = 1, then returns obj (64-bit)
#include "ps2x_decomp.h"
namespace fn_00196978 {
PS2X_DECOMP(0x196978, CallSetBothVectorsEx_196978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const Frame frame(ctx, 0x30); // its stack frame (buffers the callees fill)
    g.st8(obj + 0x20, 0);
    g.st8(obj + 0x22, 0);
    g.st8(obj + 0x21, 0xFFu);
    call(rdram, ctx, runtime, 0x222E18u, {obj + 4, frame.at(0)});
    g.st32(obj + 0x1C, 1);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00196978

// ===== 0x1969C0 Delete_1969C0 (was 001969c0_Delete_1969C0.cpp) =====
// 0x1969C0 Delete_1969C0(obj, flags): a destructor with nothing to undo: when flags bit 0 is set, frees obj
// (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_001969c0 {
PS2X_DECOMP(0x1969C0, Delete_1969C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t flags = reg64(ctx, 5);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001969c0

// ===== 0x1969E8 SetupFromKey_1969E8 (was 001969e8_SetupFromKey_1969E8.cpp) =====
// 0x1969E8 SetupFromKey_1969E8(obj, name): finds the entry for name (FindFree_1FC700 (0x1FE2A8)(name), then
// FindByKey16 (0x2018F0)(it, &kind, 0, 0)); unless the kind string differs from 0x699B28 (the compare hook at the word
// 0x7310B0 says not 0), obj->+0x1C = 1 and obj->+0 = the entry's +0x18; then BoundsOfPoints (0x222D28)(obj + 4,
// obj->+0->+4, obj->+0->+0)
#include "ps2x_decomp.h"
namespace fn_001969e8 {
PS2X_DECOMP(0x1969E8, SetupFromKey_1969E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x1FE2A8u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, frame.at(0));
    setReg(ctx, 7, 0);
    setReg(ctx, 6, 0);
    const uint32_t entry = call(rdram, ctx, runtime, 0x2018F0u);
    const uint32_t compare = g.ld32(0x7310B0u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, compare);
    if (call(rdram, ctx, runtime, compare, {0x699B28u, g.ld32(frame.at(0))}) == 0)
    {
        const uint32_t data = g.ld32(entry + 0x18);
        g.st32(obj + 0x1C, 1);
        g.st32(obj + 0, data);
    }
    const uint32_t points = g.ld32(obj + 0);
    call(rdram, ctx, runtime, 0x222D28u, {obj + 4, g.ld32(points + 4), g.ld32(points)});
    retVoid(ctx);
}
} // namespace fn_001969e8

// ===== 0x196A80 GetField0_196A80 (was 00196a80_GetField0_196A80.cpp) =====
// 0x196A80 GetField0_196A80(obj): the word at +0 of the object.
#include "ps2x_decomp.h"
namespace fn_00196a80 {
PS2X_DECOMP(0x196A80, GetField0_196A80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj));
}
} // namespace fn_00196a80

// ===== 0x196A88 AddressOfField4 (was 00196a88_AddressOfField4.cpp) =====
// 0x196A88 AddressOfField4(value): p + 4 (the address of its second word).
#include "ps2x_decomp.h"
namespace fn_00196a88 {
PS2X_DECOMP(0x196A88, AddressOfField4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0);
    ret(ctx, value + 4);
}
} // namespace fn_00196a88

// ===== 0x196A90 DoNothing_196A90 (was 00196a90_DoNothing_196A90.cpp) =====
// 0x196A90 DoNothing_196A90(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00196a90 {
PS2X_DECOMP(0x196A90, DoNothing_196A90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00196a90

// ===== 0x196A98 ReadArray_196A98 (was 00196a98_ReadArray_196A98.cpp) =====
// 0x196A98 ReadArray_196A98(stream): reads three header words into the stack (func_24D518 (0x24D518)(stream, dst,
// 4) each); for a count (the third) > 0 makes the record {count, entries} (func_2023C0 (0x2023C0)(8, 2)) and reads
// count 12-byte entries (func_202490 (0x202490)(count * 12, 2), func_24D518); returns it, or 0
#include "ps2x_decomp.h"
namespace fn_00196a98 {
PS2X_DECOMP(0x196A98, ReadArray_196A98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const Frame frame(ctx, 0x50);
    for (uint32_t i = 0; i < 3; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, frame.at(4 * i));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x24D518u);
    }
    const int32_t count = static_cast<int32_t>(g.ld32(frame.at(8)));
    setReg(ctx, 4, 8);
    if (count <= 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    const uint64_t recordWhole = reg64(ctx, 2);
    const uint32_t record = static_cast<uint32_t>(recordWhole);
    const uint32_t n = g.ld32(frame.at(8));
    g.st32(record, n);
    call(rdram, ctx, runtime, 0x202490u, {n * 12u, 2});
    const uint64_t entries = reg64(ctx, 2);
    g.st32(record + 4, static_cast<uint32_t>(entries));
    setReg64(ctx, 4, stream);
    setReg64(ctx, 5, entries);
    setReg(ctx, 6, g.ld32(record) * 12u);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg64(ctx, 2, recordWhole);
    retVoid(ctx);
}
} // namespace fn_00196a98
