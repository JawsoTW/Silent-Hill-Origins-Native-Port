// Hand-written game functions 0x2DCE48 to 0x2E0CA0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2DCE48 StartSoundGroups
//   0x2DCEF8 ShutdownRing6FE0
//   0x2DCF70 CreateSoundGroup
//   0x2DD010 DestroyGroup2DD010
//   0x2DD108 Call2DF588Then2DF538_2DD108
//   0x2DD148 IsRegisteredKey
//   0x2DD1B0 CheckAt0C
//   0x2DD1E8 FindHandlerFor
//   0x2DD280 AddUniqueToList
//   0x2DD2F0 GpWord741C_2DD2F0
//   0x2DD300 ForEachInRing6FE0
//   0x2DD358 InitSoundGroupNode
//   0x2DD418 ReleaseObject
//   0x2DD478 FormatBlockSize2DD478
//   0x2DD5A8 StreamSoundDesc
//   0x2DD8F8 TypeSize2DD8F8
//   0x2DDAC0 SameRecord2DDAC0
//   0x2DDB40 StreamBytesToUnits
//   0x2DDC80 FillInfo2DDC80
//   0x2DDD08 RecordInRange2DDD08
//   0x2DDDA0 ReleaseHandle
//   0x2DDDF8 HeaderSize
//   0x2DDE28 FindKey16In6843A8
//   0x2DDE98 SetBothFields
//   0x2DDEE8 CreateSoundType
//   0x2DDFC8 DestroySoundEmitter
//   0x2DE080 FindWithCallback2DE3F0
//   0x2DE0C0 SetSource28
//   0x2DE140 HasMatchingEntry
//   0x2DE248 InitPool5C
//   0x2DE298 Shutdown2DE298
//   0x2DE2E0 RunAllUntilFail
//   0x2DE358 MatchGroupId
//   0x2DE3A0 DestroyOwnerGroups
//   0x2DE3F0 FindNotMatching
//   0x2DE468 CreateVoice
//   0x2DE7F0 ReadVoiceChunk
//   0x2DED18 CreateVoiceFromRecord
//   0x2DF138 DestroySoundInstanceObject
//   0x2DF1F8 CallTypeHandler1C
//   0x2DF240 InitVoicePool
//   0x2DF290 Release708068
//   0x2DF2B8 ReleaseBlock
//   0x2DF320 ReadHexByte
//   0x2DF450 Key16Compare
//   0x2DF480 CompareWithHook
//   0x2DF4B8 InitPool10
//   0x2DF508 Release708090
//   0x2DF538 SetField4
//   0x2DF588 SetField0
//   0x2DF5D8 Call2DF668Then2DF608
//   0x2DF608 ReleaseField4
//   0x2DF668 ReleaseField0
//   0x2DF6C8 Clear12
//   0x2DF6E0 CopyGuid
//   0x2DF7B8 UpdateVoices
//   0x2DFB18 BuildItemTree2DFB18
//   0x2DFD58 Requeue2DFD58
//   0x2DFEF0 UpdateVoiceLevel
//   0x2E01A8 LinkIntoGpList6FD8
//   0x2E01F0 SetVoiceState
//   0x2E0330 InitLists6FD0
//   0x2E0370 Call2E1D68AndClear73F8
//   0x2E0390 AdvanceSoundClock
//   0x2E0460 StopAllSoundChannels
//   0x2E04F8 ReleaseSoundVoice
//   0x2E05F0 AddToCounter
//   0x2E0600 PoolAlloc2E0600
//   0x2E07A8 FreePoolBlock
//   0x2E08F0 InitPool24
//   0x2E0970 FreeAllInRing6FC0
//   0x2E09C0 CreatePool2E09C0
//   0x2E0B40 DestroySoundPool
//   0x2E0C00 DestroySoundGroup
//   0x2E0CA0 PushValue

// ===== 0x2DCE48 StartSoundGroups (was 002dce48_StartSoundGroups.cpp) =====
// 0x2DCE48 StartSoundGroups (): empties the group list at gp-0x6FE0 and sets gp-0x7428; makes the 0x24-byte pool 0x708018 (0x2E09C0(0x24,
// 8, 0x40, 0, t0 = pool, t1 = 0x40808)), then the root group 0x2DCF70(0x707FF0) goes to gp-0x741C and gp-0x7420 and gets
// 0x2DD108(root, 0x6AF0E0, 0x6B3C58); 1 when it all worked, else the pool is freed (0x2E0B40) and the three words cleared
#include "decomp_d.h"
namespace fn_002dce48 {
PS2X_DECOMP(0x2DCE48, StartSoundGroups, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = 0x6BB070u - 0x6FE0u, pool = 0x708018u;
    g.st32(0x6BB070u - 0x6FDCu, list);
    g.st32(list, list);
    g.st32(0x6BB070u - 0x7428u, 1);
    setReg(ctx, 8, pool);
    setReg(ctx, 9, 0x40808u);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x24u, 8u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {
        g.st32(0x6BB070u - 0x7420u, 0);
        g.st32(0x6BB070u - 0x741Cu, 0);
        g.st32(0x6BB070u - 0x7428u, 0);
        ret(ctx, 0);
        return;
    }
    const uint32_t root = jal(rdram, ctx, runtime, 0x2DCF70u, {0x707FF0u});
    g.st32(0x6BB070u - 0x741Cu, root);
    g.st32(0x6BB070u - 0x7420u, root);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, 0x6AF0E0u);
        setReg(ctx, 6, 0x6B3C58u);
        jal(rdram, ctx, runtime, 0x2DD108u);
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E0B40u, {pool});
    g.st32(0x6BB070u - 0x7420u, 0);
    g.st32(0x6BB070u - 0x741Cu, 0);
    g.st32(0x6BB070u - 0x7428u, 0);
    ret(ctx, 0);
}
} // namespace fn_002dce48

// ===== 0x2DCEF8 ShutdownRing6FE0 (was 002dcef8_ShutdownRing6FE0.cpp) =====
// 0x2DCEF8 ShutdownRing6FE0 (): with the busy flag at gp-0x7424 set, 0x2DD010(node - 0x1C) for every node of the ring at gp-0x6FE0 until
// it is empty, 0x2E0B40(0x708018), resets the ring and clears the words at gp-0x7420, -0x741C, -0x7428 and -0x7424
#include "decomp_d.h"
namespace fn_002dcef8 {
PS2X_DECOMP(0x2DCEF8, ShutdownRing6FE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FE0;
    g.st32(gp - 0x7424, 1);
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2DD010u, {node - 0x1C});
    jal(rdram, ctx, runtime, 0x2E0B40u, {0x708018u});
    g.st32(head + 4, head);
    g.st32(head, head);
    for (uint32_t off : {0x7420u, 0x741Cu, 0x7428u, 0x7424u})
        g.st32(gp - off, 0);
    retVoid(ctx);
}
} // namespace fn_002dcef8

// ===== 0x2DCF70 CreateSoundGroup (was 002dcf70_CreateSoundGroup.cpp) =====
// 0x2DCF70 CreateSoundGroup (grp): a new group from the pool 0x708018 (0x2E0600(pool, 0x30808); 0 gives 0) gets kind 1 at +0x1B, or a
// given one kind 4; then 0x2DF6C8(grp), it goes on the front of the group list at gp-0x6FE0 (+0x1C next, +0x20 prev), its
// child ring at +0xC is made empty and +0x14 cleared; returns grp
#include "decomp_d.h"
namespace fn_002dcf70 {
PS2X_DECOMP(0x2DCF70, CreateSoundGroup, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t grp64 = reg64(ctx, 4);
    uint8_t kind = 4;
    if (grp64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2E0600u, {0x708018u, 0x30808u});
        grp64 = reg64(ctx, 2);
        if (grp64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        kind = 1;
    }
    const uint32_t grp = static_cast<uint32_t>(grp64), list = 0x6BB070u - 0x6FE0u;
    g.st8(grp + 0x1B, kind);
    setReg64(ctx, 4, grp64);
    jal(rdram, ctx, runtime, 0x2DF6C8u);
    g.st32(grp + 0x20, 0);
    g.st32(grp + 0x1C, 0);
    const uint32_t first = g.ld32(list);
    g.st32(grp + 0x20, list);
    g.st32(grp + 0x1C, first);
    g.st32(g.ld32(list) + 4, grp + 0x1C);
    g.st32(list, grp + 0x1C);
    g.st32(grp + 0x10, grp + 0xC);
    g.st32(grp + 0xC, grp + 0xC);
    g.st32(grp + 0x14, 0);
    setReg64(ctx, 2, grp64);
    retVoid(ctx);
}
} // namespace fn_002dcf70

// ===== 0x2DD010 DestroyGroup2DD010 (was 002dd010_DestroyGroup2DD010.cpp) =====
// 0x2DD010 DestroyGroup2DD010 (group): unlinks group from its list (+0x1C next, +0x20 prev), then for every member of its own ring (head at
// +0xC, +0x10 first, members +4 next, +8 the item) looks the item up in the global ring at gp-0x6FE0 (0x2DD1B0(entry -
// 0x1C, item) answers non-zero for the owner); an item nobody owns is freed with 0x2DF138 (twice when the global ring is
// empty, as the game does). Then 0x2E0DC0(group + 0xC), moves the current-group pointer gp-0x741C to gp-0x7420 when it
// was this group, and ends with 0x2DD418(group)
#include "decomp_d.h"
namespace fn_002dd010 {
PS2X_DECOMP(0x2DD010, DestroyGroup2DD010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0), ring = group + 0xC;
    const uint32_t gp = reg(ctx, 28), all = gp - 0x6FE0;
    g.st32(g.ld32(group + 0x20), g.ld32(group + 0x1C));
    g.st32(g.ld32(group + 0x1C) + 4, g.ld32(group + 0x20));
    for (uint32_t m = g.ld32(group + 0x10); m != ring; m = g.ld32(m + 4))
    {
        const uint32_t item = g.ld32(m + 8);
        uint32_t e = g.ld32(all);
        if (e == all)
            jal(rdram, ctx, runtime, 0x2DF138u, {item});
        bool owned = false;
        for (; e != all; e = g.ld32(e))
            if (jal(rdram, ctx, runtime, 0x2DD1B0u, {e - 0x1C, item}) != 0)
            {
                owned = true;
                break;
            }
        if (!owned)
            jal(rdram, ctx, runtime, 0x2DF138u, {item});
    }
    jal(rdram, ctx, runtime, 0x2E0DC0u, {ring});
    if (group == g.ld32(gp - 0x741C))
        g.st32(gp - 0x741C, g.ld32(gp - 0x7420));
    jal(rdram, ctx, runtime, 0x2DD418u, {group});
    retVoid(ctx);
}
} // namespace fn_002dd010

// ===== 0x2DD108 Call2DF588Then2DF538_2DD108 (was 002dd108_Call2DF588Then2DF538_2DD108.cpp) =====
// 0x2DD108 Call2DF588Then2DF538_2DD108 (a, b, c): 0x2DF588(a, b, c), then 0x2DF538(a, c); returns a
#include "decomp_d.h"
namespace fn_002dd108 {
PS2X_DECOMP(0x2DD108, Call2DF588Then2DF538_2DD108, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), c = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2DF588u);
    jal(rdram, ctx, runtime, 0x2DF538u, {a, c});
    ret(ctx, a);
}
} // namespace fn_002dd108

// ===== 0x2DD148 IsRegisteredKey (was 002dd148_IsRegisteredKey.cpp) =====
// 0x2DD148 IsRegisteredKey (key): looks for key in a list of lists: the outer ring starts at gp-0x6FE0 (that address is also its end),
// each outer link at node + 0x10 heads an inner list (first at node + 4, end = node itself, next at +4) whose
// entries point (+8) at objects with the key at +0xC. Returns key when found, else 0
#include "decomp_d.h"
namespace fn_002dd148 {
PS2X_DECOMP(0x2DD148, IsRegisteredKey, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t outerEnd = reg(ctx, 28) - 0x6FE0u;
    const uint64_t key = reg64(ctx, 4);
    for (uint32_t link = g.ld32(outerEnd); link != outerEnd; link = g.ld32(link))
    {
        const uint32_t innerEnd = link - 0x10;
        for (uint32_t entry = g.ld32(link - 0xC); entry != innerEnd; entry = g.ld32(entry + 4))
        {
            if (sext(g.ld32(g.ld32(entry + 8) + 0xC)) == key)
            {
                setReg64(ctx, 2, key);
                retVoid(ctx);
                return;
            }
        }
    }
    ret(ctx, 0);
}
} // namespace fn_002dd148

// ===== 0x2DD1B0 CheckAt0C (was 002dd1b0_CheckAt0C.cpp) =====
// 0x2DD1B0 CheckAt0C (obj): obj, or 0 when 0x2E0D88(obj + 0xC) returns -1 (all 64 bits set)
#include "decomp_d.h"
namespace fn_002dd1b0 {
PS2X_DECOMP(0x2DD1B0, CheckAt0C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2E0D88u, {obj + 0xC});
    ret(ctx, ~reg64(ctx, 2) == 0 ? 0u : obj);
}
} // namespace fn_002dd1b0

// ===== 0x2DD1E8 FindHandlerFor (was 002dd1e8_FindHandlerFor.cpp) =====
// 0x2DD1E8 FindHandlerFor (obj, key): walks the ring at obj + 0xC (next at +4); for each node's item (+8) whose +4 is set, returns the item
// when 0x2DF480(item->+4, key) returns 0; 0 when none
#include "decomp_d.h"
namespace fn_002dd1e8 {
PS2X_DECOMP(0x2DD1E8, FindHandlerFor, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0) + 0xC, key = arg(ctx, 1);
    for (uint32_t node = g.ld32(head + 4); node != head; node = g.ld32(node + 4))
    {
        const uint32_t item = g.ld32(node + 8);
        const uint32_t handler = g.ld32(item + 4);
        if (handler == 0)
            continue;
        jal(rdram, ctx, runtime, 0x2DF480u, {handler, key});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, item);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_002dd1e8

// ===== 0x2DD280 AddUniqueToList (was 002dd280_AddUniqueToList.cpp) =====
// 0x2DD280 AddUniqueToList (obj, x): when 0x2E0D88(obj + 0xC) (find) does not return -1, returns obj; else 0x2E0CA0(obj + 0xC, x) (add)
// and returns obj, or 0 when that fails
#include "decomp_d.h"
namespace fn_002dd280 {
PS2X_DECOMP(0x2DD280, AddUniqueToList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2E0D88u, {obj + 0xC});
    if (~reg64(ctx, 2) != 0 && obj64 != 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E0CA0u, {obj + 0xC, x});
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : obj64);
    retVoid(ctx);
}
} // namespace fn_002dd280

// ===== 0x2DD2F0 GpWord741C_2DD2F0 (was 002dd2f0_GpWord741C_2DD2F0.cpp) =====
// 0x2DD2F0 GpWord741C_2DD2F0 (): returns the word at gp-0x741C
#include "decomp_d.h"
namespace fn_002dd2f0 {
PS2X_DECOMP(0x2DD2F0, GpWord741C_2DD2F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(reg(ctx, 28) - 0x741Cu));
}
} // namespace fn_002dd2f0

// ===== 0x2DD300 ForEachInRing6FE0 (was 002dd300_ForEachInRing6FE0.cpp) =====
// 0x2DD300 ForEachInRing6FE0 (x): 0x2E0D08(node - 0x10, x) for every node of the ring at gp-0x6FE0 (the next link read after each
// call)
#include "decomp_d.h"
namespace fn_002dd300 {
PS2X_DECOMP(0x2DD300, ForEachInRing6FE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    const uint32_t head = reg(ctx, 28) - 0x6FE0;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(node))
        jal(rdram, ctx, runtime, 0x2E0D08u, {node - 0x10, x});
    retVoid(ctx);
}
} // namespace fn_002dd300

// ===== 0x2DD358 InitSoundGroupNode (was 002dd358_InitSoundGroupNode.cpp) =====
// 0x2DD358 InitSoundGroupNode (grp, x): empties the child ring at +0xC and clears +0x14; with a sound (+0) it sets up the voice block at
// +0x24 (0x2DF6E0(v, v, x), 0x2DF588(grp, v)); with a bank (+4) the block at +0x34 (0x2DF538(grp, b) and the hook at
// 0x7310BC(b)), or the +0x24 one when there is no sound; then puts grp on the front of the group list at gp-0x6FE0 (+0x1C next, +0x20 prev); returns grp
#include "decomp_d.h"
namespace fn_002dd358 {
PS2X_DECOMP(0x2DD358, InitSoundGroupNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t grp64 = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t grp = static_cast<uint32_t>(grp64), list = 0x6BB070u - 0x6FE0u;
    g.st32(grp + 0x10, grp + 0xC);
    g.st32(grp + 0xC, grp + 0xC);
    g.st32(grp + 0x14, 0);
    if (g.ld32(grp) != 0)
    {
        setReg64(ctx, 6, x);
        jal(rdram, ctx, runtime, 0x2DF6E0u, {grp + 0x24, grp + 0x24});
        setReg64(ctx, 4, grp64);
        setReg(ctx, 5, grp + 0x24);
        jal(rdram, ctx, runtime, 0x2DF588u);
        if (g.ld32(grp + 4) != 0)
        {
            setReg64(ctx, 4, grp64);
            setReg(ctx, 5, grp + 0x34);
            jal(rdram, ctx, runtime, 0x2DF538u);
            jal(rdram, ctx, runtime, g.ld32(0x7310BCu), {grp + 0x34});
        }
    }
    else if (g.ld32(grp + 4) != 0)
    {
        // without a sound the game hands the bank the +0x24 block (its pointer is only moved to +0x34 on the other path)
        setReg64(ctx, 4, grp64);
        setReg(ctx, 5, grp + 0x24);
        jal(rdram, ctx, runtime, 0x2DF538u);
        jal(rdram, ctx, runtime, g.ld32(0x7310BCu), {grp + 0x24});
    }
    g.st32(grp + 0x20, 0);
    g.st32(grp + 0x1C, 0);
    const uint32_t first = g.ld32(list);
    g.st32(grp + 0x20, list);
    g.st32(grp + 0x1C, first);
    g.st32(g.ld32(list) + 4, grp + 0x1C);
    g.st32(list, grp + 0x1C);
    setReg64(ctx, 2, grp64);
    retVoid(ctx);
}
} // namespace fn_002dd358

