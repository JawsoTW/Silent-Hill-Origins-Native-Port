// Hand-written game functions 0x280DD8 to 0x283948 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x280DD8 SetState2SlotWordC
//   0x280E48 SetState2SlotFloat8
//   0x280E98 GetState2SlotWord4
//   0x280EE0 GetState2SlotWord0
//   0x280F28 GetState2SlotWordC
//   0x280F70 GetState2SlotFloat8
//   0x280FB8 AttachToFreeSlot4
//   0x281078 SetType4ChannelParams
//   0x281118 GetState4SlotWord0
//   0x281160 GetState4SlotPair
//   0x2811C8 SetState5Slot
//   0x281220 FindActiveSlot5
//   0x281290 ReleaseRef67E690
//   0x2812F8 OpenSharedFreeList
//   0x281398 ClearPluginSlot_281398
//   0x2813B0 ReleasePluginEntry77E8
//   0x281420 ClearPluginSlot_281420
//   0x281438 ClearPluginSlot_281438
//   0x281450 PluginCopyFlag_281450
//   0x281478 WritePluginWord77E4
//   0x2814A8 ReadFlagThen280AB8
//   0x281508 PluginStreamSize_281508
//   0x281520 ClearPluginSlot_281520
//   0x281538 ClearPluginSlot_281538
//   0x281550 PluginCopyFlag_281550
//   0x281578 WritePluginWord77E0
//   0x2815A8 ReadFlagThen280B18
//   0x281608 PluginStreamSize_281608
//   0x281620 SetTextureSamplingBits
//   0x281730 SetPluginRegisterDefaults
//   0x2817C8 SetSlotMode
//   0x281820 Return1_281820
//   0x281830 Return1_281830
//   0x281838 Return1_281838
//   0x281840 SelectPipeline6C
//   0x281898 SelectPipeline7C
//   0x2818F0 PassTo280150
//   0x281910 RandomMT
//   0x281D28 RandomNext
//   0x281DB8 Register225798Type10C
//   0x281DF8 RandomSeed
//   0x281F80 FreeEngineSlot77C0
//   0x281FE0 RandomPluginOpen
//   0x282068 CreateSkin
//   0x282660 PluginStreamWrite282660
//   0x282790 PluginDataRead282790
//   0x2828D8 SkinStreamRead
//   0x282CB8 RegisterPlugin116
//   0x282DB8 SetAtOffset67E6E4
//   0x282DD0 GetAtBase67E6E4
//   0x282DE8 SetAttachedObject
//   0x282E70 GetPluginSlot67E6E8
//   0x282E90 DestroyRecordObject
//   0x282EF8 GetField0_282EF8
//   0x282F00 GetField18_282F00
//   0x282F08 GetField14_282F08
//   0x282F10 GetField0C_282F10
//   0x282F18 SkinGlobalsOpen
//   0x283018 ReleaseRef67E6E0
//   0x283088 ClearPluginSlot_283088
//   0x2830A0 RebuildPlugin67E6E8
//   0x283110 ReturnSelf_283110
//   0x283118 ClearPluginSlot_283118
//   0x283130 ClearPluginSlotIfSet67E6E4
//   0x283150 CopyPluginSlot67E6E4
//   0x283170 RefreshMaterialMode
//   0x283240 MaterialModeCallback
//   0x2832E0 MaterialPluginStreamSize
//   0x283370 ReturnSelf_283370
//   0x283378 Return0_283378
//   0x283380 PackSkinWeights
//   0x283610 PluginDataWrite283610
//   0x283768 StreamReadObject116
//   0x283940 ReturnArg0_283940
//   0x283948 GetBlockData

// ===== 0x280DD8 SetState2SlotWordC (was 00280dd8_SetState2SlotWordC.cpp) =====
// 0x280DD8 SetState2SlotWordC(obj, value): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the word
// at +0xC of the first whose +0x20 is 2 to value (when neither is: the word at address 0xC, as the original), then
// 0x2817C8 SetSlotMode(obj). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00280dd8 {
PS2X_DECOMP(0x280DD8, SetState2SlotWordC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t slot = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            slot = slots + (i << 6);
            break;
        }
    g.st32(slot + 0xC, value);
    call(rdram, ctx, runtime, 0x2817C8u, {obj, value, slots, 2});
    ret(ctx, obj);
}
} // namespace fn_00280dd8

// ===== 0x280E48 SetState2SlotFloat8 (was 00280e48_SetState2SlotFloat8.cpp) =====
// 0x280E48 SetState2SlotFloat8(obj, f12): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the
// float at +8 of the first whose +0x20 is 2 to f12. Returns obj. Quirk of the original: if neither is, f12 is written
// at address 8.
#include "upper_fpu.h"
namespace fn_00280e48 {
PS2X_DECOMP(0x280E48, SetState2SlotFloat8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            found = slots + (i << 6);
            break;
        }
    g.stf(found + 8, farg(ctx, 0));
    ret(ctx, obj);
}
} // namespace fn_00280e48

// ===== 0x280E98 GetState2SlotWord4 (was 00280e98_GetState2SlotWord4.cpp) =====
// 0x280E98 GetState2SlotWord4(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the word
// at +0x4 of the first whose +0x20 is 2. Quirk of the original: if neither is, it returns the word at address 0x4.
#include "ps2x_decomp.h"
namespace fn_00280e98 {
PS2X_DECOMP(0x280E98, GetState2SlotWord4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            found = slots + (i << 6);
            break;
        }
    ret(ctx, g.ld32(found + 0x4));
}
} // namespace fn_00280e98

// ===== 0x280EE0 GetState2SlotWord0 (was 00280ee0_GetState2SlotWord0.cpp) =====
// 0x280EE0 GetState2SlotWord0(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the word
// at +0x0 of the first whose +0x20 is 2. Quirk of the original: if neither is, it returns the word at address 0x0.
#include "ps2x_decomp.h"
namespace fn_00280ee0 {
PS2X_DECOMP(0x280EE0, GetState2SlotWord0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            found = slots + (i << 6);
            break;
        }
    ret(ctx, g.ld32(found + 0x0));
}
} // namespace fn_00280ee0

// ===== 0x280F28 GetState2SlotWordC (was 00280f28_GetState2SlotWordC.cpp) =====
// 0x280F28 GetState2SlotWordC(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the word
// at +0xC of the first whose +0x20 is 2. Quirk of the original: if neither is, it returns the word at address 0xC.
#include "ps2x_decomp.h"
namespace fn_00280f28 {
PS2X_DECOMP(0x280F28, GetState2SlotWordC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            found = slots + (i << 6);
            break;
        }
    ret(ctx, g.ld32(found + 0xC));
}
} // namespace fn_00280f28

// ===== 0x280F70 GetState2SlotFloat8 (was 00280f70_GetState2SlotFloat8.cpp) =====
// 0x280F70 GetState2SlotFloat8(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), the float at +8
// of the first whose +0x20 is 2 (in f0; v0 = that slot). Quirk of the original: if neither is, the float at address 8
// (v0 = 0).
#include "upper_fpu.h"
namespace fn_00280f70 {
PS2X_DECOMP(0x280F70, GetState2SlotFloat8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            found = slots + (i << 6);
            break;
        }
    ctx->f[0] = g.ldf(found + 8);
    ret(ctx, found);
}
} // namespace fn_00280f70

// ===== 0x280FB8 AttachToFreeSlot4 (was 00280fb8_AttachToFreeSlot4.cpp) =====
// 0x280FB8 AttachToFreeSlot4(object, owner): finds the first of the object's two 0x40-byte plugin entries (plugin
// at object + the offset at gp - 0x77E8) whose +0x20 is 4 (none: entry 0, i.e. address 0, as the game does),
// counts owner +0x54 up, releases what the entry held (0x22ADD0) and puts owner there, then updates it twice
// (0x281820(entry, 2), (entry, 1)); returns object.
#include "ps2x_decomp.h"
namespace fn_00280fb8 {
PS2X_DECOMP(0x280FB8, AttachToFreeSlot4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), owner = arg(ctx, 1);
    const uint32_t entries = g.ld32(object + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t index = 0, entry = 0;
    for (;;)
    {
        const uint32_t candidate = entries + (index << 6);
        if (g.ld32(candidate + 0x20u) == 4u)
        {
            entry = candidate;
            break;
        }
        index = (index + 1u) & 0xFFu;
        if (index >= 2u)
            break;
    }
    g.st32(owner + 0x54u, g.ld32(owner + 0x54u) + 1u);
    const uint32_t old = g.ld32(entry);
    if (old != 0)
    {
        setReg(ctx, 5, index);
        setReg(ctx, 6, entries);
        setReg(ctx, 7, 4);
        call(rdram, ctx, runtime, 0x22ADD0u, {old});
        g.st32(entry, 0);
    }
    g.st32(entry, owner);
    call(rdram, ctx, runtime, 0x281820u, {entry, 2});
    call(rdram, ctx, runtime, 0x281820u, {entry, 1});
    return ret(ctx, object);
}
} // namespace fn_00280fb8

// ===== 0x281078 SetType4ChannelParams (was 00281078_SetType4ChannelParams.cpp) =====
// 0x281078 SetType4ChannelParams(object, a, b): the object's plugin block (at the offset in gp-0x77E8) holds two
// channels of 0x40 bytes; the first whose type (+0x20) is 4 gets a (+4) and b (+8) (with none, the game writes them
// to addresses 4 and 8), then 0x281820(channel, 0xA) and 0x281820(channel, 0xB), and 0x281620(object) runs.
// Returns object.
#include "ps2x_decomp.h"
namespace fn_00281078 {
PS2X_DECOMP(0x281078, SetType4ChannelParams, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t channels = g.ld32(static_cast<uint32_t>(object) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t channel = 0;
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (g.ld32(channels + (i << 6) + 0x20u) == 4)
        {
            channel = channels + (i << 6);
            break;
        }
    }
    g.st32(channel + 4u, arg(ctx, 1));
    g.st32(channel + 8u, arg(ctx, 2));
    call(rdram, ctx, runtime, 0x281820u, {channel, 0xAu});
    call(rdram, ctx, runtime, 0x281820u, {channel, 0xBu});
    setReg64(ctx, 4, object);
    call(rdram, ctx, runtime, 0x281620u);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00281078

// ===== 0x281118 GetState4SlotWord0 (was 00281118_GetState4SlotWord0.cpp) =====
// 0x281118 GetState4SlotWord0(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the word
// at +0x0 of the first whose +0x20 is 4. Quirk of the original: if neither is, it returns the word at address 0x0.
#include "ps2x_decomp.h"
namespace fn_00281118 {
PS2X_DECOMP(0x281118, GetState4SlotWord0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 4)
        {
            found = slots + (i << 6);
            break;
        }
    ret(ctx, g.ld32(found + 0x0));
}
} // namespace fn_00281118

// ===== 0x281160 GetState4SlotPair (was 00281160_GetState4SlotPair.cpp) =====
// 0x281160 GetState4SlotPair(obj, out4, out8): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), the
// first whose +0x20 is 4 gives *out4 = its +4 and *out8 = its +8. Returns obj. Quirk of the original: if neither is,
// the words at addresses 4 and 8 are used.
#include "ps2x_decomp.h"
namespace fn_00281160 {
PS2X_DECOMP(0x281160, GetState4SlotPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out4 = arg(ctx, 1), out8 = arg(ctx, 2);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 4)
        {
            found = slots + (i << 6);
            break;
        }
    g.st32(out4, g.ld32(found + 4));
    g.st32(out8, g.ld32(found + 8));
    ret(ctx, obj);
}
} // namespace fn_00281160

