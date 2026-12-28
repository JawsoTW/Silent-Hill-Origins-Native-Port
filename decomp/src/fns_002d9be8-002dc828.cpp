// Hand-written game functions 0x2D9BE8 to 0x2DC828 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2D9BE8 CallHandlerEntry
//   0x2D9C40 CallHandlerEntryByRef
//   0x2D9C98 CallHandlerEntryByRef2
//   0x2D9CF0 CallHandlerEntryChecked
//   0x2D9D48 CallHandlerEntryFloatRef
//   0x2D9DC0 QueryHandlerEntry
//   0x2D9E38 QueryHandlerEntry2D9E38
//   0x2D9EC8 QueryHandlerEntry2D9EC8
//   0x2D9F48 GetOrCreate14
//   0x2D9F98 Register707BF8Unless10
//   0x2D9FD0 CreateObjectOfClass
//   0x2DA2E0 InitPacketHeader
//   0x2DA440 FreeBankEntryLinks
//   0x2DA5C0 StartSoundChannels
//   0x2DA660 Shutdown2DA660
//   0x2DA6A0 PrepareAndAlloc
//   0x2DA708 DetachSoundChannel
//   0x2DA800 ObjectDataSize
//   0x2DA8A0 ForEachInList
//   0x2DA908 MatchKeyCallback
//   0x2DA928 BroadcastVirtual2C
//   0x2DA9C0 BroadcastVirtual30
//   0x2DAA58 GpWord74AC_2DAA58
//   0x2DAAC8 ForEachChannel
//   0x2DAB50 GetTable707C20
//   0x2DAB60 AcquireBankBinding
//   0x2DAE40 ArraysCovered2DAE40
//   0x2DAFA8 InitSoundEntryPool
//   0x2DB008 FreeAllInRing7028
//   0x2DB068 RunAllUntilFail2DB068
//   0x2DB0E0 ReleaseRef
//   0x2DB148 Call2DF588Then2DF538_2DB148
//   0x2DB188 CreateSoundChannelObject
//   0x2DB230 DestroySoundBank
//   0x2DB348 FindKey16InList
//   0x2DB3F0 SetEntryArrays2DB3F0
//   0x2DB590 CreateValuePair2DB590
//   0x2DB7B8 DestroySoundEntry
//   0x2DB948 InitSoundBanks
//   0x2DBAA0 CreateSoundEntries
//   0x2DBD70 ShutDownSoundEntries
//   0x2DBE10 ResolveRef2DBE10
//   0x2DBE68 Check684110With2DBAA0
//   0x2DBE90 Register707CA8Unless1C
//   0x2DBEC8 ReleaseVoiceBanks
//   0x2DBFA0 InitList
//   0x2DBFB8 InitList_2DBFB8
//   0x2DBFD0 LinkNode20
//   0x2DC010 RingRemove
//   0x2DC060 FindKey16InRing
//   0x2DC0D0 FindInRingByKey18
//   0x2DC108 ListNth
//   0x2DC158 Nothing2DC158
//   0x2DC160 SetId2DC160
//   0x2DC1D8 CallAllocHook
//   0x2DC200 CallFreeHook
//   0x2DC230 CallHook3
//   0x2DC258 AllocAligned64
//   0x2DC298 FreeAligned
//   0x2DC2B8 Forward2DC2B8To3151C8
//   0x2DC2D8 Forward2DC2D8To316060
//   0x2DC2F8 AllocZeroed
//   0x2DC348 SizeClassCode
//   0x2DC470 InitSoundSystem
//   0x2DC590 StartFrame2DC590
//   0x2DC5D0 Call2DAA58Then2DA9C0
//   0x2DC608 Call2DC590Then2DC5D0
//   0x2DC640 GpWord7440_2DC640
//   0x2DC648 StartSoundSystem
//   0x2DC6C8 SetMinimum16
//   0x2DC6F0 OpenDevice
//   0x2DC770 InitOnce225
//   0x2DC7A8 IsDefaultHandlerReady
//   0x2DC7F8 Call2DC158IfDefault
//   0x2DC828 ReadSoundGroup

// ===== 0x2D9BE8 CallHandlerEntry (was 002d9be8_CallHandlerEntry.cpp) =====
// 0x2D9BE8 CallHandlerEntry (obj, index, unused, value): entry = obj->+4->+4 + index*8 ({handler, u16 id}); calls
// handler(obj->+0, id, value, value); returns obj if the handler returned non-zero, else 0
#include "decomp_d.h"
namespace fn_002d9be8 {
PS2X_DECOMP(0x2D9BE8, CallHandlerEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 3);
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 4) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), value});
    ret(ctx, r != 0 ? obj : 0u);
}
} // namespace fn_002d9be8

// ===== 0x2D9C40 CallHandlerEntryByRef (was 002d9c40_CallHandlerEntryByRef.cpp) =====
// 0x2D9C40 CallHandlerEntryByRef (obj, index, unused, value): returns 0 for no obj; else entry = obj->+4->+4 + index*8 ({handler, u16 id})
// and handler(obj->+0, id, &value) is called with value in a word of the 0x30-byte stack frame (a3 still holds it too);
// returns obj if the handler returned non-zero, else 0
#include "decomp_d.h"
namespace fn_002d9c40 {
PS2X_DECOMP(0x2D9C40, CallHandlerEntryByRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(frame.at(0), arg(ctx, 3)); // the value, passed by reference
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 4) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), frame.at(0)});
    ret(ctx, r != 0 ? obj : 0u);
}
} // namespace fn_002d9c40

// ===== 0x2D9C98 CallHandlerEntryByRef2 (was 002d9c98_CallHandlerEntryByRef2.cpp) =====
// 0x2D9C98 CallHandlerEntryByRef2 (obj, index, unused, value): returns 0 for no obj; else entry = obj->+4->+4 + index*8 ({handler, u16 id})
// and handler(obj->+0, id, &value) is called with value in a word of the 0x30-byte stack frame (a3 still holds it too);
// returns obj if the handler returned non-zero, else 0 (the same code as 0x2D9C40)
#include "decomp_d.h"
namespace fn_002d9c98 {
PS2X_DECOMP(0x2D9C98, CallHandlerEntryByRef2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(frame.at(0), arg(ctx, 3)); // the value, passed by reference
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 4) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), frame.at(0)});
    ret(ctx, r != 0 ? obj : 0u);
}
} // namespace fn_002d9c98

// ===== 0x2D9CF0 CallHandlerEntryChecked (was 002d9cf0_CallHandlerEntryChecked.cpp) =====
// 0x2D9CF0 CallHandlerEntryChecked (obj, index, unused, value): CallHandlerEntry with a null check: returns 0 for no obj, else
// handler(obj->+0, id, value, value) and obj if it returned non-zero, else 0
#include "decomp_d.h"
namespace fn_002d9cf0 {
PS2X_DECOMP(0x2D9CF0, CallHandlerEntryChecked, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 3);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 4) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), value});
    ret(ctx, r != 0 ? obj : 0u);
}
} // namespace fn_002d9cf0

// ===== 0x2D9D48 CallHandlerEntryFloatRef (was 002d9d48_CallHandlerEntryFloatRef.cpp) =====
// 0x2D9D48 CallHandlerEntryFloatRef (obj, index, x f12): returns 0 for no obj; else entry = obj->+4->+4 + index*8 ({handler, u16 id}),
// and handler(obj->+0, id, &x) is called with x in a word of the 0x30-byte stack frame; returns obj if the handler
// returned non-zero, else 0
#include "decomp_d.h"
namespace fn_002d9d48 {
PS2X_DECOMP(0x2D9D48, CallHandlerEntryFloatRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.stf(frame.at(0), farg(ctx, 0));
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 4) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), frame.at(0)});
    ret(ctx, r != 0 ? obj : 0u);
}
} // namespace fn_002d9d48

// ===== 0x2D9DC0 QueryHandlerEntry (was 002d9dc0_QueryHandlerEntry.cpp) =====
// 0x2D9DC0 QueryHandlerEntry (obj, index, unused, &ok): entry = obj->+4->+8 + index*8 ({handler, u16 id}); handler(obj->+0, id,
// &result) with result in the 0x40-byte stack frame; if ok is given it is set to 1 when the handler returned non-zero
// (and obj isn't 0), else 0. Returns the result word
#include "decomp_d.h"
namespace fn_002d9dc0 {
PS2X_DECOMP(0x2D9DC0, QueryHandlerEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ok = arg(ctx, 3);
    const Frame frame(ctx, 0x40);
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 8) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), frame.at(0)});
    const uint32_t found = r != 0 ? obj : 0u;
    if (ok != 0)
        g.st32(ok, found != 0 ? 1u : 0u);
    ret(ctx, g.ld32(frame.at(0)));
}
} // namespace fn_002d9dc0

// ===== 0x2D9E38 QueryHandlerEntry2D9E38 (was 002d9e38_QueryHandlerEntry2D9E38.cpp) =====
// 0x2D9E38 QueryHandlerEntry2D9E38 (obj, index, unused, &ok): the same code as QueryHandlerEntry (0x2D9DC0): handler from obj->+4->+8 +
// index*8, called as handler(obj->+0, id, &result); ok (if given) = 1 when it returned non-zero, else 0; returns result
#include "decomp_d.h"
namespace fn_002d9e38 {
PS2X_DECOMP(0x2D9E38, QueryHandlerEntry2D9E38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ok = arg(ctx, 3);
    const Frame frame(ctx, 0x40);
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 8) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), frame.at(0)});
    const uint32_t found = r != 0 ? obj : 0u;
    if (ok != 0)
        g.st32(ok, found != 0 ? 1u : 0u);
    ret(ctx, g.ld32(frame.at(0)));
}
} // namespace fn_002d9e38

// ===== 0x2D9EC8 QueryHandlerEntry2D9EC8 (was 002d9ec8_QueryHandlerEntry2D9EC8.cpp) =====
// 0x2D9EC8 QueryHandlerEntry2D9EC8 (obj, index, unused, &ok): the same code as QueryHandlerEntry (0x2D9DC0): handler from obj->+4->+8 +
// index*8, called as handler(obj->+0, id, &result); ok (if given) = 1 when it returned non-zero, else 0; returns result
#include "decomp_d.h"
namespace fn_002d9ec8 {
PS2X_DECOMP(0x2D9EC8, QueryHandlerEntry2D9EC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ok = arg(ctx, 3);
    const Frame frame(ctx, 0x40);
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 8) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), frame.at(0)});
    const uint32_t found = r != 0 ? obj : 0u;
    if (ok != 0)
        g.st32(ok, found != 0 ? 1u : 0u);
    ret(ctx, g.ld32(frame.at(0)));
}
} // namespace fn_002d9ec8

// ===== 0x2D9F48 GetOrCreate14 (was 002d9f48_GetOrCreate14.cpp) =====
// 0x2D9F48 GetOrCreate14 (obj): p = obj->+0x14; when set, p->+0x10 = 1; else p = 0x2E0600(0x707BF8, 0x3080B) and p->+0x10 = 0;
// returns p
#include "decomp_d.h"
namespace fn_002d9f48 {
PS2X_DECOMP(0x2D9F48, GetOrCreate14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = g.ld32(arg(ctx, 0) + 0x14);
    if (p != 0)
    {
        g.st32(p + 0x10, 1);
        ret(ctx, p);
        return;
    }
    p = jal(rdram, ctx, runtime, 0x2E0600u, {0x707BF8u, 0x3080Bu});
    g.st32(p + 0x10, 0);
    ret(ctx, p);
}
} // namespace fn_002d9f48

// ===== 0x2D9F98 Register707BF8Unless10 (was 002d9f98_Register707BF8Unless10.cpp) =====
// 0x2D9F98 Register707BF8Unless10 (item): returns 1 when bit 0 of item->+0x10 is set; otherwise returns 0x2E07A8(0x707BF8, item)
// (a static list)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d9f98 {
PS2X_DECOMP(0x2D9F98, Register707BF8Unless10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    if (g.ld32(item + 0x10) & 1)
    {
        ret(ctx, 1);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E07A8u, {0x707BF8u, item})), retVoid(ctx));
}
} // namespace fn_002d9f98