// ===== 0x2DD418 ReleaseObject (was 002dd418_ReleaseObject.cpp) =====
// 0x2DD418 ReleaseObject (obj): 0x2DF5D8(obj); then by the flags byte obj->+0x1B: bit 0 = give it back to the pool 0x708018
// (0x2E07A8), else unless bit 2 is set 0x2DC200(obj); v0 = the callee's, or 4
#include "decomp_d.h"
namespace fn_002dd418 {
PS2X_DECOMP(0x2DD418, ReleaseObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    const uint32_t flags = g.ld8(obj + 0x1B);
    if (flags & 1u)
    {
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708018u, obj});
        retVoid(ctx);
        return;
    }
    if (flags & 4u)
    {
        ret(ctx, 4);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DC200u, {obj});
    retVoid(ctx);
}
} // namespace fn_002dd418

// ===== 0x2DD478 FormatBlockSize2DD478 (was 002dd478_FormatBlockSize2DD478.cpp) =====
// 0x2DD478 FormatBlockSize2DD478 (obj): compares the 16-byte id at obj->+4 with the ids at 0x6AF100, 0x6AF0F0, 0x6AF110, 0x6AF120,
// 0x6AF130 / 0x6AF190 and 0x6AF150 (0x2DF450, 0 = same). Returns the byte at obj+0xC >> 3, 0x10, 4, 8, (0x24 if the
// byte at obj+0xD is 1, else 4), or for the last id (rate * 0x90) / (obj->+0 or 48000), rate = *(obj->+0x10) or
// 128000 when that is null. 0 for any other id
#include "decomp_d.h"
namespace fn_002dd478 {
PS2X_DECOMP(0x2DD478, FormatBlockSize2DD478, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto same = [&](uint32_t id) {
        jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(obj + 4), id});
        return reg64(ctx, 2) == 0;
    };
    if (same(0x6AF100u))
    {
        ret(ctx, g.ld8(obj + 0xC) >> 3);
        return;
    }
    if (same(0x6AF0F0u))
    {
        ret(ctx, 0x10);
        return;
    }
    if (same(0x6AF110u))
    {
        ret(ctx, 4);
        return;
    }
    if (same(0x6AF120u))
    {
        ret(ctx, 8);
        return;
    }
    if (same(0x6AF130u) || same(0x6AF190u))
    {
        ret(ctx, g.ld8(obj + 0xD) == 1 ? 0x24u : 4u);
        return;
    }
    if (!same(0x6AF150u))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t p = g.ld32(obj + 0x10);
    const uint32_t rate = p != 0 ? g.ld32(p) : 0x1F400u;
    uint32_t d = g.ld32(obj);
    if (d == 0)
        d = 0xBB80u;
    ret(ctx, (rate * 0x90u) / d);
}
} // namespace fn_002dd478

// ===== 0x2DD5A8 StreamSoundDesc (was 002dd5a8_StreamSoundDesc.cpp) =====
// 0x2DD5A8 StreamSoundDesc(desc, buffer, writing, swap): writes a 0x1C-byte sound description to a file buffer, or
// reads one back. The fields: +0, a pointer +4 (written as 1 / 0, followed by its 16-byte id), +8, two bytes
// +0xC / +0xD, +0x10 a data pointer and +0x14 its size (the data follows), two bytes +0x18 / +0x19, each group of
// bytes padded to 4. With swap the fields go one by one through WriteSwapped 0x2E1070 (big-endian, 0x3124F4 memset
// zeroes the padding), else the 0x1C bytes are copied as they are (unaligned). The id is copied by CopyGuid 0x2DF6E0;
// reading looks it up again (0x2DDE28) and fails (returns 0) when it is unknown. Written data sets bit 1 of +0x18; a
// read one is left in the buffer (+0x10 = where it is). Returns desc.
// 0x60-byte frame: the write cursor +0, the pointer flag +4, the read cursor +8, ra +0x10, s3..s0 +0x20..+0x50.
#include "ps2x_decomp.h"
namespace fn_002dd5a8 {
PS2X_DECOMP(0x2DD5A8, StreamSoundDesc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t desc64 = reg64(ctx, 4), buffer64 = reg64(ctx, 5), swap = reg64(ctx, 7);
    const uint32_t desc = static_cast<uint32_t>(desc64), writing = reg(ctx, 6);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    const int slotOf[4] = {0x50, 0x40, 0x30, 0x20};
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], s[2 * i]);
        g.st64(sp + slotOf[i] + 8u, s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x10u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto swapped = [&](uint32_t cursor, uint32_t src, uint32_t size) {
        setReg(ctx, 4, cursor);
        setReg(ctx, 5, src);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x2E1070u);
    };
    const auto pad2 = [&](uint32_t cursor) { // memset(*cursor, 0, 2), *cursor += 2
        setReg(ctx, 4, g.ld32(cursor));
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 2);
        call(rdram, ctx, runtime, 0x3124F4u);
        g.st32(cursor, g.ld32(cursor) + 2u);
    };
    // the unaligned 0x1C-byte copy; the last word stays in a register (a3 writing, a1 reading)
    const auto copyRaw = [&](uint32_t to, uint32_t from, int lastReg) {
        uint8_t bytes[0x1C]; // all loaded before any store, as the game's ldl / ldr pairs
        for (uint32_t k = 0; k < 0x1Cu; ++k)
            bytes[k] = static_cast<uint8_t>(g.ld8(from + k));
        for (uint32_t k = 0; k < 0x1Cu; ++k)
            g.st8(to + k, bytes[k]);
        setReg(ctx, lastReg, bytes[0x18] | bytes[0x19] << 8 | bytes[0x1A] << 16 | static_cast<uint32_t>(bytes[0x1B]) << 24);
    };
    if (writing != 0)
    {
        const uint32_t cursor = sp;
        if (swap != 0)
        {
            g.st32(sp, static_cast<uint32_t>(buffer64));
            g.st32(sp + 4u, g.ld32(desc + 4u) != 0 ? 1u : 0u);
            swapped(cursor, desc, 4);
            swapped(cursor, sp + 4u, 4);
            swapped(cursor, desc + 8u, 4);
            swapped(cursor, desc + 0xCu, 1);
            swapped(cursor, desc + 0xDu, 1);
            pad2(cursor);
            swapped(cursor, desc + 0x10u, 4);
            swapped(cursor, desc + 0x14u, 4);
            swapped(cursor, desc + 0x18u, 1);
            swapped(cursor, desc + 0x19u, 1);
            pad2(cursor);
        }
        else
        {
            g.st32(sp, static_cast<uint32_t>(buffer64));
            copyRaw(static_cast<uint32_t>(buffer64), desc, 7);
            g.st32(sp, static_cast<uint32_t>(buffer64) + 0x1Cu);
        }
        if (const uint32_t id = g.ld32(desc + 4u); id != 0)
        {
            setReg(ctx, 4, id);
            setReg(ctx, 5, g.ld32(sp));
            setReg64(ctx, 6, swap);
            call(rdram, ctx, runtime, 0x2DF6E0u);
            g.st32(sp, g.ld32(sp) + 0x10u);
        }
        if (const uint32_t data = g.ld32(desc + 0x10u); data != 0)
        {
            setReg(ctx, 4, g.ld32(sp));
            setReg(ctx, 5, data);
            setReg(ctx, 6, g.ld32(desc + 0x14u));
            call(rdram, ctx, runtime, 0x1D7F70u); // memcpy
            g.st8(desc + 0x18u, static_cast<uint8_t>(g.ld8(desc + 0x18u) | 2u));
            g.st32(sp, g.ld32(sp) + g.ld32(desc + 0x14u));
        }
        return finish(desc64);
    }
    uint32_t at = static_cast<uint32_t>(buffer64); // s1
    if (swap != 0)
    {
        const uint32_t cursor = sp + 8u;
        g.st32(cursor, desc);
        const uint32_t sizes[9] = {4, 4, 4, 1, 1, 4, 4, 1, 1};
        for (uint32_t k = 0; k < 9; ++k)
        {
            swapped(cursor, at, sizes[k]);
            at += sizes[k];
            if (k == 4 || k == 8)
            {
                at += 2u;
                pad2(cursor);
            }
        }
    }
    else
    {
        copyRaw(desc, at, 5);
        at += 0x1Cu;
    }
    if (g.ld32(desc + 4u) != 0)
    {
        setReg(ctx, 4, at);
        setReg(ctx, 5, at);
        setReg64(ctx, 6, swap);
        call(rdram, ctx, runtime, 0x2DF6E0u);
        setReg(ctx, 4, at);
        call(rdram, ctx, runtime, 0x2DDE28u);
        g.st32(desc + 4u, reg(ctx, 2));
        if (reg64(ctx, 2) == 0)
            return finish(0);
        at += 0x10u;
    }
    if (g.ld32(desc + 0x10u) != 0)
        g.st32(desc + 0x10u, at);
    finish(desc64);
}
} // namespace fn_002dd5a8

// ===== 0x2DD8F8 TypeSize2DD8F8 (was 002dd8f8_TypeSize2DD8F8.cpp) =====
// 0x2DD8F8 TypeSize2DD8F8 (type): the byte size of a type, picked by its 16-byte id at type +4 (0x2DF450 answers 0 for the same id): 0x6AF100
// 1, 0x6AF0F0 0x1C, 0x6AF110 1, 0x6AF180 0x600, 0x6AF120 0xE, 0x6AF150 / 0x6AF160 0x480, 0x6AF170 0, anything else 0x180.
// The two array ids 0x6AF130 / 0x6AF190 give 0x40 when the element count byte +0xD is 1; else the size of a one-element
// copy (this function again) divided by (0x2DD478(copy) / 0x2DD478(type))
#include "decomp_d.h"
namespace fn_002dd8f8 {
PS2X_DECOMP(0x2DD8F8, TypeSize2DD8F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t type = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    auto is = [&](uint32_t id) {
        jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(type + 4), id});
        return reg64(ctx, 2) == 0;
    };
    static const uint32_t simple[][2] = {{0x6AF100u, 1}, {0x6AF0F0u, 0x1C}, {0x6AF110u, 1}, {0x6AF180u, 0x600}, {0x6AF120u, 0xE}};
    for (const auto &s : simple)
        if (is(s[0]))
        {
            ret(ctx, s[1]);
            return;
        }
    if (is(0x6AF130u) || is(0x6AF190u))
    {
        if (g.ld8(type + 0xD) == 1)
        {
            ret(ctx, 0x40);
            return;
        }
        const uint32_t one = frame.at(0);
        for (uint32_t k = 0; k < 0x18; ++k)
            g.st8(one + k, g.ld8(type + k));
        g.st32(one + 0x18, g.ld32(type + 0x18));
        g.st8(one + 0xD, 1);
        const uint32_t size = jal(rdram, ctx, runtime, 0x2DD8F8u, {one});
        const uint32_t a = jal(rdram, ctx, runtime, 0x2DD478u, {one});
        const uint32_t b = jal(rdram, ctx, runtime, 0x2DD478u, {type});
        const uint32_t ratio = a / b; // b == 0 traps (break 7) in the game
        ret(ctx, ratio != 0 ? size / ratio : 0xFFFFFFFFu); // divu by 0 leaves lo = -1
        return;
    }
    if (is(0x6AF150u) || is(0x6AF160u))
    {
        ret(ctx, 0x480);
        return;
    }
    ret(ctx, is(0x6AF170u) ? 0 : 0x180);
}
} // namespace fn_002dd8f8

// ===== 0x2DDAC0 SameRecord2DDAC0 (was 002ddac0_SameRecord2DDAC0.cpp) =====
// 0x2DDAC0 SameRecord2DDAC0 (a, b): 1 when the two records match: same 16-byte key at +4 (0x2DF450), same +0, same 16-bit +0xC
// and the same byte +0x18 apart from bit 2; else 0
#include "decomp_d.h"
namespace fn_002ddac0 {
PS2X_DECOMP(0x2DDAC0, SameRecord2DDAC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(a + 4), g.ld32(b + 4)}) != 0 || g.ld32(a) != g.ld32(b) ||
        g.ld16(a + 0xC) != g.ld16(b + 0xC))
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, (g.ld8(a + 0x18) & 0xFDu) == (g.ld8(b + 0x18) & 0xFDu) ? 1u : 0u);
}
} // namespace fn_002ddac0

// ===== 0x2DDB40 StreamBytesToUnits (was 002ddb40_StreamBytesToUnits.cpp) =====
// 0x2DDB40 StreamBytesToUnits (s, bytes): turns a byte count of stream s into its units: with the formats at 0x6AF130 or 0x6AF190 (by
// 0x2DF450 on s->+4) and 2 channels (+0xD) the ratio bytes / 0x2DD478(s) is scaled by gp-0x7D64 in floats, otherwise
// 0x2DD8F8(s) * (bytes / 0x2DD478(s)); divided by the channel count unless flag 4 of +0x18
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ddb40 {
PS2X_DECOMP(0x2DDB40, StreamBytesToUnits, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64), bytes = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2DD8F8u);
    const uint32_t per = static_cast<uint32_t>(reg64(ctx, 2));
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DD478u);
    const uint32_t block = static_cast<uint32_t>(reg64(ctx, 2));
    setReg(ctx, 4, g.ld32(s + 4));
    setReg(ctx, 5, 0x6AF130u);
    jal(rdram, ctx, runtime, 0x2DF450u);
    bool known = reg64(ctx, 2) == 0;
    if (!known)
    {
        setReg(ctx, 4, g.ld32(s + 4));
        setReg(ctx, 5, 0x6AF190u);
        jal(rdram, ctx, runtime, 0x2DF450u);
        known = reg64(ctx, 2) == 0;
    }
    // a zero divisor would hit the game's break 7 (divide by zero) trap; the divide itself gives 0xFFFFFFFF
    uint32_t units;
    if (known && g.ld8(s + 0xD) == 2)
    {
        // (the game converts the low 32 bits as unsigned values)
        auto utof = [](uint32_t v) {
            if (static_cast<int32_t>(v) >= 0)
                return cvtsw(static_cast<int32_t>(v));
            const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
            return add_s(h, h);
        };
        const float ratio = div_s(utof(bytes), utof(block));
        ctx->f[0] = mul_s(g.ldf(0x6BB070u - 0x7D64u), ratio);
        units = static_cast<uint32_t>(cvtws(ctx->f[0]));
    }
    else
        units = per * (block != 0 ? bytes / block : 0xFFFFFFFFu);
    if ((g.ld8(s + 0x18) & 4) == 0)
    {
        const uint32_t channels = g.ld8(s + 0xD);
        units = channels != 0 ? units / channels : 0xFFFFFFFFu;
    }
    ret(ctx, units);
}
} // namespace fn_002ddb40

// ===== 0x2DDC80 FillInfo2DDC80 (was 002ddc80_FillInfo2DDC80.cpp) =====
// 0x2DDC80 FillInfo2DDC80 (src, dst, clear): clear zeroes dst's fields first; then dst+0xC = src's byte +4, dst->+4 = src->+0,
// dst+0xD = src's byte +5, dst's byte +0x18 = (src's byte +0x10 bit 1 ? 1 : 0) | (its bit 4 ? 4 : 0). v0 = that
// byte when bit 4 is set, else 0
#include "decomp_d.h"
namespace fn_002ddc80 {
PS2X_DECOMP(0x2DDC80, FillInfo2DDC80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    if (reg64(ctx, 6) != 0)
    {
        g.st32(dst, 0);
        g.st32(dst + 4, 0);
        g.st32(dst + 8, 0);
        g.st8(dst + 0xC, 0);
        g.st8(dst + 0xD, 0);
        g.st8(dst + 0x18, 0);
        g.st8(dst + 0x19, 0);
        g.st32(dst + 0x10, 0);
        g.st32(dst + 0x14, 0);
    }
    g.st8(dst + 0xC, g.ld8(src + 4));
    g.st32(dst + 4, g.ld32(src));
    const uint8_t b5 = g.ld8(src + 5);
    g.st8(dst + 0x18, 0);
    g.st8(dst + 0xD, b5);
    if ((g.ld8(src + 0x10) & 1u) != 0)
        g.st8(dst + 0x18, 1);
    if ((g.ld8(src + 0x10) & 4u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint8_t v = static_cast<uint8_t>(g.ld8(dst + 0x18) | 4u);
    g.st8(dst + 0x18, v);
    ret(ctx, v);
}
} // namespace fn_002ddc80

// ===== 0x2DDD08 RecordInRange2DDD08 (was 002ddd08_RecordInRange2DDD08.cpp) =====
// 0x2DDD08 RecordInRange2DDD08 (range, rec): 1 when rec fits range: rec->+0xC (16-bit) == range->+4, range->+8 <= rec->+0 <=
// range->+0xC (unsigned), same 16-byte key (0x2DF450(rec->+4, range->+0)) and the same bit 0 in rec->+0x18 and
// range->+0x10; else 0
#include "decomp_d.h"
namespace fn_002ddd08 {
PS2X_DECOMP(0x2DDD08, RecordInRange2DDD08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t range = arg(ctx, 0), rec = arg(ctx, 1);
    if (g.ld16(rec + 0xC) != g.ld16(range + 4))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t v = g.ld32(rec);
    if (v < g.ld32(range + 8) || g.ld32(range + 0xC) < v ||
        jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(rec + 4), g.ld32(range)}) != 0)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, ((g.ld8(rec + 0x18) & 1u) ^ (g.ld8(range + 0x10) & 1u)) ^ 1u);
}
} // namespace fn_002ddd08