// ===== 0x2811C8 SetState5Slot (was 002811c8_SetState5Slot.cpp) =====
// 0x2811C8 SetState5Slot(obj, a, b): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), the first whose
// +0x20 is 5 gets {+0 = a, +4 = b} (none: they go to address 0). Returns obj.
#include "ps2x_decomp.h"
namespace fn_002811c8 {
PS2X_DECOMP(0x2811C8, SetState5Slot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t hit = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + i * 64 + 0x20) == 5)
        {
            hit = slots + i * 64;
            break;
        }
    g.st32(hit + 4, arg(ctx, 2));
    g.st32(hit, arg(ctx, 1));
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002811c8

// ===== 0x281220 FindActiveSlot5 (was 00281220_FindActiveSlot5.cpp) =====
// 0x281220 FindActiveSlot5(obj, outA, outB): looks through the two 64-byte entries of obj's plugin array (obj + the
// offset at gp - 0x77E8) for one whose +0x20 is 5; *outA / *outB (when given) = its +0 / +4 (read from address 0 when
// none matches, as the original does); returns obj.
#include "ps2x_decomp.h"
namespace fn_00281220 {
PS2X_DECOMP(0x281220, FindActiveSlot5, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), outA = arg(ctx, 1), outB = arg(ctx, 2);
    const uint32_t entries = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    setReg(ctx, 9, 5);
    setReg(ctx, 8, entries);
    uint32_t i = 0, found = 0;
    for (;;)
    {
        const uint32_t entry = entries + (i << 6);
        const uint32_t state = g.ld32(entry + 0x20u);
        setReg(ctx, 2, entry);
        setReg(ctx, 3, state);
        if (state == 5)
        {
            found = entry;
            break;
        }
        i = (i + 1u) & 0xFFu;
        setReg(ctx, 2, i << 6);
        if (!(i < 2u))
            break;
    }
    setReg(ctx, 7, i);
    setReg(ctx, 3, found);
    if (reg64(ctx, 5) != 0)
    {
        const uint32_t v = g.ld32(found);
        setReg(ctx, 2, v);
        g.st32(outA, v);
    }
    if (reg64(ctx, 6) != 0)
    {
        const uint32_t v = g.ld32(found + 4u);
        setReg(ctx, 2, v);
        g.st32(outB, v);
    }
    return ret(ctx, obj);
}
} // namespace fn_00281220

// ===== 0x281290 ReleaseRef67E690 (was 00281290_ReleaseRef67E690.cpp) =====
// 0x281290 ReleaseRef67E690(x): counts down the users at 0x67E694 (0x67E690 + 4), running 0x281838() at 0; then
// unlinks the entry at 0x67E698 when there is one (0x24C418) and clears it; returns x.
#include "ps2x_decomp.h"
namespace fn_00281290 {
PS2X_DECOMP(0x281290, ReleaseRef67E690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBlock = 0x67E690u;
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(kBlock + 4u) - 1u;
    g.st32(kBlock + 4u, count);
    setReg(ctx, 3, 0x680000u);
    setReg(ctx, 2, count);
    if (count == 0)
        call(rdram, ctx, runtime, 0x281838u);
    const uint32_t entry = g.ld32(kBlock + 8u);
    setReg(ctx, 4, entry);
    setReg(ctx, 2, x);
    if (entry != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u);
        g.st32(kBlock + 8u, 0);
    }
    return ret(ctx, x);
}
} // namespace fn_00281290

// ===== 0x2812F8 OpenSharedFreeList (was 002812f8_OpenSharedFreeList.cpp) =====
// 0x2812F8 OpenSharedFreeList(instance): reference-counted open of a shared free list (globals 0x67E690: +4 count,
// +8 list). The first user creates it (0x24C338 RwFreeListCreate(0x90, gp - 0x77DC, 16, gp - 0x77D8, 0x705968,
// hint 0x40120)) and runs 0x281830; 0 when either fails. Returns instance.
#include "ps2x_decomp.h"
namespace fn_002812f8 {
PS2X_DECOMP(0x2812F8, OpenSharedFreeList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kGlobals = 0x67E690u;
    const uint32_t instance = arg(ctx, 0);
    if (g.ld32(kGlobals + 4u) == 0)
    {
        const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                                   {0x90, g.ld32(reg(ctx, 28) - 0x77DCu), 0x10, g.ld32(reg(ctx, 28) - 0x77D8u),
                                    0x705968u, 0x40120});
        g.st32(kGlobals + 8u, list);
        if (list == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x281830u) == 0)
            return ret(ctx, 0);
    }
    g.st32(kGlobals + 4u, g.ld32(kGlobals + 4u) + 1u);
    return ret(ctx, instance);
}
} // namespace fn_002812f8

// ===== 0x281398 ClearPluginSlot_281398 (was 00281398_ClearPluginSlot_281398.cpp) =====
// 0x281398 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at gp - 0x77E8) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00281398 {
PS2X_DECOMP(0x281398, ClearPluginSlot_281398, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E8u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
} // namespace fn_00281398

// ===== 0x2813B0 ReleasePluginEntry77E8 (was 002813b0_ReleasePluginEntry77E8.cpp) =====
// 0x2813B0 ReleasePluginEntry77E8(obj): when obj has a plugin entry (the word at obj + the offset at gp - 0x77E8),
// 0x27F558(entry), gives it back to the free list at 0x67E698 (memoryFuncs rwfreelistfree) and clears the word;
// returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002813b0 {
PS2X_DECOMP(0x2813B0, ReleasePluginEntry77E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    setReg(ctx, 2, obj);
    if (entry == 0)
        return ret(ctx, obj);
    call(rdram, ctx, runtime, 0x27F558u, {entry});
    const uint32_t fn = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x680000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(0x67E698u), entry});
    const uint32_t slot = obj + g.ld32(reg(ctx, 28) - 0x77E8u);
    g.st32(slot, 0);
    setReg(ctx, 3, slot);
    return ret(ctx, obj);
}
} // namespace fn_002813b0

// ===== 0x281420 ClearPluginSlot_281420 (was 00281420_ClearPluginSlot_281420.cpp) =====
// 0x281420 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at gp - 0x77E4) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00281420 {
PS2X_DECOMP(0x281420, ClearPluginSlot_281420, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E4u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
} // namespace fn_00281420

// ===== 0x281438 ClearPluginSlot_281438 (was 00281438_ClearPluginSlot_281438.cpp) =====
// 0x281438 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at gp - 0x77E4) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00281438 {
PS2X_DECOMP(0x281438, ClearPluginSlot_281438, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E4u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
} // namespace fn_00281438

// ===== 0x281450 PluginCopyFlag_281450 (was 00281450_PluginCopyFlag_281450.cpp) =====
// 0x281450 PluginCopyFlag(dst, src): plugin copy callback: when src's plugin word (src + the offset at gp - 0x77E4) is
// set, dst's plugin word becomes 1; returns dst (only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00281450 {
PS2X_DECOMP(0x281450, PluginCopyFlag_281450, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E4u);
    const uint32_t srcSlot = arg(ctx, 1) + offset, dstSlot = arg(ctx, 0) + offset;
    setReg(ctx, 5, srcSlot);
    setReg(ctx, 6, dstSlot);
    const uint32_t value = g.ld32(srcSlot);
    setReg(ctx, 3, value);
    if (value != 0)
        g.st32(dstSlot, 1);
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00281450

// ===== 0x281478 WritePluginWord77E4 (was 00281478_WritePluginWord77E4.cpp) =====
// 0x281478 WritePluginWord77E4(stream, length, object) (RenderWare plugin stream write): writes the object's plugin
// word (at the offset in gp-0x77E4) to the stream as 4 bytes through 0x249E08 (from a copy on the stack) and returns
// what that returns.
#include "ps2x_decomp.h"
namespace fn_00281478 {
PS2X_DECOMP(0x281478, WritePluginWord77E4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t word = stackFrame.at(0);
    const uint32_t value = g.ld32(arg(ctx, 2) + g.ld32(reg(ctx, 28) - 0x77E4u));
    setReg(ctx, 3, value);
    g.st32(word, value);
    setReg(ctx, 5, word);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00281478

// ===== 0x2814A8 ReadFlagThen280AB8 (was 002814a8_ReadFlagThen280AB8.cpp) =====
// 0x2814A8 ReadFlagThen280AB8(stream, unused, obj): reads a 4-byte word with 0x249EF8(stream, &word, 4); NULL when
// that fails; when the word is non-zero runs 0x280AB8(obj); returns stream.
#include "ps2x_decomp.h"
namespace fn_002814a8 {
PS2X_DECOMP(0x2814A8, ReadFlagThen280AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    const uint32_t word = stackFrame.at(0);
    setReg(ctx, 5, word);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t value = g.ld32(word);
    setReg(ctx, 2, value);
    if (value != 0)
        call(rdram, ctx, runtime, 0x280AB8u, {obj});
    return ret(ctx, stream);
}
} // namespace fn_002814a8

// ===== 0x281508 PluginStreamSize_281508 (was 00281508_PluginStreamSize_281508.cpp) =====
// 0x281508 PluginStreamSize(object): 4 when the object's plugin word (object + the offset kept at gp - 0x77E4) is set,
// else 0 (a plugin's "size in the stream" callback, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00281508 {
PS2X_DECOMP(0x281508, PluginStreamSize_281508, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E4u);
    setReg(ctx, 5, offset);
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    const uint32_t value = g.ld32(slot);
    setReg(ctx, 3, value);
    return ret(ctx, value != 0 ? 4u : 0u);
}
} // namespace fn_00281508

// ===== 0x281520 ClearPluginSlot_281520 (was 00281520_ClearPluginSlot_281520.cpp) =====
// 0x281520 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at gp - 0x77E0) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00281520 {
PS2X_DECOMP(0x281520, ClearPluginSlot_281520, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E0u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
} // namespace fn_00281520