// ===== 0x2D9FD0 CreateObjectOfClass (was 002d9fd0_CreateObjectOfClass.cpp) =====
// 0x2D9FD0 CreateObjectOfClass(cls, group, flags, data, allocFn, allocArg): makes an object of the class.
//   With tracking on (gp-0x74AC): no group means 0x2DAA58() (the default one), and 0x2E3F00(*group, cls) must agree
//   (else 0).
//   Without data, the class's defaults are made by its +0x3C(0, buffer) in a buffer (0x200 bytes on the stack, or
//   0x2DC1D8(cls +0x44, 0x1080B) for a bigger size; 0 when that fails); with no +0x3C the data is 0.
//   size = 0x2DA800(cls, flags & 7, &extra); when the class key (+0) matches the 16 bytes at 0x6AEFC0
//   (0x2DF450 = 0), the alignment 1 << (cls +0x40 >> 28) is added to it.
//   The memory comes from allocFn(cls, allocArg, data, size) (flags |= 0x20) or else 0x2DA6A0(cls, &flags, data,
//   size). With an alignment, a misaligned block is rounded up and the original pointer kept for freeing just
//   before it (flags |= 8) or, with less than four bytes of room there, just after the object (flags |= 0x10).
//   No memory: the buffer is freed (0x2DC200), 0. Else object +0x24 = group, 0x2DA2E0(object, cls, flags, extra),
//   with tracking the object goes on the group's list (+0xC; links at object +0x14 / +0x18), and the class's
//   +0x28(object, group, data, allocFn, allocArg) must succeed (else the buffer is freed, the object unlinked and
//   destroyed (0x2E4258(object, 0, 0)), 0). Then the buffer is freed and the object goes on the list at gp-0x7038
//   (links +4 / +8). Returns the object.
// Values the game copies whole from returned registers (daddu) are kept 64-bit for the next call's arguments.
// 0x2C0-byte frame: the default buffer +0, the key +0x200, extra +0x210, flags +0x214, ra +0x220, fp +0x230,
// s7..s0 +0x240..+0x2B0.
#include "ps2x_decomp.h"
namespace fn_002d9fd0 {
PS2X_DECOMP(0x2D9FD0, CreateObjectOfClass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cls64 = reg64(ctx, 4), allocFn64 = reg64(ctx, 8), allocArg64 = reg64(ctx, 9);
    const uint32_t cls = static_cast<uint32_t>(cls64), allocFn = static_cast<uint32_t>(allocFn64);
    uint64_t group64 = reg64(ctx, 5), data64 = reg64(ctx, 7);
    Frame f(ctx, 0x2C0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x2B0, 0x2A0, 0x290, 0x280, 0x270, 0x260, 0x250, 0x240}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x230u, saved[16]);
    g.st64(sp + 0x238u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x220u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t flags = sp + 0x214u, extra = sp + 0x210u;
    setReg(ctx, 6, reg(ctx, 6) & 7u);
    g.st32(flags, reg(ctx, 6));

    if (g.ld32(gp - 0x74ACu) != 0)
    {
        if (static_cast<uint32_t>(group64) == 0)
            group64 = fn(0x2DAA58u);
        setReg(ctx, 4, g.ld32(static_cast<uint32_t>(group64)));
        setReg64(ctx, 5, cls64);
        if (fn(0x2E3F00u) == 0)
            return finish(0);
    }
    const uint32_t group = static_cast<uint32_t>(group64);
    uint64_t buffer64 = 0; // s6: an allocated defaults buffer
    if (static_cast<uint32_t>(data64) == 0)
    {
        data64 = sp;
        if (!(g.ld16(cls + 0x44u) < 0x201u))
        {
            setReg(ctx, 4, g.ld16(cls + 0x44u));
            setReg(ctx, 5, 0x1080Bu);
            buffer64 = fn(0x2DC1D8u);
            data64 = buffer64;
            if (static_cast<uint32_t>(buffer64) == 0)
                return finish(0);
        }
        if (const uint32_t defaults = g.ld32(cls + 0x3Cu); defaults == 0)
            data64 = 0;
        else
        {
            setReg(ctx, 4, 0);
            setReg64(ctx, 5, data64);
            fn(defaults);
        }
    }
    const uint32_t data = static_cast<uint32_t>(data64);
    const auto freeBuffer = [&]() {
        if (static_cast<uint32_t>(buffer64) != 0)
        {
            setReg64(ctx, 4, buffer64);
            fn(0x2DC200u);
        }
    };
    setReg64(ctx, 4, cls64);
    setReg(ctx, 5, g.ld32(flags));
    setReg(ctx, 6, extra);
    uint64_t size64 = fn(0x2DA800u);
    // the class key against the one at 0x6AEFC0
    const uint64_t key0 = g.ld64(0x6AEFC0u), key1 = g.ld64(0x6AEFC8u);
    g.st64(sp + 0x200u, key0);
    g.st64(sp + 0x208u, key1);
    setReg(ctx, 4, sp + 0x200u);
    setReg(ctx, 5, g.ld32(cls));
    setReg64(ctx, 6, key1);
    setReg(ctx, 8, 0x6AEFC0u);
    uint32_t align = 0;
    if (fn(0x2DF450u) == 0)
    {
        align = 1u << (g.ld32(cls + 0x40u) >> 28);
        size64 = sx(static_cast<uint32_t>(size64) + align);
    }
    uint64_t object64 = 0;
    if (allocFn != 0)
    {
        setReg64(ctx, 4, cls64);
        setReg64(ctx, 5, allocArg64);
        setReg64(ctx, 6, data64);
        setReg64(ctx, 7, size64);
        object64 = fn(allocFn);
        if (static_cast<uint32_t>(object64) != 0)
            g.st32(flags, g.ld32(flags) | 0x20u);
    }
    if (static_cast<uint32_t>(object64) == 0)
    {
        setReg64(ctx, 4, cls64);
        setReg(ctx, 5, flags);
        setReg64(ctx, 6, data64);
        setReg64(ctx, 7, size64);
        object64 = fn(0x2DA6A0u);
    }
    if (align != 0 && (static_cast<uint32_t>(object64) & (align - 1u)) != 0)
    {
        const uint32_t raw = static_cast<uint32_t>(object64);
        const uint32_t aligned = (raw - 1u + align) & ~(align - 1u);
        if (aligned - raw < 4u)
        {
            g.st32(aligned + static_cast<uint32_t>(size64), raw);
            g.st32(flags, g.ld32(flags) | 0x10u);
        }
        else
        {
            g.st32(aligned - 4u, raw);
            g.st32(flags, g.ld32(flags) | 8u);
        }
        object64 = sx(aligned);
    }
    const uint32_t object = static_cast<uint32_t>(object64);
    if (object == 0)
    {
        freeBuffer();
        return finish(0);
    }
    g.st32(object + 0x24u, group);
    setReg64(ctx, 4, object64);
    setReg64(ctx, 5, cls64);
    setReg(ctx, 6, g.ld32(flags));
    setReg(ctx, 7, g.ld32(extra));
    fn(0x2DA2E0u);
    if (g.ld32(gp - 0x74ACu) != 0)
    {
        const uint32_t first = g.ld32(group + 0xCu);
        g.st32(object + 0x18u, group + 0xCu);
        g.st32(object + 0x14u, first);
        g.st32(g.ld32(group + 0xCu) + 4u, object + 0x14u);
        g.st32(group + 0xCu, object + 0x14u);
    }
    setReg64(ctx, 5, group64);
    if (const uint32_t made = g.ld32(g.ld32(object) + 0x28u); made != 0)
    {
        setReg64(ctx, 6, data64);
        setReg64(ctx, 7, allocFn64);
        setReg64(ctx, 8, allocArg64);
        setReg64(ctx, 4, object64);
        if (static_cast<uint32_t>(fn(made)) == 0)
        {
            freeBuffer();
            if (g.ld32(gp - 0x74ACu) != 0)
            {
                g.st32(g.ld32(object + 0x18u), g.ld32(object + 0x14u));
                g.st32(g.ld32(object + 0x14u) + 4u, g.ld32(object + 0x18u));
            }
            setReg64(ctx, 4, object64);
            setReg(ctx, 5, 0);
            setReg(ctx, 6, 0);
            fn(0x2E4258u);
            return finish(0);
        }
    }
    freeBuffer();
    g.st32(object + 8u, gp - 0x7038u);
    g.st32(object + 4u, g.ld32(gp - 0x7038u));
    g.st32(g.ld32(gp - 0x7038u) + 4u, object + 4u);
    g.st32(gp - 0x7038u, object + 4u);
    finish(object64);
}
} // namespace fn_002d9fd0

// ===== 0x2DA2E0 InitPacketHeader (was 002da2e0_InitPacketHeader.cpp) =====
// 0x2DA2E0 InitPacketHeader (hdr, owner, flags, offset): hdr->+0 = owner, +0x1C = flags, +0x20 = data = hdr + offset.
// With flags bit 0 it builds two lists in a block: the block is data (+ owner->+0x40 low 28 bits, + 4 more with bit 1)
// or, when data is 0, hdr + 0x28 (bit 1: + 0x2C). Block: +0 = first table (12-byte self-linked nodes, owner->+0x4C->+0xC
// of them), +4 = second table after it (8-byte self-linked nodes, count owner->+0x4C->+0xE). Then with flags bit 1 it
// clears the word at data + owner->+0x40 (or hdr + 0x28 if data is 0), and makes +0xC an empty ring with +0x14 = +0x18 = 0.
// Returns hdr + 0xC
#include "decomp_d.h"
namespace fn_002da2e0 {
PS2X_DECOMP(0x2DA2E0, InitPacketHeader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t hdr = arg(ctx, 0), owner = arg(ctx, 1), flags = arg(ctx, 2);
    const uint32_t data = hdr + arg(ctx, 3);
    const uint32_t kOffsetMask = 0x0FFFFFFF;
    g.st32(hdr + 0x00, owner);
    g.st32(hdr + 0x1C, flags);
    g.st32(hdr + 0x20, data);
    if (flags & 1)
    {
        uint32_t block;
        if (data != 0)
            block = data + (g.ld32(owner + 0x40) & kOffsetMask) + ((flags & 2) ? 4u : 0u);
        else
            block = (flags & 2) ? hdr + 0x2C : hdr + 0x28;
        const uint32_t nodes = block + 8;
        g.st32(block + 0, nodes);
        g.st32(block + 4, nodes + g.ld16(g.ld32(owner + 0x4C) + 0xC) * 12);
        const uint32_t count12 = g.ld16(g.ld32(owner + 0x4C) + 0xC);
        for (uint32_t i = 0; i < count12; i = (i + 1) & 0xFFFF)
        {
            const uint32_t node = nodes + i * 12;
            g.st32(node + 8, node);
            g.st32(node + 0, node);
            g.st32(node + 4, node);
        }
        const uint32_t count8 = g.ld16(g.ld32(owner + 0x4C) + 0xE);
        const uint32_t second = g.ld32(block + 4);
        for (uint32_t i = 0; i < count8; i = (i + 1) & 0xFFFF)
        {
            const uint32_t node = second + i * 8;
            g.st32(node + 4, node);
            g.st32(node + 0, node);
        }
    }
    if (g.ld32(hdr + 0x1C) & 2)
    {
        const uint32_t dataNow = g.ld32(hdr + 0x20);
        const uint32_t word = dataNow != 0 ? dataNow + (g.ld32(g.ld32(hdr) + 0x40) & kOffsetMask) : hdr + 0x28;
        g.st32(word, 0);
    }
    const uint32_t ring = hdr + 0xC;
    g.st32(hdr + 0x14, 0);
    g.st32(hdr + 0x10, ring);
    g.st32(hdr + 0x0C, ring);
    g.st32(hdr + 0x18, 0);
    ret(ctx, ring);
}
} // namespace fn_002da2e0

// ===== 0x2DA440 FreeBankEntryLinks (was 002da440_FreeBankEntryLinks.cpp) =====
// 0x2DA440 FreeBankEntryLinks(bank, index, kind): unlinks and frees every link node in one of a bank's lists. The
// list table is the bank's +0x20 block (plus *(+0)+0x40 & 0x0FFFFFFF, and 4 more with flag 2 of +0x1C), or without
// a block +0x28 (+0x2C with flag 2). Kind 1 lists are 0xC bytes each (head +0, end +4) with nodes linked 0x14 into
// themselves, the others 8 bytes (from the table's +4) with nodes linked at 0xC. Each node is taken off its two
// rings (+0xC/+0x10 and +0x14/+0x18) and freed to the pool 0x707C48 (FreePoolBlock 0x2E07A8). Returns the bank.
// 0x50-byte frame: ra +0, s3 +0x10, s2 +0x20, s1 +0x30, s0 +0x40.
#include "ps2x_decomp.h"
namespace fn_002da440 {
PS2X_DECOMP(0x2DA440, FreeBankEntryLinks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t bank64 = reg64(ctx, 4);
    const uint32_t bank = reg(ctx, 4), index = reg(ctx, 5), kind = reg(ctx, 6);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(sp + 0x20u, s[4]);
    g.st64(sp + 0x28u, s[5]);
    g.st64(sp + 0x40u, s[0]);
    g.st64(sp + 0x48u, s[1]);
    g.st64(sp + 0x30u, s[2]);
    g.st64(sp + 0x38u, s[3]);
    g.st64(sp + 0x10u, s[6]);
    g.st64(sp + 0x18u, s[7]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t block = g.ld32(bank + 0x20u), flags = g.ld32(bank + 0x1Cu);
    uint32_t table;
    if (block != 0)
        table = block + (g.ld32(g.ld32(bank) + 0x40u) & 0x0FFFFFFFu) + ((flags & 2u) ? 4u : 0u);
    else
        table = (flags & 2u) ? bank + 0x2Cu : bank + 0x28u;
    const auto freeAll = [&](uint32_t list, uint32_t link) {
        uint32_t at = g.ld32(list);
        const uint32_t end = g.ld32(list + 4u);
        while (at != end)
        {
            const uint32_t node = at - link;
            at = g.ld32(at);
            g.st32(g.ld32(node + 0x10u), g.ld32(node + 0xCu)); // off the first ring
            g.st32(g.ld32(node + 0xCu) + 4u, g.ld32(node + 0x10u));
            const uint32_t prev = g.ld32(node + 0x18u);
            g.st32(prev, g.ld32(node + 0x14u)); // and the second
            setReg(ctx, 4, 0x707C48u);
            setReg(ctx, 5, node);
            setReg(ctx, 6, prev);
            setReg(ctx, 7, node);
            g.st32(g.ld32(node + 0x14u) + 4u, g.ld32(node + 0x18u));
            call(rdram, ctx, runtime, 0x2E07A8u);
        }
    };
    if (kind == 1u)
        freeAll(g.ld32(table) + index * 0xCu, 0x14u);
    else
        freeAll(g.ld32(table + 4u) + index * 8u, 0xCu);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, bank64);
    retVoid(ctx);
}
} // namespace fn_002da440

// ===== 0x2DA5C0 StartSoundChannels (was 002da5c0_StartSoundChannels.cpp) =====
// 0x2DA5C0 StartSoundChannels (): empties the ring at gp-0x7038 and clears gp-0x7030, makes the 0x1C-byte pool 0x707C48 (0x2E09C0(0x1C,
// 0x10, 0x40, 0, t0 = pool, t1 = 0x4080B)), then the channel 0x2D9FD0(gp-0x6F98, 0, 0, 0, t0 = 0x2DAB50, t1 = 0) goes to
// gp-0x74AC with gp-0x74A8 = 1; 1 when both worked, else the pool is freed (0x2E0B40), gp-0x74A8 = 0 and 0
#include "decomp_d.h"
namespace fn_002da5c0 {
PS2X_DECOMP(0x2DA5C0, StartSoundChannels, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = 0x6BB070u - 0x7038u, pool = 0x707C48u;
    g.st32(0x6BB070u - 0x7034u, ring);
    g.st32(ring, ring);
    g.st32(0x6BB070u - 0x7030u, 0);
    setReg(ctx, 8, pool);
    setReg(ctx, 9, 0x4080Bu);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x1Cu, 0x10u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {
        g.st32(0x6BB070u - 0x74A8u, 0);
        ret(ctx, 0);
        return;
    }
    const uint32_t owner = g.ld32(0x6BB070u - 0x6F98u);
    g.st32(0x6BB070u - 0x74A8u, 1);
    setReg(ctx, 8, 0x2DAB50u);
    setReg(ctx, 9, 0);
    const uint32_t ch = jal(rdram, ctx, runtime, 0x2D9FD0u, {owner, 0u, 0u, 0u});
    g.st32(0x6BB070u - 0x74ACu, ch);
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E0B40u, {pool});
    g.st32(0x6BB070u - 0x74A8u, 0);
    ret(ctx, 0);
}
} // namespace fn_002da5c0