// ===== 0x2DDDA0 ReleaseHandle (was 002ddda0_ReleaseHandle.cpp) =====
// 0x2DDDA0 ReleaseHandle (obj): unless bit 1 of the byte obj->+0x18 is set, 0x2DC200(obj->+0x10) when it is not 0; then clears
// obj->+0x14 and obj->+0x10 (v0 = the callee's, else the bit test)
#include "decomp_d.h"
namespace fn_002ddda0 {
PS2X_DECOMP(0x2DDDA0, ReleaseHandle, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld8(obj + 0x18) & 2u;
    bool called = false;
    if (flag == 0)
    {
        const uint32_t handle = g.ld32(obj + 0x10);
        if (handle != 0)
        {
            jal(rdram, ctx, runtime, 0x2DC200u, {handle});
            called = true;
        }
    }
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, 0);
    if (called)
        retVoid(ctx);
    else
        ret(ctx, flag);
}
} // namespace fn_002ddda0

// ===== 0x2DDDF8 HeaderSize (was 002dddf8_HeaderSize.cpp) =====
// 0x2DDDF8 HeaderSize(h): 0x2C when h+4 is set, else 0x1C; plus h+0x14 when h+0x10 is set.
#include "ps2x_decomp.h"
namespace fn_002dddf8 {
PS2X_DECOMP(0x2DDDF8, HeaderSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t h = arg(ctx, 0);
    const uint32_t big = g.ld32(h + 4);
    const uint32_t extra = g.ld32(h + 0x10);
    uint32_t size = big != 0 ? 0x2C : 0x1C;
    if (extra != 0)
        size += g.ld32(h + 0x14);
    ret(ctx, size);
}
} // namespace fn_002dddf8

// ===== 0x2DDE28 FindKey16In6843A8 (was 002dde28_FindKey16In6843A8.cpp) =====
// 0x2DDE28 FindKey16In6843A8 (key): the first of the 9 entries at 0x6843A8 whose 16-byte key equals key (0x2DF450), else 0
#include "decomp_d.h"
namespace fn_002dde28 {
PS2X_DECOMP(0x2DDE28, FindKey16In6843A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0);
    for (uint32_t i = 0; i < 9; ++i)
    {
        const uint32_t at = 0x6843A8u + i * 4;
        if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(at), key}) == 0)
        {
            ret(ctx, g.ld32(at));
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_002dde28

// ===== 0x2DDE98 SetBothFields (was 002dde98_SetBothFields.cpp) =====
// 0x2DDE98 SetBothFields (obj, a, value): 0 when 0x2DF588(obj, a) fails, else 0x2DF538(obj, value) and returns obj, or 0 when
// that fails
#include "decomp_d.h"
namespace fn_002dde98 {
PS2X_DECOMP(0x2DDE98, SetBothFields, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2DF588u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DF538u, {obj, value});
    ret(ctx, reg64(ctx, 2) == 0 ? 0u : obj);
}
} // namespace fn_002dde98

// ===== 0x2DDEE8 CreateSoundType (was 002ddee8_CreateSoundType.cpp) =====
// 0x2DDEE8 CreateSoundType (owner, t): a new type from the pool 0x708040 (0x2E0600(pool, 0x30805); 0 gives 0) gets +0x48 = 2, a given one 0;
// 0x2DF6C8(t), its fields cleared (+0x38 = 0x40), 0x2DE0C0(t, 0, 0); then it goes on the front of the type list (+0x20) of
// owner (default gp-0x6F98) through +0x40 next / +0x44 prev, with +0x30 = owner; returns t
#include "decomp_d.h"
namespace fn_002ddee8 {
PS2X_DECOMP(0x2DDEE8, CreateSoundType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t t64 = reg64(ctx, 5);
    const uint64_t owner64 = reg64(ctx, 4);
    uint32_t kind = 0;
    if (t64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2E0600u, {0x708040u, 0x30805u});
        t64 = reg64(ctx, 2);
        if (t64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        kind = 2;
    }
    const uint32_t t = static_cast<uint32_t>(t64);
    g.st32(t + 0x48, kind);
    setReg64(ctx, 4, t64);
    jal(rdram, ctx, runtime, 0x2DF6C8u);
    g.st32(t + 0xC, 0);
    g.st32(t + 0x10, 0);
    g.st32(t + 0x14, 0);
    g.st32(t + 0x1C, 0);
    g.st32(t + 0x18, 0);
    g.st32(t + 0x20, 0);
    g.st32(t + 0x34, 0);
    g.st32(t + 0x38, 0x40);
    g.st32(t + 0x3C, 0);
    setReg64(ctx, 4, t64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x2DE0C0u);
    const uint32_t fallback = g.ld32(0x6BB070u - 0x6F98u);
    g.st32(t + 0x44, 0);
    const uint32_t owner = owner64 != 0 ? static_cast<uint32_t>(owner64) : fallback;
    g.st32(t + 0x40, 0);
    g.st32(t + 0x30, owner);
    const uint32_t first = g.ld32(owner + 0x20);
    g.st32(t + 0x44, owner + 0x20);
    g.st32(t + 0x40, first);
    g.st32(g.ld32(owner + 0x20) + 4, t + 0x40);
    g.st32(owner + 0x20, t + 0x40);
    setReg64(ctx, 2, t64);
    retVoid(ctx);
}
} // namespace fn_002ddee8

// ===== 0x2DDFC8 DestroySoundEmitter (was 002ddfc8_DestroySoundEmitter.cpp) =====
// 0x2DDFC8 DestroySoundEmitter (e): unless 0x2DD148(e, 1) says it is still busy (then 0): its +0x20 hook, 0x2E0B40 on its pool +0x3C,
// 0x2DC200(e->+0x28) when flag bit 0 (+0x48), unlinks it (+0x40 next, +0x44 prev), 0x2DF5D8(e), and flag bit 1 puts it back on
// 0x708040 (0x2E07A8); returns 1
#include "decomp_d.h"
namespace fn_002ddfc8 {
PS2X_DECOMP(0x2DDFC8, DestroySoundEmitter, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t e64 = reg64(ctx, 4);
    const uint32_t e = static_cast<uint32_t>(e64);
    setReg(ctx, 5, 1);
    jal(rdram, ctx, runtime, 0x2DD148u);
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t hook = g.ld32(e + 0x20);
    if (hook != 0)
    {
        setReg64(ctx, 4, e64);
        jal(rdram, ctx, runtime, hook);
    }
    const uint32_t pool = g.ld32(e + 0x3C);
    if (pool != 0)
        jal(rdram, ctx, runtime, 0x2E0B40u, {pool});
    if ((g.ld32(e + 0x48) & 1) != 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(e + 0x28)});
    const uint32_t prev = g.ld32(e + 0x44);
    g.st32(prev, g.ld32(e + 0x40));
    g.st32(g.ld32(e + 0x40) + 4, g.ld32(e + 0x44));
    setReg64(ctx, 4, e64);
    setReg(ctx, 5, prev);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    setReg64(ctx, 5, e64);
    if ((g.ld32(e + 0x48) & 2) != 0)
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708040u});
    ret(ctx, 1);
}
} // namespace fn_002ddfc8

// ===== 0x2DE080 FindWithCallback2DE3F0 (was 002de080_FindWithCallback2DE3F0.cpp) =====
// 0x2DE080 FindWithCallback2DE3F0 (key): runs 0x2E4018(0, 0, 0x2DE3F0, &search, 1) (t0 = 1) with search = {key, result 0} in the
// 0x20-byte stack frame; returns the result
#include "decomp_d.h"
namespace fn_002de080 {
PS2X_DECOMP(0x2DE080, FindWithCallback2DE3F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), arg(ctx, 0));
    g.st32(frame.at(4), 0);
    setReg(ctx, 8, 1);
    jal(rdram, ctx, runtime, 0x2E4018u, {0u, 0u, 0x2DE3F0u, frame.at(0)});
    ret(ctx, g.ld32(frame.at(4)));
}
} // namespace fn_002de080

// ===== 0x2DE0C0 SetSource28 (was 002de0c0_SetSource28.cpp) =====
// 0x2DE0C0 SetSource28 (obj, source, size): when bit 0 of obj->+0x48 says the old source is owned, frees it (0x2DC200) when set and
// clears the bit (v0 = -2); then obj->+0x28 = source, +0x24 = size, +0x2C = 0 (v0 = 0 when the bit was clear)
#include "decomp_d.h"
namespace fn_002de0c0 {
PS2X_DECOMP(0x2DE0C0, SetSource28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), source = arg(ctx, 1), size = arg(ctx, 2);
    uint32_t v0 = 0;
    if (g.ld32(obj + 0x48) & 1u)
    {
        const uint32_t old = g.ld32(obj + 0x28);
        if (old != 0)
            jal(rdram, ctx, runtime, 0x2DC200u, {old});
        v0 = 0xFFFFFFFEu;
        g.st32(obj + 0x48, g.ld32(obj + 0x48) & v0);
    }
    g.st32(obj + 0x28, source);
    g.st32(obj + 0x24, size);
    g.st32(obj + 0x2C, 0);
    ret(ctx, v0);
}
} // namespace fn_002de0c0