// ===== 0x281538 ClearPluginSlot_281538 (was 00281538_ClearPluginSlot_281538.cpp) =====
// 0x281538 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at gp - 0x77E0) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00281538 {
PS2X_DECOMP(0x281538, ClearPluginSlot_281538, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E0u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
} // namespace fn_00281538

// ===== 0x281550 PluginCopyFlag_281550 (was 00281550_PluginCopyFlag_281550.cpp) =====
// 0x281550 PluginCopyFlag(dst, src): plugin copy callback: when src's plugin word (src + the offset at gp - 0x77E0) is
// set, dst's plugin word becomes 1; returns dst (only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00281550 {
PS2X_DECOMP(0x281550, PluginCopyFlag_281550, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E0u);
    const uint32_t srcSlot = arg(ctx, 1) + offset, dstSlot = arg(ctx, 0) + offset;
    setReg(ctx, 5, srcSlot);
    setReg(ctx, 6, dstSlot);
    const uint32_t value = g.ld32(srcSlot);
    setReg(ctx, 3, value);
    if (value != 0)
        g.st32(dstSlot, 1);
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00281550

// ===== 0x281578 WritePluginWord77E0 (was 00281578_WritePluginWord77E0.cpp) =====
// 0x281578 WritePluginWord77E0(stream, length, object) (RenderWare plugin stream write): writes the object's plugin
// word (at the offset in gp-0x77E0) to the stream as 4 bytes through 0x249E08 (from a copy on the stack) and returns
// what that returns.
#include "ps2x_decomp.h"
namespace fn_00281578 {
PS2X_DECOMP(0x281578, WritePluginWord77E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t word = stackFrame.at(0);
    const uint32_t value = g.ld32(arg(ctx, 2) + g.ld32(reg(ctx, 28) - 0x77E0u));
    setReg(ctx, 3, value);
    g.st32(word, value);
    setReg(ctx, 5, word);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00281578

// ===== 0x2815A8 ReadFlagThen280B18 (was 002815a8_ReadFlagThen280B18.cpp) =====
// 0x2815A8 ReadFlagThen280B18(stream, unused, obj): reads a 4-byte word with 0x249EF8(stream, &word, 4); NULL when
// that fails; when the word is non-zero runs 0x280B18 InitPluginFlag77E0(obj); returns stream.
#include "ps2x_decomp.h"
namespace fn_002815a8 {
PS2X_DECOMP(0x2815A8, ReadFlagThen280B18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    const uint32_t word = stackFrame.at(0);
    setReg(ctx, 5, word);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t value = g.ld32(word);
    setReg(ctx, 2, value);
    if (value != 0)
        call(rdram, ctx, runtime, 0x280B18u, {obj});
    return ret(ctx, stream);
}
} // namespace fn_002815a8

// ===== 0x281608 PluginStreamSize_281608 (was 00281608_PluginStreamSize_281608.cpp) =====
// 0x281608 PluginStreamSize(object): 4 when the object's plugin word (object + the offset kept at gp - 0x77E0) is set,
// else 0 (a plugin's "size in the stream" callback, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00281608 {
PS2X_DECOMP(0x281608, PluginStreamSize_281608, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E0u);
    setReg(ctx, 5, offset);
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    const uint32_t value = g.ld32(slot);
    setReg(ctx, 3, value);
    return ret(ctx, value != 0 ? 4u : 0u);
}
} // namespace fn_00281608

// ===== 0x281620 SetTextureSamplingBits (was 00281620_SetTextureSamplingBits.cpp) =====
// 0x281620 SetTextureSamplingBits(object): for the object's sampling record (its plugin slot at the offset in
// gp-0x77E8; the first 0x40-byte half when the record's mode +0x80 is 4, else the second), maps the two settings at
// +4 and +8 (1..8, jump tables 0x6ACCE0 / 0x6ACD00 in the game) to 0..5 and stores the matching byte of the table
// 0x67E6A0[second][first] with bit 39 set into the half's +0x28 (64 bits); returns that value.
#include "ps2x_decomp.h"
namespace fn_00281620 {
PS2X_DECOMP(0x281620, SetTextureSamplingBits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    const uint32_t record = g.ld32(object + g.ld32(reg(ctx, 28) - 0x77E8u));
    const uint32_t half = record + (g.ld32(record + 0x80u) != 4 ? 0x40u : 0u);
    // setting 1..8 -> index (the game's two jump tables are the same): 1->0 2->1 5->2 6->3 7->4, 3, 4, 8 and others->5
    auto index = [](uint32_t setting) -> uint32_t
    {
        switch (setting)
        {
        case 1: return 0;
        case 2: return 1;
        case 5: return 2;
        case 6: return 3;
        case 7: return 4;
        default: return 5;
        }
    };
    const uint32_t first = index(g.ld32(half + 4u)), second = index(g.ld32(half + 8u));
    const uint64_t value = g.ld8(0x67E6A0u + second * 6u + first) | (1ull << 39);
    g.st64(half + 0x28u, value);
    setReg64(ctx, 2, value);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00281620

// ===== 0x281730 SetPluginRegisterDefaults (was 00281730_SetPluginRegisterDefaults.cpp) =====
// 0x281730 SetPluginRegisterDefaults(object): sets 64-bit GS register words in the object's plugin record (object +
// the offset at gp - 0x77E8) for its mode (+0x80, jump table 0x6ACD20 in the game): 1: +0x28 = 0x80'00000048, +0x30 =
// +0x38 = 0; 2: +0x28 = 0x80'00000068, +0x30 = +0x38 = 0; 3: +0x68 = 0x58, +0x70 = +0x78 = 0, then as 1; 4: +0x30 =
// 0x1000000, +0x38 = 0; 6: +0x70 = 0x1000000, +0x78 = 0; 0, 5, 7 and up: nothing. v0 is left as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_00281730 {
PS2X_DECOMP(0x281730, SetPluginRegisterDefaults, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u);
    setReg(ctx, 4, slot);
    const uint32_t record = g.ld32(slot);
    setReg(ctx, 5, record);
    const uint32_t mode = g.ld32(record + 0x80u);
    if (mode >= 7u)
        return ret(ctx, 0x6B0000u);
    setReg(ctx, 3, 0x6ACD20u + mode * 4u);
    uint64_t v0 = 0x6ACD20u;
    switch (mode)
    {
    case 3:
        g.st64(record + 0x70u, 0);
        g.st64(record + 0x68u, 0x58);
        g.st64(record + 0x78u, 0);
        [[fallthrough]];
    case 1:
        v0 = (0x80ull << 32) | 0x48u;
        g.st64(record + 0x38u, 0);
        g.st64(record + 0x28u, v0);
        g.st64(record + 0x30u, 0);
        break;
    case 2:
        v0 = (0x80ull << 32) | 0x68u;
        g.st64(record + 0x38u, 0);
        g.st64(record + 0x28u, v0);
        g.st64(record + 0x30u, 0);
        break;
    case 4:
        v0 = 0x1000000u;
        g.st64(record + 0x38u, 0);
        g.st64(record + 0x30u, v0);
        break;
    case 6:
        v0 = 0x1000000u;
        g.st64(record + 0x78u, 0);
        g.st64(record + 0x70u, v0);
        break;
    default: // 0, 5
        break;
    }
    setReg64(ctx, 2, v0);
    return retVoid(ctx);
}
} // namespace fn_00281730

// ===== 0x2817C8 SetSlotMode (was 002817c8_SetSlotMode.cpp) =====
// 0x2817C8 SetSlotMode(obj): r = *(obj + the offset at gp-0x77E8). If r->+0x80 is 3, the 64-bit word at r+0x68 =
// (r->+0x4C ? 0x58 : 0x80_00000068); otherwise the one at r+0x28 = (r->+0xC ? 0x58 : 0x80_00000068). Returns the
// flag word it looked at.
#include "ps2x_decomp.h"
namespace fn_002817c8 {
PS2X_DECOMP(0x2817C8, SetSlotMode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    const bool three = g.ld32(r + 0x80) == 3;
    const uint32_t flag = g.ld32(r + (three ? 0x4C : 0xC));
    g.st64(r + (three ? 0x68 : 0x28), flag != 0 ? 0x58ull : 0x8000000068ull);
    ret(ctx, flag);
}
} // namespace fn_002817c8