// ===== 0x2DA660 Shutdown2DA660 (was 002da660_Shutdown2DA660.cpp) =====
// 0x2DA660 Shutdown2DA660 (): sets gp-0x7030 to 1, calls 0x2DA708(gp-0x74AC word, 0, 0), clears gp-0x74AC, calls 0x2E0B40(0x707C48),
// clears gp-0x74A8; returns the last call's v0
#include "decomp_d.h"
namespace fn_002da660 {
PS2X_DECOMP(0x2DA660, Shutdown2DA660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t current = g.ld32(gp - 0x74AC);
    g.st32(gp - 0x7030, 1);
    jal(rdram, ctx, runtime, 0x2DA708u, {current, 0u, 0u});
    g.st32(gp - 0x74AC, 0);
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E0B40u, {0x707C48u});
    g.st32(gp - 0x74A8, 0);
    ret(ctx, r);
}
} // namespace fn_002da660

// ===== 0x2DA6A0 PrepareAndAlloc (was 002da6a0_PrepareAndAlloc.cpp) =====
// 0x2DA6A0 PrepareAndAlloc (obj, &flags, unused, size): unless obj->+0x48 is set, first 0x2E4130(obj, size, bit 2 of flags) (0 when
// that fails); then returns AllocFromSource (0x2E41F8)(obj, size)
#include "decomp_d.h"
namespace fn_002da6a0 {
PS2X_DECOMP(0x2DA6A0, PrepareAndAlloc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), size = arg(ctx, 3);
    const uint32_t flags = g.ld32(arg(ctx, 1));
    if (g.ld32(obj + 0x48) == 0)
    {
        jal(rdram, ctx, runtime, 0x2E4130u, {obj, size, (flags >> 2) & 1u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x2E41F8u, {obj, size});
    retVoid(ctx);
}
} // namespace fn_002da6a0

// ===== 0x2DA708 DetachSoundChannel (was 002da708_DetachSoundChannel.cpp) =====
// 0x2DA708 DetachSoundChannel (ch, a, b): its class (+0) +0x34 hook (when set); takes it off its parent list (+0x14 next, +0x18 prev, then
// cleared), empties its child ring at +0xC (just unlinking), with flag 1 of +0x1C runs ForEachChannel (0x2DAAC8) for kinds 1
// and 2; unlinks it from its own list (+4 next, +8 prev) and finishes with 0x2E4258(ch, a, b, prev)
#include "decomp_d.h"
namespace fn_002da708 {
PS2X_DECOMP(0x2DA708, DetachSoundChannel, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t ch64 = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6);
    const uint32_t ch = static_cast<uint32_t>(ch64), head = ch + 0xC;
    const uint32_t hook = g.ld32(g.ld32(ch) + 0x34);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook);
    if (g.ld32(ch + 0x14) != 0)
    {
        g.st32(g.ld32(ch + 0x18), g.ld32(ch + 0x14));
        g.st32(g.ld32(ch + 0x14) + 4, g.ld32(ch + 0x18));
        g.st32(ch + 0x18, 0);
        g.st32(ch + 0x14, 0);
    }
    for (uint32_t node = g.ld32(head); node != head;)
    {
        const uint32_t prev = g.ld32(node + 4), next = g.ld32(node);
        g.st32(prev, next);
        const uint32_t p2 = g.ld32(node + 4), n2 = g.ld32(node);
        g.st32(n2 + 4, p2);
        node = next;
    }
    if ((g.ld32(ch + 0x1C) & 1) != 0)
    {
        setReg64(ctx, 4, ch64);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, head);
        jal(rdram, ctx, runtime, 0x2DAAC8u);
        setReg64(ctx, 4, ch64);
        setReg(ctx, 5, 2);
        jal(rdram, ctx, runtime, 0x2DAAC8u);
    }
    const uint32_t prev = g.ld32(ch + 8);
    g.st32(prev, g.ld32(ch + 4));
    g.st32(g.ld32(ch + 4) + 4, g.ld32(ch + 8));
    setReg64(ctx, 4, ch64);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg(ctx, 7, prev);
    jal(rdram, ctx, runtime, 0x2E4258u);
    retVoid(ctx);
}
} // namespace fn_002da708

// ===== 0x2DA800 ObjectDataSize (was 002da800_ObjectDataSize.cpp) =====
// 0x2DA800 ObjectDataSize(obj, flags, out): 0x28 bytes, plus (when the low 28 bits of obj->+0x40 are set) a part
// of that many bytes after an alignment of 1 << (+0x40 >> 28) (its offset, (that alignment + 0x27) rounded down to
// it, goes to *out, else *out = 0), plus 4 with flags bit 1, plus 8 + 12 * u16 +0xC + 8 * u16 +0xE of obj->+0x4C
// with flags bit 0. out = 0: the offset goes to a word on the (dead) stack instead, as the original.
#include "ps2x_decomp.h"
namespace fn_002da800 {
PS2X_DECOMP(0x2DA800, ObjectDataSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t out = reg64(ctx, 6) != 0 ? arg(ctx, 2) : reg(ctx, 29) - 0x10;
    const uint32_t w = g.ld32(obj + 0x40);
    uint32_t size = 0x28;
    if ((w & 0x0FFFFFFFu) != 0)
    {
        const uint32_t align = 1u << ((w >> 28) & 31);
        const uint32_t off = (align + 0x27) & (0u - align);
        g.st32(out, off);
        size = off + (g.ld32(obj + 0x40) & 0x0FFFFFFFu);
    }
    else
        g.st32(out, 0);
    if (flags & 2)
        size += 4;
    if (flags & 1)
    {
        const uint32_t d = g.ld32(obj + 0x4C);
        size += 8;
        size += g.ld16(d + 0xC) * 0xCu;
        size += static_cast<uint32_t>(g.ld16(d + 0xE)) << 3;
    }
    ret(ctx, size);
}
} // namespace fn_002da800

// ===== 0x2DA8A0 ForEachInList (was 002da8a0_ForEachInList.cpp) =====
// 0x2DA8A0 ForEachInList (fn, user): walks the ring headed at gp-0x7038 (links at +0 of each item's +4 field) and calls
// fn(item, user) for each; stops and returns 0 as soon as one returns 0. Otherwise v0 is the last call's result, or
// v0 as it came in for an empty ring
#include "decomp_d.h"
namespace fn_002da8a0 {
PS2X_DECOMP(0x2DA8A0, ForEachInList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = arg(ctx, 0), user = arg(ctx, 1);
    const uint32_t head = reg(ctx, 28) - 0x7038;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        if (jal(rdram, ctx, runtime, fn, {link - 4, user}) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    retVoid(ctx);
}
} // namespace fn_002da8a0

// ===== 0x2DA908 MatchKeyCallback (was 002da908_MatchKeyCallback.cpp) =====
// 0x2DA908 MatchKeyCallback (item, search): a list-walk callback: if item->+0 equals search->+4 it stores item in search->+0 and
// returns 0 (stop), else 1 (go on)
#include "decomp_d.h"
namespace fn_002da908 {
PS2X_DECOMP(0x2DA908, MatchKeyCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), search = arg(ctx, 1);
    if (g.ld32(item) == g.ld32(search + 4))
    {
        g.st32(search, item);
        ret(ctx, 0);
        return;
    }
    ret(ctx, 1);
}
} // namespace fn_002da908

// ===== 0x2DA928 BroadcastVirtual2C (was 002da928_BroadcastVirtual2C.cpp) =====
// 0x2DA928 BroadcastVirtual2C (obj, childrenOnly): calls the vtable slot +0x2C (when set) on obj itself (unless childrenOnly) and then on
// each child of the ring at obj + 0xC (the child object sits 0x14 before its link); returns obj, or 0 once any call gave 0
// (an unset slot re-checks the last result instead, which on obj itself is the caller's v1)
#include "decomp_d.h"
namespace fn_002da928 {
PS2X_DECOMP(0x2DA928, BroadcastVirtual2C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t head = static_cast<uint32_t>(obj64) + 0xC;
    uint64_t result = obj64;
    uint64_t last = reg64(ctx, 3); // v1: the last call's result
    if (reg64(ctx, 5) == 0)
    {
        const uint32_t fn = g.ld32(g.ld32(static_cast<uint32_t>(obj64)) + 0x2C);
        if (fn != 0)
        {
            setReg64(ctx, 4, obj64);
            jal(rdram, ctx, runtime, fn);
            last = reg64(ctx, 2);
        }
        if (last == 0)
            result = 0;
    }
    for (uint32_t link = g.ld32(head); link != head;)
    {
        const uint32_t child = link - 0x14;
        const uint32_t fn = g.ld32(g.ld32(child) + 0x2C);
        link = g.ld32(link);
        if (fn != 0)
        {
            jal(rdram, ctx, runtime, fn, {child});
            last = reg64(ctx, 2);
        }
        if (last == 0)
            result = 0;
    }
    setReg64(ctx, 3, last);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002da928

// ===== 0x2DA9C0 BroadcastVirtual30 (was 002da9c0_BroadcastVirtual30.cpp) =====
// 0x2DA9C0 BroadcastVirtual30 (obj, childrenOnly): calls the vtable slot +0x30 (when set) on obj itself (unless childrenOnly) and then on
// each child of the ring at obj + 0xC (the child object sits 0x14 before its link); returns obj, or 0 once any call gave 0
// (an unset slot re-checks the last result instead, which on obj itself is the caller's v1)
#include "decomp_d.h"
namespace fn_002da9c0 {
PS2X_DECOMP(0x2DA9C0, BroadcastVirtual30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t head = static_cast<uint32_t>(obj64) + 0xC;
    uint64_t result = obj64;
    uint64_t last = reg64(ctx, 3); // v1: the last call's result
    if (reg64(ctx, 5) == 0)
    {
        const uint32_t fn = g.ld32(g.ld32(static_cast<uint32_t>(obj64)) + 0x30);
        if (fn != 0)
        {
            setReg64(ctx, 4, obj64);
            jal(rdram, ctx, runtime, fn);
            last = reg64(ctx, 2);
        }
        if (last == 0)
            result = 0;
    }
    for (uint32_t link = g.ld32(head); link != head;)
    {
        const uint32_t child = link - 0x14;
        const uint32_t fn = g.ld32(g.ld32(child) + 0x30);
        link = g.ld32(link);
        if (fn != 0)
        {
            jal(rdram, ctx, runtime, fn, {child});
            last = reg64(ctx, 2);
        }
        if (last == 0)
            result = 0;
    }
    setReg64(ctx, 3, last);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002da9c0

// ===== 0x2DAA58 GpWord74AC_2DAA58 (was 002daa58_GpWord74AC_2DAA58.cpp) =====
// 0x2DAA58 GpWord74AC_2DAA58 (): returns the word at gp-0x74AC
#include "decomp_d.h"
namespace fn_002daa58 {
PS2X_DECOMP(0x2DAA58, GpWord74AC_2DAA58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(reg(ctx, 28) - 0x74ACu));
}
} // namespace fn_002daa58

// ===== 0x2DAAC8 ForEachChannel (was 002daac8_ForEachChannel.cpp) =====
// 0x2DAAC8 ForEachChannel (obj, kind): n = the halfword +0xC (kind 1) or +0xE (else) of obj->+0->+0x4C; 0x2DA440(obj, i, kind) for
// i = 0 .. n-1 (v0 = obj->+0 when n is 0)
#include "decomp_d.h"
namespace fn_002daac8 {
PS2X_DECOMP(0x2DAAC8, ForEachChannel, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), kind = arg(ctx, 1);
    const uint32_t first = g.ld32(obj);
    const uint32_t n = g.ld16(g.ld32(first + 0x4C) + (reg64(ctx, 5) == 1 ? 0xC : 0xE));
    if (n == 0)
    {
        ret(ctx, first);
        return;
    }
    for (uint32_t i = 0; i < n; ++i)
        jal(rdram, ctx, runtime, 0x2DA440u, {obj, i, kind});
    retVoid(ctx);
}
} // namespace fn_002daac8

// ===== 0x2DAB50 GetTable707C20 (was 002dab50_GetTable707C20.cpp) =====
// 0x2DAB50 GetTable707C20 (): returns the address of the table at 0x707C20
#include "decomp_d.h"
namespace fn_002dab50 {
PS2X_DECOMP(0x2DAB50, GetTable707C20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0x707C20u);
}
} // namespace fn_002dab50

// ===== 0x2DAB60 AcquireBankBinding (was 002dab60_AcquireBankBinding.cpp) =====
// 0x2DAB60 AcquireBankBinding(bank, owner, alloc, allocArg): the binding between a bank and an owner (owner+0x4C
// holds a ring at +4 of bindings, linked at +0x14). An existing one gets its count (+0xC) raised. Otherwise, after
// 0x2DAE40(bank, owner, 1) agrees, a new one of 0x1C + 8 * (bank+0x14 + bank+0x16) bytes comes from alloc(size,
// allocArg) (then +0x10 = 1) or from CallAllocHook 0x2DC1D8(size, 0x3080A) (+0x10 = 0): +0 the bank, +4 / +8 its
// two tables of 8-byte entries (one per bank+0x14 / +0x16 key), count 0. Each entry is matched by key
// (Key16Compare 0x2DF450 of the bank's key at +0x10 / +0xC, 0x14 apart, with the owner's at +0x10 / +0x14, 0x18
// apart): the last match's index (halfword +4) and its value (+0x14) are kept. The binding goes to the ring's front.
// Returns it, or 0.
// 0xC0-byte frame: owner +0, the key count +4, the ring +8, the new link +0xC, a2 kept over calls +0x10, ra +0x20,
// fp +0x30, s7..s0 +0x40..+0xB0.
#include "ps2x_decomp.h"
namespace fn_002dab60 {
PS2X_DECOMP(0x2DAB60, AcquireBankBinding, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t bank64 = reg64(ctx, 4); // compared and passed as the whole register
    const uint32_t bank = reg(ctx, 4), alloc = reg(ctx, 6);
    const uint64_t allocArg = reg64(ctx, 7);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x20u, ra);
    g.st32(sp, reg(ctx, 5));
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const uint32_t links = g.ld32(reg(ctx, 5) + 0x4Cu); // s4
    const uint32_t ring = links + 4u;
    for (uint32_t at = g.ld32(ring); at != ring; at = g.ld32(at))
        if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(at - 0x14u)))) == bank64)
        {
            const uint32_t found = at - 0x14u;
            g.st32(found + 0xCu, g.ld32(found + 0xCu) + 1u);
            return finish(found);
        }
    setReg64(ctx, 4, bank64);
    setReg(ctx, 5, g.ld32(sp));
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x2DAE40u);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    const uint32_t size = g.ld16(bank + 0x14u) * 8u + (g.ld16(bank + 0x16u) * 8u + 0x1Cu);
    uint32_t binding;
    setReg(ctx, 4, size);
    if (alloc != 0)
    {
        setReg64(ctx, 5, allocArg);
        call(rdram, ctx, runtime, alloc);
        binding = reg(ctx, 2);
        if (binding == 0)
            return finish(0);
        g.st32(binding + 0x10u, 1);
    }
    else
    {
        setReg(ctx, 5, 0x3080Au);
        call(rdram, ctx, runtime, 0x2DC1D8u);
        binding = reg(ctx, 2);
        if (binding == 0)
            return finish(0);
        g.st32(binding + 0x10u, 0);
    }
    const uint32_t first = binding + 0x1Cu;
    g.st32(binding + 4u, first);
    g.st32(sp + 8u, ring);
    g.st32(sp + 0xCu, binding + 0x14u);
    g.st32(binding, bank);
    g.st32(binding + 0xCu, 0);
    g.st32(binding + 8u, first + g.ld16(bank + 0x14u) * 8u);
    // the entries: for each of the bank's keys, the owner's matching key
    const auto match = [&](uint32_t countOff, uint32_t ownerCountOff, uint32_t bankKeys, uint32_t ownerKeys, uint32_t table) {
        const uint32_t n = g.ld16(bank + countOff);
        g.st32(sp + 4u, n);
        const uint32_t m = g.ld16(g.ld32(g.ld32(sp) + 0x4Cu) + ownerCountOff);
        for (uint32_t i = 0; i < n; i = (i + 1u) & 0xFFFFu)
            for (uint32_t j = 0; j < m; j = (j + 1u) & 0xFFFFu)
            {
                const uint32_t mine = g.ld32(links + ownerKeys) + j * 0x18u;
                setReg(ctx, 5, g.ld32(g.ld32(bank + bankKeys) + i * 0x14u));
                setReg(ctx, 4, g.ld32(mine));
                setReg(ctx, 6, 0x18);
                uint8_t a2[16];
                std::memcpy(a2, &ctx->r[6], 16);
                for (uint32_t k = 0; k < 16; ++k)
                    g.st8(sp + 0x10u + k, a2[k]);
                call(rdram, ctx, runtime, 0x2DF450u);
                for (uint32_t k = 0; k < 16; ++k)
                    a2[k] = static_cast<uint8_t>(g.ld8(sp + 0x10u + k));
                std::memcpy(&ctx->r[6], a2, 16);
                if (reg64(ctx, 2) == 0)
                {
                    g.st16(g.ld32(binding + table) + i * 8u + 4u, static_cast<uint16_t>(j));
                    g.st32(g.ld32(binding + table) + i * 8u, g.ld32(g.ld32(links + ownerKeys) + j * 0x18u + 0x14u));
                }
            }
    };
    match(0x14u, 0xCu, 0x10u, 0x10u, 4u);
    match(0x16u, 0xEu, 0xCu, 0x14u, 8u);
    // to the front of the ring
    g.st32(binding + 0x14u, g.ld32(links + 4u));
    g.st32(binding + 0x18u, g.ld32(sp + 8u));
    g.st32(g.ld32(links + 4u) + 4u, g.ld32(sp + 0xCu));
    g.st32(links + 4u, g.ld32(sp + 0xCu));
    finish(binding);
}
} // namespace fn_002dab60