// ===== 0x2DE140 HasMatchingEntry (was 002de140_HasMatchingEntry.cpp) =====
// 0x2DE140 HasMatchingEntry (set, key): whether one of set's entries (count +0x24, pointers at +0x28) has key's type (+0xC halfword = entry
// +4), key's address (+0) inside the entry's range (+8 .. +0xC), 0x2DF450(key->+4, entry->+0) == 0 and the same bit 0 in
// key->+0x18 and entry->+0x10; an empty set also gives 1
#include "decomp_d.h"
namespace fn_002de140 {
PS2X_DECOMP(0x2DE140, HasMatchingEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(set + 0x24);
    if (count == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t list = g.ld32(set + 0x28);
    for (uint32_t i = 0; i < count; i++)
    {
        const uint32_t e = g.ld32(list + i * 4);
        if (g.ld16(key + 0xC) != g.ld16(e + 4))
            continue;
        const uint32_t at = g.ld32(key);
        if (at < g.ld32(e + 8) || g.ld32(e + 0xC) < at)
            continue;
        setReg(ctx, 4, g.ld32(key + 4));
        setReg(ctx, 5, g.ld32(e));
        jal(rdram, ctx, runtime, 0x2DF450u);
        if (reg64(ctx, 2) != 0)
            continue;
        if (((g.ld8(e + 0x10) ^ g.ld8(key + 0x18)) & 1) == 0)
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_002de140

// ===== 0x2DE248 InitPool5C (was 002de248_InitPool5C.cpp) =====
// 0x2DE248 InitPool5C (): r = 0x2E09C0(0x5C, 8, 0x40, 0, t0 = 0x708040, t1 = 0x40805) (a pool); the flag at gp-0x7414 = 1
// when it worked (set before the call, cleared again on failure); returns 1, or 0 on failure
#include "decomp_d.h"
namespace fn_002de248 {
PS2X_DECOMP(0x2DE248, InitPool5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7414, 1);
    setReg(ctx, 8, 0x708040u);
    setReg(ctx, 9, 0x40805u);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x5Cu, 8u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {
        g.st32(gp - 0x7414, 0);
        ret(ctx, 0);
        return;
    }

    ret(ctx, 1);
}
} // namespace fn_002de248

// ===== 0x2DE298 Shutdown2DE298 (was 002de298_Shutdown2DE298.cpp) =====
// 0x2DE298 Shutdown2DE298 (): runs 0x2E4018(0, 0, 0x2DE3A0, 0, 1) (t0 = 1), then 0x2E0B40(0x708040), and clears gp-0x7414; returns
// the last call's v0
#include "decomp_d.h"
namespace fn_002de298 {
PS2X_DECOMP(0x2DE298, Shutdown2DE298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 8, 1);
    jal(rdram, ctx, runtime, 0x2E4018u, {0u, 0u, 0x2DE3A0u, 0u});
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E0B40u, {0x708040u});
    g.st32(reg(ctx, 28) - 0x7414, 0);
    ret(ctx, r);
}
} // namespace fn_002de298

// ===== 0x2DE2E0 RunAllUntilFail (was 002de2e0_RunAllUntilFail.cpp) =====
// 0x2DE2E0 RunAllUntilFail (fns, n): calls the n functions in the table fns in order (registers passed through); returns 0 as soon as one
// returns 0, else 1
#include "decomp_d.h"
namespace fn_002de2e0 {
PS2X_DECOMP(0x2DE2E0, RunAllUntilFail, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t n = reg64(ctx, 5);
    if (n == 0)
    {
        ret(ctx, 1);
        return;
    }
    uint32_t table = arg(ctx, 0);
    for (uint64_t i = 0;;)
    {
        jal(rdram, ctx, runtime, g.ld32(table));
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        ++i;
        table += 4;
        if (!(i < n))
            break;
    }
    ret(ctx, 1);
}
} // namespace fn_002de2e0

// ===== 0x2DE358 MatchGroupId (was 002de358_MatchGroupId.cpp) =====
// 0x2DE358 MatchGroupId(unused, owner, search): a ForEachGroup 0x2E4018 callback (CreateVoiceFromRecord 0x2DED18
// passes it). Walks the owner's group list (+0x20, next +0; each group is the node - 0x40) for a group whose id
// (+0x30) is the word *search+0 points at; when found it goes into search+4 and 1 is returned (stop), else 0.
// Reached only through a pointer; its funcs2 entry 0x2DE350 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002de358 {
PS2X_DECOMP(0x2DE358, MatchGroupId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = reg(ctx, 5) + 0x20u, search = reg(ctx, 6);
    uint32_t result = 0;
    for (uint32_t node = g.ld32(list); node != list; node = g.ld32(node))
    {
        const uint32_t group = node - 0x40u;
        if (g.ld32(group + 0x30u) == g.ld32(g.ld32(search)))
        {
            g.st32(search + 4u, group);
            result = 1;
            break;
        }
    }
    setReg(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002de358

// ===== 0x2DE3A0 DestroyOwnerGroups (was 002de3a0_DestroyOwnerGroups.cpp) =====
// 0x2DE3A0 DestroyOwnerGroups(unused, owner): destroys every group on the owner's list (+0x20, next +0; each group
// is the node - 0x40) with DestroyGroup 0x2DDFC8, reading the next node before each one goes. Returns 0. A
// ForEach-style callback, reached only through a pointer.
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20.
#include "ps2x_decomp.h"
namespace fn_002de3a0 {
PS2X_DECOMP(0x2DE3A0, DestroyOwnerGroups, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = reg(ctx, 5) + 0x20u;
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s[4]; // s0, s1 (all 16 bytes each, as the game's sq)
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(sp + 0x10u, s[2]);
    g.st64(sp + 0x18u, s[3]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    g.st64(sp + 0x20u, s[0]);
    g.st64(sp + 0x28u, s[1]);
    for (uint32_t node = g.ld32(list); node != list;)
    {
        const uint32_t next = g.ld32(node);
        setReg(ctx, 4, node - 0x40u);
        call(rdram, ctx, runtime, 0x2DDFC8u);
        node = next;
    }
    setReg(ctx, 2, 0);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002de3a0

// ===== 0x2DE3F0 FindNotMatching (was 002de3f0_FindNotMatching.cpp) =====
// 0x2DE3F0 FindNotMatching (unused, owner, &query): walks the ring at owner + 0x20 (entries 0x40 before each link) for the first entry
// where 0x2DF450(entry->+0, query->+0) returns 0; stores it in query->+4 and returns 1, or 0 when none
#include "decomp_d.h"
namespace fn_002de3f0 {
PS2X_DECOMP(0x2DE3F0, FindNotMatching, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 1) + 0x20, query = arg(ctx, 2);
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(node))
    {
        const uint32_t entry = node - 0x40;
        jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(entry), g.ld32(query)});
        if (reg64(ctx, 2) == 0)
        {
            g.st32(query + 4, entry);
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_002de3f0

// ===== 0x2DE468 CreateVoice (was 002de468_CreateVoice.cpp) =====
// 0x2DE468 CreateVoice(group, id, sound, variant, flags, voice): makes a voice of a group for a sound description
// (0x1C bytes: data +0x10, size +0x14) and an optional variant description. A variant with a pointer (+4) must pass
// HasMatchingEntry 0x2DE140 when the group has +0x24; without a variant the group's table (+0x28, index +0x2C) can
// give one, filled into the frame by FillInfo2DDC80 0x2DDC80 (its +0 and data from the sound), else the sound stands
// in. When SameRecord2DDAC0 0x2DDAC0 says so the variant takes the sound's data; its +8 is 0x2E7DD0(sound, 0, it).
// The voice is the one given (+0x54 = 4) or one from the group's pool (+0x3C, made from +0x34's +0x5C by 0x2E09C0
// (8, 1, 1, 0, 0x30806) when missing) or from the shared pool 0x708068 (PoolAlloc2E0600 0x2E0600(pool, 0x30806);
// +0x54 = 1). After Clear12 0x2DF6C8 it gets the group (+0xC), the id (+0x58), copies of the sound (+0x10) and the
// variant (+0x2C) with their data duplicated (CallAllocHook 0x2DC1D8(size, 0x30806), memcpy), flag 2 (or flags & 2
// for a variant whose byte +0xD is 1, flags & 1 forcing it) and flags & 8, +0x50 = its +0x5C when the group has
// +0x34. The group's hook (+0xC) may refuse it (ReleaseBlock 0x2DF2B8); else it goes on the list 0x2DD2F0() by
// AddUniqueToList 0x2DD280. Returns the voice, or 0.
// 0x90-byte frame: the table's variant +0..+0x1B, ra +0x20, s5..s0 +0x30..+0x80.
#include "ps2x_decomp.h"
namespace fn_002de468 {
PS2X_DECOMP(0x2DE468, CreateVoice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t group64 = reg64(ctx, 4), id64 = reg64(ctx, 5), sound64 = reg64(ctx, 6), variant64 = reg64(ctx, 7);
    const uint64_t flags64 = reg64(ctx, 8), voice64 = reg64(ctx, 9);
    const uint32_t group = static_cast<uint32_t>(group64), sound = static_cast<uint32_t>(sound64);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t s[12]; // s0-s5
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + 0x80u - 0x10u * i, s[2 * i]);
        g.st64(sp + 0x88u - 0x10u * i, s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x20u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    // the variant
    uint64_t variant = variant64; // s1
    bool checked = false;
    if (variant != 0 && g.ld32(static_cast<uint32_t>(variant) + 4u) != 0 && g.ld32(group + 0x24u) != 0)
    {
        setReg64(ctx, 5, variant);
        if (fn(0x2DE140u) == 0)
            return finish(0);
        checked = true;
    }
    if (!checked)
    {
        const uint32_t table = g.ld32(group + 0x28u);
        const uint32_t entry = table != 0 ? g.ld32(table + g.ld32(group + 0x2Cu) * 4u) : 0u;
        setReg(ctx, 5, sp);
        if (entry == 0)
        {
            if (variant == 0)
                variant = sound64;
        }
        else
        {
            setReg(ctx, 4, entry);
            setReg(ctx, 6, 1);
            fn(0x2DDC80u);
            variant = sp;
            g.st32(sp, g.ld32(sound));
            g.st32(sp + 0x10u, g.ld32(sound + 0x10u));
            g.st32(sp + 0x14u, g.ld32(sound + 0x14u));
        }
    }
    const uint32_t var = static_cast<uint32_t>(variant);
    setReg64(ctx, 4, sound64);
    setReg64(ctx, 5, variant);
    if (fn(0x2DDAC0u) != 0)
    {
        g.st32(var + 0x10u, g.ld32(sound + 0x10u));
        g.st32(var + 0x14u, g.ld32(sound + 0x14u));
    }
    setReg64(ctx, 4, sound64);
    setReg(ctx, 5, 0);
    setReg64(ctx, 6, variant);
    g.st32(var + 8u, static_cast<uint32_t>(fn(0x2E7DD0u)));
    // the voice
    uint64_t voice64r = voice64;
    if (voice64 != 0)
        g.st32(static_cast<uint32_t>(voice64) + 0x54u, 4);
    else
    {
        uint32_t pool;
        if (g.ld32(group + 0x34u) == 0)
            pool = 0x708068u;
        else
        {
            if (g.ld32(group + 0x3Cu) == 0)
            {
                setReg(ctx, 4, g.ld32(group + 0x34u) + 0x5Cu);
                setReg(ctx, 5, 8);
                setReg(ctx, 6, 1);
                setReg(ctx, 7, 1);
                setReg(ctx, 8, 0);
                setReg(ctx, 9, 0x30806u);
                const uint64_t made = fn(0x2E09C0u);
                g.st32(group + 0x3Cu, static_cast<uint32_t>(made));
                if (made == 0)
                    return finish(0);
            }
            pool = g.ld32(group + 0x3Cu);
        }
        setReg(ctx, 4, pool);
        setReg(ctx, 5, 0x30806u);
        voice64r = fn(0x2E0600u);
        if (voice64r == 0)
            return finish(0);
        g.st32(static_cast<uint32_t>(voice64r) + 0x54u, 1);
    }
    const uint32_t voice = static_cast<uint32_t>(voice64r);
    setReg64(ctx, 4, voice64r);
    fn(0x2DF6C8u);
    g.st32(voice + 0xCu, group);
    g.st32(voice + 0x4Cu, 0);
    g.st32(voice + 0x48u, 0);
    g.st32(voice + 0x58u, static_cast<uint32_t>(id64));
    for (uint32_t off : {0x10u, 0x14u, 0x18u})
        g.st32(voice + off, 0);
    for (uint32_t off : {0x1Cu, 0x1Du, 0x28u, 0x29u})
        g.st8(voice + off, 0);
    g.st32(voice + 0x20u, 0);
    g.st32(voice + 0x24u, 0);
    // a description copied in (loads first, as the game's ldl / ldr), its data duplicated
    const auto copyDesc = [&](uint32_t to, uint32_t from, uint32_t dataAt) {
        uint8_t bytes[0x1C];
        for (uint32_t k = 0; k < 0x1Cu; ++k)
            bytes[k] = static_cast<uint8_t>(g.ld8(from + k));
        for (uint32_t k = 0; k < 0x1Cu; ++k)
            g.st8(to + k, bytes[k]);
        if (g.ld32(from + 0x10u) != 0 && g.ld32(from + 0x14u) != 0)
        {
            setReg(ctx, 4, g.ld32(from + 0x14u));
            setReg(ctx, 5, 0x30806u);
            const uint64_t data = fn(0x2DC1D8u);
            g.st32(voice + dataAt, static_cast<uint32_t>(data));
            if (data == 0)
                return false;
            setReg64(ctx, 4, data);
            setReg(ctx, 5, g.ld32(from + 0x10u));
            setReg(ctx, 6, g.ld32(from + 0x14u));
            fn(0x1D7F70u); // memcpy
        }
        return true;
    };
    if (!copyDesc(voice + 0x10u, sound, 0x20u))
        return finish(0);
    g.st32(voice + 0x2Cu, 0);
    for (uint32_t off : {0x30u, 0x34u})
        g.st32(voice + off, 0);
    for (uint32_t off : {0x38u, 0x39u, 0x44u, 0x45u})
        g.st8(voice + off, 0);
    g.st32(voice + 0x3Cu, 0);
    g.st32(voice + 0x40u, 0);
    if (variant != 0 && !copyDesc(voice + 0x2Cu, var, 0x3Cu))
        return finish(0);
    const uint32_t flags = static_cast<uint32_t>(flags64);
    if (g.ld8(voice + 0x39u) == 1u)
        g.st32(voice + 0x54u, g.ld32(voice + 0x54u) | ((flags & 1u) ? 2u : (flags & 2u)));
    g.st32(voice + 0x54u, g.ld32(voice + 0x54u) | (flags & 8u));
    if (g.ld32(g.ld32(voice + 0xCu) + 0x34u) != 0)
        g.st32(voice + 0x50u, voice + 0x5Cu);
    const uint32_t hook = g.ld32(g.ld32(voice + 0xCu) + 0xCu);
    setReg(ctx, 4, g.ld32(voice + 0xCu));
    setReg64(ctx, 5, id64);
    if (hook != 0)
    {
        setReg64(ctx, 4, voice64r);
        if (fn(hook) == 0)
        {
            setReg64(ctx, 4, voice64r);
            fn(0x2DF2B8u);
            return finish(0);
        }
    }
    const uint64_t list = fn(0x2DD2F0u);
    setReg64(ctx, 4, list);
    setReg64(ctx, 5, voice64r);
    fn(0x2DD280u);
    finish(voice64r);
}
} // namespace fn_002de468

// ===== 0x2DE7F0 ReadVoiceChunk (was 002de7f0_ReadVoiceChunk.cpp) =====
// 0x2DE7F0 ReadVoiceChunk(stream, group, id, voiceArg, flags): reads a voice from a sound file stream. A 0x803
// header (ReadSoundHeader 0x2E1798 into the frame; bit 4 of flags = byte-swapped file) gives its description,
// read (StreamRead24D518 0x24D518) into the shared buffer gp-0x7430 or a block of its own (CallAllocHook
// 0x2DC1D8(size, 0x30806), freed after) and made into a voice by 0x2DED18(desc, group, id, voiceArg, flags). Then
// a 0x804 header with data must follow, else the voice is destroyed again (its type's +0x10 hook, ReleaseHandle
// 0x2DDDA0 of +0x10 / +0x2C, 0x2DD300, 0x2DF5D8, and back to its pool or freed, unless it was given: +0x54 bit 2).
// The data is read in pieces (all at once into its own AllocAligned64 0x2DC258 block when the two keys at
// +0x14 / +0x30 differ and one of them is 0x6AF0F0 or 0x6AF120, or when there is no shared buffer; else at most
// gp-0x742C bytes at a time into the shared buffer), byte-swapped (SwapByteOrder 0x2E0FB0, by the sample size
// +0x1C / 8 when above 8), and each piece goes to the type's +0x14 handler(voice, offset, data, size): directly when
// SameRecord2DDAC0 0x2DDAC0 says the two descriptions match, else converted first (a copy of the description with the
// piece's size, 0x2E7DA0 / 0x2E7DD0 for the offset and the converted size, AllocAligned64, 0x2E4AE8), waiting on
// 0x2DF1F8 and freeing the block (FreeAligned 0x2DC298). After each piece the type's +0x1C hook runs until it stops
// returning 1. Returns the voice, or 0.
// 0x100-byte frame: the header +0..+0xB, a description +0x20..+0x3B, the stream +0x40, owned buffer +0x44, swap
// +0x48, offset +0x4C, total +0x50, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0.
#include "ps2x_decomp.h"
namespace fn_002de7f0 {
PS2X_DECOMP(0x2DE7F0, ReadVoiceChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream64 = reg64(ctx, 4), group64 = reg64(ctx, 5), id64 = reg64(ctx, 6), arg64 = reg64(ctx, 7);
    const uint64_t flags64 = reg64(ctx, 8);
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x60u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto fn1 = [&](uint32_t target, uint64_t a0) { setReg64(ctx, 4, a0); return fn(target); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t swap = (static_cast<uint32_t>(flags64) >> 4) & 1u;
    g.st32(sp + 0x40u, static_cast<uint32_t>(stream64));
    g.st32(sp + 0x48u, swap);
    uint32_t buffer = g.ld32(gp - 0x7430u); // s7
    g.st32(sp + 0x44u, 0);
    // the description
    setReg(ctx, 5, sp);
    setReg(ctx, 6, swap);
    if (fn(0x2E1798u) == 0)
        return finish(0);
    if (g.ld32(sp) != 0x803u || g.ld32(sp + 8u) == 0)
        return finish(0);
    uint64_t desc = g.ld32(gp - 0x7430u); // s0
    if (desc == 0)
    {
        setReg(ctx, 4, g.ld32(sp + 4u));
        setReg(ctx, 5, 0x30806u);
        desc = fn(0x2DC1D8u);
        if (desc == 0)
            return finish(0);
    }
    setReg(ctx, 4, g.ld32(sp + 0x40u));
    setReg64(ctx, 5, desc);
    setReg(ctx, 6, g.ld32(sp + 4u));
    if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(sp + 4u)))) != fn(0x24D518u))
        return finish(0);
    setReg64(ctx, 4, desc);
    setReg64(ctx, 5, group64);
    setReg64(ctx, 6, id64);
    setReg64(ctx, 7, arg64);
    setReg64(ctx, 8, flags64);
    const uint64_t voice64 = fn(0x2DED18u);
    if (g.ld32(gp - 0x7430u) == 0)
        fn1(0x2DC200u, desc);
    if (voice64 == 0)
        return finish(0);
    const uint32_t voice = static_cast<uint32_t>(voice64);
    // the data header
    const auto destroy = [&]() {
        if (const uint32_t hook = g.ld32(g.ld32(voice + 0xCu) + 0x10u); hook != 0)
            fn1(hook, voice64);
        fn1(0x2DDDA0u, voice + 0x10u);
        fn1(0x2DDDA0u, voice + 0x2Cu);
        fn1(0x2DD300u, voice64);
        fn1(0x2DF5D8u, voice64);
        const uint32_t kind = g.ld32(voice + 0x54u);
        if (kind & 1u)
        {
            const uint32_t pool = g.ld32(g.ld32(voice + 0xCu) + 0x3Cu);
            setReg(ctx, 4, pool != 0 ? pool : 0x708068u);
            setReg64(ctx, 5, voice64);
            fn(0x2E07A8u);
        }
        else if ((kind & 4u) == 0)
            fn1(0x2DC200u, voice64);
        return finish(0);
    };
    setReg(ctx, 4, g.ld32(sp + 0x40u));
    setReg(ctx, 5, sp);
    setReg(ctx, 6, g.ld32(sp + 0x48u));
    if (fn(0x2E1798u) == 0 || g.ld32(sp) != 0x804u || g.ld32(sp + 8u) == 0)
        return destroy();
    // a buffer of its own for converted data with a special key, or without a shared one
    const auto differ = [&](uint32_t a, uint32_t b) { setReg(ctx, 4, a); setReg(ctx, 5, b); return fn(0x2DF450u) != 0; };
    bool special = false; // s4
    const bool keysDiffer = differ(g.ld32(voice + 0x14u), g.ld32(voice + 0x30u)); // s3
    if (!differ(g.ld32(voice + 0x14u), 0x6AF0F0u) || !differ(g.ld32(voice + 0x14u), 0x6AF120u) ||
        !differ(g.ld32(voice + 0x30u), 0x6AF0F0u) || !differ(g.ld32(voice + 0x30u), 0x6AF120u))
        special = true;
    if ((keysDiffer && special) || buffer == 0)
    {
        g.st32(sp + 0x44u, 1);
        setReg(ctx, 4, g.ld32(sp + 4u));
        setReg(ctx, 5, 0x30806u);
        buffer = static_cast<uint32_t>(fn(0x2DC258u));
    }
    g.st32(sp + 0x4Cu, 0);
    g.st32(sp + 0x50u, g.ld32(sp + 4u));
    // the pieces
    for (;;)
    {
        const uint32_t owns = g.ld32(sp + 0x44u);
        setReg(ctx, 8, owns); // t0 as the game leaves it, also when the loop ends
        if (!(g.ld32(sp + 0x4Cu) < g.ld32(sp + 0x50u)))
            break;
        uint32_t size = g.ld32(sp + 4u); // s3
        if (owns == 0)
        {
            const uint32_t total = g.ld32(sp + 0x50u), done = g.ld32(sp + 0x4Cu);
            setReg(ctx, 9, total);
            size = g.ld32(gp - 0x742Cu);
            if (total < done + size)
                size = total - done;
        }
        setReg(ctx, 4, g.ld32(sp + 0x40u));
        setReg(ctx, 5, buffer);
        setReg(ctx, 6, size);
        const uint64_t got = fn(0x24D518u);
        setReg(ctx, 8, g.ld32(sp + 0x48u));
        if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(size))) != got)
            break;
        if (g.ld32(sp + 0x48u) != 0)
        {
            const uint32_t bits = g.ld8(voice + 0x1Cu);
            setReg(ctx, 6, bits);
            if (bits >= 9u)
            {
                setReg(ctx, 4, buffer);
                setReg(ctx, 5, size);
                setReg(ctx, 6, bits >> 3);
                fn(0x2E0FB0u);
            }
        }
        const uint32_t handler = g.ld32(g.ld32(voice + 0xCu) + 0x14u); // fp
        uint64_t result = 0;
        if (handler != 0)
        {
            const uint32_t other = voice + 0x2Cu; // s1
            setReg(ctx, 4, voice + 0x10u);
            setReg(ctx, 5, other);
            const bool same = fn(0x2DDAC0u) != 0;
            uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(sp + 0x4Cu)))); // s6
            uint64_t data = buffer, length = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(size)));
            uint64_t block = 0; // s4
            bool go = true;
            if (!same)
            {
                // a copy of the description (loads first, as the game's ldl / ldr) with this piece's size
                uint8_t bytes[0x1C];
                for (uint32_t k = 0; k < 0x1Cu; ++k)
                    bytes[k] = static_cast<uint8_t>(g.ld8(voice + 0x10u + k));
                uint64_t first = 0;
                for (uint32_t k = 0; k < 8; ++k)
                    first |= static_cast<uint64_t>(bytes[k]) << (8 * k);
                for (uint32_t k = 0; k < 0x1Cu; ++k)
                    g.st8(sp + 0x20u + k, bytes[k]);
                setReg(ctx, 4, sp + 0x20u);
                setReg(ctx, 5, buffer);
                setReg(ctx, 6, g.ld32(sp + 0x4Cu));
                setReg(ctx, 7, other);
                setReg(ctx, 8, g.ld32(voice + 0x28u));
                setReg64(ctx, 9, first);
                const uint64_t converted = fn(0x2E7DA0u);
                g.st32(sp + 0x28u, size);
                setReg(ctx, 4, sp + 0x20u);
                setReg(ctx, 5, buffer);
                setReg(ctx, 6, other);
                offset = converted;
                length = fn(0x2E7DD0u);
                setReg64(ctx, 4, length);
                setReg(ctx, 5, 0x30806u);
                block = fn(0x2DC258u);
                setReg(ctx, 7, other);
                go = false;
                if (block != 0)
                {
                    setReg(ctx, 4, sp + 0x20u);
                    setReg(ctx, 5, buffer);
                    setReg(ctx, 6, 0);
                    setReg(ctx, 7, other);
                    setReg64(ctx, 8, block);
                    data = block;
                    if (fn(0x2E4AE8u) != 0)
                        go = true;
                    else
                        fn1(0x2DC298u, block);
                }
            }
            if (go)
            {
                setReg64(ctx, 4, voice64);
                setReg64(ctx, 5, offset);
                setReg64(ctx, 6, data);
                setReg64(ctx, 7, length);
                result = fn(handler);
                if (block != 0)
                {
                    while (fn1(0x2DF1F8u, result) != 0)
                        ;
                    fn1(0x2DC298u, block);
                }
            }
        }
        setReg(ctx, 9, g.ld32(sp + 0x4Cu)); // t1 as the game leaves it
        if (result == 0)
            break;
        const uint32_t next = g.ld32(sp + 0x4Cu) + size;
        for (;;)
        {
            const uint32_t hook = g.ld32(g.ld32(voice + 0xCu) + 0x1Cu);
            if ((hook != 0 ? fn(hook) : 0u) != 1u)
                break;
        }
        g.st32(sp + 0x4Cu, next);
    }
    if (g.ld32(sp + 0x44u) != 0)
        fn1(0x2DC298u, buffer);
    finish(voice64);
}
} // namespace fn_002de7f0