// ===== 0x281820 Return1_281820 (was 00281820_Return1_281820.cpp) =====
// 0x281820 Return1_281820(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00281820 {
PS2X_DECOMP(0x281820, Return1_281820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00281820

// ===== 0x281830 Return1_281830 (was 00281830_Return1_281830.cpp) =====
// 0x281830 Return1_281830(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00281830 {
PS2X_DECOMP(0x281830, Return1_281830, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00281830

// ===== 0x281838 Return1_281838 (was 00281838_Return1_281838.cpp) =====
// 0x281838 Return1_281838(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00281838 {
PS2X_DECOMP(0x281838, Return1_281838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00281838

// ===== 0x281840 SelectPipeline6C (was 00281840_SelectPipeline6C.cpp) =====
// 0x281840 SelectPipeline6C(obj): obj->pipeline (+0x6C) = 0x265168(0x1100E) when flag 0x80 is set in the word at
// +8 of obj's +0x18 object, else 0x265168(0x1100D). Returns obj (the whole register).
#include "ps2x_decomp.h"
namespace fn_00281840 {
PS2X_DECOMP(0x281840, SelectPipeline6C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t other = g.ld32(static_cast<uint32_t>(obj) + 0x18u);
    setReg(ctx, 3, other);
    const uint32_t flagged = g.ld32(other + 8u) & 0x80u;
    setReg(ctx, 2, flagged);
    const uint32_t pipeline = call(rdram, ctx, runtime, 0x265168u, {flagged != 0 ? 0x1100Eu : 0x1100Du});
    g.st32(static_cast<uint32_t>(obj) + 0x6Cu, pipeline);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00281840

// ===== 0x281898 SelectPipeline7C (was 00281898_SelectPipeline7C.cpp) =====
// 0x281898 SelectPipeline7C(obj): info = 0x25C620(obj); obj->word_7C = 0x265168(0x11010) when flag 0x80 is set in
// info's word at +8, else 0x265168(0x1100F). Returns obj (the whole register).
#include "ps2x_decomp.h"
namespace fn_00281898 {
PS2X_DECOMP(0x281898, SelectPipeline7C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t info = call(rdram, ctx, runtime, 0x25C620u);
    const uint32_t flagged = g.ld32(info + 8u) & 0x80u;
    setReg(ctx, 3, flagged);
    const uint32_t pipeline = call(rdram, ctx, runtime, 0x265168u, {flagged != 0 ? 0x11010u : 0x1100Fu});
    g.st32(static_cast<uint32_t>(obj) + 0x7Cu, pipeline);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00281898

// ===== 0x2818F0 PassTo280150 (was 002818f0_PassTo280150.cpp) =====
// 0x2818F0 PassTo280150(...): calls 0x280150 with the same arguments and returns what it returns (its own stack frame
// only, so not a plain jump).
#include "ps2x_decomp.h"
namespace fn_002818f0 {
PS2X_DECOMP(0x2818F0, PassTo280150, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x280150u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002818f0

// ===== 0x281910 RandomMT (was 00281910_RandomMT.cpp) =====
// 0x281910 RandomMT(): the next 32-bit number of a Mersenne Twister (MT19937) with its state at 0x705990 (624 words),
// the words left at gp[-0x77CC] and the next word at gp[-0x7068]. When no words are left the state is regenerated,
// after seeding it the old way (mt[0] = 4357, mt[i] = mt[i - 1] * 69069) when it was never seeded (left < -1).
// Returns the tempered word. (The game unrolls the regeneration loops by four and three.)
#include "ps2x_decomp.h"
namespace fn_00281910 {
PS2X_DECOMP(0x281910, RandomMT, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame (s0 / s1 saved)
    constexpr uint32_t kState = 0x705990u, kN = 624u, kM = 397u;
    constexpr uint32_t kUpper = 0x80000000u, kLower = 0x7FFFFFFFu, kMatrix = 0x9908B0DFu;
    const uint32_t gp = reg(ctx, 28);
    auto mt = [&](uint32_t i) { return kState + i * 4u; };
    auto temper = [](uint32_t y) {
        y ^= y >> 11;
        y ^= (y << 7) & 0x9D2C5680u;
        y ^= (y << 15) & 0xEFC60000u;
        return y ^ (y >> 18);
    };
    auto twist = [&](uint32_t to, uint32_t current, uint32_t next, uint32_t far) {
        const uint32_t y = (current & kUpper) | (next & kLower);
        g.st32(mt(to), g.ld32(mt(far)) ^ (y >> 1) ^ ((next & 1u) ? kMatrix : 0u));
    };

    const int32_t left = static_cast<int32_t>(g.ld32(gp - 0x77CCu)) - 1;
    g.st32(gp - 0x77CCu, static_cast<uint32_t>(left));
    if (left >= 0)
    {
        const uint32_t next = g.ld32(gp - 0x7068u);
        const uint32_t y = g.ld32(next);
        g.st32(gp - 0x7068u, next + 4u);
        return ret(ctx, temper(y));
    }

    if (left < -1)
    {
        g.st32(gp - 0x77CCu, 0);
        uint32_t seed = 4357u;
        g.st32(mt(0), seed);
        for (uint32_t i = 1; i < kN; ++i)
        {
            seed *= 69069u;
            g.st32(mt(i), seed);
        }
    }
    uint32_t i = 0;
    for (; i < kN - kM; ++i)
        twist(i, g.ld32(mt(i)), g.ld32(mt(i + 1)), i + kM);
    g.st32(gp - 0x77CCu, kN - 1u);
    g.st32(gp - 0x7068u, mt(1));
    for (; i < kN - 1; ++i)
        twist(i, g.ld32(mt(i)), g.ld32(mt(i + 1)), i + kM - kN);
    twist(kN - 1, g.ld32(mt(kN - 1)), g.ld32(mt(0)), kM - 1);
    return ret(ctx, temper(g.ld32(mt(0))));
}
} // namespace fn_00281910

// ===== 0x281D28 RandomNext (was 00281d28_RandomNext.cpp) =====
// 0x281D28 RandomNext(): the next number of the engine's additive (lagged Fibonacci) random generator (globals at
// 0x730FC8 + the offset at gp - 0x77C0: +0 table start, +4 front, +8 rear, +0x0C table end; seeded by 0x281DF8):
// *front += *rear, both pointers step on one word (wrapping to the start), returns the new *front >> 1.
#include "ps2x_decomp.h"
namespace fn_00281d28 {
PS2X_DECOMP(0x281D28, RandomNext, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = g.ld32(reg(ctx, 28) - 0x77C0u) + 0x730FC8u;
    const uint32_t front = g.ld32(state + 4u);
    g.st32(front, g.ld32(front) + g.ld32(g.ld32(state + 8u)));

    const uint32_t s = g.ld32(reg(ctx, 28) - 0x77C0u) + 0x730FC8u;
    setReg(ctx, 5, s);
    const uint32_t f = g.ld32(s + 4u);
    const uint32_t end = g.ld32(s + 0x0Cu);
    const uint32_t value = g.ld32(f) >> 1;
    g.st32(s + 4u, f + 4u);
    if (f + 4u >= end)
    {
        g.st32(s + 8u, g.ld32(s + 8u) + 4u);
        g.st32(s + 4u, g.ld32(s));
    }
    else
    {
        const uint32_t rear = g.ld32(s + 8u) + 4u;
        g.st32(s + 8u, rear);
        if (rear >= end)
            g.st32(s + 8u, g.ld32(s));
    }
    return ret(ctx, value);
}
} // namespace fn_00281d28

// ===== 0x281DB8 Register225798Type10C (was 00281db8_Register225798Type10C.cpp) =====
// 0x281DB8 Register225798Type10C(): 0x225798(0x10, 0x10C, 0x281FE0, 0x281F80), keeping the result at gp - 0x77C0;
// returns 1 unless it is negative.
#include "ps2x_decomp.h"
namespace fn_00281db8 {
PS2X_DECOMP(0x281DB8, Register225798Type10C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x225798u, {0x10u, 0x10Cu, 0x281FE0u, 0x281F80u});
    const uint64_t got = reg64(ctx, 2);
    const uint32_t negative = static_cast<int64_t>(got) < 0 ? 1u : 0u;
    setReg(ctx, 3, negative);
    g.st32(reg(ctx, 28) - 0x77C0u, static_cast<uint32_t>(got));
    return ret(ctx, negative ^ 1u);
}
} // namespace fn_00281db8

// ===== 0x281DF8 RandomSeed (was 00281df8_RandomSeed.cpp) =====
// 0x281DF8 RandomSeed(seed) (RenderWare random numbers): the engine's random state (RwEngineInstance + the offset in
// gp-0x77C0; +0 points at a 31-word table, +4 / +8 are the two table cursors) gets table[0] = seed and
// table[i] = table[i - 1] * 0x41C64E6D + 0x3039 for i = 1..30, the cursors at table + 0xC and table + 0, then 310
// numbers are drawn and thrown away (0x281D28). v0 is left as the last draw gave it.
#include "ps2x_decomp.h"
namespace fn_00281df8 {
PS2X_DECOMP(0x281DF8, RandomSeed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t gp = reg(ctx, 28);
    auto state = [&] { return kEngine + g.ld32(gp - 0x77C0u); }; // the game reads the offset again each time
    g.st32(g.ld32(state()), arg(ctx, 0));
    for (uint32_t i = 1; i <= 30; ++i)
    {
        const uint32_t at = g.ld32(state()) + i * 4u;
        g.st32(at, g.ld32(at - 4u) * 0x41C64E6Du + 0x3039u);
    }
    const uint32_t s = state(), table = g.ld32(s);
    g.st32(s + 8u, table);
    g.st32(s + 4u, table + 0xCu);
    for (int i = 0; i < 310; ++i)
        call(rdram, ctx, runtime, 0x281D28u);
    ctx->pc = reg(ctx, 31); // v0 stays as the last call left it
}
} // namespace fn_00281df8

// ===== 0x281F80 FreeEngineSlot77C0 (was 00281f80_FreeEngineSlot77C0.cpp) =====
// 0x281F80 FreeEngineSlot77C0(x): frees the block in the engine slot 0x730FC8 + (the offset at gp - 0x77C0) when there
// is one (memoryFuncs rwfree) and clears the slot; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00281f80 {
PS2X_DECOMP(0x281F80, FreeEngineSlot77C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t slot = g.ld32(reg(ctx, 28) - 0x77C0u) + rw_engine::kGlobals;
    const uint32_t block = g.ld32(slot);
    setReg(ctx, 3, slot);
    setReg(ctx, 2, x);
    if (block != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {block});
        const uint32_t slot2 = g.ld32(reg(ctx, 28) - 0x77C0u) + rw_engine::kGlobals;
        g.st32(slot2, 0);
    }
    return ret(ctx, x);
}
} // namespace fn_00281f80

// ===== 0x281FE0 RandomPluginOpen (was 00281fe0_RandomPluginOpen.cpp) =====
// 0x281FE0 RandomPluginOpen(instance): engine plugin open: allocates its 0x7C-byte state with RwEngineInstance's
// malloc (0x730FC8 + 0x108, hint 0x4010C) into the plugin's globals (0x730FC8 + the offset at gp - 0x77C0:
// +0 block, +4 block + 0x0C, +8 block, +0x0C block + 0x7C) and seeds it with 0x9A319039 (0x281DF8); returns
// instance, or 0 when out of memory.
#include "ps2x_decomp.h"
namespace fn_00281fe0 {
PS2X_DECOMP(0x281FE0, RandomPluginOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t instance = arg(ctx, 0);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {0x7C, 0x4010C});
    const uint32_t globals = g.ld32(reg(ctx, 28) - 0x77C0u) + kEngine;
    g.st32(globals, block);
    if (block == 0)
        return ret(ctx, 0);
    g.st32(globals + 0x0Cu, block + 0x7Cu);
    g.st32(globals + 4u, block + 0x0Cu);
    g.st32(globals + 8u, block);
    call(rdram, ctx, runtime, 0x281DF8u, {0x9A319039u, block, globals});
    return ret(ctx, instance);
}
} // namespace fn_00281fe0

// ===== 0x282068 CreateSkin (was 00282068_CreateSkin.cpp) =====
// 0x282068 CreateSkin (vertexCount, boneCount, usedBoneCount, keepWeightCount, weights, boneIndices, matrices): makes a skin record
// (0x48 bytes from the allocator hook 0x730FC8+0x118 on the heap word at 0x67E6E0+0x18, cleared). Unless keepWeightCount, +0x10 =
// the most weights any vertex uses (1-4: leading non-zero words of its 16-byte weight row). Unless usedBoneCount is given, the
// bones the weighted slots name (bytes of each vertex's index word) are listed once each in a stack buffer. One block
// (hook +0x108) then holds the used-bone list (+8, count +4), boneCount 64-byte matrices (+0xC, rounded up to 16; copied
// last to first with lq/sq), the index words (+0x14) and the weight rows (+0x18); +0 = boneCount. When that block can't be
// had the record is freed (hook +0x11C) and 0 returned
#include "decomp_d.h"
namespace fn_00282068 {
PS2X_DECOMP(0x282068, CreateSkin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1B0);
    const uint32_t count = arg(ctx, 0), bones = arg(ctx, 1), givenUsed = arg(ctx, 2), keepWeightCount = arg(ctx, 3);
    const uint32_t weights = reg(ctx, 8), indices = reg(ctx, 9), matrices = reg(ctx, 10);
    const uint32_t sp = frame.at(0), usedCount = sp + 0x100; // the used-bone list is built at sp, its length at sp + 0x100
    const uint32_t hooks = 0x730FC8u, heapWord = 0x67E6E0u + 0x18;
    g.st32(usedCount, givenUsed);
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x118), {g.ld32(heapWord), 0x30116});
    const uint32_t skin = static_cast<uint32_t>(reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x3124F4u, {skin, 0, 0x48});
    const uint32_t maxWeights = skin + 0x10;
    if (keepWeightCount == 0)
    {
        g.st32(maxWeights, 1);
        bool full = false;
        for (uint32_t i = 0; i < count && !full; ++i)
        {
            const uint32_t row = weights + i * 16;
            for (uint32_t k = g.ld32(maxWeights); k < 4 && g.ld32(row + k * 4) != 0;)
            {
                g.st32(maxWeights, ++k);
                if (k == 4)
                    full = true;
            }
        }
    }
    uint32_t used = givenUsed;
    if (givenUsed == 0)
    {
        g.st32(usedCount, 0);
        for (uint32_t i = 0; i < count; ++i)
            for (uint32_t j = 0; j < g.ld32(maxWeights); ++j)
            {
                if (g.ld32(weights + i * 16 + j * 4) == 0)
                    continue;
                const uint32_t bone = (g.ld32(indices + i * 4) >> ((j * 8) & 31)) & 0xFF;
                const uint32_t listed = g.ld32(usedCount);
                bool fresh = true;
                for (uint32_t k = 0; k < listed && fresh; ++k)
                    fresh = g.ld8(sp + k) != bone;
                if (fresh)
                {
                    g.st8(sp + listed, bone);
                    g.st32(usedCount, listed + 1);
                }
            }
        used = g.ld32(usedCount);
    }
    const uint32_t size = count * 0x14 + (bones << 6) + used + 0xF;
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {size, 0x30116});
    const uint32_t block = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(skin + 0x44, block);
    if (block == 0)
    {
        jal(rdram, ctx, runtime, g.ld32(hooks + 0x11C), {g.ld32(heapWord), skin});
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {block, 0, size});
    const uint32_t list = g.ld32(skin + 0x44);
    const uint32_t mats = (list + used + 0xF) & ~0xFu;
    g.st32(skin + 0x0, bones);
    g.st32(skin + 0x4, used);
    g.st32(skin + 0x8, list);
    g.st32(skin + 0xC, mats);
    g.st32(skin + 0x18, mats + (bones << 6) + (count << 2));
    g.st32(skin + 0x14, mats + (bones << 6));
    if (used != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {list, sp, used});
    if (matrices != 0)
    {
        for (uint32_t b = g.ld32(skin) - 1; b != 0xFFFFFFFFu; --b) // last matrix first, 16 bytes at a time (lq/sq round down)
            for (uint32_t q = 0; q < 64; q += 16)
            {
                const uint32_t from = (matrices + b * 64 + q) & ~0xFu, to = (g.ld32(skin + 0xC) + b * 64 + q) & ~0xFu;
                for (uint32_t w = 0; w < 16; w += 4)
                    g.st32(to + w, g.ld32(from + w));
            }
    }
    if (indices != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(skin + 0x14), indices, count << 2});
    if (weights != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(skin + 0x18), weights, count << 4});
    ret(ctx, skin);
}
} // namespace fn_00282068