// ===== 0x2DAE40 ArraysCovered2DAE40 (was 002dae40_ArraysCovered2DAE40.cpp) =====
// 0x2DAE40 ArraysCovered2DAE40 (obj, other): checks that every entry of obj's two 0x14-byte arrays (+0x10 with u16 count +0x14, +0xC with +0x16)
// has the same id (0x2DF450 answers 0) as some 0x18-byte entry of other's extension +0x4C (+0x10 / count +0xC, +0x14 /
// count +0xE; see SetEntryArrays2DB3F0 / SetExtArrays2E39A0). Returns obj when all are found, else 0
#include "decomp_d.h"
namespace fn_002dae40 {
PS2X_DECOMP(0x2DAE40, ArraysCovered2DAE40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), other);
    const uint32_t ext = g.ld32(other + 0x4C);
    bool all = true;
    // (count of obj's array, its pointer field, other's count, other's pointer field)
    auto covered = [&](uint32_t count, uint32_t mineField, uint32_t theirs, uint32_t theirField) {
        for (uint32_t i = 0; i < count; ++i)
        {
            bool found = false;
            for (uint32_t j = 0; j < theirs; ++j)
            {
                jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(g.ld32(ext + theirField) + j * 0x18), g.ld32(g.ld32(obj + mineField) + i * 0x14)});
                if (reg64(ctx, 2) == 0)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                all = false;
        }
    };
    covered(g.ld16(obj + 0x14), 0x10, g.ld16(ext + 0xC), 0x10);
    covered(g.ld16(obj + 0x16), 0xC, g.ld16(g.ld32(g.ld32(frame.at(0)) + 0x4C) + 0xE), 0x14);
    ret(ctx, all ? obj : 0);
}
} // namespace fn_002dae40

// ===== 0x2DAFA8 InitSoundEntryPool (was 002dafa8_InitSoundEntryPool.cpp) =====
// 0x2DAFA8 InitSoundEntryPool(): empties the list at gp-0x7028 (next / prev both pointing at itself) and makes the
// pool 0x707C70 of 0x28-byte entries (0x2E09C0(0x28, 0x10, 0x40, 0, pool, 0x4080A)); marks the sound system
// started (gp-0x749C = 1, only when it works). Returns 1, or 0 when the pool could not be made.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2DAFA0 starts with two dead
// instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002dafa8 {
PS2X_DECOMP(0x2DAFA8, InitSoundEntryPool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t gp = reg(ctx, 28), list = gp - 0x7028u;
    g.st32(gp - 0x7024u, list);
    g.st32(list, list);
    setReg(ctx, 4, 0x28);
    setReg(ctx, 5, 0x10);
    setReg(ctx, 6, 0x40);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x707C70u);
    setReg(ctx, 9, 0x4080Au);
    call(rdram, ctx, runtime, 0x2E09C0u);
    const bool made = reg64(ctx, 2) != 0;
    if (made)
        g.st32(gp - 0x749Cu, 1);
    setReg(ctx, 2, made ? 1u : 0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002dafa8

// ===== 0x2DB008 FreeAllInRing7028 (was 002db008_FreeAllInRing7028.cpp) =====
// 0x2DB008 FreeAllInRing7028 (): 0x2DB230(node - 0x20) for every node of the ring at gp-0x7028 until it is empty, resets the ring,
// 0x2E0B40(0x707C70), then clears gp-0x749C
#include "decomp_d.h"
namespace fn_002db008 {
PS2X_DECOMP(0x2DB008, FreeAllInRing7028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x7028;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2DB230u, {node - 0x20});
    g.st32(head + 4, head);
    g.st32(head, head);
    jal(rdram, ctx, runtime, 0x2E0B40u, {0x707C70u});
    g.st32(gp - 0x749C, 0);
    retVoid(ctx);
}
} // namespace fn_002db008

// ===== 0x2DB068 RunAllUntilFail2DB068 (was 002db068_RunAllUntilFail2DB068.cpp) =====
// 0x2DB068 RunAllUntilFail2DB068 (fns, count): calls fns[0 .. count-1] in turn with no arguments set; returns 0 as soon as one returns
// 0, else 1
#include "decomp_d.h"
namespace fn_002db068 {
PS2X_DECOMP(0x2DB068, RunAllUntilFail2DB068, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fns = arg(ctx, 0), count = arg(ctx, 1);
    for (uint32_t i = 0; i < count; ++i)
    {
        // each function gets the registers as they are (a0 = the list only for the first one)
        if (jal(rdram, ctx, runtime, g.ld32(fns + i * 4)) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_002db068

// ===== 0x2DB0E0 ReleaseRef (was 002db0e0_ReleaseRef.cpp) =====
// 0x2DB0E0 ReleaseRef (obj): while refs are left (obj->+0xC) takes one off and returns 0; else unlinks obj from its list
// (+0x14 next, +0x18 prev), frees it with 0x2DC200 unless bit 0 of obj->+0x10 is set, and returns 1
#include "decomp_d.h"
namespace fn_002db0e0 {
PS2X_DECOMP(0x2DB0E0, ReleaseRef, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t refs = g.ld32(obj + 0xC);
    if (refs != 0)
    {
        g.st32(obj + 0xC, refs - 1);
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(obj + 0x18), g.ld32(obj + 0x14));
    g.st32(g.ld32(obj + 0x14) + 4, g.ld32(obj + 0x18));
    if ((g.ld32(obj + 0x10) & 1u) == 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {obj, obj});
    ret(ctx, 1);
}
} // namespace fn_002db0e0

// ===== 0x2DB148 Call2DF588Then2DF538_2DB148 (was 002db148_Call2DF588Then2DF538_2DB148.cpp) =====
// 0x2DB148 Call2DF588Then2DF538_2DB148 (a, b, c): 0x2DF588(a, b, c), then 0x2DF538(a, c); returns a
#include "decomp_d.h"
namespace fn_002db148 {
PS2X_DECOMP(0x2DB148, Call2DF588Then2DF538_2DB148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), c = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2DF588u);
    jal(rdram, ctx, runtime, 0x2DF538u, {a, c});
    ret(ctx, a);
}
} // namespace fn_002db148

// ===== 0x2DB188 CreateSoundChannelObject (was 002db188_CreateSoundChannelObject.cpp) =====
// 0x2DB188 CreateSoundChannelObject (ch): a new channel from the pool 0x707C70 (0x2E0600(pool, 0x3080A); 0 gives 0) gets mode 0 at +0x18, a
// given one mode 2; its fields +0xC..+0x1C are cleared, 0x2DF6C8(ch), and it goes on the front of the list at gp-0x7028
// (+0x20 next, +0x24 prev); returns ch
#include "decomp_d.h"
namespace fn_002db188 {
PS2X_DECOMP(0x2DB188, CreateSoundChannelObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t ch64 = reg64(ctx, 4);
    uint32_t mode = 2;
    if (ch64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2E0600u, {0x707C70u, 0x3080Au});
        ch64 = reg64(ctx, 2);
        if (ch64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        mode = 0;
    }
    const uint32_t ch = static_cast<uint32_t>(ch64), list = 0x6BB070u - 0x7028u;
    g.st32(ch + 0x18, mode);
    g.st16(ch + 0x14, 0);
    g.st16(ch + 0x16, 0);
    g.st32(ch + 0x10, 0);
    g.st32(ch + 0xC, 0);
    g.st32(ch + 0x1C, 0);
    setReg64(ctx, 4, ch64);
    jal(rdram, ctx, runtime, 0x2DF6C8u);
    g.st32(ch + 0x24, 0);
    g.st32(ch + 0x20, 0);
    const uint32_t first = g.ld32(list);
    g.st32(ch + 0x24, list);
    g.st32(ch + 0x20, first);
    g.st32(g.ld32(list) + 4, ch + 0x20);
    g.st32(list, ch + 0x20);
    setReg64(ctx, 2, ch64);
    retVoid(ctx);
}
} // namespace fn_002db188

// ===== 0x2DB230 DestroySoundBank (was 002db230_DestroySoundBank.cpp) =====
// 0x2DB230 DestroySoundBank (bank): its +0x1C hook (when set), 0x2DF5D8 on the bank and on each 0x14-byte entry of the +0x10 list (count
// +0x14) and the +0xC list (count +0x16), frees +0x10 with 0x2DC200 unless flag 1 of +0x18; unlinks it (+0x20 next, +0x24
// prev) and without flag 2 hands it to 0x2E07A8(0x707C70, bank); returns 1
#include "decomp_d.h"
namespace fn_002db230 {
PS2X_DECOMP(0x2DB230, DestroySoundBank, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t bank64 = reg64(ctx, 4);
    const uint32_t bank = static_cast<uint32_t>(bank64);
    const uint32_t hook = g.ld32(bank + 0x1C);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook);
    setReg64(ctx, 4, bank64);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    const uint32_t n1 = g.ld16(bank + 0x14);
    for (uint32_t i = 0; i < n1; i++)
    {
        setReg(ctx, 4, g.ld32(bank + 0x10) + i * 0x14);
        jal(rdram, ctx, runtime, 0x2DF5D8u);
    }
    const uint32_t n2 = g.ld16(bank + 0x16);
    for (uint32_t i = 0; i < n2; i++)
    {
        setReg(ctx, 4, g.ld32(bank + 0xC) + i * 0x14);
        jal(rdram, ctx, runtime, 0x2DF5D8u);
    }
    if ((g.ld32(bank + 0x18) & 1) == 0)
    {
        setReg(ctx, 4, g.ld32(bank + 0x10));
        jal(rdram, ctx, runtime, 0x2DC200u);
    }
    g.st32(g.ld32(bank + 0x24), g.ld32(bank + 0x20));
    g.st32(g.ld32(bank + 0x20) + 4, g.ld32(bank + 0x24));
    if ((g.ld32(bank + 0x18) & 2) == 0)
    {
        setReg(ctx, 4, 0x707C70u);
        setReg64(ctx, 5, bank64);
        jal(rdram, ctx, runtime, 0x2E07A8u);
    }
    ret(ctx, 1);
}
} // namespace fn_002db230

// ===== 0x2DB348 FindKey16InList (was 002db348_FindKey16InList.cpp) =====
// 0x2DB348 FindKey16InList (key): 0 for no key; else the first entry of the ring list at gp-0x7028 (links 0x20 into each entry)
// whose 16-byte key (entry->+0) equals key (0x2DF450), else 0
#include "decomp_d.h"
namespace fn_002db348 {
PS2X_DECOMP(0x2DB348, FindKey16InList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), head = reg(ctx, 28) - 0x7028;
    if (key == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
        if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(link - 0x20), key}) == 0)
        {
            ret(ctx, link - 0x20);
            return;
        }
    ret(ctx, 0);
}
} // namespace fn_002db348