// ===== 0x2DED18 CreateVoiceFromRecord (was 002ded18_CreateVoiceFromRecord.cpp) =====
// 0x2DED18 CreateVoiceFromRecord(record, group, id, voiceArg, flags): makes a voice from a voice record read out of a
// sound file. The record is a word of parts (byte-swapped by SwapWords 0x2E0F68 when bit 4 of flags says the file is),
// then two sound descriptions (StreamSoundDesc 0x2DD5A8 into the frame, each as long as SoundDescSize 0x2DDDF8 says),
// then a word for the voice's +0x58 flag (taken from bit 1 of flags instead when bit 0 is set; stored before the
// swap), and then the parts the first word names:
//   1: a 0x10-byte key (FixKey 0x2DF6E0), kept unless bit 3 of flags;
//   2: a name (strlen at 0x7310BC, padded to gp-0x6FE8), kept unless bit 2 of flags;
//   4: a 0x10-byte group key, used to find the group when none is given (FindGroup 0x2DE080, or the default group
//      0x6AFFA8 when the found one's key is not 0x6AF5C8 and it cannot take the sound: 0x2DE140 / 0x2DDC80); with
//      an id instead, the group is looked up by id (ForEachGroup 0x2E4018 with 0x2DE358);
//   8: a 0x10-byte bank key (0x2E3E90), used with the group's +0x30 to find the id when none is given (0x2DA8A0
//      with 0x2DA908).
// The voice-arg record (or the second description) takes the first description's +0 when its own is 0 or bit 5 of
// flags is set. The voice gets a block (CallAllocHook 0x2DC1D8(type size + key + name, 0x30806)) holding the key
// and name, is made by CreateVoice 0x2DE468 and is then started (0x2DF588 / 0x2DF538, its +0x54 bit 2 cleared).
// Returns the voice, or 0.
// 0x100-byte frame: the descriptions +0 / +0x20, a lookup record +0x40, the parts word +0x50, bank +0x54, flag
// +0x58, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0.
#include "ps2x_decomp.h"
namespace fn_002ded18 {
PS2X_DECOMP(0x2DED18, CreateVoiceFromRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t record = reg(ctx, 4);
    uint64_t group = reg64(ctx, 5), id = reg64(ctx, 6), voiceArg = reg64(ctx, 7);
    const uint32_t flags = reg(ctx, 8);
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x60u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto fixKey = [&](uint32_t key, uint32_t swap) {
        setReg(ctx, 4, key);
        setReg(ctx, 5, key);
        setReg(ctx, 6, swap);
        fn(0x2DF6E0u);
    };

    uint32_t at = record + 4u; // s1
    const uint32_t swap = (flags >> 4) & 1u; // s2
    uint32_t key = 0;  // fp
    uint32_t name = 0; // s6
    g.st32(sp + 0x50u, g.ld32(record));
    g.st32(sp + 0x54u, 0);
    if (swap)
    {
        setReg(ctx, 4, sp + 0x50u);
        setReg(ctx, 5, 4);
        fn(0x2E0F68u);
    }
    // the two descriptions
    for (const uint32_t desc : {sp, sp + 0x20u})
    {
        setReg(ctx, 4, desc);
        setReg(ctx, 5, at);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, swap);
        fn(0x2DD5A8u);
        setReg(ctx, 4, desc);
        at += static_cast<uint32_t>(fn(0x2DDDF8u));
    }
    if (flags & 1u)
        g.st32(sp + 0x58u, (flags >> 1) & 1u);
    else
    {
        g.st32(sp + 0x58u, g.ld32(at)); // as read, before the swap
        if (swap)
        {
            setReg(ctx, 4, at);
            setReg(ctx, 5, 4);
            fn(0x2E0F68u);
        }
    }
    at += 4u;
    // the parts
    if (g.ld32(sp + 0x50u) & 1u)
    {
        if ((flags & 8u) == 0)
        {
            key = at;
            fixKey(key, swap);
        }
        at += 0x10u;
    }
    if (g.ld32(sp + 0x50u) & 2u)
    {
        name = (flags & 4u) ? 0u : at;
        setReg(ctx, 4, at);
        const uint32_t length = static_cast<uint32_t>(fn(g.ld32(0x7310BCu)));
        const uint32_t align = g.ld32(reg(ctx, 28) - 0x6FE8u);
        at += (length + align) & (0u - align);
    }
    if (g.ld32(sp + 0x50u) & 4u)
    {
        if (group == 0)
        {
            if (id != 0)
            {
                g.st32(sp + 0x40u, static_cast<uint32_t>(id));
                g.st32(sp + 0x44u, 0);
                setReg(ctx, 4, 0);
                setReg(ctx, 5, 0);
                setReg(ctx, 6, 0x2DE358u);
                setReg(ctx, 7, sp + 0x40u);
                setReg(ctx, 8, 1);
                fn(0x2E4018u);
                group = sext(g.ld32(sp + 0x44u));
                if (group == 0)
                    return finish(0);
            }
            else
            {
                fixKey(at, swap);
                setReg(ctx, 4, at);
                group = fn(0x2DE080u);
                if (group == 0)
                    return finish(0);
                setReg(ctx, 4, g.ld32(static_cast<uint32_t>(group)));
                setReg(ctx, 5, 0x6AF5C8u);
                if (fn(0x2DF450u) == 0)
                {
                    setReg(ctx, 4, 0x6AFFA8u);
                    group = fn(0x2DE080u);
                    setReg64(ctx, 4, group);
                    setReg(ctx, 5, sp + 0x20u);
                    if (fn(0x2DE140u) == 0)
                    {
                        const uint32_t table = g.ld32(static_cast<uint32_t>(group) + 0x28u);
                        setReg(ctx, 4, table != 0 ? g.ld32(table + g.ld32(static_cast<uint32_t>(group) + 0x2Cu) * 4u) : 0u);
                        setReg(ctx, 5, sp + 0x20u);
                        setReg(ctx, 6, 0);
                        fn(0x2DDC80u);
                    }
                }
            }
        }
        at += 0x10u;
    }
    if (voiceArg == 0)
        voiceArg = sp + 0x20u;
    if (g.ld32(static_cast<uint32_t>(voiceArg)) == 0 || (flags & 0x20u) != 0)
        g.st32(static_cast<uint32_t>(voiceArg), g.ld32(sp + 0x20u));
    if (id == 0)
    {
        if (g.ld32(sp + 0x50u) & 8u)
        {
            if (group != 0)
                g.st32(sp + 0x54u, g.ld32(static_cast<uint32_t>(group) + 0x30u));
            else
            {
                fixKey(at, swap);
                setReg(ctx, 4, 0);
                setReg(ctx, 5, at);
                setReg(ctx, 6, 0);
                const uint64_t bank = fn(0x2E3E90u);
                g.st32(sp + 0x54u, static_cast<uint32_t>(bank));
                if (bank == 0)
                    return finish(0);
            }
        }
        g.st32(sp + 0x40u, 0);
        g.st32(sp + 0x44u, g.ld32(sp + 0x54u));
        setReg(ctx, 4, 0x2DA908u);
        setReg(ctx, 5, sp + 0x40u);
        setReg(ctx, 6, g.ld32(sp + 0x54u));
        fn(0x2DA8A0u);
        id = sext(g.ld32(sp + 0x40u));
    }
    // the voice's block: the type's size, then the key, then the name
    const uint32_t typeSize = g.ld32(static_cast<uint32_t>(group) + 0x34u);
    uint32_t keyAt = typeSize + 0x5Cu; // s2
    uint32_t size = key != 0 ? typeSize + 0x6Cu : typeSize + 0x5Cu; // s1
    if (name != 0)
    {
        setReg(ctx, 4, name);
        size = size + 1u + static_cast<uint32_t>(fn(g.ld32(0x7310BCu)));
    }
    setReg(ctx, 4, size);
    setReg(ctx, 5, 0x30806u);
    const uint64_t block = fn(0x2DC1D8u);
    if (block == 0)
        return finish(0);
    if (key != 0)
    {
        const uint32_t to = static_cast<uint32_t>(block) + keyAt;
        uint8_t bytes[0x10];
        for (uint32_t k = 0; k < 0x10u; ++k)
            bytes[k] = static_cast<uint8_t>(g.ld8(key + k));
        for (uint32_t k = 0; k < 0x10u; ++k)
            g.st8(to + k, bytes[k]);
        keyAt = typeSize + 0x6Cu;
        key = to;
    }
    if (name != 0)
    {
        const uint32_t to = static_cast<uint32_t>(block) + keyAt;
        setReg(ctx, 4, to);
        setReg(ctx, 5, name);
        setReg(ctx, 6, to);
        fn(g.ld32(0x731094u)); // strcpy
        name = to;
    }
    setReg64(ctx, 4, group);
    setReg64(ctx, 5, id);
    setReg(ctx, 6, sp);
    setReg64(ctx, 7, voiceArg);
    setReg(ctx, 8, g.ld32(sp + 0x58u));
    setReg64(ctx, 9, block);
    const uint64_t voice64 = fn(0x2DE468u);
    if (voice64 == 0 || size == 0)
        return finish(0);
    const uint32_t voice = static_cast<uint32_t>(voice64);
    g.st32(voice + 0x54u, g.ld32(voice + 0x54u) & ~4u);
    setReg64(ctx, 4, voice64);
    setReg(ctx, 5, key);
    if (fn(0x2DF588u) == 0)
        return finish(0);
    setReg64(ctx, 4, voice64);
    setReg(ctx, 5, name);
    finish(fn(0x2DF538u) != 0 ? voice64 : 0);
}
} // namespace fn_002ded18

// ===== 0x2DF138 DestroySoundInstanceObject (was 002df138_DestroySoundInstanceObject.cpp) =====
// 0x2DF138 DestroySoundInstanceObject (s): its class (+0xC) +0x10 hook (when set), 0x2DDDA0 on its lists at +0x10 and +0x2C, 0x2DD300(s) and
// 0x2DF5D8(s); then by the flags +0x54: bit 0 puts s back on the class pool (+0x3C) or else on 0x708068 (0x2E07A8); without
// bit 2 it is freed with 0x2DC200
#include "decomp_d.h"
namespace fn_002df138 {
PS2X_DECOMP(0x2DF138, DestroySoundInstanceObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    const uint32_t hook = g.ld32(g.ld32(s + 0xC) + 0x10);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook);
    jal(rdram, ctx, runtime, 0x2DDDA0u, {s + 0x10});
    jal(rdram, ctx, runtime, 0x2DDDA0u, {s + 0x2C});
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DD300u);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    const uint32_t flags = g.ld32(s + 0x54);
    if ((flags & 1) != 0)
    {
        const uint32_t pool = g.ld32(g.ld32(s + 0xC) + 0x3C);
        setReg64(ctx, 5, s64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {pool != 0 ? pool : 0x708068u});
        retVoid(ctx);
        return;
    }
    if ((flags & 4) != 0)
    {
        ret(ctx, flags & 4);
        return;
    }
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DC200u);
    retVoid(ctx);
}
} // namespace fn_002df138

// ===== 0x2DF1F8 CallTypeHandler1C (was 002df1f8_CallTypeHandler1C.cpp) =====
// 0x2DF1F8 CallTypeHandler1C (obj, ...): returns 0 if obj->+0xC->+0x1C is not set, else that handler with the same arguments
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002df1f8 {
PS2X_DECOMP(0x2DF1F8, CallTypeHandler1C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t handler = g.ld32(g.ld32(arg(ctx, 0) + 0xC) + 0x1C);
    if (handler == 0)
    {
        ret(ctx, 0);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, handler)), retVoid(ctx));
}
} // namespace fn_002df1f8

// ===== 0x2DF240 InitVoicePool (was 002df240_InitVoicePool.cpp) =====
// 0x2DF240 InitVoicePool(): makes the pool 0x708068 of 0x5C-byte voices (0x2E09C0(0x5C, 0x10, 0x40, 0, pool,
// 0x40806)) and marks it made (gp-0x7410 = 1, only when it works). Returns 1, or 0 when the pool could not be
// made. 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2DF230 starts with 4 dead
// instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002df240 {
PS2X_DECOMP(0x2DF240, InitVoicePool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    setReg(ctx, 4, 0x5C);
    setReg(ctx, 5, 0x10);
    setReg(ctx, 6, 0x40);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x708068u);
    setReg(ctx, 9, 0x40806u);
    call(rdram, ctx, runtime, 0x2E09C0u);
    const bool made = reg64(ctx, 2) != 0;
    if (made)
        g.st32(reg(ctx, 28) - 0x7410u, 1);
    setReg(ctx, 2, made ? 1u : 0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002df240

// ===== 0x2DF290 Release708068 (was 002df290_Release708068.cpp) =====
// 0x2DF290 Release708068 (...): calls 0x2E0B40(0x708068) (a static object), then clears the word at gp-0x7410; returns its v0
#include "decomp_d.h"
namespace fn_002df290 {
PS2X_DECOMP(0x2DF290, Release708068, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E0B40u, {0x708068u});
    g.st32(reg(ctx, 28) - 0x7410, 0);
    ret(ctx, r);
}
} // namespace fn_002df290

// ===== 0x2DF2B8 ReleaseBlock (was 002df2b8_ReleaseBlock.cpp) =====
// 0x2DF2B8 ReleaseBlock (obj): by the flags obj->+0x54: bit 0 = give it back to its pool (obj->+0xC->+0x3C, or 0x708068) with
// 0x2E07A8; else unless bit 2 is set 0x2DC200(obj); a1 = obj for all of them
#include "decomp_d.h"
namespace fn_002df2b8 {
PS2X_DECOMP(0x2DF2B8, ReleaseBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = g.ld32(obj + 0x54);
    if (flags & 1u)
    {
        const uint32_t pool = g.ld32(g.ld32(obj + 0xC) + 0x3C);
        jal(rdram, ctx, runtime, 0x2E07A8u, {pool != 0 ? pool : 0x708068u, obj});
        retVoid(ctx);
        return;
    }
    if (flags & 4u)
    {
        ret(ctx, 4);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DC200u, {obj, obj});
    retVoid(ctx);
}
} // namespace fn_002df2b8

// ===== 0x2DF320 ReadHexByte (was 002df320_ReadHexByte.cpp) =====
// 0x2DF320 ReadHexByte (&p): reads up to two hex digits (0-9, A-F; any other character counts as 0) from the text at p, skipping '-'
// characters, and moves p past what it read; stops at the end of the text; returns the byte
#include "decomp_d.h"
namespace fn_002df320 {
PS2X_DECOMP(0x2DF320, ReadHexByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pp = arg(ctx, 0);
    uint32_t p = g.ld32(pp), value = 0, digits = 0;
    if (g.ld8(p) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (;;)
    {
        const uint8_t c = g.ld8(p);
        if (c != '-')
        {
            uint32_t d = 0;
            if (c >= '0' && c <= '9')
                d = c - '0';
            else if (c >= 'A' && c <= 'F')
                d = c - 'A' + 10;
            value = (value | (d << (((1u - digits) * 4) & 31))) & 0xFF;
            digits = (digits + 1) & 0xFF;
        }
        const uint32_t at = g.ld32(pp);
        g.st32(pp, at + 1);
        p = at + 1;
        if (g.ld8(at + 1) == 0 || digits >= 2)
            break;
    }
    ret(ctx, value);
}
} // namespace fn_002df320

// ===== 0x2DF450 Key16Compare (was 002df450_Key16Compare.cpp) =====
// 0x2DF450 Key16Compare (a, b): 0 when a and b are the same pointer, else memcmp(a, b, 16)
// (the pointer test is on the whole 64-bit registers, as the game's beq)
#include "decomp_d.h"
namespace fn_002df450 {
PS2X_DECOMP(0x2DF450, Key16Compare, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    if (reg64(ctx, 4) == reg64(ctx, 5))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x312364u, {arg(ctx, 0), arg(ctx, 1), 0x10u});
    retVoid(ctx);
}
} // namespace fn_002df450

// ===== 0x2DF480 CompareWithHook (was 002df480_CompareWithHook.cpp) =====
// 0x2DF480 CompareWithHook (a, b, ...): returns 0 when a == b, else the hook at 0x7310B0 with the same arguments
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002df480 {
PS2X_DECOMP(0x2DF480, CompareWithHook, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (arg(ctx, 0) == arg(ctx, 1))
    {
        ret(ctx, 0);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(0x7310B0u))), retVoid(ctx));
}
} // namespace fn_002df480

// ===== 0x2DF4B8 InitPool10 (was 002df4b8_InitPool10.cpp) =====
// 0x2DF4B8 InitPool10 (): r = 0x2E09C0(0x10, 8, 0x40, 0, t0 = 0x708090, t1 = 0x40802) (a pool); the flag at gp-0x7408 = 1
// when it worked; returns 1, or 0 on failure
#include "decomp_d.h"
namespace fn_002df4b8 {
PS2X_DECOMP(0x2DF4B8, InitPool10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);

    setReg(ctx, 8, 0x708090u);
    setReg(ctx, 9, 0x40802u);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x10u, 8u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {

        ret(ctx, 0);
        return;
    }
    g.st32(gp - 0x7408, 1);
    ret(ctx, 1);
}
} // namespace fn_002df4b8

// ===== 0x2DF508 Release708090 (was 002df508_Release708090.cpp) =====
// 0x2DF508 Release708090 (...): calls 0x2E0B40(0x708090) (a static object), then clears the word at gp-0x7408; returns its v0
#include "decomp_d.h"
namespace fn_002df508 {
PS2X_DECOMP(0x2DF508, Release708090, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E0B40u, {0x708090u});
    g.st32(reg(ctx, 28) - 0x7408, 0);
    ret(ctx, r);
}
} // namespace fn_002df508

// ===== 0x2DF538 SetField4 (was 002df538_SetField4.cpp) =====
// 0x2DF538 SetField4 (obj, value): 0x2DF608(obj, value), then obj->+4 = value and clears bit 2 of obj->+8; returns obj
#include "decomp_d.h"
namespace fn_002df538 {
PS2X_DECOMP(0x2DF538, SetField4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2DF608u, {obj, value});
    const uint32_t flags = g.ld32(obj + 8) & ~2u;
    g.st32(obj + 4, value);
    g.st32(obj + 8, flags);
    ret(ctx, obj);
}
} // namespace fn_002df538

// ===== 0x2DF588 SetField0 (was 002df588_SetField0.cpp) =====
// 0x2DF588 SetField0 (obj, value): 0x2DF668(obj, value), then obj->+0 = value and clears bit 1 of obj->+8; returns obj
#include "decomp_d.h"
namespace fn_002df588 {
PS2X_DECOMP(0x2DF588, SetField0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2DF668u, {obj, value});
    const uint32_t flags = g.ld32(obj + 8) & ~1u;
    g.st32(obj + 0, value);
    g.st32(obj + 8, flags);
    ret(ctx, obj);
}
} // namespace fn_002df588