// ===== 0x282660 PluginStreamWrite282660 (was 00282660_PluginStreamWrite282660.cpp) =====
// 0x282660 PluginStreamWrite282660(stream, length, object) (plugin stream write callback; the extension is the
// pointer at object + *0x67E6E8): no extension = nothing to write. Objects with flag 0x1000000 (+8) go to 0x283610.
// Else writes a packed header word {count +0 low byte, +4 << 8, +0x10 << 16} (0x249E08 RwStreamWriteInt32), +4 bytes
// from +8 (0x24D6A8 RwStreamWrite), 4 * object's +0x14 bytes of ints from +0x14 (0x249E08), 16 times that of reals
// from +0x18 and 64 * count bytes of reals from +0xC (0x249D70), then 0x283C68(stream, extension). Returns stream,
// or NULL when any step fails.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00282660 {
PS2X_DECOMP(0x282660, PluginStreamWrite282660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (the first callee is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint64_t stream64 = reg64(ctx, 4);
    const uint32_t stream = static_cast<uint32_t>(stream64), object = arg(ctx, 2);
    setReg(ctx, 7, object);
    const uint32_t ext = g.ld32(object + g.ld32(0x67E6E8u));
    if (ext == 0)
        return ret(ctx, stream);
    setReg(ctx, 5, object);
    if (g.ld32(object + 8u) & 0x1000000u)
        return ret(ctx, call(rdram, ctx, runtime, 0x283610u, {stream}) != 0 ? stream : 0u);
    const uint32_t header = ((g.ld32(ext + 0x10u) << 16) & 0xFF0000u) | ((g.ld32(ext + 4u) << 8) & 0xFF00u) | g.ld8(ext);
    const uint32_t ints = g.ld32(object + 0x14u);
    g.st32(frame.at(0), header);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, frame.at(0), 4u}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(ext + 8u), g.ld32(ext + 4u)}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(ext + 0x14u), ints << 2}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249D70u, {stream, g.ld32(ext + 0x18u), ints << 4}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249D70u, {stream, g.ld32(ext + 0xCu), g.ld32(ext) << 6}) == 0)
        return ret(ctx, 0);
    return ret(ctx, call(rdram, ctx, runtime, 0x283C68u, {stream, ext}) != 0 ? stream : 0u);
}
} // namespace fn_00282660

// ===== 0x282790 PluginDataRead282790 (was 00282790_PluginDataRead282790.cpp) =====
// 0x282790 PluginDataRead282790(stream, ?, object) (RenderWare plugin stream read): an object flagged 0x1000000
// (+8) is read by 0x283768(stream, object). Otherwise a 4-byte header {kind, count, extra} is read
// (0x249EF8 RwStreamRead), the plugin data is made (0x282068(object +0x14 size, kind, count, extra, 0, 0, 0)) and
// filled: count bytes at +8 (0x24D518), size*4 bytes at +0x14 (0x249EF8), size*16 at +0x18 and data[0]*64 bytes at
// +0xC (0x249EA8 RwStreamReadReal), extra stored at +0x10, then 0x283A78(stream, data). Success attaches it
// (0x282DE8(object, data)) and returns stream; any failure returns NULL.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00282790 {
PS2X_DECOMP(0x282790, PluginDataRead282790, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    for (int i = 0; i < 6; ++i) // s5 at +0x20 up to s0 at +0x70, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[21 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 2), header = frame.at(0);
    if ((g.ld32(object + 8u) & 0x1000000u) != 0)
    {
        const uint32_t ok = call(rdram, ctx, runtime, 0x283768u, {stream, object});
        return ret(ctx, ok != 0 ? stream : 0u);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, header, 4}) == 0)
        return ret(ctx, 0);
    const uint32_t kind = g.ld8(header), count = g.ld8(header + 1u), extra = g.ld8(header + 2u);
    const uint32_t size = g.ld32(object + 0x14u);
    const uint32_t data = call(rdram, ctx, runtime, 0x282068u, {size, kind, count, extra, 0, 0, 0});
    if (data == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(data + 8u), count}) != count)
        return ret(ctx, 0);
    const uint32_t okWeights = call(rdram, ctx, runtime, 0x249EF8u, {stream, g.ld32(data + 0x14u), size << 2});
    setReg(ctx, 6, size << 4); // the branch's delay slot
    if (okWeights == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(data + 0x18u), size << 4}) == 0)
        return ret(ctx, 0);
    g.st32(data + 0x10u, extra);
    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(data + 0xCu), g.ld32(data) << 6}) == 0)
        return ret(ctx, 0);
    const uint32_t done = call(rdram, ctx, runtime, 0x283A78u, {stream, data});
    setReg(ctx, 4, object); // the branch's delay slot
    if (done == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x282DE8u, {object, data});
    return ret(ctx, stream);
}
} // namespace fn_00282790

// ===== 0x2828D8 SkinStreamRead (was 002828d8_SkinStreamRead.cpp) =====
// 0x2828D8 SkinStreamRead(stream, -, object, -, length): reads the skin of the object's geometry (object[0x18]).
// When 0x282E70(geometry) says it is handled elsewhere, the chunk is skipped (0x24D880(stream, length)) and the
// stream returned (0 when the skip fails). Otherwise: the bone count (0x249EF8, 4 bytes), the skin from
// 0x282068(vertices = geometry[0x14], bones, bones, 4, 0, 0, 0) {+0 bones, +4 used count, +8 used bones (bytes),
// +0xC matrices, +0x10 weights per vertex, +0x14 indices, +0x18 weights}, 4 bytes skipped, the indices (vertices
// * 4 bytes, 0x249EF8), the weights (vertices * 16, 0x249EA8), and per bone 0xC bytes skipped and its 0x40-byte
// matrix. Then +0x10 = the most weights any vertex has (from 1, counting on while the next weight is set, at
// most 4), +8 = the bones the vertices use (each index byte whose weight is set, in first-seen order, +4 their
// count), and 0x282DE8(geometry, skin) attaches it. Returns the stream, or 0 when a read fails.
// (The game unrolls the weight-count loop by two; the counts are compared unsigned.)
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002828d8 {
PS2X_DECOMP(0x2828D8, SkinStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the bone count at +0
    const uint32_t stream = arg(ctx, 0), length = arg(ctx, 4);
    const uint32_t geometry = g.ld32(arg(ctx, 2) + 0x18u);
    const uint32_t bonesAt = stackFrame.at(0);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x70, 16}, {0x30, 20}, {0x60, 17}, {0x50, 18}, {0x40, 19}, {0x20, 21}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x10, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x10, 31, false);
        return ret(ctx, value);
    };

    if (call(rdram, ctx, runtime, 0x282E70u, {geometry}) != 0)
        return finish(call(rdram, ctx, runtime, 0x24D880u, {stream, length}) != 0 ? stream : 0u);

    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, bonesAt, 4}) == 0)
        return finish(0);
    const uint32_t vertices = g.ld32(geometry + 0x14u);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    setReg(ctx, 10, 0);
    const uint32_t skin =
        call(rdram, ctx, runtime, 0x282068u, {vertices, g.ld32(bonesAt), g.ld32(bonesAt), 4});
    if (call(rdram, ctx, runtime, 0x24D880u, {stream, 4}) == 0)
        return finish(0);
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, g.ld32(skin + 0x14u), vertices << 2}) == 0)
        return finish(0);
    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(skin + 0x18u), vertices << 4}) == 0)
        return finish(0);
    for (uint32_t bone = 0; bone < g.ld32(skin); ++bone)
    {
        if (call(rdram, ctx, runtime, 0x24D880u, {stream, 0xC}) == 0)
            return finish(0);
        if (call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(skin + 0xCu) + bone * 0x40u, 0x40}) == 0)
            return finish(0);
    }

    // the most weights per vertex: each vertex may raise it while its next weight is set
    const uint32_t weights = g.ld32(skin + 0x18u);
    g.st32(skin + 0x10u, 1);
    for (uint32_t i = 0; i < vertices; ++i)
    {
        bool full = false;
        for (uint32_t k = g.ld32(skin + 0x10u); k < 4 && g.ld32(weights + i * 16u + k * 4u) != 0; ++k)
        {
            g.st32(skin + 0x10u, g.ld32(skin + 0x10u) + 1u);
            if (g.ld32(skin + 0x10u) == 4)
            {
                full = true;
                break;
            }
        }
        if (full)
            break;
    }

    // the bones used, in the order they are first seen
    const uint32_t indices = g.ld32(skin + 0x14u), used = g.ld32(skin + 8u);
    const uint32_t weightRows = g.ld32(skin + 0x18u);
    g.st32(skin + 4u, 0);
    for (uint32_t i = 0; i < vertices; ++i)
    {
        for (uint32_t j = 0; j < g.ld32(skin + 0x10u); ++j)
        {
            if (g.ld32(weightRows + i * 16u + j * 4u) == 0)
                continue;
            const uint8_t bone = static_cast<uint8_t>(g.ld32(indices + i * 4u) >> (j * 8u));
            const uint32_t count = g.ld32(skin + 4u);
            bool seen = false;
            for (uint32_t k = 0; k < count; ++k)
            {
                if (g.ld8(used + k) == bone)
                {
                    seen = true;
                    break;
                }
            }
            if (!seen)
            {
                g.st8(used + count, bone);
                g.st32(skin + 4u, g.ld32(skin + 4u) + 1u);
            }
        }
    }
    call(rdram, ctx, runtime, 0x282DE8u, {geometry, skin});
    return finish(stream);
}
} // namespace fn_002828d8