// ===== 0x2DB3F0 SetEntryArrays2DB3F0 (was 002db3f0_SetEntryArrays2DB3F0.cpp) =====
// 0x2DB3F0 SetEntryArrays2DB3F0 (obj, a, countA, b, countB): gives obj two arrays of 0x14-byte entries (+0x10 a, +0xC b). An old pair is let go
// first (freed with 0x2DC200 unless +0x18 bit 0 says it was given). With both arrays given, each entry gets +8 = 0 and
// 0x2DBE10(entry + 0xC) (a 0 answer returns 0), the counts go to the u16s +0x14 / +0x16 and bit 0 is set. Otherwise one
// block of (countA + countB) * 0x14 bytes comes from 0x2DC1D8(.., 0x3080A) (0 when that fails), is split at countA and
// cleared (0x3124F4 = memset), and bit 0 is cleared. Returns obj
#include "decomp_d.h"
namespace fn_002db3f0 {
PS2X_DECOMP(0x2DB3F0, SetEntryArrays2DB3F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), countA = arg(ctx, 2), b = arg(ctx, 3), countB = arg(ctx, 4);
    const uint32_t old = g.ld32(obj + 0x10);
    if (old != 0 && g.ld32(obj + 0xC) != 0)
    {
        if ((g.ld32(obj + 0x18) & 1) == 0)
            jal(rdram, ctx, runtime, 0x2DC200u, {old});
        g.st32(obj + 0x10, 0);
        g.st32(obj + 0xC, 0);
    }
    if (a != 0 && b != 0)
    {
        for (const auto &[array, count] : {std::pair{a, countA}, std::pair{b, countB}})
            for (uint32_t i = 0; i < count; ++i)
            {
                const uint32_t entry = array + 0x14 * i;
                g.st32(entry + 8, 0);
                if (jal(rdram, ctx, runtime, 0x2DBE10u, {entry + 0xC}) == 0)
                {
                    ret(ctx, 0);
                    return;
                }
            }
        g.st32(obj + 0x10, a);
        g.st32(obj + 0xC, b);
        g.st16(obj + 0x14, static_cast<uint16_t>(countA));
        g.st16(obj + 0x16, static_cast<uint16_t>(countB));
        g.st32(obj + 0x18, g.ld32(obj + 0x18) | 1);
        ret(ctx, obj);
        return;
    }
    const uint32_t bytes = (countA + countB) * 0x14;
    const uint32_t block = jal(rdram, ctx, runtime, 0x2DC1D8u, {bytes, 0x3080Au});
    g.st32(obj + 0x10, block);
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0xC, block + countA * 0x14);
    jal(rdram, ctx, runtime, 0x3124F4u, {block, 0, bytes});
    g.st32(obj + 0x18, g.ld32(obj + 0x18) & 0xFFFFFFFEu);
    ret(ctx, obj);
}
} // namespace fn_002db3f0

// ===== 0x2DB590 CreateValuePair2DB590 (was 002db590_CreateValuePair2DB590.cpp) =====
// 0x2DB590 CreateValuePair2DB590 (type, a, b, obj, buffers): a record holding up to two values of `type` (0x2DC348 gives its size): obj or one from
// the pool 0x707CA8 (+0x1C = 1 for a given one, 0 else; the game stores that 0 even when the pool is empty, at address
// 0x1C). With buffers the values live there (+0xC = buffers, +0x10 = buffers + size; bit 1 of +0x1C). Without, each wanted
// value gets a block from the size-class pool of the table 0x6840E8 (5 pairs: pool, size) whose size matches, 0 when none
// does; a failure runs 0x2DBEC8 (and 0x2DBE90 for b) but carries on. a / b are copied in (0x1D7F70), then 0x2DF6C8(obj),
// +0x14 = type, +0x18 = 0 and it goes on the list 0x707C98 (0x2DBFD0). Returns obj (0 without one)
#include "decomp_d.h"
namespace fn_002db590 {
PS2X_DECOMP(0x2DB590, CreateValuePair2DB590, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t type = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), buffers = arg(ctx, 4);
    uint32_t obj = arg(ctx, 3);
    const uint32_t size = jal(rdram, ctx, runtime, 0x2DC348u, {type});
    if (obj == 0)
    {
        obj = jal(rdram, ctx, runtime, 0x2E0600u, {0x707CA8u, 0x30803u});
        g.st32(obj + 0x1C, 0); // stored before the check: address 0x1C when the pool is empty
    }
    else
        g.st32(obj + 0x1C, 1);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x10, 0);
    // a block of the size class that matches the type's size (pools at 0x6840E8: {pool, size} x 5), 0 when none does
    auto fromClass = [&](uint32_t slot) {
        const uint32_t want = jal(rdram, ctx, runtime, 0x2DC348u, {type});
        const uint32_t table = 0x6840E8u;
        setReg(ctx, 6, want);
        setReg(ctx, 7, table);
        for (uint32_t i = 0; i < 5; ++i)
        {
            setReg(ctx, 5, table + 4 + 8 * i);
            if (g.ld32(table + 8 * i + 4) == want)
            {
                const uint32_t block = jal(rdram, ctx, runtime, 0x2E0600u, {g.ld32(table + 8 * i), 0x30803u});
                g.st32(obj + slot, block);
                return block;
            }
        }
        setReg(ctx, 5, table + 4 + 8 * 5);
        g.st32(obj + slot, 0);
        return 0u;
    };
    if (buffers != 0)
    {
        g.st32(obj + 0x1C, g.ld32(obj + 0x1C) | 2);
        if (a != 0)
        {
            g.st32(obj + 0xC, buffers);
            if (b != 0)
                g.st32(obj + 0x10, buffers + jal(rdram, ctx, runtime, 0x2DC348u, {type}));
        }
        else if (b != 0)
            g.st32(obj + 0x10, buffers);
    }
    else
    {
        if (a != 0 && fromClass(0xC) == 0)
            jal(rdram, ctx, runtime, 0x2DBEC8u, {obj});
        if (b != 0 && fromClass(0x10) == 0)
        {
            jal(rdram, ctx, runtime, 0x2DBE90u, {obj});
            jal(rdram, ctx, runtime, 0x2DBEC8u, {obj});
        }
    }
    if (a != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(obj + 0xC), a, size});
    if (b != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(obj + 0x10), b, size});
    jal(rdram, ctx, runtime, 0x2DF6C8u, {obj});
    g.st32(obj + 0x14, type);
    g.st32(obj + 0x18, 0);
    jal(rdram, ctx, runtime, 0x2DBFD0u, {0x707C98u, obj});
    ret(ctx, obj);
}
} // namespace fn_002db590

// ===== 0x2DB7B8 DestroySoundEntry (was 002db7b8_DestroySoundEntry.cpp) =====
// 0x2DB7B8 DestroySoundEntry(entry, recursive): destroys a sound entry and the ones that refer to it. While
// FindInRingByKey18 0x2DC0D0 finds an entry keyed to this one in the ring 0x707C98, it is destroyed too (when
// recursive is 1; otherwise the search just runs again). Then the entry goes back to the pool 0x707CA8 (unless
// flag 1 of +0x1C), off the ring (RingRemove 0x2DC010) and through 0x2DF5D8. Without flag 2 its two buffers
// (+0xC and +0x10) are freed to the pool of their size class (SizeClassCode 0x2DC348 of +0x14) in the five
// {pool, code} pairs at 0x6840E8, when one matches. v0 is what the last call or search left.
// 0x50-byte frame: ra +0, s3 +0x10, s2 +0x20, s1 +0x30, s0 +0x40.

// The body, also run directly for the referring entries (as the game's jal to itself: the nested run saves the
// return address 0x2DB80C in its frame, which call() would not give it).
#include "ps2x_decomp.h"
namespace fn_002db7b8 {
static void destroySoundEntry(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t entry64 = reg64(ctx, 4), recursive = reg64(ctx, 5);
    const uint32_t entry = static_cast<uint32_t>(entry64);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(sp + 0x40u, s[0]);
    g.st64(sp + 0x48u, s[1]);
    g.st64(sp + 0x30u, s[2]);
    g.st64(sp + 0x38u, s[3]);
    g.st64(sp + 0x20u, s[4]);
    g.st64(sp + 0x28u, s[5]);
    g.st64(sp + 0x10u, s[6]);
    g.st64(sp + 0x18u, s[7]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    constexpr uint32_t kRing = 0x707C98u, kPool = 0x707CA8u, kClasses = 0x6840E8u;
    // the game's s0-s3 (a nested run saves them in its frame)
    setReg64(ctx, 16, entry64);
    setReg64(ctx, 17, recursive);
    setReg(ctx, 18, 0x700000u);
    setReg(ctx, 19, 1);
    for (;;)
    {
        setReg(ctx, 4, kRing);
        setReg64(ctx, 5, entry64);
        call(rdram, ctx, runtime, 0x2DC0D0u);
        const uint64_t child = reg64(ctx, 2);
        if (child == 0)
            break;
        if (recursive == 1)
        {
            setReg64(ctx, 4, child);
            setReg(ctx, 5, 1);
            setReg(ctx, 31, 0x2DB80Cu); // the jal's return address
            destroySoundEntry(rdram, ctx, runtime);
        }
    }
    if ((g.ld32(entry + 0x1Cu) & 1u) == 0)
    {
        setReg(ctx, 4, kPool);
        setReg64(ctx, 5, entry64);
        call(rdram, ctx, runtime, 0x2E07A8u);
    }
    setReg(ctx, 4, kRing);
    setReg64(ctx, 5, entry64);
    call(rdram, ctx, runtime, 0x2DC010u);
    setReg64(ctx, 4, entry64);
    call(rdram, ctx, runtime, 0x2DF5D8u);
    // the buffers, to the pool of their size class
    const auto release = [&](uint32_t buffer) {
        setReg(ctx, 4, g.ld32(entry + 0x14u));
        call(rdram, ctx, runtime, 0x2DC348u);
        const uint64_t code = reg64(ctx, 2);
        for (uint32_t i = 0; i < 5; ++i)
            if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(kClasses + 4u + i * 8u)))) == code)
            {
                setReg(ctx, 4, g.ld32(kClasses + i * 8u));
                setReg(ctx, 5, buffer);
                setReg64(ctx, 6, code);
                setReg(ctx, 7, kClasses);
                call(rdram, ctx, runtime, 0x2E07A8u);
                return;
            }
        setReg(ctx, 2, 0); // the search as it ends: its last test, index * 8, the pair pointer and the table
        setReg(ctx, 4, 0x20);
        setReg(ctx, 5, kClasses + 4u + 5u * 8u);
        setReg64(ctx, 6, code);
        setReg(ctx, 7, kClasses);
    };
    if ((g.ld32(entry + 0x1Cu) & 2u) == 0)
    {
        if (const uint32_t a = g.ld32(entry + 0xCu); a != 0)
            release(a);
        if (const uint32_t b = g.ld32(entry + 0x10u); b != 0)
            release(b);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}

PS2X_DECOMP(0x2DB7B8, DestroySoundEntry, ps2x_decomp::Calls)
{
    destroySoundEntry(rdram, ctx, runtime);
}
} // namespace fn_002db7b8

// ===== 0x2DB948 InitSoundBanks (was 002db948_InitSoundBanks.cpp) =====
// 0x2DB948 InitSoundBanks (): 0x2DBFA0(0x707C98), then the five bank pools of the table at 0x6840E8 ({pool, block size}, 8 per chunk,
// alignment 0x40, flags 0x40803) with 0x2E09C0; when one fails, the ones made are freed (0x2E0B40) and it starts over
// from the second; then the channel pool at 0x707CA8 (0x28-byte blocks, 0x10 per chunk) and 0x2DBE68 must succeed
// (gp-0x7498 set meanwhile, gp-0x7020 cleared), else everything is freed and 0 returned; returns 1
#include "decomp_d.h"
namespace fn_002db948 {
PS2X_DECOMP(0x2DB948, InitSoundBanks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = 0x6BB070u, table = 0x6840E8u, channels = 0x707CA8u;
    setReg(ctx, 4, 0x707C98u);
    jal(rdram, ctx, runtime, 0x2DBFA0u);
    auto freeBanks = [&](uint32_t n) {
        while (n != 0)
        {
            n--;
            setReg(ctx, 4, g.ld32(table + n * 8));
            jal(rdram, ctx, runtime, 0x2E0B40u);
        }
    };
    uint32_t i = 0;
    while (i < 5)
    {
        jal(rdram, ctx, runtime, 0x2E09C0u, {g.ld32(table + i * 8 + 4), 8, 0x40, 0, g.ld32(table + i * 8), 0x40803});
        if (reg64(ctx, 2) == 0 && i != 0)
        {
            freeBanks(i); // the game then carries on from the second pool
            i = 0;
        }
        i++;
    }
    g.st32(gp - 0x7020u, 0);
    g.st32(gp - 0x7498u, 1);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x28, 0x10, 0x40, 0, channels, 0x40803});
    if (reg64(ctx, 2) != 0)
    {
        jal(rdram, ctx, runtime, 0x2DBE68u);
        if (reg64(ctx, 2) == 1)
        {
            ret(ctx, 1);
            return;
        }
        setReg(ctx, 4, channels);
        jal(rdram, ctx, runtime, 0x2E0B40u);
    }
    freeBanks(i);
    g.st32(gp - 0x7498u, 0);
    ret(ctx, 0);
}
} // namespace fn_002db948