// ===== 0x2DF5D8 Call2DF668Then2DF608 (was 002df5d8_Call2DF668Then2DF608.cpp) =====
// 0x2DF5D8 Call2DF668Then2DF608 (obj): 0x2DF668(obj), then 0x2DF608(obj); returns obj
#include "decomp_d.h"
namespace fn_002df5d8 {
PS2X_DECOMP(0x2DF5D8, Call2DF668Then2DF608, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2DF668u);
    jal(rdram, ctx, runtime, 0x2DF608u, {obj});
    ret(ctx, obj);
}
} // namespace fn_002df5d8

// ===== 0x2DF608 ReleaseField4 (was 002df608_ReleaseField4.cpp) =====
// 0x2DF608 ReleaseField4 (obj): when obj->+4 is set and bit 1 of obj->+8 says it is owned, 0x2DC200(it) and clears that bit;
// returns obj
#include "decomp_d.h"
namespace fn_002df608 {
PS2X_DECOMP(0x2DF608, ReleaseField4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = g.ld32(obj + 4);
    if (p != 0 && (g.ld32(obj + 8) & 2u) != 0)
    {
        jal(rdram, ctx, runtime, 0x2DC200u, {p});
        g.st32(obj + 8, g.ld32(obj + 8) & ~2u);
    }
    ret(ctx, obj);
}
} // namespace fn_002df608

// ===== 0x2DF668 ReleaseField0 (was 002df668_ReleaseField0.cpp) =====
// 0x2DF668 ReleaseField0 (obj): when obj->+0 is set and bit 0 of obj->+8 says it is owned, gives it back to the pool 0x708090
// (0x2E07A8) and clears that bit; returns obj
#include "decomp_d.h"
namespace fn_002df668 {
PS2X_DECOMP(0x2DF668, ReleaseField0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = g.ld32(obj);
    if (p != 0 && (g.ld32(obj + 8) & 1u) != 0)
    {
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708090u, p});
        g.st32(obj + 8, g.ld32(obj + 8) & ~1u);
    }
    ret(ctx, obj);
}
} // namespace fn_002df668

// ===== 0x2DF6C8 Clear12 (was 002df6c8_Clear12.cpp) =====
// 0x2DF6C8 Clear12(p): zeroes 3 words (+8, +4, +0); returns p.
#include "ps2x_decomp.h"
namespace fn_002df6c8 {
PS2X_DECOMP(0x2DF6C8, Clear12, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    g.st32(p + 8, 0);
    g.st32(p + 4, 0);
    g.st32(p + 0, 0);
    ret(ctx, p);
}
} // namespace fn_002df6c8

// ===== 0x2DF6E0 CopyGuid (was 002df6e0_CopyGuid.cpp) =====
// 0x2DF6E0 CopyGuid (src, dst, swap): copies a 16-byte id; with swap the first three fields (4, 2, 2 bytes) are written
// through 0x2E1070 (a cursor on its 0x60-byte frame, it swaps their bytes) and the last 8 bytes copied after them,
// then the 16 bytes go to dst. Returns src
#include "decomp_d.h"
namespace fn_002df6e0 {
PS2X_DECOMP(0x2DF6E0, CopyGuid, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    if (arg(ctx, 2) == 0 && reg64(ctx, 6) == 0)
    {
        const uint64_t lo = g.ldu64(src), hi = g.ldu64(src + 8);
        g.stu64(dst, lo);
        g.stu64(dst + 8, hi);
        ret(ctx, src);
        return;
    }
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0), cur = sp + 0x10;
    g.st32(cur, sp);
    jal(rdram, ctx, runtime, 0x2E1070u, {cur, src, 4u});
    jal(rdram, ctx, runtime, 0x2E1070u, {cur, src + 4, 2u});
    jal(rdram, ctx, runtime, 0x2E1070u, {cur, src + 6, 2u});
    g.stu64(g.ld32(cur), g.ldu64(src + 8));
    const uint64_t lo = g.ldu64(sp), hi = g.ldu64(sp + 8);
    g.stu64(dst, lo);
    g.stu64(dst + 8, hi);
    ret(ctx, src);
}
} // namespace fn_002df6e0

// ===== 0x2DF7B8 UpdateVoices (was 002df7b8_UpdateVoices.cpp) =====
// 0x2DF7B8 UpdateVoices(): the sound system's per-frame voice update. With an output device (gp-0x73F0) it first
// copies the listener (0x2D9EC8(device, 1, 2, 0): its position +0x40..+0x4B to 0x6843E0, its +0x7C to gp-0x73E0),
// then walks the playing list at gp-0x6FD0 (next +0), counting the channels the voices use (+0x10) against the
// limit gp-0x73E4 - gp-0x73EC:
//  - a voice over the limit that has no channel (+8) gets one (0x2D9EC8(device, 4, 2, 0)) set up from it: the
//    sound +0x28 (9), volume +0x14 (4), pitch +0x18 (5), loop bit 2 of +0xC (8), the position +0x20 (7) unless
//    bit 3 (streamed) is set, +0x1C (10), the two vectors +0x30 / +0x3C (0, 1), +0x48 / +0x4C / +0x60 (2, 3, 11),
//    and then started (6 = 1);
//  - one within the limit with a channel gives it up (bit 4: 0x2E04F8; else its position is read back, 0x2D9E38(7)
//    unless streamed, stopped 0x2D9C40(6) / 0x2D9CF0(9), the channel cleared and the time gp-0x73DC kept in +0x2C);
//    when playing and not streamed (bits 0 and 3 of +0xC) its position +0x20 moves on by the time since +0x2C times
//    the volume / 1000, against the sound's length (0x2DDB40): wrapped round when it loops (bit 2), else the voice
//    ends (0x2E04F8, channel cleared).
// Setters: 0x2D9BE8 vector, 0x2D9C40 / 0x2D9CF0 / 0x2D9C98 word, 0x2D9D48 float (in f12).
// 0x60-byte frame: ra +0, s4..s0 +0x10..+0x50.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002df7b8 {
PS2X_DECOMP(0x2DF7B8, UpdateVoices, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], 10 * sizeof(uint64_t));
    const int slotOf[5] = {0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s4
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], saved, 10 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto set4 = [&](uint32_t target, uint32_t channel, uint32_t what, uint32_t mode, uint32_t value) {
        setReg(ctx, 4, channel);
        setReg(ctx, 5, what);
        setReg(ctx, 6, mode);
        setReg(ctx, 7, value);
        return fn(target);
    };
    const auto setFloat = [&](uint32_t channel, uint32_t what, float value) {
        ctx->f[12] = value;
        setReg(ctx, 4, channel);
        setReg(ctx, 5, what);
        setReg(ctx, 6, 1);
        fn(0x2D9D48u);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t list = gp - 0x6FD0u, now = gp - 0x73DCu;
    if (g.ld32(gp - 0x73F0u) == 0)
        return finish();
    // the listener
    if (const uint32_t listener = static_cast<uint32_t>(set4(0x2D9EC8u, g.ld32(gp - 0x73F0u), 1, 2, 0)); listener != 0)
    {
        const uint64_t first = g.ld64(listener + 0x40u);
        const uint32_t third = g.ld32(listener + 0x48u);
        g.st64(0x6843E0u, first);
        g.st32(0x6843E8u, third);
        setReg64(ctx, 4, first);
        setReg(ctx, 5, third);
        setReg(ctx, 7, 0x6843E0u);
        ctx->f[0] = g.ldf(listener + 0x7Cu);
        g.stf(gp - 0x73E0u, ctx->f[0]);
    }
    uint32_t used = 0; // s3
    for (uint32_t voice = g.ld32(list); voice != list;)
    {
        const uint32_t next = g.ld32(voice);
        uint32_t channel = g.ld32(voice + 8u);
        const int32_t limit = static_cast<int32_t>(g.ld32(gp - 0x73E4u) - g.ld32(gp - 0x73ECu));
        if (static_cast<int32_t>(used) < limit)
        {
            const uint32_t flags = g.ld32(voice + 0xCu);
            if (flags & 0x10u)
            {
                setReg(ctx, 4, voice);
                fn(0x2E04F8u);
            }
            else if (channel != 0)
            {
                uint32_t position;
                if (flags & 8u)
                    position = g.ld32(voice + 0x24u);
                else
                    position = static_cast<uint32_t>(set4(0x2D9E38u, channel, 7, 2, 0));
                g.st32(voice + 0x20u, position);
                set4(0x2D9C40u, channel, 6, 1, 0);
                set4(0x2D9CF0u, channel, 9, 1, 0);
                g.st32(voice + 8u, 0);
                g.st32(voice + 0x2Cu, g.ld32(now));
            }
            // playing, not streamed: move the position on
            if ((g.ld32(voice + 0xCu) & 9u) == 1u)
            {
                const uint32_t sound = g.ld32(voice + 0x28u);
                setReg(ctx, 4, sound + 0x10u);
                setReg(ctx, 5, g.ld32(sound + 0x18u));
                const uint64_t length = fn(0x2DDB40u);
                setReg64(ctx, 5, length); // a1 as the game keeps it
                const uint32_t elapsed = g.ld32(now) - g.ld32(voice + 0x2Cu);
                float time;
                if (static_cast<int32_t>(elapsed) >= 0)
                    time = cvtsw(static_cast<int32_t>(elapsed));
                else
                {
                    time = cvtsw(static_cast<int32_t>((elapsed >> 1) | (elapsed & 1u)));
                    time = add_s(time, time);
                }
                ctx->f[0] = div_s(mul_s(time, g.ldf(voice + 0x14u)), fbits(0x447A0000u)); // / 1000
                const uint32_t position = g.ld32(voice + 0x20u) + static_cast<uint32_t>(cvtws(ctx->f[0]));
                g.st32(voice + 0x20u, position);
                if (!(sext(position) < length))
                {
                    if (g.ld32(voice + 0xCu) & 4u)
                    {
                        uint32_t wrapped;
                        do
                        {
                            wrapped = g.ld32(voice + 0x20u) - static_cast<uint32_t>(length);
                            g.st32(voice + 0x20u, wrapped);
                        } while (!(sext(wrapped) < length));
                    }
                    else
                    {
                        setReg(ctx, 4, voice);
                        fn(0x2E04F8u);
                        g.st32(voice + 8u, 0);
                    }
                }
                g.st32(voice + 0x2Cu, g.ld32(now));
            }
        }
        else if (channel == 0)
        {
            channel = static_cast<uint32_t>(set4(0x2D9EC8u, g.ld32(gp - 0x73F0u), 4, 2, 0));
            g.st32(voice + 8u, channel);
            if (channel != 0)
            {
                set4(0x2D9CF0u, channel, 9, 1, g.ld32(voice + 0x28u));
                setFloat(channel, 4, g.ldf(voice + 0x14u));
                setFloat(channel, 5, g.ldf(voice + 0x18u));
                set4(0x2D9C40u, channel, 8, 1, (g.ld32(voice + 0xCu) >> 2) & 1u);
                if ((g.ld32(voice + 0xCu) & 8u) == 0)
                    set4(0x2D9C98u, channel, 7, 1, g.ld32(voice + 0x20u));
                setFloat(channel, 10, g.ldf(voice + 0x1Cu));
                set4(0x2D9BE8u, channel, 0, 1, voice + 0x30u);
                set4(0x2D9BE8u, channel, 1, 1, voice + 0x3Cu);
                setFloat(channel, 2, g.ldf(voice + 0x48u));
                setFloat(channel, 3, g.ldf(voice + 0x4Cu));
                setFloat(channel, 11, g.ldf(voice + 0x60u));
                set4(0x2D9C40u, channel, 6, 1, 1);
            }
        }
        used += g.ld32(voice + 0x10u);
        voice = next;
    }
    finish();
}
} // namespace fn_002df7b8

// ===== 0x2DFB18 BuildItemTree2DFB18 (was 002dfb18_BuildItemTree2DFB18.cpp) =====
// 0x2DFB18 BuildItemTree2DFB18 (owner, items, count): looks up the two templates 0x6AF3D0 and 0x6AF220 (0x2DB348), allocates one buffer
// (0x2DC1D8(.., 0x3080D)) big enough for a root, count item nodes and a count-word array, and builds the root from
// owner (0x2D9990(owner, template1, ctx)) and one node per items[i] (template2) with the stack context {2, 0, 0, the
// callback 0x2E05F0, &next, current}. Globals: gp-0x73F0 root, gp-0x6FC8 the node array, gp-0x73EC count, gp-0x73F4 = 1
// on success, after which the root is handed (0x2D9CF0(root, 5, 1, {count, array})). If the root fails the buffer is freed
// (0x2DC200); if a node fails, the nodes built so far (newest first) and the root are released (0x2D9AD0(.., 0)) and the
// globals cleared, but the buffer is kept. Returns 1 on success, else 0
#include "decomp_d.h"
namespace fn_002dfb18 {
PS2X_DECOMP(0x2DFB18, BuildItemTree2DFB18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), items = arg(ctx, 1), count = arg(ctx, 2), gp = reg(ctx, 28);
    const Frame frame(ctx, 0xD0);
    const uint32_t rootTemplate = jal(rdram, ctx, runtime, 0x2DB348u, {0x6AF3D0u});
    const uint32_t itemTemplate = jal(rdram, ctx, runtime, 0x2DB348u, {0x6AF220u});
    const uint32_t itemPart = g.ld16(itemTemplate + 0x14) * 8 + g.ld16(itemTemplate + 0x16) * 8 + 0x28;
    const uint32_t size = (count + 1) * 0x18 + (g.ld16(rootTemplate + 0x14) * 8 + g.ld16(rootTemplate + 0x16) * 8 + 0x1C) + itemPart + count * 4;
    setReg(ctx, 6, itemPart); // left in a2 by the game's size sum
    const uint32_t buffer = jal(rdram, ctx, runtime, 0x2DC1D8u, {size, 0x3080Du});
    if (buffer == 0)
    {
        ret(ctx, 0);
        return;
    }
    // the build context: +0 2, +4 / +8 0, +0xC callback, +0x10 -> the next free byte (+0x20), +0x14 the current node
    const uint32_t build = frame.at(0x10), next = frame.at(0x30);
    g.st32(build + 8, 0);
    g.st32(build + 0, 2);
    g.st32(build + 4, 0);
    g.st32(next, buffer + 0x18);
    g.st32(build + 0xC, 0x2E05F0u);
    g.st32(build + 0x10, next);
    g.st32(build + 0x14, buffer);
    const uint32_t root = jal(rdram, ctx, runtime, 0x2D9990u, {owner, rootTemplate, build});
    g.st32(gp - 0x73F0, root);
    if (root == 0)
    {
        jal(rdram, ctx, runtime, 0x2DC200u, {buffer});
        ret(ctx, 0);
        return;
    }
    uint32_t node = g.ld32(next);
    g.st32(gp - 0x6FC8, node); // the node array
    node += count * 4;
    for (uint32_t i = 0; i < count; ++i)
    {
        g.st32(next, node + 0x18);
        g.st32(build + 0x14, node);
        const uint32_t made = jal(rdram, ctx, runtime, 0x2D9990u, {g.ld32(items + i * 4), itemTemplate, build});
        g.st32(g.ld32(gp - 0x6FC8) + i * 4, made);
        if (g.ld32(g.ld32(gp - 0x6FC8) + i * 4) == 0)
        {
            for (int32_t j = static_cast<int32_t>(i) - 1; j != -1; --j)
                jal(rdram, ctx, runtime, 0x2D9AD0u, {g.ld32(g.ld32(gp - 0x6FC8) + j * 4), 0});
            jal(rdram, ctx, runtime, 0x2D9AD0u, {g.ld32(gp - 0x73F0), 0});
            g.st32(gp - 0x73EC, 0);
            g.st32(gp - 0x73F0, 0); // the buffer is not freed here
            ret(ctx, 0);
            return;
        }
        node = g.ld32(next);
    }
    const uint32_t array = g.ld32(gp - 0x6FC8);
    g.st32(gp - 0x73F4, 1);
    g.st32(frame.at(0), count);
    g.st32(frame.at(4), array);
    g.st32(gp - 0x73EC, count);
    jal(rdram, ctx, runtime, 0x2D9CF0u, {g.ld32(gp - 0x73F0), 5, 1, frame.at(0)});
    ret(ctx, 1);
}
} // namespace fn_002dfb18

// ===== 0x2DFD58 Requeue2DFD58 (was 002dfd58_Requeue2DFD58.cpp) =====
// 0x2DFD58 Requeue2DFD58 (obj): when obj +0xC bit 0 is set: unlinks obj (+0 next, +4 prev), lets go of its owner +8 (0x2D9DC0(owner, 6,
// 2, 0) and, when that answers, 0x2D9C40(owner, 6, 1, 0); then 0x2D9CF0(owner, 9, 1, 0)), puts obj at the head of the
// list at gp-0x6FD8, takes it off the counters (gp-0x73E8 one less, gp-0x73E4 minus its weight +0x10), copies +0x24 to
// +0x20 and clears bits 0-1, +0x58 and +0x10. Then 0x2DFEF0(obj), sets bit 1 and the weight to the byte +0x1D of its
// template +0x28 (2 instead when the template's +0x54 bit 1 is set, 0x2D9DC0(gp-0x73F0 word, 3, 2, 0) answers 4 and that
// word's first pointer chain ends at 0x6AFE00), and counts it back in. Returns the weight
#include "decomp_d.h"
namespace fn_002dfd58 {
PS2X_DECOMP(0x2DFD58, Requeue2DFD58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28), list = gp - 0x6FD8, count = gp - 0x73E8, weight = gp - 0x73E4;
    if (g.ld32(obj + 0xC) & 1)
    {
        g.st32(g.ld32(obj + 4), g.ld32(obj + 0));
        g.st32(g.ld32(obj + 0) + 4, g.ld32(obj + 4));
        const uint32_t owner = g.ld32(obj + 8);
        if (owner != 0)
        {
            if (jal(rdram, ctx, runtime, 0x2D9DC0u, {owner, 6, 2, 0}) != 0)
                jal(rdram, ctx, runtime, 0x2D9C40u, {owner, 6, 1, 0});
            jal(rdram, ctx, runtime, 0x2D9CF0u, {owner, 9, 1, 0});
            g.st32(obj + 8, 0);
        }
        const uint32_t first = g.ld32(list);
        g.st32(obj + 4, list);
        g.st32(obj + 0, first);
        const uint32_t n = g.ld32(count);
        g.st32(g.ld32(list) + 4, obj);
        g.st32(list, obj);
        g.st32(count, n - 1);
        g.st32(weight, g.ld32(weight) - g.ld32(obj + 0x10));
        g.st32(obj + 0x20, g.ld32(obj + 0x24));
        g.st32(obj + 0xC, g.ld32(obj + 0xC) & 0xFFFFFFFCu);
        g.st32(obj + 0x58, 0);
        g.st32(obj + 0x10, 0);
    }
    jal(rdram, ctx, runtime, 0x2DFEF0u, {obj});
    const uint32_t flags = g.ld32(obj + 0xC);
    g.st32(obj + 0x10, 1);
    const uint32_t tmpl = g.ld32(obj + 0x28);
    g.st32(obj + 0xC, flags | 2);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x10, g.ld8(tmpl + 0x1D));
    if (g.ld32(tmpl + 0x54) & 2)
        if (jal(rdram, ctx, runtime, 0x2D9DC0u, {g.ld32(gp - 0x73F0), 3, 2, 0}) == 4 &&
            g.ld32(g.ld32(g.ld32(g.ld32(gp - 0x73F0)))) == 0x6AFE00u)
            g.st32(obj + 0x10, 2);
    const uint32_t w = g.ld32(obj + 0x10);
    g.st32(weight, g.ld32(weight) + w);
    g.st32(count, g.ld32(count) + 1);
    ret(ctx, w);
}
} // namespace fn_002dfd58