// ===== 0x282CB8 RegisterPlugin116 (was 00282cb8_RegisterPlugin116.cpp) =====
// 0x282CB8 RegisterPlugin116(): registers RenderWare plugin 0x116 with its callbacks: on the engine (0x225798:
// size 0, constructor 0x282F28, destructor 0x283018; offset kept at 0x67E6E0), on atomics (0x255E78: 4 bytes,
// 0x283118 / 0x283130 / 0x283150; offset at 0x67E6E4) with stream callbacks (0x255F08: 0x2828D8 / 0x283370 /
// 0x283378), an always callback (0x255F40: 0x283170) and a rights callback (0x255F68: 0x283240), and on clumps
// (0x256C90: 4 bytes, 0x283088 / 0x2830A0 / 0x283110; offset at 0x67E6E8) with stream callbacks (0x256CD8: 0x282790
// / 0x282660 / 0x2832E0). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00282cb8 {
PS2X_DECOMP(0x282CB8, RegisterPlugin116, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kOffsets = 0x67E6E0u, kPlugin = 0x116u;
    g.st32(kOffsets, call(rdram, ctx, runtime, 0x225798u, {0, kPlugin, 0x282F28u, 0x283018u}));
    g.st32(kOffsets + 4u, call(rdram, ctx, runtime, 0x255E78u, {4, kPlugin, 0x283118u, 0x283130u, 0x283150u}));
    call(rdram, ctx, runtime, 0x255F08u, {kPlugin, 0x2828D8u, 0x283370u, 0x283378u});
    call(rdram, ctx, runtime, 0x255F40u, {kPlugin, 0x283170u});
    call(rdram, ctx, runtime, 0x255F68u, {kPlugin, 0x283240u});
    g.st32(kOffsets + 8u, call(rdram, ctx, runtime, 0x256C90u, {4, kPlugin, 0x283088u, 0x2830A0u, 0x283110u}));
    call(rdram, ctx, runtime, 0x256CD8u, {kPlugin, 0x282790u, 0x282660u, 0x2832E0u});
    return ret(ctx, 1);
}
} // namespace fn_00282cb8

// ===== 0x282DB8 SetAtOffset67E6E4 (was 00282db8_SetAtOffset67E6E4.cpp) =====
// 0x282DB8 SetAtOffset67E6E4(value, value2): the word at p + the offset held at 0x67E6E4 = value; returns p.
#include "ps2x_decomp.h"
namespace fn_00282db8 {
PS2X_DECOMP(0x282DB8, SetAtOffset67E6E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    const uint32_t t1 = g.ld32(0x67E6E4u);
    g.st32(value + t1, value2);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns value (the whole register)
    retVoid(ctx);
}
} // namespace fn_00282db8

// ===== 0x282DD0 GetAtBase67E6E4 (was 00282dd0_GetAtBase67E6E4.cpp) =====
// 0x282DD0 GetAtBase67E6E4(value): the word at p + the offset held at 0x67E6E4.
#include "ps2x_decomp.h"
namespace fn_00282dd0 {
PS2X_DECOMP(0x282DD0, GetAtBase67E6E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x67E6E4u)));
}
} // namespace fn_00282dd0

// ===== 0x282DE8 SetAttachedObject (was 00282de8_SetAttachedObject.cpp) =====
// 0x282DE8 SetAttachedObject(object, attached): the object keeps a pointer at the plugin offset in 0x67E6E8. If
// it already holds attached (all 64 bits, word sign-extended), returns object. Otherwise releases the old one
// (0x283940(object, attached)) if any, stores attached and, if that is not NULL, sets it up with 0x283380(object):
// returns object, or NULL if that fails.
#include "ps2x_decomp.h"
namespace fn_00282de8 {
PS2X_DECOMP(0x282DE8, SetAttachedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kPluginOffset = 0x67E6E0u + 8u;
    const uint64_t object = reg64(ctx, 4), attached = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(object);
    const uint32_t old = g.ld32(o + g.ld32(kPluginOffset));
    setReg(ctx, 2, old);
    if (attached == reg64(ctx, 2))
    {
        setReg64(ctx, 2, object);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (old != 0)
        call(rdram, ctx, runtime, 0x283940u);
    g.st32(o + g.ld32(kPluginOffset), static_cast<uint32_t>(attached));
    if (attached == 0)
    {
        setReg64(ctx, 2, object);
        ctx->pc = reg(ctx, 31);
        return;
    }
    setReg64(ctx, 4, object);
    call(rdram, ctx, runtime, 0x283380u);
    setReg64(ctx, 3, reg64(ctx, 2));
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00282de8

// ===== 0x282E70 GetPluginSlot67E6E8 (was 00282e70_GetPluginSlot67E6E8.cpp) =====
// 0x282E70 GetPluginSlot67E6E8(object): the object's plugin word (object + the plugin offset kept at 0x67E6E8).
#include "ps2x_decomp.h"
namespace fn_00282e70 {
PS2X_DECOMP(0x282E70, GetPluginSlot67E6E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x67E6E8u);
    setReg(ctx, 3, offset);
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    return ret(ctx, g.ld32(slot));
}
} // namespace fn_00282e70

// ===== 0x282E90 DestroyRecordObject (was 00282e90_DestroyRecordObject.cpp) =====
// 0x282E90 DestroyRecordObject(obj): frees obj's buffer at +0x44 with RwFree when set, clears its record
// (0x283C08 FreeRecord2C), then gives obj back to the free list at 0x67E6F8 with RwFreeListFree. Returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00282e90 {
PS2X_DECOMP(0x282E90, DestroyRecordObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t buffer = g.ld32(obj + 0x44u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rw_engine::kGlobals);
        setReg(ctx, 3, rwFree);
        call(rdram, ctx, runtime, rwFree);
    }
    call(rdram, ctx, runtime, 0x283C08u, {obj});
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    setReg(ctx, 6, 0x680000u);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(0x67E6F8u), obj});
    ret(ctx, 0);
}
} // namespace fn_00282e90

// ===== 0x282EF8 GetField0_282EF8 (was 00282ef8_GetField0_282EF8.cpp) =====
// 0x282EF8 GetField0_282EF8(obj): the word at +0 of the object.
#include "ps2x_decomp.h"
namespace fn_00282ef8 {
PS2X_DECOMP(0x282EF8, GetField0_282EF8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj));
}
} // namespace fn_00282ef8

// ===== 0x282F00 GetField18_282F00 (was 00282f00_GetField18_282F00.cpp) =====
// 0x282F00 GetField18_282F00(obj): the word at +0x18 of the object.
#include "ps2x_decomp.h"
namespace fn_00282f00 {
PS2X_DECOMP(0x282F00, GetField18_282F00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x18));
}
} // namespace fn_00282f00

// ===== 0x282F08 GetField14_282F08 (was 00282f08_GetField14_282F08.cpp) =====
// 0x282F08 GetField14_282F08(obj): the word at +0x14 of the object.
#include "ps2x_decomp.h"
namespace fn_00282f08 {
PS2X_DECOMP(0x282F08, GetField14_282F08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x14));
}
} // namespace fn_00282f08

// ===== 0x282F10 GetField0C_282F10 (was 00282f10_GetField0C_282F10.cpp) =====
// 0x282F10 GetField0C(object): the word at object + 0x0C.
#include "ps2x_decomp.h"
namespace fn_00282f10 {
PS2X_DECOMP(0x282F10, GetField0C_282F10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x0Cu));
}
} // namespace fn_00282f10