// ===== 0x2DBAA0 CreateSoundEntries (was 002dbaa0_CreateSoundEntries.cpp) =====
// 0x2DBAA0 CreateSoundEntries(descs, count): makes a sound entry (CreateValuePair2DB590 0x2DB590(type, a, b, obj
// +0x18, buffers +0x1C)) for each 0x20-byte description: +0 / +0x10 the two keys it gets (SetField4 0x2DF538 /
// SetField0 0x2DF588), +4 the type, +8 / +0xC values, +0x14 the key of an entry it refers to (FindKey16InRing
// 0x2DC060 in the ring 0x707C98). Type 0x2000: a 0 and +8 (from the frame), the entry marked with 0x2000 or with
// the referred one's type | 0x4000 (and +0x18 = it). Type 0x4000: a copy of the referred entry (its type, and +0xC /
// +0x10 when the description gives no +0xC / sum with the size class (SizeClassCode 0x2DC348)); when the chain has
// none the game spins forever, as here), marked 0x4000. Type 0x1000: the referred entry's two values, or none.
// Others: +0xC and +8 + +0xC. When one fails, the entries made so far are destroyed (DestroySoundEntry 0x2DB7B8 of
// each found by its +0x10 key, last first) and 0 is returned; else the descriptions.
// 0xB0-byte frame: a / b for type 0x2000 +0 / +4, ra +0x10, fp +0x20, s7..s0 +0x30..+0xA0.
#include "ps2x_decomp.h"
namespace fn_002dbaa0 {
PS2X_DECOMP(0x2DBAA0, CreateSoundEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t descs64 = reg64(ctx, 4), count = reg64(ctx, 5);
    const uint32_t descs = static_cast<uint32_t>(descs64);
    Frame f(ctx, 0xB0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x10u, ra);
    constexpr uint32_t kRing = 0x707C98u;
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto find = [&](uint32_t key) {
        setReg(ctx, 4, kRing);
        setReg(ctx, 5, key);
        return fn(0x2DC060u);
    };
    const auto create = [&](uint32_t type, uint32_t a, uint32_t b, uint32_t obj, uint32_t buffers) {
        setReg(ctx, 4, type);
        setReg(ctx, 5, a);
        setReg(ctx, 6, b);
        setReg(ctx, 7, obj);
        setReg(ctx, 8, buffers);
        return fn(0x2DB590u);
    };
    uint64_t result = descs64;
    for (uint64_t i = 0; i < count; ++i)
    {
        const uint32_t d = descs + static_cast<uint32_t>(i) * 0x20u;
        const uint32_t type = g.ld32(d + 4u);
        uint64_t made; // s1
        if (type == 0x2000u)
        {
            const uint64_t ref = find(g.ld32(d + 0x14u));
            const uint32_t obj = g.ld32(d + 0x18u), buffers = g.ld32(d + 0x1Cu);
            g.st32(sp + 4u, g.ld32(d + 8u));
            g.st32(sp, 0);
            const uint64_t e = create(0x2000u, sp, sp + 4u, obj, buffers);
            setReg64(ctx, 7, e); // kept in a3
            made = 0;
            if (e != 0)
            {
                const uint32_t entry = static_cast<uint32_t>(e);
                uint32_t mark = 0x2000u;
                if (ref != 0)
                {
                    mark = g.ld32(static_cast<uint32_t>(ref) + 0x14u) | 0x4000u;
                    g.st32(entry + 0x18u, static_cast<uint32_t>(ref));
                }
                made = e;
                g.st32(entry + 0x14u, g.ld32(entry + 0x14u) | mark);
            }
        }
        else if (type == 0x4000u)
        {
            const uint32_t ref = static_cast<uint32_t>(find(g.ld32(d + 0x14u)));
            setReg(ctx, 4, g.ld32(ref + 0x14u));
            const uint64_t code = fn(0x2DC348u);
            uint32_t a = g.ld32(d + 0xCu);
            const uint32_t buffers = g.ld32(d + 0x1Cu);
            uint32_t b = static_cast<uint32_t>(a + code);
            const uint32_t refType = g.ld32(ref + 0x14u);
            uint32_t obj = g.ld32(d + 0x18u);
            if (a == 0 && obj != 0)
            {
                a = g.ld32(ref + 0xCu);
                obj = g.ld32(ref + 0x18u);
                volatile uint32_t spin = obj; // the game's loop never reloads: no value with a chain spins forever
                while (a == 0 && spin != 0)
                    ;
            }
            if (static_cast<uint32_t>(g.ld32(d + 0xCu) + code) == 0 && obj != 0)
            {
                b = g.ld32(ref + 0x10u);
                obj = g.ld32(ref + 0x18u);
                volatile uint32_t spin = obj;
                while (b == 0 && spin != 0)
                    ;
            }
            const uint64_t e = create(refType, a, b, obj, buffers);
            setReg64(ctx, 7, e); // kept in a3
            made = e;
            if (e != 0)
            {
                const uint32_t entry = static_cast<uint32_t>(e);
                g.st32(entry + 0x18u, ref);
                g.st32(entry + 0x14u, g.ld32(entry + 0x14u) | 0x4000u);
            }
        }
        else if (type == 0x1000u)
        {
            const uint32_t key = g.ld32(d + 0x14u);
            uint64_t ref = 0;
            if (key != 0)
                ref = find(key);
            const uint32_t obj = g.ld32(d + 0x18u), buffers = g.ld32(d + 0x1Cu);
            if (ref == 0)
                made = create(0x1000u, 0, 0, obj, buffers);
            else
            {
                const uint64_t e = create(0x1000u, g.ld32(static_cast<uint32_t>(ref) + 0xCu), g.ld32(static_cast<uint32_t>(ref) + 0x10u), obj, buffers);
                made = e;
                if (e != 0)
                    g.st32(static_cast<uint32_t>(e) + 0x18u, static_cast<uint32_t>(ref));
            }
        }
        else
        {
            const uint32_t a = g.ld32(d + 0xCu);
            made = create(type, a, a + g.ld32(d + 8u), g.ld32(d + 0x18u), g.ld32(d + 0x1Cu));
        }
        if (made == 0) // undo: the entries made so far, last first
        {
            for (uint64_t k = i; k-- > 0;)
            {
                const uint64_t e = find(g.ld32(descs + static_cast<uint32_t>(k) * 0x20u + 0x10u));
                setReg64(ctx, 4, e);
                setReg(ctx, 5, 1);
                fn(0x2DB7B8u);
            }
            result = 0;
            break;
        }
        setReg64(ctx, 4, made);
        setReg(ctx, 5, g.ld32(d + 0x10u));
        fn(0x2DF588u);
        setReg64(ctx, 4, made);
        setReg(ctx, 5, g.ld32(d));
        fn(0x2DF538u);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002dbaa0

// ===== 0x2DBD70 ShutDownSoundEntries (was 002dbd70_ShutDownSoundEntries.cpp) =====
// 0x2DBD70 ShutDownSoundEntries(): marks the shutdown (gp-0x7020 = 1), destroys every sound entry still on the ring
// 0x707C98 (taken off one at a time with 0x2DC108(ring, 0), DestroySoundEntry 0x2DB7B8(entry, 1)), clears the ring
// (0x2DBFB8) and frees the entry pool 0x707CA8 and the five buffer pools of the size classes at 0x6840E8 (last
// first, 0x2E0B40), then clears gp-0x7498. v0 is what the last call left.
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x2DBD48 starts with
// ten dead instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_002dbd70 {
PS2X_DECOMP(0x2DBD70, ShutDownSoundEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s[4]; // s0, s1 (all 16 bytes each, as the game's sq)
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(sp + 0x20u, s[0]);
    g.st64(sp + 0x28u, s[1]);
    g.st64(sp + 0x10u, s[2]);
    g.st64(sp + 0x18u, s[3]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    constexpr uint32_t kRing = 0x707C98u, kClasses = 0x6840E8u;
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7020u, 1);
    for (;;)
    {
        setReg(ctx, 4, kRing);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x2DC108u);
        const uint64_t entry = reg64(ctx, 2);
        if (entry == 0)
            break;
        setReg64(ctx, 4, entry);
        setReg(ctx, 5, 1);
        call(rdram, ctx, runtime, 0x2DB7B8u);
    }
    setReg(ctx, 4, kRing);
    call(rdram, ctx, runtime, 0x2DBFB8u);
    setReg(ctx, 4, 0x707CA8u);
    call(rdram, ctx, runtime, 0x2E0B40u);
    for (int i = 4; i >= 0; --i)
    {
        setReg(ctx, 4, g.ld32(kClasses + static_cast<uint32_t>(i) * 8u));
        call(rdram, ctx, runtime, 0x2E0B40u);
    }
    g.st32(gp - 0x7498u, 0);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002dbd70

// ===== 0x2DBE10 ResolveRef2DBE10 (was 002dbe10_ResolveRef2DBE10.cpp) =====
// 0x2DBE10 ResolveRef2DBE10 (ref): when ref->+4 == 1 (by name), looks ref->+0 up with 0x2DC060(0x707C98, it): found: ref->+0 = it,
// ref->+4 = 0, returns ref; not found: 0. Otherwise returns ref
#include "decomp_d.h"
namespace fn_002dbe10 {
PS2X_DECOMP(0x2DBE10, ResolveRef2DBE10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    if (g.ld32(ref + 4) != 1)
    {
        ret(ctx, ref);
        return;
    }
    const uint32_t found = jal(rdram, ctx, runtime, 0x2DC060u, {0x707C98u, g.ld32(ref)});
    if (found == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(ref, found);
    g.st32(ref + 4, 0);
    ret(ctx, ref);
}
} // namespace fn_002dbe10

// ===== 0x2DBE68 Check684110With2DBAA0 (was 002dbe68_Check684110With2DBAA0.cpp) =====
// 0x2DBE68 Check684110With2DBAA0 (): 1 if 0x2DBAA0(0x684110, 0xF) returns non-zero, else 0
#include "decomp_d.h"
namespace fn_002dbe68 {
PS2X_DECOMP(0x2DBE68, Check684110With2DBAA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, jal(rdram, ctx, runtime, 0x2DBAA0u, {0x684110u, 0xFu}) != 0 ? 1u : 0u);
}
} // namespace fn_002dbe68

// ===== 0x2DBE90 Register707CA8Unless1C (was 002dbe90_Register707CA8Unless1C.cpp) =====
// 0x2DBE90 Register707CA8Unless1C (item): returns 1 when bit 0 of item->+0x1C is set; otherwise returns 0x2E07A8(0x707CA8, item)
// (a static list)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dbe90 {
PS2X_DECOMP(0x2DBE90, Register707CA8Unless1C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    if (g.ld32(item + 0x1C) & 1)
    {
        ret(ctx, 1);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E07A8u, {0x707CA8u, item})), retVoid(ctx));
}
} // namespace fn_002dbe90

// ===== 0x2DBEC8 ReleaseVoiceBanks (was 002dbec8_ReleaseVoiceBanks.cpp) =====
// 0x2DBEC8 ReleaseVoiceBanks (v): unless flag 2 of +0x1C is set (returns 2): each of the two bank blocks +0xC and +0x10 (when set) goes back on
// the pool whose id in the 5-entry table at 0x6840E8 ({pool, id}) matches 0x2DC348(v->+0x14) (0x2E07A8(pool, block))
#include "decomp_d.h"
namespace fn_002dbec8 {
PS2X_DECOMP(0x2DBEC8, ReleaseVoiceBanks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const uint32_t flag = g.ld32(v + 0x1C) & 2;
    if (flag != 0)
    {
        ret(ctx, flag);
        return;
    }
    uint64_t result = 0;
    for (uint32_t field = 0xC; field <= 0x10; field += 4)
    {
        const uint32_t block = g.ld32(v + field);
        if (block == 0)
            continue; // v0 keeps the last result (0 at the start: the flag test)
        jal(rdram, ctx, runtime, 0x2DC348u, {g.ld32(v + 0x14)});
        const uint64_t id = reg64(ctx, 2);
        result = 0; // the loop test left in v0 when no entry matches
        for (uint32_t i = 0; i < 5; ++i)
        {
            const uint32_t entry = 0x6840E8u + i * 8;
            if (sext(g.ld32(entry + 4)) == id)
            {
                setReg(ctx, 3, i + 1);
                jal(rdram, ctx, runtime, 0x2E07A8u, {g.ld32(entry), block});
                result = reg64(ctx, 2);
                break;
            }
        }
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002dbec8

// ===== 0x2DBFA0 InitList (was 002dbfa0_InitList.cpp) =====
// 0x2DBFA0 InitList(obj): an empty list: +0 = 0, +4 and +8 = the address of +4; returns that address.
#include "ps2x_decomp.h"
namespace fn_002dbfa0 {
PS2X_DECOMP(0x2DBFA0, InitList, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 8, obj + 4);
    g.st32(obj + 4, obj + 4);
    ret(ctx, obj + 4);
}
} // namespace fn_002dbfa0

// ===== 0x2DBFB8 InitList_2DBFB8 (was 002dbfb8_InitList_2DBFB8.cpp) =====
// 0x2DBFB8 InitList_2DBFB8(obj): the same as 0x2DBFA0: +0 = 0, +4 and +8 = the address of +4.
#include "ps2x_decomp.h"
namespace fn_002dbfb8 {
PS2X_DECOMP(0x2DBFB8, InitList_2DBFB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 8, obj + 4);
    g.st32(obj + 4, obj + 4);
    ret(ctx, obj + 4);
}
} // namespace fn_002dbfb8

// ===== 0x2DBFD0 LinkNode20 (was 002dbfd0_LinkNode20.cpp) =====
// 0x2DBFD0 LinkNode20(obj, p): puts node (p, links at +0x20/+0x24) at the front of the list at obj+4 and adds one to
// the count obj+0; returns obj.
#include "ps2x_decomp.h"
namespace fn_002dbfd0 {
PS2X_DECOMP(0x2DBFD0, LinkNode20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    g.st32(p + 0x24, 0);
    g.st32(p + 0x20, 0);
    const uint32_t t1 = g.ld32(obj + 4);
    g.st32(p + 0x24, obj + 4);
    g.st32(p + 0x20, t1);
    const uint32_t t2 = g.ld32(obj + 4);
    g.st32(t2 + 4, p + 0x20);
    g.st32(obj + 4, p + 0x20);
    const uint32_t t3 = g.ld32(obj) + 1;
    g.st32(obj, t3);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002dbfd0

// ===== 0x2DC010 RingRemove (was 002dc010_RingRemove.cpp) =====
// 0x2DC010 RingRemove(list, obj): list = {count +0, head link +4}; obj's link is at +0x20 {next +0x20, prev +0x24}.
// Walks the ring from the head until it finds obj or is back at the head, then (either way, as the original) takes
// obj out: count - 1, prev->next = next, next->prev = prev. Returns list.
#include "ps2x_decomp.h"
namespace fn_002dc010 {
PS2X_DECOMP(0x2DC010, RingRemove, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), obj = arg(ctx, 1);
    for (uint32_t link = g.ld32(list + 4); link != list + 4 && link - 0x20 != obj;)
        link = g.ld32(link);
    g.st32(list, g.ld32(list) - 1);
    g.st32(g.ld32(obj + 0x24), g.ld32(obj + 0x20));
    const uint32_t prev = g.ld32(obj + 0x24);
    g.st32(g.ld32(obj + 0x20) + 4, prev);
    ret(ctx, list);
}
} // namespace fn_002dc010

// ===== 0x2DC060 FindKey16InRing (was 002dc060_FindKey16InRing.cpp) =====
// 0x2DC060 FindKey16InRing (list, key): walks the ring list->+4 (links 0x20 into each entry, back to list + 4) for the first
// entry whose 16-byte key (entry->+0) equals key (0x2DF450), else 0. As in the game the first link is tried before the
// end test, so an empty ring compares the list head itself
#include "decomp_d.h"
namespace fn_002dc060 {
PS2X_DECOMP(0x2DC060, FindKey16InRing, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), key = arg(ctx, 1), head = list + 4;
    uint32_t link = g.ld32(list + 4);
    for (;;)
    {
        if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(link - 0x20), key}) == 0)
        {
            ret(ctx, link - 0x20);
            return;
        }
        link = g.ld32(link);
        if (link == head)
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_002dc060

// ===== 0x2DC0D0 FindInRingByKey18 (was 002dc0d0_FindInRingByKey18.cpp) =====
// 0x2DC0D0 FindInRingByKey18(list, key): walks the ring of links from list->+4 (next at +0; each link is +0x20 into
// its object) and returns the first object whose +0x18 is key, or 0 when the walk is back at list+4. Quirk: the first
// link is checked before the ring end test, so an empty ring checks the head's own "object" too.
#include "ps2x_decomp.h"
namespace fn_002dc0d0 {
PS2X_DECOMP(0x2DC0D0, FindInRingByKey18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0) + 4, key = arg(ctx, 1);
    uint32_t link = g.ld32(head);
    for (;;)
    {
        const uint32_t obj = link - 0x20;
        if (g.ld32(obj + 0x18) == key)
            return ret(ctx, obj);
        link = g.ld32(link);
        if (link == head)
            return ret(ctx, 0);
    }
}
} // namespace fn_002dc0d0