// ===== 0x2DFEF0 UpdateVoiceLevel (was 002dfef0_UpdateVoiceLevel.cpp) =====
// 0x2DFEF0 UpdateVoiceLevel(voice): works out a voice's level (+0x58) and moves it to its place in the playing list
// at gp-0x6FD0, kept in falling level order (next +0, prev +4). With a volume (+0x18) above 0 the level is the gain
// mixed with +0x50 by +0x54: gain * (1 - p) + +0x50 * p. The gain is 1, unless the sound is 3D (bit 1 of
// *(+0x28)+0x54): then it is 0 outside the maximum distance +0x4C from the listener (0x6843E0), 1 inside the minimum
// +0x48, else volume * (max - d) / ((d - min) * gp-0x73E0 + (max - min)); the distance d is a table square root
// (the mantissa's top bits index the halfwords at 0x684400, the exponent is halved). A voice already listed
// (bit 0 of +0xC) is walked next / prev until its neighbours bracket the level (2 and -1 past the ends); a new one
// is inserted before the first lower one. Bit 0 of +0xC is set; v0 is +0xC.
// 0x10-byte frame: the listener offset +0..+8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002dfef0 {
PS2X_DECOMP(0x2DFEF0, UpdateVoiceLevel, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = reg(ctx, 4);
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint32_t list = reg(ctx, 28) - 0x6FD0u;
    const uint32_t kListener = 0x6843E0u, kRootTable = 0x684400u;
    float f0;
    g.st32(voice + 0x58u, 0);
    const float volume = g.ldf(voice + 0x18u);
    f0 = volume;
    if (lt_s(g.ldf(voice + 0x58u), volume))
    {
        float gain = 1.0f; // f6
        if ((g.ld32(g.ld32(voice + 0x28u) + 0x54u) >> 1) & 1u)
        {
            const float maxDist = g.ldf(voice + 0x4Cu), minDist = g.ldf(voice + 0x48u);
            const float dy = sub_s(g.ldf(kListener + 4u), g.ldf(voice + 0x34u));
            const float dz = sub_s(g.ldf(kListener + 8u), g.ldf(voice + 0x38u));
            const float dx = sub_s(g.ldf(kListener), g.ldf(voice + 0x30u));
            g.stf(sp + 4u, dy);
            g.stf(sp + 8u, dz);
            g.stf(sp, dx);
            const float d2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
            if (!lt_s(d2, mul_s(maxDist, maxDist)))
                gain = 0.0f; // out of range
            else
            {
                uint32_t bits = std::bit_cast<uint32_t>(d2);
                if (!eq_s(d2, 0.0f)) // the table square root
                {
                    const uint32_t e = (bits >> 23) - 0x7Fu, mantissa = bits & 0x7FFFFFu;
                    const uint32_t m = (e & 1u) ? mantissa | 0x800000u : mantissa;
                    const uint32_t root = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(kRootTable + (m >> 16) * 2u))));
                    const uint32_t exp = static_cast<uint32_t>((static_cast<int32_t>(e << 16) >> 17) + 0x7F);
                    bits = root << 16 | exp << 23;
                }
                const float d = fbits(bits);
                if (lt_s(d, minDist))
                    gain = 1.0f;
                else
                {
                    const float range = sub_s(maxDist, minDist), over = sub_s(d, minDist);
                    gain = mul_s(div_s(sub_s(range, over), add_s(mul_s(over, g.ldf(reg(ctx, 28) - 0x73E0u)), range)), g.ldf(voice + 0x18u));
                }
            }
        }
        f0 = 0.0f;
        if (lt_s(0.0f, gain))
        {
            const float p = g.ldf(voice + 0x54u);
            f0 = p;
            g.stf(voice + 0x58u, add_s(mul_s(gain, sub_s(1.0f, p)), mul_s(g.ldf(voice + 0x50u), p)));
        }
    }
    const auto linkBefore = [&](uint32_t at) { // voice goes in front of at
        g.st32(voice, at);
        g.st32(voice + 4u, g.ld32(at + 4u));
        g.st32(g.ld32(at + 4u), voice);
        g.st32(at + 4u, voice);
    };
    if (g.ld32(voice + 0xCu) & 1u) // listed: walk to its place
    {
        const float level = g.ldf(voice + 0x58u);
        uint32_t at = voice;
        for (;;)
        {
            const uint32_t next = g.ld32(at), prev = g.ld32(at + 4u);
            const float above = next != list ? g.ldf(next + 0x58u) : 2.0f;
            f0 = prev != list ? g.ldf(prev + 0x58u) : -1.0f;
            if (lt_s(above, level))
                at = g.ld32(at);
            else if (lt_s(level, f0))
                at = g.ld32(at + 4u);
            else
                break;
        }
        if (at != voice)
        {
            g.st32(g.ld32(voice + 4u), g.ld32(voice)); // unlinked
            g.st32(g.ld32(voice) + 4u, g.ld32(voice + 4u));
            g.st32(voice + 4u, g.ld32(at + 4u));
            g.st32(voice, at);
            g.st32(g.ld32(at + 4u), voice);
            g.st32(at + 4u, voice);
        }
    }
    else
    {
        g.st32(g.ld32(voice + 4u), g.ld32(voice));
        g.st32(g.ld32(voice) + 4u, g.ld32(voice + 4u));
        uint32_t at = g.ld32(list);
        const float level = g.ldf(voice + 0x58u);
        while (at != list)
        {
            f0 = g.ldf(at + 0x58u);
            if (lt_s(level, f0))
                break;
            at = g.ld32(at);
        }
        linkBefore(at); // before the first lower one, or at the end
    }
    g.st32(voice + 0xCu, g.ld32(voice + 0xCu) | 1u);
    ctx->f[0] = f0;
    setReg(ctx, 2, g.ld32(voice + 0xCu));
    retVoid(ctx);
}
} // namespace fn_002dfef0

// ===== 0x2E01A8 LinkIntoGpList6FD8 (was 002e01a8_LinkIntoGpList6FD8.cpp) =====
// 0x2E01A8 LinkIntoGpList6FD8(obj): puts obj (links at +0x40/+0x44) at the front of the list at gp-0x6FD8 and clears
// bit 0 of obj+0x4C; returns 1.
#include "ps2x_decomp.h"
namespace fn_002e01a8 {
PS2X_DECOMP(0x2E01A8, LinkIntoGpList6FD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x40, 0);
    const uint32_t t1 = g.ld32(gp - 0x6FD8);
    g.st32(obj + 0x40, t1);
    g.st32(obj + 0x44, gp - 0x6FD8);
    const uint32_t t2 = g.ld32(gp - 0x6FD8);
    g.st32(t2 + 4, obj + 0x40);
    g.st32(gp - 0x6FD8, obj + 0x40);
    const uint32_t t3 = g.ld32(obj + 0x4C) & 0xFFFFFFFEu;
    g.st32(obj + 0x4C, t3);
    ret(ctx, 1);
}
} // namespace fn_002e01a8

// ===== 0x2E01F0 SetVoiceState (was 002e01f0_SetVoiceState.cpp) =====
// 0x2E01F0 SetVoiceState (voice, state): 0 starts it (0x2DFD58), 2 stops it when active (flag 1 of +0xC, 0x2DFEF0), 1 releases an
// active voice: off its list (+0 next, +4 prev), its owner (+8) told (0x2D9DC0(owner, 6, 2, 0), then 0x2D9C40(owner, 6, 1,
// 0) when that gives non-zero, and 0x2D9CF0(owner, 9, 1, 0)) and dropped, back on the free list at gp-0x6FD8 (one fewer
// in use at gp-0x73E8, its size +0x10 taken off gp-0x73E4), +0x20 = +0x24, flags 1 and 2 cleared, +0x10 and +0x58 cleared
#include "decomp_d.h"
namespace fn_002e01f0 {
PS2X_DECOMP(0x2E01F0, SetVoiceState, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t v64 = reg64(ctx, 4), state = reg64(ctx, 5);
    const uint32_t v = static_cast<uint32_t>(v64), gp = 0x6BB070u;
    if (state == 0)
    {
        setReg(ctx, 2, 2);
        setReg64(ctx, 4, v64);
        jal(rdram, ctx, runtime, 0x2DFD58u);
        retVoid(ctx);
        return;
    }
    if (state == 2)
    {
        const uint32_t active = g.ld32(v + 0xC) & 1;
        setReg(ctx, 2, active);
        if (active != 0)
        {
            setReg64(ctx, 4, v64);
            jal(rdram, ctx, runtime, 0x2DFEF0u);
        }
        retVoid(ctx);
        return;
    }
    if (state != 1)
    {
        ret(ctx, 2);
        return;
    }
    if ((g.ld32(v + 0xC) & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(v + 4), g.ld32(v));
    g.st32(g.ld32(v) + 4, g.ld32(v + 4));
    const uint32_t owner = g.ld32(v + 8);
    setReg(ctx, 4, owner);
    if (owner != 0)
    {
        jal(rdram, ctx, runtime, 0x2D9DC0u, {owner, 6, 2, 0});
        if (reg64(ctx, 2) != 0)
            jal(rdram, ctx, runtime, 0x2D9C40u, {owner, 6, 1, 0});
        jal(rdram, ctx, runtime, 0x2D9CF0u, {owner, 9, 1, 0});
    }
    g.st32(v + 8, 0);
    const uint32_t head = gp - 0x6FD8u;
    const uint32_t first = g.ld32(head);
    g.st32(v + 4, head);
    g.st32(v, first);
    const uint32_t used = g.ld32(gp - 0x73E8u);
    const uint32_t now = g.ld32(head);
    const uint32_t bytes = g.ld32(gp - 0x73E4u);
    g.st32(now + 4, v);
    g.st32(head, v);
    g.st32(gp - 0x73E8u, used - 1);
    const uint32_t size = g.ld32(v + 0x10), flags = g.ld32(v + 0xC), reset = g.ld32(v + 0x24);
    g.st32(gp - 0x73E4u, bytes - size);
    g.st32(v + 0x20, reset);
    g.st32(v + 0xC, flags & 0xFFFFFFFCu);
    g.st32(v + 0x10, 0);
    g.st32(v + 0x58, 0);
    ret(ctx, flags & 0xFFFFFFFCu);
}
} // namespace fn_002e01f0

// ===== 0x2E0330 InitLists6FD0 (was 002e0330_InitLists6FD0.cpp) =====
// 0x2E0330 InitLists6FD0 (): sets the word at gp-0x73F8 to 1, makes the rings at gp-0x6FD0 and gp-0x6FD8 empty (both links to
// themselves), then calls 0x2E1DA8(gp-0x6FD0); returns 1
#include "decomp_d.h"
namespace fn_002e0330 {
PS2X_DECOMP(0x2E0330, InitLists6FD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t first = gp - 0x6FD0, second = gp - 0x6FD8;
    g.st32(gp - 0x73F8, 1);
    g.st32(gp - 0x6FCC, first);
    g.st32(gp - 0x6FD0, first);
    g.st32(gp - 0x6FD4, second);
    g.st32(gp - 0x6FD8, second);
    jal(rdram, ctx, runtime, 0x2E1DA8u, {first});
    ret(ctx, 1);
}
} // namespace fn_002e0330

// ===== 0x2E0370 Call2E1D68AndClear73F8 (was 002e0370_Call2E1D68AndClear73F8.cpp) =====
// 0x2E0370 Call2E1D68AndClear73F8 (...): calls 0x2E1D68 with the same arguments, then clears the word at gp-0x73F8; returns its v0
#include "decomp_d.h"
namespace fn_002e0370 {
PS2X_DECOMP(0x2E0370, Call2E1D68AndClear73F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E1D68u);
    g.st32(reg(ctx, 28) - 0x73F8, 0);
    ret(ctx, r);
}
} // namespace fn_002e0370

// ===== 0x2E0390 AdvanceSoundClock (was 002e0390_AdvanceSoundClock.cpp) =====
// 0x2E0390 AdvanceSoundClock (): now = 0x2E3568() and rate = 0x2E3578(); the ticks since the last call (gp-0x73D8; one less when the counter
// wrapped) over the rate, times 1000, are added (truncated) to the millisecond count at gp-0x73DC, which it returns
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e0390 {
PS2X_DECOMP(0x2E0390, AdvanceSoundClock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t now = jal(rdram, ctx, runtime, 0x2E3568u);
    const uint32_t rate = jal(rdram, ctx, runtime, 0x2E3578u);
    const uint32_t last = g.ld32(0x6BB070u - 0x73D8u);
    const uint32_t ticks = now < last ? (now - 1) - last : now - last;
    float t, r;
    if (static_cast<int32_t>(ticks) >= 0)
        t = cvtsw(static_cast<int32_t>(ticks));
    else
    {
        const float half = cvtsw(static_cast<int32_t>((ticks >> 1) | (ticks & 1u)));
        t = add_s(half, half);
    }
    if (static_cast<int32_t>(rate) >= 0)
        r = cvtsw(static_cast<int32_t>(rate));
    else
    {
        const float half = cvtsw(static_cast<int32_t>((rate >> 1) | (rate & 1u)));
        r = add_s(half, half);
    }
    const float seconds = div_s(t, r);
    const uint32_t ms = g.ld32(0x6BB070u - 0x73DCu);
    g.st32(0x6BB070u - 0x73D8u, now);
    ctx->f[0] = mul_s(seconds, 1000.0f);
    const uint32_t total = ms + static_cast<uint32_t>(cvtws(ctx->f[0]));
    g.st32(0x6BB070u - 0x73DCu, total);
    ret(ctx, total);
}
} // namespace fn_002e0390

// ===== 0x2E0460 StopAllSoundChannels (was 002e0460_StopAllSoundChannels.cpp) =====
// 0x2E0460 StopAllSoundChannels (): 0x2D9CF0(main, 5, 1, 0) on the main channel at gp-0x73F0, 0x2D9AD0(ch, 0) on each of the gp-0x73EC
// channels in the table at gp-0x6FC8 and then on the main one, 0x2DC200(main); clears gp-0x73F4 and the count
#include "decomp_d.h"
namespace fn_002e0460 {
PS2X_DECOMP(0x2E0460, StopAllSoundChannels, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x2D9CF0u, {g.ld32(0x6BB070u - 0x73F0u), 5u, 1u, 0u});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(0x6BB070u - 0x73ECu)); ++i)
    {
        const uint32_t table = g.ld32(0x6BB070u - 0x6FC8u);
        // the game keeps the slot address in v0 and the table in v1 across the call; neither is an argument
        jal(rdram, ctx, runtime, 0x2D9AD0u, {g.ld32(table + i * 4), 0u});
    }
    const uint32_t mainCh = g.ld32(0x6BB070u - 0x73F0u);
    jal(rdram, ctx, runtime, 0x2D9AD0u, {mainCh, 0u});
    jal(rdram, ctx, runtime, 0x2DC200u, {mainCh});
    g.st32(0x6BB070u - 0x73F4u, 0);
    g.st32(0x6BB070u - 0x73ECu, 0);
    retVoid(ctx);
}
} // namespace fn_002e0460

// ===== 0x2E04F8 ReleaseSoundVoice (was 002e04f8_ReleaseSoundVoice.cpp) =====
// 0x2E04F8 ReleaseSoundVoice (v): only for an active voice (flag 1 of +0xC; else 0): unlinks it (+0 next, +4 prev); its channel +8 (when set)
// is stopped (0x2D9DC0(ch, 6, 2, 0), then 0x2D9C40(ch, 6, 1, 0) when that was set, and 0x2D9CF0(ch, 9, 1, 0)) and cleared;
// the voice goes on the free list at gp-0x6FD8, the active count gp-0x73E8 drops by one and the used memory gp-0x73E4 by
// +0x10; flags lose bits 0-1, +0x20 = +0x24, +0x10 and +0x58 are cleared; returns the new flags
#include "decomp_d.h"
namespace fn_002e04f8 {
PS2X_DECOMP(0x2E04F8, ReleaseSoundVoice, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0), list = 0x6BB070u - 0x6FD8u;
    if ((g.ld32(v + 0xC) & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(v + 4), g.ld32(v));
    g.st32(g.ld32(v) + 4, g.ld32(v + 4));
    const uint32_t ch = g.ld32(v + 8);
    if (ch != 0)
    {
        jal(rdram, ctx, runtime, 0x2D9DC0u, {ch, 6u, 2u, 0u});
        if (reg64(ctx, 2) != 0)
            jal(rdram, ctx, runtime, 0x2D9C40u, {ch, 6u, 1u, 0u});
        jal(rdram, ctx, runtime, 0x2D9CF0u, {ch, 9u, 1u, 0u});
        g.st32(v + 8, 0);
    }
    const uint32_t first = g.ld32(list);
    g.st32(v + 4, list);
    g.st32(v, first);
    const uint32_t active = g.ld32(0x6BB070u - 0x73E8u);
    const uint32_t head = g.ld32(list);
    const uint32_t used = g.ld32(0x6BB070u - 0x73E4u);
    g.st32(head + 4, v);
    g.st32(list, v);
    g.st32(0x6BB070u - 0x73E8u, active - 1);
    const uint32_t size = g.ld32(v + 0x10), flags = g.ld32(v + 0xC), reset = g.ld32(v + 0x24);
    g.st32(0x6BB070u - 0x73E4u, used - size);
    g.st32(v + 0x20, reset);
    g.st32(v + 0xC, flags & 0xFFFFFFFCu);
    g.st32(v + 0x10, 0);
    g.st32(v + 0x58, 0);
    ret(ctx, flags & 0xFFFFFFFCu);
}
} // namespace fn_002e04f8