// ===== 0x282F18 SkinGlobalsOpen (was 00282f18_SkinGlobalsOpen.cpp) =====
// 0x282F18 SkinGlobalsOpen(instance): opens the skin plugin's globals at 0x67E6E0 (the entry point lies four
// instructions early, in the previous function's tail: they only set v0). On the first open (+0x20 open count 0):
// picks the platform flags (1, 3 when 0x2257D8(0x120) is not -1, | 4 when 0x2257D8(0x12E) is not -1) for 0x283998,
// creates a free list (0x24C338(0x48, gp[-0x77B4], 4, gp[-0x77B0], 0x706358, 0x40116)) at +0x18, and allocates
// (RwEngineInstance malloc 0x7310D0) 0x400F cleared bytes at +0x10, +0xC = them 16-aligned. The open count grows by
// one either way; returns the instance.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00282f18 {
PS2X_DECOMP(0x282F18, SkinGlobalsOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t instance = arg(ctx, 0);
    constexpr uint32_t kGlobals = 0x67E6E0u, kMalloc = 0x7310D0u;
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x20, 17}, {0x10, 18}, {0x30, 16}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    setReg(ctx, 17, kGlobals);
    setReg(ctx, 18, instance);

    if (g.ld32(kGlobals + 0x20u) == 0)
    {
        setReg(ctx, 16, 1);
        uint32_t flags = call(rdram, ctx, runtime, 0x2257D8u, {0x120}) != 0xFFFFFFFFu ? 3u : 1u;
        setReg(ctx, 16, flags);
        if (call(rdram, ctx, runtime, 0x2257D8u, {0x12E}) != 0xFFFFFFFFu)
            flags |= 4u;
        call(rdram, ctx, runtime, 0x283998u, {flags});
        const uint32_t gp = reg(ctx, 28);
        const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                                   {0x48, g.ld32(gp - 0x77B4u), 4, g.ld32(gp - 0x77B0u), 0x706358u, 0x40116u});
        const uint32_t malloc = g.ld32(kMalloc);
        g.st32(kGlobals + 0x18u, list);
        setReg(ctx, 6, malloc); // the jalr goes through a2
        const uint32_t memory = call(rdram, ctx, runtime, malloc, {0x400F, 0x40116u});
        g.st32(kGlobals + 0x10u, memory);
        call(rdram, ctx, runtime, 0x3124F4u, {memory, 0, 0x400F}); // memset
        g.st32(kGlobals + 0xCu, (g.ld32(kGlobals + 0x10u) + 0xFu) & 0xFFFFFFF0u);
    }
    g.st32(kGlobals + 0x20u, g.ld32(kGlobals + 0x20u) + 1u);
    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x0, 31, false);
    return ret(ctx, instance);
}

// port 5547: the game's own entry is 0x282F28, the constructor RegisterPlugin116 hands over (0x282F18's four
// instructions only set v0, which this function sets itself). The census (5546b) found the game going in at
// 0x282F28, which had no hand-written function: recompiled code ran.
PS2X_DECOMP(0x282F28, SkinGlobalsOpen_282F28, ps2x_decomp::Calls)
{
    ps2xDecomp_SkinGlobalsOpen(rdram, ctx, runtime);
}
} // namespace fn_00282f18

// ===== 0x283018 ReleaseRef67E6E0 (was 00283018_ReleaseRef67E6E0.cpp) =====
// 0x283018 ReleaseRef67E6E0(x): counts down the users at 0x67E700 (0x67E6E0 + 0x20); at 0 runs 0x2839A0(), unlinks
// the entry at +0x18 (0x24C418) and frees the block at +0x10 (memoryFuncs rwfree), clearing both; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00283018 {
PS2X_DECOMP(0x283018, ReleaseRef67E6E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBlock = 0x67E6E0u;
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(kBlock + 0x20u) - 1u;
    g.st32(kBlock + 0x20u, count);
    setReg(ctx, 3, 0x680000u);
    setReg(ctx, 2, count);
    if (count == 0)
    {
        call(rdram, ctx, runtime, 0x2839A0u);
        call(rdram, ctx, runtime, 0x24C418u, {g.ld32(kBlock + 0x18u)});
        g.st32(kBlock + 0x18u, 0);
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {g.ld32(kBlock + 0x10u)});
        g.st32(kBlock + 0x10u, 0);
    }
    return ret(ctx, x);
}
} // namespace fn_00283018

// ===== 0x283088 ClearPluginSlot_283088 (was 00283088_ClearPluginSlot_283088.cpp) =====
// 0x283088 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at 0x67E6E8) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00283088 {
PS2X_DECOMP(0x283088, ClearPluginSlot_283088, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x67E6E8u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
} // namespace fn_00283088

// ===== 0x2830A0 RebuildPlugin67E6E8 (was 002830a0_RebuildPlugin67E6E8.cpp) =====
// 0x2830A0 RebuildPlugin67E6E8(obj): when obj's plugin word (obj + the offset at 0x67E6E8) is set, 0x283940(obj) and
// then the word = 0x282E90(old word); returns obj.
#include "ps2x_decomp.h"
namespace fn_002830a0 {
PS2X_DECOMP(0x2830A0, RebuildPlugin67E6E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBlock = 0x67E6E0u;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t word = g.ld32(obj + g.ld32(kBlock + 8u));
    setReg(ctx, 3, 0x680000u);
    setReg(ctx, 2, obj);
    if (word == 0)
        return ret(ctx, obj);
    call(rdram, ctx, runtime, 0x283940u);
    call(rdram, ctx, runtime, 0x282E90u, {word});
    const uint32_t slot = obj + g.ld32(kBlock + 8u);
    g.st32(slot, reg(ctx, 2));
    setReg(ctx, 3, slot);
    return ret(ctx, obj);
}
} // namespace fn_002830a0