// ===== 0x2DC108 ListNth (was 002dc108_ListNth.cpp) =====
// 0x2DC108 ListNth(list, n): list = {count +0, then the head link at +4 (next at +0)}; returns the object (link - 0x20)
// of the n-th link after the first, or 0 if n > count, the list is empty or the walk gets back to the head.
#include "ps2x_decomp.h"
namespace fn_002dc108 {
PS2X_DECOMP(0x2DC108, ListNth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(arg(ctx, 1));
    const int32_t count = static_cast<int32_t>(g.ld32(list));
    if (count < n || count == 0)
        return ret(ctx, 0);
    uint32_t link = g.ld32(list + 4);
    for (int32_t i = 0; i < n; ++i)
        if ((link = g.ld32(link)) == list + 4)
            return ret(ctx, 0);
    ret(ctx, link - 0x20);
}
} // namespace fn_002dc108

// ===== 0x2DC158 Nothing2DC158 (was 002dc158_Nothing2DC158.cpp) =====
// 0x2DC158 Nothing2DC158 (): does nothing (an empty function)
#include "decomp_d.h"
namespace fn_002dc158 {
PS2X_DECOMP(0x2DC158, Nothing2DC158, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    retVoid(ctx);
}
} // namespace fn_002dc158

// ===== 0x2DC160 SetId2DC160 (was 002dc160_SetId2DC160.cpp) =====
// 0x2DC160 SetId2DC160 (id): copies the 16 bytes at id to 0x7310D0; no id: puts the four default handlers 0x2DC2B8 0x315218
// 0x2DC2D8 0x2DC2F8 at 0x7310D0..0x7310DC instead. Returns 1
#include "decomp_d.h"
namespace fn_002dc160 {
PS2X_DECOMP(0x2DC160, SetId2DC160, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
    {
        const uint32_t t = 0x730FC8u;
        g.st32(t + 0x114, 0x2DC2F8u);
        g.st32(t + 0x108, 0x2DC2B8u);
        g.st32(t + 0x10C, 0x315218u);
        g.st32(t + 0x110, 0x2DC2D8u);
        ret(ctx, 1);
        return;
    }
    const uint32_t id = arg(ctx, 0);
    const uint64_t lo = g.ldu64(id), hi = g.ldu64(id + 8);
    g.stu64(0x7310D0u, lo);
    g.stu64(0x7310D8u, hi);
    ret(ctx, 1);
}
} // namespace fn_002dc160

// ===== 0x2DC1D8 CallAllocHook (was 002dc1d8_CallAllocHook.cpp) =====
// 0x2DC1D8 CallAllocHook (...): calls the hook at 0x7310D0 with the caller's arguments; returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc1d8 {
PS2X_DECOMP(0x2DC1D8, CallAllocHook, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(kAllocHook))), retVoid(ctx));
}
} // namespace fn_002dc1d8

// ===== 0x2DC200 CallFreeHook (was 002dc200_CallFreeHook.cpp) =====
// 0x2DC200 CallFreeHook (...): calls the hook at 0x7310D4 with the caller's arguments; returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc200 {
PS2X_DECOMP(0x2DC200, CallFreeHook, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(kFreeHook))), retVoid(ctx));
}
} // namespace fn_002dc200

// ===== 0x2DC230 CallHook3 (was 002dc230_CallHook3.cpp) =====
// 0x2DC230 CallHook3 (...): calls the hook at 0x7310DC with the caller's arguments; returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc230 {
PS2X_DECOMP(0x2DC230, CallHook3, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(kHook3))), retVoid(ctx));
}
} // namespace fn_002dc230

// ===== 0x2DC258 AllocAligned64 (was 002dc258_AllocAligned64.cpp) =====
// 0x2DC258 AllocAligned64 (size): p = alloc hook (0x7310D0)(size + 0x40); returns 0 if that failed, else the first 64-byte
// boundary after p, with p stored in the word just before it (for the matching free)
#include "decomp_d.h"
namespace fn_002dc258 {
PS2X_DECOMP(0x2DC258, AllocAligned64, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t raw = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {arg(ctx, 0) + 0x40});
    if (raw == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t aligned = (raw + 0x40) & ~0x3Fu;
    g.st32(aligned - 4, raw);
    ret(ctx, aligned);
}
} // namespace fn_002dc258

// ===== 0x2DC298 FreeAligned (was 002dc298_FreeAligned.cpp) =====
// 0x2DC298 FreeAligned (p): frees an AllocAligned64 block: 0x2DC200 (free hook caller) with the raw pointer stored at p - 4
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc298 {
PS2X_DECOMP(0x2DC298, FreeAligned, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(arg(ctx, 0) - 4)})), retVoid(ctx));
}
} // namespace fn_002dc298

// ===== 0x2DC2B8 Forward2DC2B8To3151C8 (was 002dc2b8_Forward2DC2B8To3151C8.cpp) =====
// 0x2DC2B8 Forward2DC2B8To3151C8 (...): calls 0x3151C8 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc2b8 {
PS2X_DECOMP(0x2DC2B8, Forward2DC2B8To3151C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x3151C8u)), retVoid(ctx));
}
} // namespace fn_002dc2b8

// ===== 0x2DC2D8 Forward2DC2D8To316060 (was 002dc2d8_Forward2DC2D8To316060.cpp) =====
// 0x2DC2D8 Forward2DC2D8To316060 (...): calls 0x316060 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc2d8 {
PS2X_DECOMP(0x2DC2D8, Forward2DC2D8To316060, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x316060u)), retVoid(ctx));
}
} // namespace fn_002dc2d8

// ===== 0x2DC2F8 AllocZeroed (was 002dc2f8_AllocZeroed.cpp) =====
// 0x2DC2F8 AllocZeroed (count, size): p = Malloc (0x3151C8) of count * size bytes; when it worked, 0x3124F4(p, 0, that size)
// (memset); returns p
#include "decomp_d.h"
namespace fn_002dc2f8 {
PS2X_DECOMP(0x2DC2F8, AllocZeroed, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t bytes = arg(ctx, 0) * arg(ctx, 1);
    const uint32_t p = jal(rdram, ctx, runtime, 0x3151C8u, {bytes});
    if (reg64(ctx, 2) != 0)
        jal(rdram, ctx, runtime, 0x3124F4u, {p, 0u, bytes});
    ret(ctx, p);
}
} // namespace fn_002dc2f8

// ===== 0x2DC348 SizeClassCode (was 002dc348_SizeClassCode.cpp) =====
// 0x2DC348 SizeClassCode (size): maps a power-of-two size to a small code, exactly as the game's table:
// 1, 2 -> 1; 4, 8 -> 2; 0x10, 0x20 -> 4; 0x40, 0x80 -> 8; 0x100, 0x200 -> 0x10; 0x400 .. 0x2000 -> 4; anything else -> 0
#include "decomp_d.h"
namespace fn_002dc348 {
PS2X_DECOMP(0x2DC348, SizeClassCode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    switch (arg(ctx, 0))
    {
    case 0x1: case 0x2: ret(ctx, 1); return;
    case 0x4: case 0x8: ret(ctx, 2); return;
    case 0x10: case 0x20: ret(ctx, 4); return;
    case 0x40: case 0x80: ret(ctx, 8); return;
    case 0x100: case 0x200: ret(ctx, 0x10); return;
    case 0x400: case 0x800: case 0x1000: case 0x2000: ret(ctx, 4); return;
    default: ret(ctx, 0); return;
    }
}
} // namespace fn_002dc348

// ===== 0x2DC470 InitSoundSystem (was 002dc470_InitSoundSystem.cpp) =====
// 0x2DC470 InitSoundSystem (a, b): 0x2DC6C8(0x10), keeps a and b (gp-0x7448, gp-0x7438) and runs the 15 start-up steps of the table at
// 0x6842F0 (start, stop pairs), each followed by 0x2DC7A8(step, i); when one fails, the steps done so far are stopped in
// reverse order (each with 0x2DC7F8(step, i)) and 0 is returned; on success marks it ready (gp-0x7450 = 1, clears
// gp-0x743C and gp-0x7440) and returns 1
#include "decomp_d.h"
namespace fn_002dc470 {
PS2X_DECOMP(0x2DC470, InitSoundSystem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t table = 0x6842F0u, gp = 0x6BB070u;
    setReg(ctx, 4, 0x10);
    jal(rdram, ctx, runtime, 0x2DC6C8u);
    g.st32(gp - 0x7448, a);
    g.st32(gp - 0x7438, b);
    uint32_t done = 0;
    bool ok = true;
    while (done < 15)
    {
        const uint32_t step = table + done * 8;
        jal(rdram, ctx, runtime, g.ld32(step));
        if (reg64(ctx, 2) == 0)
        {
            ok = false;
            break;
        }
        setReg(ctx, 4, step);
        setReg(ctx, 5, done);
        jal(rdram, ctx, runtime, 0x2DC7A8u);
        done++;
        if (reg64(ctx, 2) == 0)
        {
            ok = false;
            break;
        }
    }
    if (!ok)
    {
        while (done != 0)
        {
            const uint32_t i = done - 1;
            jal(rdram, ctx, runtime, g.ld32(table + done * 8 - 4));
            setReg(ctx, 4, table + i * 8);
            setReg(ctx, 5, i);
            jal(rdram, ctx, runtime, 0x2DC7F8u);
            done = i;
        }
        ret(ctx, 0);
        return;
    }
    g.st32(gp - 0x7450, 1);
    g.st32(gp - 0x743C, 0);
    g.st32(gp - 0x7440, 0);
    ret(ctx, 1);
}
} // namespace fn_002dc470

// ===== 0x2DC590 StartFrame2DC590 (was 002dc590_StartFrame2DC590.cpp) =====
// 0x2DC590 StartFrame2DC590 (...): sets the word at gp-0x743C to 1, calls 0x2E0390, then 0x2DA928(0x2DAA58(), 0), then 0x2DF7B8;
// returns the last one's v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc590 {
PS2X_DECOMP(0x2DC590, StartFrame2DC590, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(reg(ctx, 28) - 0x743C, 1);
    jal(rdram, ctx, runtime, 0x2E0390u);
    const uint32_t r = jal(rdram, ctx, runtime, 0x2DAA58u);
    jal(rdram, ctx, runtime, 0x2DA928u, {r, 0u});
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DF7B8u)), retVoid(ctx));
}
} // namespace fn_002dc590

// ===== 0x2DC5D0 Call2DAA58Then2DA9C0 (was 002dc5d0_Call2DAA58Then2DA9C0.cpp) =====
// 0x2DC5D0 Call2DAA58Then2DA9C0 (...): r = 0x2DAA58 (same arguments); returns 0x2DA9C0(r, 0), then bumps the counter at gp-0x7440 and
// clears the word at gp-0x743C
#include "decomp_d.h"
namespace fn_002dc5d0 {
PS2X_DECOMP(0x2DC5D0, Call2DAA58Then2DA9C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = jal(rdram, ctx, runtime, 0x2DAA58u);
    const uint32_t result = jal(rdram, ctx, runtime, 0x2DA9C0u, {r, 0u});
    const uint32_t gp = reg(ctx, 28);
    const uint32_t count = g.ld32(gp - 0x7440) + 1;
    g.st32(gp - 0x743C, 0);
    g.st32(gp - 0x7440, count);
    ret(ctx, result);
}
} // namespace fn_002dc5d0