// ===== 0x2E05F0 AddToCounter (was 002e05f0_AddToCounter.cpp) =====
// 0x2E05F0 AddToCounter (amount, &counter): *counter += amount; v0 = the old value
#include "decomp_d.h"
namespace fn_002e05f0 {
PS2X_DECOMP(0x2E05F0, AddToCounter, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t counter = arg(ctx, 1);
    const uint32_t old = g.ld32(counter);
    g.st32(counter, old + arg(ctx, 0));
    ret(ctx, old);
}
} // namespace fn_002e05f0

// ===== 0x2E0600 PoolAlloc2E0600 (was 002e0600_PoolAlloc2E0600.cpp) =====
// 0x2E0600 PoolAlloc2E0600 (pool, heap): takes a free item from a block pool (see CreatePool2E09C0). Each block on the ring +0x10 has an
// in-use bitmap at +8 (bit 7 of byte 0 = item 0) and its items after it, aligned to +0xC, +0 bytes each; full bytes are
// skipped 8 items at a time, a block's +4 items are counted down as used bits are passed. The first free bit is set and
// its item returned. With none free a new block (items * size + 8 + bitmap + align bytes from 0x2DC1D8(.., heap), 0
// when that fails) goes on the front of the ring with item 0 taken. The scan's a2, a3 and t0-t3 reach 0x2DC1D8 as the
// game leaves them
#include "decomp_d.h"
namespace fn_002e0600 {
PS2X_DECOMP(0x2E0600, PoolAlloc2E0600, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), heap = arg(ctx, 1), ring = pool + 0x10;
    const uint32_t mapBytes = g.ld32(pool + 8);
    uint32_t found = 0;
    for (uint32_t block = g.ld32(ring); block != ring && found == 0; block = g.ld32(block))
    {
        uint32_t left = g.ld32(pool + 4); // items not yet passed (t1)
        setReg(ctx, 9, left);
        if (mapBytes == 0)
            continue;
        const uint32_t data = block + 8 + mapBytes; // the items start here, before aligning (a2)
        setReg(ctx, 6, data);
        uint32_t at = block + 8; // bitmap byte (t3)
        setReg(ctx, 11, at);
        for (uint32_t i = 0; i < mapBytes; ++i)
        {
            const uint32_t bits = g.ld8(at);
            setReg(ctx, 10, bits);
            if (bits == 0xFF)
            {
                left -= 8;
                setReg(ctx, 9, left);
            }
            else
            {
                uint32_t bit = 0;
                setReg(ctx, 8, bit);
                if (left != 0)
                    for (;;)
                    {
                        const uint32_t mask = (0x80u >> bit) & 0xFF;
                        setReg(ctx, 7, mask);
                        if ((bits & mask) == 0)
                        {
                            g.st8(at, static_cast<uint8_t>(g.ld8(at) | mask));
                            const uint32_t offset = (i * 8 + bit) * g.ld32(pool + 0), align = g.ld32(pool + 0xC);
                            found = ((data + align - 1) & (0u - align)) + offset;
                            break;
                        }
                        ++bit;
                        --left;
                        setReg(ctx, 8, bit);
                        setReg(ctx, 9, left);
                        if (bit >= 8 || left == 0)
                            break;
                    }
            }
            if (found != 0)
                break;
            setReg(ctx, 11, ++at);
        }
    }
    if (found != 0)
    {
        ret(ctx, found);
        return;
    }
    const uint32_t bytes = g.ld32(pool + 4) * g.ld32(pool + 0) + 8 + mapBytes + g.ld32(pool + 0xC);
    const uint32_t block = jal(rdram, ctx, runtime, 0x2DC1D8u, {bytes, heap});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {block + 8, 0, mapBytes});
    const uint32_t first = g.ld32(ring);
    g.st32(block + 4, ring);
    g.st32(block + 0, first);
    g.st32(g.ld32(ring) + 4, block);
    g.st32(ring, block);
    g.st8(block + 8, 0x80);
    const uint32_t align = g.ld32(pool + 0xC);
    ret(ctx, (block + mapBytes + 8 + align - 1) & (0u - align));
}
} // namespace fn_002e0600

// ===== 0x2E07A8 FreePoolBlock (was 002e07a8_FreePoolBlock.cpp) =====
// 0x2E07A8 FreePoolBlock (pool, block): finds the chunk holding block (ring at pool+0x10; each chunk has a bitmap of +8 bytes at +8 and
// its blocks after it, +4 per chunk, +0 bytes each), clears the block's bit and moves the chunk to the front of the ring;
// with flag 2 of +0x18 a chunk left with no blocks in use is freed (0x2DC200) instead, unless it is the only one
#include "decomp_d.h"
namespace fn_002e07a8 {
PS2X_DECOMP(0x2E07A8, FreePoolBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t pool64 = reg64(ctx, 4);
    const uint32_t pool = static_cast<uint32_t>(pool64), block = arg(ctx, 1);
    const uint32_t head = pool + 0x10;
    const uint32_t mapBytes = g.ld32(pool + 8);
    uint32_t chunk = g.ld32(head);
    if (chunk == head)
    {
        retVoid(ctx); // v0 is left as it came in
        return;
    }
    for (; chunk != head; chunk = g.ld32(chunk))
    {
        const uint32_t data = chunk + mapBytes + 8;
        if (block < data)
            continue;
        const uint32_t size = g.ld32(pool);
        if (g.ld32(pool + 4) * size + data < block)
            continue;
        // a zero block size would hit the game's break 7 (divide by zero) trap; the divide gives 0xFFFFFFFF
        const uint32_t index = size != 0 ? (block - data) / size : 0xFFFFFFFFu;
        const uint32_t map = chunk + 8, at = map + (index >> 3);
        g.st8(at, static_cast<uint8_t>(g.ld8(at) & ~((0x80u >> (index & 7)) & 0xFFu)));
        g.st32(g.ld32(chunk + 4), g.ld32(chunk));
        g.st32(g.ld32(chunk) + 4, g.ld32(chunk + 4));
        const uint32_t first = g.ld32(head);
        bool keep = true;
        if (first != head && (g.ld32(pool + 0x18) & 2) != 0)
        {
            uint32_t used = 0, i = 0;
            for (; i < mapBytes; i++)
                used += g.ld8(map + i);
            if (used == 0)
            {
                keep = false;
                setReg(ctx, 4, chunk);
                setReg(ctx, 5, i);
                setReg(ctx, 6, (index >> 3) << 3);
                setReg(ctx, 7, chunk);
                setReg64(ctx, 8, pool64);
                setReg(ctx, 9, head);
                setReg(ctx, 10, mapBytes);
                setReg(ctx, 11, map);
                jal(rdram, ctx, runtime, 0x2DC200u);
            }
        }
        if (keep)
        {
            g.st32(chunk, first);
            g.st32(chunk + 4, head);
            const uint32_t now = g.ld32(head);
            g.st32(now + 4, chunk);
            g.st32(head, chunk);
            setReg(ctx, 2, now);
        }
        retVoid(ctx);
        return;
    }
    ret(ctx, mapBytes + 8);
}
} // namespace fn_002e07a8

// ===== 0x2E08F0 InitPool24 (was 002e08f0_InitPool24.cpp) =====
// 0x2E08F0 InitPool24 (): makes the ring at gp-0x6FC0 empty and sets the flag at gp-0x73D4, then p = 0x2E09C0(0x24, 0x10, 0x40, 0,
// t0 = 0x7080B8, t1 = 0x40800) goes to gp-0x73D0; on success takes p's own node (+0x1C / +0x20) out of its list and
// returns 1; else clears the flag and returns 0
#include "decomp_d.h"
namespace fn_002e08f0 {
PS2X_DECOMP(0x2E08F0, InitPool24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FC0;
    g.st32(head + 4, head);
    g.st32(gp - 0x73D4, 1);
    g.st32(head, head);
    setReg(ctx, 8, 0x7080B8u);
    setReg(ctx, 9, 0x40800u);
    const uint32_t pool = jal(rdram, ctx, runtime, 0x2E09C0u, {0x24u, 0x10u, 0x40u, 0u});
    const uint64_t pool64 = reg64(ctx, 2);
    g.st32(gp - 0x73D0, pool);
    if (pool64 == 0)
    {
        g.st32(gp - 0x73D4, 0);
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(pool + 0x20), g.ld32(pool + 0x1C));
    g.st32(g.ld32(pool + 0x1C) + 4, g.ld32(pool + 0x20));
    ret(ctx, 1);
}
} // namespace fn_002e08f0

// ===== 0x2E0970 FreeAllInRing6FC0 (was 002e0970_FreeAllInRing6FC0.cpp) =====
// 0x2E0970 FreeAllInRing6FC0 (): frees every node of the ring at gp-0x6FC0 with 0x2E0B40(node - 0x1C) until it is empty, then
// 0x2E0B40(the word at gp-0x73D0) and clears gp-0x73D0 and gp-0x73D4
#include "decomp_d.h"
namespace fn_002e0970 {
PS2X_DECOMP(0x2E0970, FreeAllInRing6FC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FC0;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2E0B40u, {node - 0x1C});
    jal(rdram, ctx, runtime, 0x2E0B40u, {g.ld32(gp - 0x73D0)});
    g.st32(gp - 0x73D0, 0);
    g.st32(gp - 0x73D4, 0);
    retVoid(ctx);
}
} // namespace fn_002e0970

// ===== 0x2E09C0 CreatePool2E09C0 (was 002e09c0_CreatePool2E09C0.cpp) =====
// 0x2E09C0 CreatePool2E09C0 (size, itemSize, align, blocks, pool, heap): sets up a block pool. Without `pool` it allocates its 0x24-byte header
// (from the allocator at gp-0x73D0 through 0x2E0600(.., 0x30800) when there is one, else 0x2DC1D8(0x24, heap)); type
// +0x18 = 2 then, 3 for a given one. +0 the size rounded up to align (0 counts as 1), +4 itemSize, +8 (itemSize + 7) / 8
// (bytes of the in-use bitmap), +0xC align, +0x10 / +0x14 an empty block ring. Then `blocks` blocks of bitmap + size *
// itemSize + 8 (+ align) bytes from 0x2DC1D8 are put on the ring and their bitmaps cleared (0x3124F4 = memset); when one
// fails the pool is destroyed (0x2E0C00) and 0 returned. Finally the pool goes onto the global list at gp-0x6FC0
#include "decomp_d.h"
namespace fn_002e09c0 {
PS2X_DECOMP(0x2E09C0, CreatePool2E09C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t pool = arg(ctx, 4);
    const uint32_t size = arg(ctx, 0), itemSize = arg(ctx, 1), heap = arg(ctx, 5);
    const uint32_t align = arg(ctx, 2) != 0 ? arg(ctx, 2) : 1;
    uint32_t blocks = arg(ctx, 3);
    const uint32_t gp = reg(ctx, 28);
    uint32_t type = 3;
    if (pool == 0)
    {
        const uint32_t allocator = g.ld32(gp - 0x73D0);
        if (allocator != 0)
            pool = jal(rdram, ctx, runtime, 0x2E0600u, {allocator, 0x30800u});
        else
            pool = jal(rdram, ctx, runtime, 0x2DC1D8u, {0x24, heap});
        if (pool == 0)
        {
            ret(ctx, 0);
            return;
        }
        type = 2;
    }
    g.st32(pool + 0x18, type);
    const uint32_t rounded = (size - 1 + align) & (0u - align);
    const uint32_t bitmapBytes = (itemSize + 7) >> 3;
    const uint32_t ring = pool + 0x10;
    g.st32(pool + 0, rounded);
    g.st32(pool + 4, itemSize);
    g.st32(pool + 0xC, align);
    g.st32(pool + 8, bitmapBytes);
    g.st32(pool + 0x10, ring);
    g.st32(pool + 0x14, ring);
    if (blocks != 0)
    {
        const uint32_t blockBytes = bitmapBytes + (itemSize * rounded + 8);
        do
        {
            const uint32_t block = jal(rdram, ctx, runtime, 0x2DC1D8u, {blockBytes + align, heap});
            if (block == 0)
            {
                setReg(ctx, 7, block); // a3 still holds the failed answer
                jal(rdram, ctx, runtime, 0x2E0C00u, {pool});
                ret(ctx, 0);
                return;
            }
            g.st32(block + 4, 0);
            g.st32(block + 0, 0);
            --blocks;
            // onto the ring after the head: block->prev = head, block->next = old first
            g.st32(block + 4, ring);
            g.st32(block + 0, g.ld32(pool + 0x10));
            g.st32(g.ld32(pool + 0x10) + 4, block);
            g.st32(pool + 0x10, block);
            jal(rdram, ctx, runtime, 0x3124F4u, {block + 8, 0, bitmapBytes});
        } while (blocks != 0);
    }
    // onto the global pool list
    const uint32_t list = gp - 0x6FC0;
    g.st32(pool + 0x20, list);
    g.st32(pool + 0x1C, g.ld32(list));
    g.st32(g.ld32(list) + 4, pool + 0x1C);
    g.st32(list, pool + 0x1C);
    ret(ctx, pool);
}
} // namespace fn_002e09c0

// ===== 0x2E0B40 DestroySoundPool (was 002e0b40_DestroySoundPool.cpp) =====
// 0x2E0B40 DestroySoundPool (p): unlinks p from its list (+0x1C next, +0x20 prev) and frees every node on the ring at p + 0x10 with
// 0x2DC200(node, prev, node); then, unless the flag bit 0 of +0x18 is set (returns 1), frees p itself: 0x2E07A8(pool, p) onto
// the pool at gp-0x73D0, or 0x2DC200(p) when there is none or p is that pool
#include "decomp_d.h"
namespace fn_002e0b40 {
PS2X_DECOMP(0x2E0B40, DestroySoundPool, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p64 = reg64(ctx, 4);
    const uint32_t p = static_cast<uint32_t>(p64), head = p + 0x10;
    const uint32_t prev = g.ld32(p + 0x20);
    g.st32(prev, g.ld32(p + 0x1C));
    g.st32(g.ld32(p + 0x1C) + 4, g.ld32(p + 0x20));
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
    {
        const uint32_t before = g.ld32(node + 4);
        g.st32(before, g.ld32(node));
        g.st32(g.ld32(node) + 4, g.ld32(node + 4));
        jal(rdram, ctx, runtime, 0x2DC200u, {node, before, node});
    }
    if ((g.ld32(p + 0x18) & 1) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t pool = g.ld32(0x6BB070u - 0x73D0u);
    setReg(ctx, 6, head); // a2 still holds the (now empty) ring's first link
    if (sext(pool) == p64 || pool == 0)
    {
        setReg64(ctx, 4, p64);
        jal(rdram, ctx, runtime, 0x2DC200u);
    }
    else
    {
        setReg64(ctx, 5, p64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {pool});
    }
    retVoid(ctx);
}
} // namespace fn_002e0b40

// ===== 0x2E0C00 DestroySoundGroup (was 002e0c00_DestroySoundGroup.cpp) =====
// 0x2E0C00 DestroySoundGroup (grp): frees every node on the ring at grp + 0x10 (+0 next, +4 prev) with 0x2DC200(node, prev, node); then,
// unless the flag bit 0 of +0x18 is set (returns 1), frees grp itself: 0x2E07A8(pool, grp) onto the pool at gp-0x73D0, or
// 0x2DC200(grp) when there is none or grp is that pool
#include "decomp_d.h"
namespace fn_002e0c00 {
PS2X_DECOMP(0x2E0C00, DestroySoundGroup, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t grp64 = reg64(ctx, 4);
    const uint32_t grp = static_cast<uint32_t>(grp64), head = grp + 0x10;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
    {
        const uint32_t prev = g.ld32(node + 4);
        g.st32(prev, g.ld32(node));
        g.st32(g.ld32(node) + 4, g.ld32(node + 4));
        jal(rdram, ctx, runtime, 0x2DC200u, {node, prev, node});
    }
    if ((g.ld32(grp + 0x18) & 1) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t pool = g.ld32(0x6BB070u - 0x73D0u);
    setReg(ctx, 6, head); // a2 still holds the (now empty) ring's first link
    if (sext(pool) == grp64 || pool == 0)
    {
        setReg64(ctx, 4, grp64);
        jal(rdram, ctx, runtime, 0x2DC200u);
    }
    else
    {
        setReg64(ctx, 5, grp64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {pool});
    }
    retVoid(ctx);
}
} // namespace fn_002e0c00

// ===== 0x2E0CA0 PushValue (was 002e0ca0_PushValue.cpp) =====
// 0x2E0CA0 PushValue (list, value): n = 0x2E0600(0x7080E0, 0x30804) (a node from the pool); when it worked, n->value (+8) = value and
// n goes first in the list (n->next = the old first, n->prev = list); returns n
#include "decomp_d.h"
namespace fn_002e0ca0 {
PS2X_DECOMP(0x2E0CA0, PushValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t node = jal(rdram, ctx, runtime, 0x2E0600u, {0x7080E0u, 0x30804u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(node + 8, value);
    const uint32_t first = g.ld32(list);
    g.st32(node + 4, list);
    g.st32(node, first);
    g.st32(g.ld32(list) + 4, node);
    g.st32(list, node);
    retVoid(ctx);
}
} // namespace fn_002e0ca0