// ===== 0x283110 ReturnSelf_283110 (was 00283110_ReturnSelf_283110.cpp) =====
// 0x283110 ReturnSelf(object): returns its first argument unchanged (the whole 64-bit register, as daddu copies it).
#include "ps2x_decomp.h"
namespace fn_00283110 {
PS2X_DECOMP(0x283110, ReturnSelf_283110, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00283110

// ===== 0x283118 ClearPluginSlot_283118 (was 00283118_ClearPluginSlot_283118.cpp) =====
// 0x283118 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at 0x67E6E4) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00283118 {
PS2X_DECOMP(0x283118, ClearPluginSlot_283118, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x67E6E4u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
} // namespace fn_00283118

// ===== 0x283130 ClearPluginSlotIfSet67E6E4 (was 00283130_ClearPluginSlotIfSet67E6E4.cpp) =====
// 0x283130 ClearPluginSlotIfSet67E6E4(object): zeroes the plugin word (object + the offset kept at 0x67E6E4) when it
// isn't already 0; returns object.
#include "ps2x_decomp.h"
namespace fn_00283130 {
PS2X_DECOMP(0x283130, ClearPluginSlotIfSet67E6E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0) + g.ld32(0x67E6E4u);
    setReg(ctx, 3, slot);
    if (g.ld32(slot) != 0)
        g.st32(slot, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00283130

// ===== 0x283150 CopyPluginSlot67E6E4 (was 00283150_CopyPluginSlot67E6E4.cpp) =====
// 0x283150 CopyPluginSlot67E6E4(dst, src): copies src's plugin word to dst's (both at + the offset kept at
// 0x67E6E4); returns dst.
#include "ps2x_decomp.h"
namespace fn_00283150 {
PS2X_DECOMP(0x283150, CopyPluginSlot67E6E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x67E6E4u);
    setReg(ctx, 6, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t srcSlot = arg(ctx, 1) + offset, dstSlot = arg(ctx, 0) + offset;
    setReg(ctx, 5, srcSlot);
    setReg(ctx, 4, dstSlot);
    const uint32_t value = g.ld32(srcSlot);
    setReg(ctx, 3, value);
    g.st32(dstSlot, value);
    return retVoid(ctx);
}
} // namespace fn_00283150

// ===== 0x283170 RefreshMaterialMode (was 00283170_RefreshMaterialMode.cpp) =====
// 0x283170 RefreshMaterialMode(object): picks the object's mode: 2 when plugin 0x120 is registered (0x2257D8 gives
// its offset, -1 = none) and the object's byte at its offset (0x255F90) is set, else 1; then, when the object's
// +0x18 has the 0x67E6E8 plugin data (GetPluginSlot67E6E8), corrects the mode (mode 2 without plugin 0x120 becomes 1;
// otherwise mode 3 without plugin 0x12E becomes 1) and applies it (0x2839A8(object, mode)). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00283170 {
PS2X_DECOMP(0x283170, RefreshMaterialMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    auto pluginMissing = [&](uint32_t id)
    {
        call(rdram, ctx, runtime, 0x2257D8u, {id});
        return reg64(ctx, 2) == ~0ull;
    };
    uint32_t mode = 1;
    if (!pluginMissing(0x120))
    {
        const uint32_t offset = call(rdram, ctx, runtime, 0x255F90u, {0x120});
        if (g.ld8(object + offset) != 0)
            mode = 2;
    }
    const uint32_t data = g.ld32(object + 0x18u);
    if (data == 0)
        return ret(ctx, 1);
    if (call(rdram, ctx, runtime, 0x282E70u, {data}) == 0)
        return ret(ctx, 1);
    uint32_t use = mode;
    if (pluginMissing(0x120) && use == 2u)
        use = 1;
    else if (pluginMissing(0x12E))
        use = mode != 3u ? mode : 1u;
    call(rdram, ctx, runtime, 0x2839A8u, {object, use});
    return ret(ctx, 1);
}
} // namespace fn_00283170

// ===== 0x283240 MaterialModeCallback (was 00283240_MaterialModeCallback.cpp) =====
// 0x283240 MaterialModeCallback(object, a1, a2, mode): when the object's +0x18 has the 0x67E6E8 plugin data, corrects
// the given mode the way RefreshMaterialMode (0x283170) does (2 without plugin 0x120 -> 1, else 3 without plugin
// 0x12E -> 1) and applies it (0x2839A8(object, mode)). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00283240 {
PS2X_DECOMP(0x283240, MaterialModeCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 7);
    auto pluginMissing = [&](uint32_t id)
    {
        call(rdram, ctx, runtime, 0x2257D8u, {id});
        return reg64(ctx, 2) == ~0ull;
    };
    const uint32_t data = g.ld32(object + 0x18u);
    if (data == 0)
        return ret(ctx, 1);
    if (call(rdram, ctx, runtime, 0x282E70u, {data}) == 0)
        return ret(ctx, 1);
    uint64_t use = mode;
    if (pluginMissing(0x120) && use == 2u)
        use = 1;
    else if (pluginMissing(0x12E))
        use = mode != 3u ? mode : 1u;
    setReg64(ctx, 5, use);
    call(rdram, ctx, runtime, 0x2839A8u, {object});
    return ret(ctx, 1);
}
} // namespace fn_00283240

// ===== 0x2832E0 MaterialPluginStreamSize (was 002832e0_MaterialPluginStreamSize.cpp) =====
// 0x2832E0 MaterialPluginStreamSize(object): the stream size of the object's 0x67E6E8 plugin data (0 when none): with
// flag 0x1000000 in +8 it is 0x283948's answer; else 4 + 4 * n + 16 * n (n = object +0x14) + 64 * (data +0) + the
// data's +4 + 0x283D20(data, data +4, 4 * n).
#include "ps2x_decomp.h"
namespace fn_002832e0 {
PS2X_DECOMP(0x2832E0, MaterialPluginStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t data = g.ld32(object + g.ld32(0x67E6E8u));
    if (data == 0)
        return ret(ctx, 0);
    if (g.ld32(object + 8u) & 0x1000000u)
    {
        setReg(ctx, 7, data);
        call(rdram, ctx, runtime, 0x283948u);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t n = g.ld32(object + 0x14u);
    const uint32_t extra = g.ld32(data + 4u);
    const uint32_t size = extra + 4u + (n << 2) + (n << 4) + (g.ld32(data) << 6);
    setReg(ctx, 7, data);
    const uint32_t more = call(rdram, ctx, runtime, 0x283D20u, {data, extra, n << 2});
    return ret(ctx, size + more);
}
} // namespace fn_002832e0

// ===== 0x283370 ReturnSelf_283370 (was 00283370_ReturnSelf_283370.cpp) =====
// 0x283370 ReturnSelf(object): returns its first argument unchanged (the whole 64-bit register, as daddu copies it).
#include "ps2x_decomp.h"
namespace fn_00283370 {
PS2X_DECOMP(0x283370, ReturnSelf_283370, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00283370

// ===== 0x283378 Return0_283378 (was 00283378_Return0_283378.cpp) =====
// 0x283378 Return0(): returns 0 (only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00283378 {
PS2X_DECOMP(0x283378, Return0_283378, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
} // namespace fn_00283378

// ===== 0x283380 PackSkinWeights (was 00283380_PackSkinWeights.cpp) =====
// 0x283380 PackSkinWeights(geometry): unless the geometry's flags (+8) have bit 24, packs each vertex's bone indices
// into its 4 skin weights (skin = 0x282E70(geometry); +0x14 indices, 4 bytes per vertex, +0x18 weights, 4 floats;
// geometry +0x14 = vertex count): the low 10 bits of a weight become (bone + 1) * 4, a 0 weight becomes 0 (the first
// weight is never checked). When skin +0x30 is set the bones go through the byte table at skin +0x38 first.
// skin +0x1C ... +0x28 count the vertices with 1 ... 4 weights in use. Returns the geometry.
// PS2RECOMP-QUIRK: c.eq.s follows IEEE rules here (upper_fpu.h): -0 equals 0, NaN never equals; the EE FPU has no NaN.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00283380 {
PS2X_DECOMP(0x283380, PackSkinWeights, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t geometry = arg(ctx, 0);
    if (g.ld32(geometry + 8u) & 0x01000000u)
        return ret(ctx, geometry);
    const uint32_t skin = call(rdram, ctx, runtime, 0x282E70u, {geometry});
    const uint32_t vertices = g.ld32(geometry + 0x14u);
    const bool remapped = g.ld32(skin + 0x30u) != 0;
    const uint32_t weights = g.ld32(skin + 0x18u), indices = g.ld32(skin + 0x14u);
    for (uint32_t o = 0x1Cu; o <= 0x28u; o += 4)
        g.st32(skin + o, 0);
    if (vertices == 0)
        return ret(ctx, geometry);

    constexpr uint32_t kKeep = 0xFFFFFC00u;
    const uint32_t firstRemap = g.ld32(skin + 0x38u);
    ctx->f[1] = 0.0f;
    for (uint32_t i = 0; i < vertices; ++i)
    {
        const uint32_t weight = weights + i * 16u, index = indices + i * 4u;
        // the bone of weight k (the table is read once for the first two, again for the others)
        auto bone = [&](uint32_t k) {
            const uint32_t b = g.ld8(index + k);
            if (!remapped)
                return b;
            return static_cast<uint32_t>(g.ld8((k < 2 ? firstRemap : g.ld32(skin + 0x38u)) + b));
        };
        uint32_t counter = skin + 0x1Cu; // moves on for every weight in use after the first
        ctx->f[0] = g.ldf(weight + 4u);
        g.st32(weight, (g.ld32(weight) & kKeep) | ((bone(0) + 1u) << 2));
        for (uint32_t k = 1; k < 4; ++k)
        {
            uint32_t packed = g.ld32(weight + 4u * k) & kKeep;
            if (eq_s(ctx->f[0], 0.0f))
                packed = 0;
            else
            {
                packed |= (bone(k) + 1u) << 2;
                counter += 4u;
            }
            if (k < 3)
                ctx->f[0] = g.ldf(weight + 4u * (k + 1));
            g.st32(weight + 4u * k, packed);
        }
        g.st32(counter, g.ld32(counter) + 1u);
    }
    return ret(ctx, geometry);
}
} // namespace fn_00283380

// ===== 0x283610 PluginDataWrite283610 (was 00283610_PluginDataWrite283610.cpp) =====
// 0x283610 PluginDataWrite283610(stream, object) (RenderWare plugin stream write): the object's plugin data (the
// word at object + the plugin offset, 0x67E6E0 +8) is sized as data[0]*64 + 0x14 + data[1] + 0x10 + 0x283D20(data),
// a chunk header written (0x249BD0(stream, 1, size - 12, 0x37002, 0x65)), then the word 4 and the packed word
// {byte data[0], byte data[1] << 8, byte data[4] << 16} (0x249E08 RwStreamWrite), data[1] bytes from +8 and
// data[0]*64 bytes from +0xC (0x24D6A8), 16 bytes from +0x1C, and the rest by 0x283C68(stream, data). Returns
// stream, or NULL when a write fails.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00283610 {
PS2X_DECOMP(0x283610, PluginDataWrite283610, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1), plugin = 0x67E6E0u, words = frame.at(0);
    g.st32(words, 4);
    uint32_t data = g.ld32(object + g.ld32(plugin + 8u));
    const uint32_t fixed = (g.ld32(data) << 6) + 0x14u + g.ld32(data + 4u);
    const uint32_t size = fixed + 0x10u + call(rdram, ctx, runtime, 0x283D20u, {data});
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1, size - 0xCu, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    const uint32_t okWord = call(rdram, ctx, runtime, 0x249E08u, {stream, words, 4});
    setReg(ctx, 8, 0xFF0000u); // the branch's delay slot
    if (okWord == 0)
        return ret(ctx, 0);
    data = g.ld32(object + g.ld32(plugin + 8u));
    const uint32_t low = g.ld8(data);
    g.st32(words + 4u, ((g.ld32(data + 0x10u) << 16) & 0xFF0000u) | ((g.ld32(data + 4u) << 8) & 0xFF00u) | low);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, words + 4u, 4, low}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(data + 8u), g.ld32(data + 4u)}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(data + 0xCu), g.ld32(data) << 6}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, data + 0x1Cu, 0x10}) == 0)
        return ret(ctx, 0);
    const uint32_t ok = call(rdram, ctx, runtime, 0x283C68u, {stream, data});
    return ret(ctx, ok != 0 ? stream : 0u);
}
} // namespace fn_00283610

// ===== 0x283768 StreamReadObject116 (was 00283768_StreamReadObject116.cpp) =====
// 0x283768 StreamReadObject116(stream, owner): reads object 0x116's struct chunk (0x249C28, type 1; a version outside
// 0x35000-0x37002 raises error {0x116, 0x24A120(0x80000004)} through 0x24A068 and gives 0): a word that must be 4,
// then a 0x48-byte record from the free list at *0x67E6F8 (RwEngineInstance +0x118, hint 0x30116; cleared) whose
// +0 / +4 / +0x10 come from the bytes of the next word. One malloc (+0x108) of +0 * 64 + +4 + 15 bytes (kept at
// +0x44) holds, 16-aligned, +0 * 64 bytes (+0xC) and then +4 bytes (+8); both are read (0x24D518, +8 first), then
// 16 bytes into +0x1C (0x249EF8) and the rest by 0x283A78; the record goes to the owner (0x282DE8). Returns the
// stream, or 0 when a read fails.
#include "ps2x_decomp.h"
namespace fn_00283768 {
PS2X_DECOMP(0x283768, StreamReadObject116, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: error at +0, chunk info +0x10 / +0x14, words +0x18 / +0x1C
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t stream = arg(ctx, 0), owner = arg(ctx, 1);
    const uint32_t error = stackFrame.at(0), sizeAt = stackFrame.at(0x10), versionAt = stackFrame.at(0x14);
    const uint32_t checkAt = stackFrame.at(0x18), shapeAt = stackFrame.at(0x1C);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, sizeAt, versionAt}) == 0)
        return ret(ctx, 0);
    if (g.ld32(versionAt) - 0x35000u >= 0x2003u)
    {
        g.st32(error, 0x116u);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, checkAt, 4}) == 0 || g.ld32(checkAt) != 4)
        return ret(ctx, 0);
    const uint32_t record = call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {g.ld32(0x67E6F8u), 0x30116u});
    call(rdram, ctx, runtime, 0x3124F4u, {record, 0, 0x48u});
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, shapeAt, 4}) == 0)
        return ret(ctx, 0);
    const uint32_t rows = g.ld8(shapeAt), tail = g.ld8(shapeAt + 1u);
    g.st32(record, rows);
    g.st32(record + 4u, tail);
    g.st32(record + 0x10u, g.ld8(shapeAt + 2u));
    const uint32_t bytes = (rows << 6) + tail;
    g.st32(sizeAt, bytes);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {bytes + 0xFu, 0x30116u});
    const uint32_t aligned = (block + 0xFu) & 0xFFFFFFF0u;
    const uint32_t second = aligned + (g.ld32(record) << 6);
    g.st32(record + 0x44u, block);
    g.st32(record + 8u, second);
    g.st32(record + 0xCu, aligned);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, second, tail}) != tail)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(record + 0xCu), rows << 6}) != (rows << 6))
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, record + 0x1Cu, 0x10u}) != stream)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x283A78u, {stream, record}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x282DE8u, {owner, record});
    return ret(ctx, stream);
}
} // namespace fn_00283768

// ===== 0x283940 ReturnArg0_283940 (was 00283940_ReturnArg0_283940.cpp) =====
// 0x283940 ReturnArg0_283940(): returns its argument 0 unchanged.
#include "ps2x_decomp.h"
namespace fn_00283940 {
PS2X_DECOMP(0x283940, ReturnArg0_283940, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
} // namespace fn_00283940

// ===== 0x283948 GetBlockData (was 00283948_GetBlockData.cpp) =====
// 0x283948 GetBlockData(obj): b = *(obj + the offset at 0x67E6E8); returns (b->+0 * 64 + 0x14 + b->+4) + 0x10 +
// 0x283D20(b).
#include "ps2x_decomp.h"
namespace fn_00283948 {
PS2X_DECOMP(0x283948, GetBlockData, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = g.ld32(arg(ctx, 0) + g.ld32(0x67E6E8u));
    const uint32_t base = (g.ld32(b) << 6) + 0x14 + g.ld32(b + 4);
    const uint32_t v = call(rdram, ctx, runtime, 0x283D20u, {b});
    ret(ctx, base + 0x10 + v);
}
} // namespace fn_00283948