// ===== 0x2DC608 Call2DC590Then2DC5D0 (was 002dc608_Call2DC590Then2DC5D0.cpp) =====
// 0x2DC608 Call2DC590Then2DC5D0 (...): calls 0x2DC590, then 0x2DC5D0 (registers as the first left them); returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc608 {
PS2X_DECOMP(0x2DC608, Call2DC590Then2DC5D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2DC590u);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DC5D0u)), retVoid(ctx));
}
} // namespace fn_002dc608

// ===== 0x2DC640 GpWord7440_2DC640 (was 002dc640_GpWord7440_2DC640.cpp) =====
// 0x2DC640 GpWord7440_2DC640(): the word at gp - 0x7440.
#include "ps2x_decomp.h"
namespace fn_002dc640 {
PS2X_DECOMP(0x2DC640, GpWord7440_2DC640, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    ret(ctx, g.ld32(gp - 0x7440));
}
} // namespace fn_002dc640

// ===== 0x2DC648 StartSoundSystem (was 002dc648_StartSoundSystem.cpp) =====
// 0x2DC648 StartSoundSystem (): 0x2DB068(0x684370, 3), 0x2E3FA0(0x684368, 1) and RunAllUntilFail (0x2DE2E0)(0x684380, 1) must each return 1;
// returns 1 when all do, else 0
#include "decomp_d.h"
namespace fn_002dc648 {
PS2X_DECOMP(0x2DC648, StartSoundSystem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2DB068u, {0x684370u, 3u});
    if (reg64(ctx, 2) != 1)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E3FA0u, {0x684368u, 1u});
    if (reg64(ctx, 2) != 1)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DE2E0u, {0x684380u, 1u});
    ret(ctx, reg64(ctx, 2) == 1 ? 1u : 0u);
}
} // namespace fn_002dc648

// ===== 0x2DC6C8 SetMinimum16 (was 002dc6c8_SetMinimum16.cpp) =====
// 0x2DC6C8 SetMinimum16 (n): stores max(n, 16) (unsigned) at gp-0x6FE8 and returns it
#include "decomp_d.h"
namespace fn_002dc6c8 {
PS2X_DECOMP(0x2DC6C8, SetMinimum16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0) < 0x10 ? 0x10u : arg(ctx, 0);
    g.st32(reg(ctx, 28) - 0x6FE8, n);
    ret(ctx, n);
}
} // namespace fn_002dc6c8

// ===== 0x2DC6F0 OpenDevice (was 002dc6f0_OpenDevice.cpp) =====
// 0x2DC6F0 OpenDevice (...): 1 when the open flag at gp-0x7438 is set; else h = 0x225C98(the device at gp-0x7448, 0, 0x400) (0 when
// that fails), then with {h} in a 0x20-byte stack frame: 0x225B80(&it), 0x225A70(); returns 1 when both work, else
// closes again (0x225B20 when only the second failed, then 0x225C50) and returns 0
#include "decomp_d.h"
namespace fn_002dc6f0 {
PS2X_DECOMP(0x2DC6F0, OpenDevice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    if (g.ld32(gp - 0x7438) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t h = jal(rdram, ctx, runtime, 0x225C98u, {g.ld32(gp - 0x7448), 0u, 0x400u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), h);
    jal(rdram, ctx, runtime, 0x225B80u, {frame.at(0)});
    if (reg64(ctx, 2) != 0)
    {
        jal(rdram, ctx, runtime, 0x225A70u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 1);
            return;
        }
        jal(rdram, ctx, runtime, 0x225B20u);
    }
    jal(rdram, ctx, runtime, 0x225C50u);
    ret(ctx, 0);
}
} // namespace fn_002dc6f0

// ===== 0x2DC770 InitOnce225 (was 002dc770_InitOnce225.cpp) =====
// 0x2DC770 InitOnce225 (): when the word at gp-0x7438 is 0, calls 0x2259E8, 0x225B20 and 0x225C50 in turn and returns the last
// one's v0; otherwise returns that word
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc770 {
PS2X_DECOMP(0x2DC770, InitOnce225, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t done = g.ld32(reg(ctx, 28) - 0x7438);
    if (done != 0)
    {
        ret(ctx, done);
        return;
    }
    jal(rdram, ctx, runtime, 0x2259E8u);
    jal(rdram, ctx, runtime, 0x225B20u);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x225C50u)), retVoid(ctx));
}
} // namespace fn_002dc770

// ===== 0x2DC7A8 IsDefaultHandlerReady (was 002dc7a8_IsDefaultHandlerReady.cpp) =====
// 0x2DC7A8 IsDefaultHandlerReady (obj): 1 unless obj's handler (+0) is 0x2DC6F0; else gets the object at gp-0x7448 (0x24CB50() on
// first use) and returns whether 0x2DC160(it) is 1
#include "decomp_d.h"
namespace fn_002dc7a8 {
PS2X_DECOMP(0x2DC7A8, IsDefaultHandlerReady, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    if (g.ld32(arg(ctx, 0)) != 0x2DC6F0u)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(gp - 0x7448) == 0)
        g.st32(gp - 0x7448, jal(rdram, ctx, runtime, 0x24CB50u));
    jal(rdram, ctx, runtime, 0x2DC160u, {g.ld32(gp - 0x7448)});
    ret(ctx, reg64(ctx, 2) == 1 ? 1u : 0u);
}
} // namespace fn_002dc7a8

// ===== 0x2DC7F8 Call2DC158IfDefault (was 002dc7f8_Call2DC158IfDefault.cpp) =====
// 0x2DC7F8 Call2DC158IfDefault (obj, ...): calls 0x2DC158 with the same arguments when obj->+4 is 0x2DC770 (the default handler) and
// returns its v0; otherwise returns 0x2DC770
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002dc7f8 {
PS2X_DECOMP(0x2DC7F8, Call2DC158IfDefault, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kDefault = 0x2DC770u;
    if (g.ld32(arg(ctx, 0) + 4) != kDefault)
    {
        ret(ctx, kDefault);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DC158u)), retVoid(ctx));
}
} // namespace fn_002dc7f8

// ===== 0x2DC828 ReadSoundGroup (was 002dc828_ReadSoundGroup.cpp) =====
// 0x2DC828 ReadSoundGroup(group, stream, id, groupArg, voiceArg, flags): reads a sound group from a sound file
// stream: a 0x80A header (ReadSoundHeader 0x2E1798 into the frame; bit 4 of flags = byte-swapped file), then the
// group record, read into a new group (CallAllocHook 0x2DC1D8(size, 0x30808), StreamRead24D518 0x24D518, made by
// 0x2DD358, bit 3 of its +0x1B byte = swapped, which also sets bit 4 of the flags) or skipped when a group is given
// (StreamSkip 0x24D880). Then a 0x80C header with a voice count follows (made the current group gp-0x741C for the
// while; the old one in the frame +0x30), and each voice is read by ReadVoiceChunk 0x2DE7F0(stream, groupArg, id,
// voiceArg, flags) after its 0x802 header (FindSoundHeader 0x2E1850), into the shared read buffer gp-0x7430 (a 0x10000
// block of its own, AllocAligned64 0x2DC258, when there is none; freed at the end). A failed read removes the
// group's voices (0x2E0D08 / 0x2DF138) and, for a group it made, takes it down again: out of its list (+0x1C / +0x20),
// each voice destroyed unless a sound at gp-0x6FE0 holds it (0x2DD1B0), the list freed (0x2E0DC0), gp-0x741C
// moved on (gp-0x7420) when it was this group, and the group freed (0x2DD418). Returns the group, or 0.
// The game leaves gp-0x741C as this group on some failed paths (a given group, or before the count was read).
// 0xE0-byte frame: the header +0..+0xB, count +0x20, id +0x24, groupArg +0x28, voiceArg +0x2C, old current group
// +0x30, ra +0x40, fp +0x50, s7..s0 +0x60..+0xD0.
#include "ps2x_decomp.h"
namespace fn_002dc828 {
PS2X_DECOMP(0x2DC828, ReadSoundGroup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint64_t group64 = reg64(ctx, 4);
    const uint64_t stream64 = reg64(ctx, 5);
    uint64_t flags64 = reg64(ctx, 9);
    Frame f(ctx, 0xE0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x40u, ra);
    g.st32(sp + 0x24u, reg(ctx, 6));
    g.st32(sp + 0x28u, reg(ctx, 7));
    g.st32(sp + 0x2Cu, reg(ctx, 8));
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
    const uint32_t current = gp - 0x741Cu, sounds = gp - 0x6FE0u;
    uint32_t swap = (static_cast<uint32_t>(flags64) >> 4) & 1u; // s2
    bool made = false;                                            // fp
    const auto readHeader = [&]() {
        setReg64(ctx, 4, stream64);
        setReg(ctx, 5, sp);
        setReg(ctx, 6, swap);
        return fn(0x2E1798u) != 0;
    };
    // takes a group this call made down again
    const auto takeDown = [&]() {
        const uint32_t group = static_cast<uint32_t>(group64);
        const uint32_t list = group + 0xCu;
        g.st32(g.ld32(group + 0x20u), g.ld32(group + 0x1Cu));
        g.st32(g.ld32(group + 0x1Cu) + 4u, g.ld32(group + 0x20u));
        for (uint32_t node = g.ld32(group + 0x10u); node != list; node = g.ld32(node + 4u))
        {
            const uint32_t voice = g.ld32(node + 8u);
            uint32_t sound = g.ld32(sounds);
            bool held = false;
            if (sound == sounds)
                fn1(0x2DF138u, voice); // (and again below: the game destroys it twice then)
            for (; sound != sounds; sound = g.ld32(sound))
            {
                setReg(ctx, 4, sound - 0x1Cu);
                setReg(ctx, 5, voice);
                if (fn(0x2DD1B0u) != 0)
                {
                    held = true;
                    break;
                }
            }
            if (!held)
                fn1(0x2DF138u, voice);
        }
        setReg(ctx, 4, list);
        fn(0x2E0DC0u);
        if (static_cast<uint32_t>(group64) == g.ld32(current))
            g.st32(current, g.ld32(gp - 0x7420u));
        fn1(0x2DD418u, group64);
    };

    if (!readHeader() || g.ld32(sp) != 0x80Au || g.ld32(sp + 8u) == 0)
        return finish(0);
    if (group64 != 0)
    {
        setReg64(ctx, 4, stream64);
        setReg(ctx, 5, g.ld32(sp + 4u));
        if (fn(0x24D880u) == 0)
            return finish(0);
    }
    else
    {
        setReg(ctx, 4, g.ld32(sp + 4u));
        setReg(ctx, 5, 0x30808u);
        group64 = fn(0x2DC1D8u);
        if (group64 == 0)
            return finish(0);
        setReg64(ctx, 4, stream64);
        setReg64(ctx, 5, group64);
        setReg(ctx, 6, g.ld32(sp + 4u));
        if (sext(g.ld32(sp + 4u)) != fn(0x24D518u))
        {
            fn1(0x2DC200u, group64);
            return finish(0);
        }
        swap = (g.ld8(static_cast<uint32_t>(group64) + 0x1Bu) >> 3) & 1u;
        if (swap)
            flags64 |= 0x10u;
        setReg64(ctx, 4, group64);
        setReg(ctx, 5, swap);
        made = true;
        if (fn(0x2DD358u) == 0)
        {
            fn1(0x2DC200u, group64);
            return finish(0);
        }
    }
    // the voices
    if (!readHeader() || g.ld32(sp) != 0x80Cu || g.ld32(sp + 8u) == 0)
    {
        if (made)
            takeDown();
        return finish(0);
    }
    g.st32(sp + 0x30u, g.ld32(current));
    g.st32(current, static_cast<uint32_t>(group64));
    const auto failRestoring = [&]() {
        if (made)
        {
            takeDown();
            g.st32(current, g.ld32(sp + 0x30u));
        }
        return finish(0);
    };
    setReg64(ctx, 4, stream64);
    setReg(ctx, 5, sp + 0x20u);
    setReg(ctx, 6, 4);
    if (fn(0x24D518u) != 4u)
        return failRestoring();
    setReg(ctx, 4, sp + 0x20u);
    if (swap)
    {
        setReg(ctx, 5, 4);
        fn(0x2E0F68u);
    }
    uint64_t buffer = 0; // s7, a block of its own
    if (g.ld32(gp - 0x7430u) == 0)
    {
        setReg(ctx, 4, 0x10000u);
        setReg(ctx, 5, 0x30808u);
        buffer = fn(0x2DC258u);
        if (buffer == 0)
            return failRestoring();
        g.st32(gp - 0x7430u, static_cast<uint32_t>(buffer));
        g.st32(gp - 0x742Cu, 0x10000u);
    }
    bool failed = false; // s1
    for (uint32_t i = 0; i < g.ld32(sp + 0x20u); ++i)
    {
        setReg64(ctx, 4, stream64);
        setReg(ctx, 5, 0x802u);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, 0);
        setReg(ctx, 8, swap);
        if (fn(0x2E1850u) == 0)
            failed = true;
        setReg64(ctx, 4, stream64);
        setReg(ctx, 5, g.ld32(sp + 0x28u));
        setReg(ctx, 6, g.ld32(sp + 0x24u));
        setReg(ctx, 7, g.ld32(sp + 0x2Cu));
        setReg64(ctx, 8, flags64);
        if (fn(0x2DE7F0u) == 0)
            failed = true;
        if (failed)
        {
            const uint32_t group = static_cast<uint32_t>(group64), list = group + 0xCu;
            for (uint32_t node = g.ld32(group + 0x10u); node != list; node = g.ld32(group + 0x10u))
            {
                const uint32_t voice = g.ld32(node + 8u);
                setReg(ctx, 4, list);
                setReg(ctx, 5, voice);
                fn(0x2E0D08u);
                fn1(0x2DF138u, voice);
            }
            if (made)
            {
                takeDown();
                g.st32(current, g.ld32(sp + 0x30u));
            }
            if (buffer != 0)
            {
                g.st32(gp - 0x7430u, 0);
                g.st32(gp - 0x742Cu, 0);
                fn1(0x2DC298u, buffer);
            }
            return finish(0);
        }
    }
    if (buffer != 0)
    {
        g.st32(gp - 0x7430u, 0);
        g.st32(gp - 0x742Cu, 0);
        fn1(0x2DC298u, buffer);
    }
    g.st32(current, g.ld32(sp + 0x30u));
    finish(group64);
}
} // namespace fn_002dc828
