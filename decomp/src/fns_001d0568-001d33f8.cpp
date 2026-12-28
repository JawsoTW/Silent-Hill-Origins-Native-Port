// Hand-written game functions 0x1D0568 to 0x1D33F8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1D0568 HookNamed6A0998
//   0x1D05C0 SendPending6B43B8Then1AFB78_1D05C0
//   0x1D0618 HookNamed6A09B8
//   0x1D0670 SendPending6B43B8Then1AFB78_1D0670
//   0x1D06C8 HookNamed6A09D0
//   0x1D0720 SendPending6B43B8Then1AFB78_1D0720
//   0x1D0778 HookNamed6A09E8
//   0x1D07D0 SendPending6B43B8Then1AFB78_1D07D0
//   0x1D0828 HookNamed6A0A00
//   0x1D0880 SendPending6B43B8Then1AFB78_1D0880
//   0x1D08D8 HookNamed6A0A18
//   0x1D0930 SendPending6B43B8Then1AFB78_1D0930
//   0x1D0988 HookNamed6A0A38
//   0x1D09E0 SendPending6B43B8Then1AFB78_1D09E0
//   0x1D0A38 HookNamed6A0A58
//   0x1D0A90 SendPending6B43B8Then1AFB78_1D0A90
//   0x1D0AE8 HookNamed6A0A70
//   0x1D0B40 SendPending6B43B8Then1AFB78_1D0B40
//   0x1D0B98 HookNamed6A0A88
//   0x1D0BF0 SendPending6B43B8Then1AFB78_1D0BF0
//   0x1D0C48 Return1_1D0C48
//   0x1D0C50 Return1_1D0C50
//   0x1D0C58 HookNamedParts6A0AF0
//   0x1D0D30 Read17F6Settings339A0C
//   0x1D0D88 SendPending6B43C8Restore339A0C
//   0x1D0E08 Read17F6Settings339A20
//   0x1D0E60 SendPending6B43C8Restore339A20
//   0x1D0EE0 HookChildren6A0B50
//   0x1D0F78 Resume1AFB78AndSend6B43B8
//   0x1D0FE0 VcallCurrent339A34Slot78
//   0x1D1018 Startup4_1D1018
//   0x1D1050 HookNamed6A0BC8
//   0x1D10A8 Resume339168Handlers
//   0x1D1110 ResetEntries339B18
//   0x1D11C8 Title_1D11C8
//   0x1D12C8 ListSaveSlots_1D12C8
//   0x1D1598 InitWorkBuffers339B18
//   0x1D1668 OpenTitle_1D1668
//   0x1D1770 EndScene_1D1770
//   0x1D1890 UpdateTextPanel_1D1890
//   0x1D1AC8 DrawSaveList_1D1AC8
//   0x1D2018 HandleSaveMenuEvent_1D2018
//   0x1D2118 StartMode_339B30
//   0x1D2190 Call1D1668With1
//   0x1D21B0 Call1D1668With2
//   0x1D21D0 IsTimer339A64Running
//   0x1D2208 HandleLoadMenuEvent_1D2208
//   0x1D2600 OpenMessage_1D2600
//   0x1D2840 ApplySettingsAndOpen_1D2840
//   0x1D2B10 BuildCrcTable_1D2B10
//   0x1D2C00 Toggle6F86C8Pair
//   0x1D2C60 Global339B5C_1D2C60
//   0x1D2C70 InitVtable6A0DF0
//   0x1D2C90 DeletingDtor_6A0DF0
//   0x1D2CC0 EnsureObject339B5C
//   0x1D2D10 SetFlag_339B60
//   0x1D2D28 CallCurrent_339B5C
//   0x1D2D68 Replace339B64With206D58
//   0x1D2DB8 GetWord_339B64
//   0x1D2DD0 GetPair_339B68
//   0x1D2E08 CallHook339B68
//   0x1D2E38 Replace339B70
//   0x1D2E90 GetGlobalPair339B70
//   0x1D2EB0 Release339B5C
//   0x1D2F30 StartState3_339B5C
//   0x1D2F80 Start339B5CSlot28
//   0x1D2FF8 StartState10_339B5C
//   0x1D3048 StartState11_339B5C
//   0x1D3098 StartState13_339B5C
//   0x1D30F0 Start339B5CMode7
//   0x1D31B0 Start339B5CMode12
//   0x1D3270 OnEvent13Or14
//   0x1D3308 SendPending6F86C8Then1D2600
//   0x1D3380 Crc32_1D3380
//   0x1D33F8 Call1D2C00On

// ===== 0x1D0568 HookNamed6A0998 (was 001d0568_HookNamed6A0998.cpp) =====
// 0x1D0568 HookNamed6A0998(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0998 (a name));
// if found, 0x1AF228(obj, 3, 0x1D05C0 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d0568 {
PS2X_DECOMP(0x1D0568, HookNamed6A0998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0998u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D05C0u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d0568

// ===== 0x1D05C0 SendPending6B43B8Then1AFB78_1D05C0 (was 001d05c0_SendPending6B43B8Then1AFB78_1D05C0.cpp) =====
// 0x1D05C0 SendPending6B43B8Then1AFB78_1D05C0(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d05c0 {
PS2X_DECOMP(0x1D05C0, SendPending6B43B8Then1AFB78_1D05C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d05c0

// ===== 0x1D0618 HookNamed6A09B8 (was 001d0618_HookNamed6A09B8.cpp) =====
// 0x1D0618 HookNamed6A09B8(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A09B8 (a name));
// if found, 0x1AF228(obj, 3, 0x1D0670 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d0618 {
PS2X_DECOMP(0x1D0618, HookNamed6A09B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A09B8u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D0670u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d0618

// ===== 0x1D0670 SendPending6B43B8Then1AFB78_1D0670 (was 001d0670_SendPending6B43B8Then1AFB78_1D0670.cpp) =====
// 0x1D0670 SendPending6B43B8Then1AFB78_1D0670(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d0670 {
PS2X_DECOMP(0x1D0670, SendPending6B43B8Then1AFB78_1D0670, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d0670

// ===== 0x1D06C8 HookNamed6A09D0 (was 001d06c8_HookNamed6A09D0.cpp) =====
// 0x1D06C8 HookNamed6A09D0(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A09D0 (a name));
// if found, 0x1AF228(obj, 3, 0x1D0720 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d06c8 {
PS2X_DECOMP(0x1D06C8, HookNamed6A09D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A09D0u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D0720u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d06c8

// ===== 0x1D0720 SendPending6B43B8Then1AFB78_1D0720 (was 001d0720_SendPending6B43B8Then1AFB78_1D0720.cpp) =====
// 0x1D0720 SendPending6B43B8Then1AFB78_1D0720(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d0720 {
PS2X_DECOMP(0x1D0720, SendPending6B43B8Then1AFB78_1D0720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d0720

// ===== 0x1D0778 HookNamed6A09E8 (was 001d0778_HookNamed6A09E8.cpp) =====
// 0x1D0778 HookNamed6A09E8(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A09E8 (a name));
// if found, 0x1AF228(obj, 3, 0x1D07D0 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d0778 {
PS2X_DECOMP(0x1D0778, HookNamed6A09E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A09E8u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D07D0u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d0778

// ===== 0x1D07D0 SendPending6B43B8Then1AFB78_1D07D0 (was 001d07d0_SendPending6B43B8Then1AFB78_1D07D0.cpp) =====
// 0x1D07D0 SendPending6B43B8Then1AFB78_1D07D0(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d07d0 {
PS2X_DECOMP(0x1D07D0, SendPending6B43B8Then1AFB78_1D07D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d07d0

// ===== 0x1D0828 HookNamed6A0A00 (was 001d0828_HookNamed6A0A00.cpp) =====
// 0x1D0828 HookNamed6A0A00(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0A00 (a name));
// if found, 0x1AF228(obj, 3, 0x1D0880 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d0828 {
PS2X_DECOMP(0x1D0828, HookNamed6A0A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0A00u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D0880u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d0828

// ===== 0x1D0880 SendPending6B43B8Then1AFB78_1D0880 (was 001d0880_SendPending6B43B8Then1AFB78_1D0880.cpp) =====
// 0x1D0880 SendPending6B43B8Then1AFB78_1D0880(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d0880 {
PS2X_DECOMP(0x1D0880, SendPending6B43B8Then1AFB78_1D0880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d0880

// ===== 0x1D08D8 HookNamed6A0A18 (was 001d08d8_HookNamed6A0A18.cpp) =====
// 0x1D08D8 HookNamed6A0A18(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0A18 (a name));
// if found, 0x1AF228(obj, 3, 0x1D0930 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d08d8 {
PS2X_DECOMP(0x1D08D8, HookNamed6A0A18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0A18u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D0930u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d08d8

// ===== 0x1D0930 SendPending6B43B8Then1AFB78_1D0930 (was 001d0930_SendPending6B43B8Then1AFB78_1D0930.cpp) =====
// 0x1D0930 SendPending6B43B8Then1AFB78_1D0930(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d0930 {
PS2X_DECOMP(0x1D0930, SendPending6B43B8Then1AFB78_1D0930, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d0930

// ===== 0x1D0988 HookNamed6A0A38 (was 001d0988_HookNamed6A0A38.cpp) =====
// 0x1D0988 HookNamed6A0A38(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0A38 (a name));
// if found, 0x1AF228(obj, 3, 0x1D09E0 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d0988 {
PS2X_DECOMP(0x1D0988, HookNamed6A0A38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0A38u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D09E0u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d0988

// ===== 0x1D09E0 SendPending6B43B8Then1AFB78_1D09E0 (was 001d09e0_SendPending6B43B8Then1AFB78_1D09E0.cpp) =====
// 0x1D09E0 SendPending6B43B8Then1AFB78_1D09E0(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d09e0 {
PS2X_DECOMP(0x1D09E0, SendPending6B43B8Then1AFB78_1D09E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d09e0

// ===== 0x1D0A38 HookNamed6A0A58 (was 001d0a38_HookNamed6A0A58.cpp) =====
// 0x1D0A38 HookNamed6A0A58(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0A58 (a name));
// if found, 0x1AF228(obj, 3, 0x1D0A90 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d0a38 {
PS2X_DECOMP(0x1D0A38, HookNamed6A0A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0A58u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D0A90u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d0a38

// ===== 0x1D0A90 SendPending6B43B8Then1AFB78_1D0A90 (was 001d0a90_SendPending6B43B8Then1AFB78_1D0A90.cpp) =====
// 0x1D0A90 SendPending6B43B8Then1AFB78_1D0A90(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d0a90 {
PS2X_DECOMP(0x1D0A90, SendPending6B43B8Then1AFB78_1D0A90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d0a90

// ===== 0x1D0AE8 HookNamed6A0A70 (was 001d0ae8_HookNamed6A0A70.cpp) =====
// 0x1D0AE8 HookNamed6A0A70(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0A70 (a name));
// if found, 0x1AF228(obj, 3, 0x1D0B40 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d0ae8 {
PS2X_DECOMP(0x1D0AE8, HookNamed6A0A70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0A70u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D0B40u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d0ae8

// ===== 0x1D0B40 SendPending6B43B8Then1AFB78_1D0B40 (was 001d0b40_SendPending6B43B8Then1AFB78_1D0B40.cpp) =====
// 0x1D0B40 SendPending6B43B8Then1AFB78_1D0B40(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d0b40 {
PS2X_DECOMP(0x1D0B40, SendPending6B43B8Then1AFB78_1D0B40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d0b40

// ===== 0x1D0B98 HookNamed6A0A88 (was 001d0b98_HookNamed6A0A88.cpp) =====
// 0x1D0B98 HookNamed6A0A88(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0A88 (a name));
// if found, 0x1AF228(obj, 3, 0x1D0BF0 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d0b98 {
PS2X_DECOMP(0x1D0B98, HookNamed6A0A88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0A88u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D0BF0u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d0b98

// ===== 0x1D0BF0 SendPending6B43B8Then1AFB78_1D0BF0 (was 001d0bf0_SendPending6B43B8Then1AFB78_1D0BF0.cpp) =====
// 0x1D0BF0 SendPending6B43B8Then1AFB78_1D0BF0(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d0bf0 {
PS2X_DECOMP(0x1D0BF0, SendPending6B43B8Then1AFB78_1D0BF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001d0bf0

// ===== 0x1D0C48 Return1_1D0C48 (was 001d0c48_Return1_1D0C48.cpp) =====
// 0x1D0C48 Return1_1D0C48(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_001d0c48 {
PS2X_DECOMP(0x1D0C48, Return1_1D0C48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_001d0c48

// ===== 0x1D0C50 Return1_1D0C50 (was 001d0c50_Return1_1D0C50.cpp) =====
// 0x1D0C50 Return1_1D0C50(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_001d0c50 {
PS2X_DECOMP(0x1D0C50, Return1_1D0C50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_001d0c50

// ===== 0x1D0C58 HookNamedParts6A0AF0 (was 001d0c58_HookNamedParts6A0AF0.cpp) =====
// 0x1D0C58 HookNamedParts6A0AF0(model): for each of the parts named at 0x6A0AF0 and 0x6A0B08 that
// 0x1B2650(model, name) finds, sets two callbacks with 0x1AF228(part, kind, fn): kind 14 (0x1D0D30 / 0x1D0E08) and the
// kind 0x1B3898() gives (0x1D0D88 / 0x1D0E60). Returns 1, or 0 when model is 0. 0x40-byte frame: return address at
// +0, s2..s0 at +0x10..+0x30.
#include "ps2x_decomp.h"
namespace fn_001d0c58 {
PS2X_DECOMP(0x1D0C58, HookNamedParts6A0AF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t model = reg64(ctx, 4);
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 17, model);
    if (model == 0)
    {
        std::memcpy(&ctx->r[16], s, 48);
        setReg(ctx, 2, 0);
        return retVoid(ctx);
    }
    setReg(ctx, 18, 1);
    // Finds one named part and sets its two callbacks.
    const auto hook = [&](uint32_t name, uint32_t fn14, uint32_t fnKind)
    {
        setReg64(ctx, 4, model);
        setReg(ctx, 5, name);
        call(rdram, ctx, runtime, 0x1B2650u);
        const uint64_t part = reg64(ctx, 2);
        setReg64(ctx, 16, part);
        setReg(ctx, 6, 0x1D0000u);
        if (part == 0)
            return;
        setReg64(ctx, 4, part);
        setReg(ctx, 5, 0xEu);
        setReg(ctx, 6, fn14);
        call(rdram, ctx, runtime, 0x1AF228u);
        call(rdram, ctx, runtime, 0x1B3898u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, part);
        setReg(ctx, 6, fnKind);
        call(rdram, ctx, runtime, 0x1AF228u);
    };
    hook(0x6A0AF0u, 0x1D0D30u, 0x1D0D88u);
    setReg(ctx, 5, 0x6A0000u);
    hook(0x6A0B08u, 0x1D0E08u, 0x1D0E60u);
    std::memcpy(&ctx->r[16], s, 48);
    setReg(ctx, 2, 1);
    retVoid(ctx);
}
} // namespace fn_001d0c58

// ===== 0x1D0D30 Read17F6Settings339A0C (was 001d0d30_Read17F6Settings339A0C.cpp) =====
// 0x1D0D30 Read17F6Settings339A0C(): stores the results of five getters: 0x17F628() -> 0x339A0C, 0x17F638() ->
// 0x339A10, 0x17F648() -> 0x339A14, 0x17F598() (float) -> 0x339A18, 0x17F5C0() (float) -> 0x339A1C. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d0d30 {
PS2X_DECOMP(0x1D0D30, Read17F6Settings339A0C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339A0Cu, call(rdram, ctx, runtime, 0x17F628u));
    g.st32(0x339A10u, call(rdram, ctx, runtime, 0x17F638u));
    g.st32(0x339A14u, call(rdram, ctx, runtime, 0x17F648u));
    call(rdram, ctx, runtime, 0x17F598u);
    g.st32(0x339A18u, asBits(ctx->f[0]));
    call(rdram, ctx, runtime, 0x17F5C0u);
    g.st32(0x339A1Cu, asBits(ctx->f[0]));
    setReg(ctx, 3, 0x340000u);
    ret(ctx, 1);
}
} // namespace fn_001d0d30

// ===== 0x1D0D88 SendPending6B43C8Restore339A0C (was 001d0d88_SendPending6B43C8Restore339A0C.cpp) =====
// 0x1D0D88 SendPending6B43C8Restore339A0C(): an event handler. If the object at 0x6B43C8 is not the one at 0x701A70 and
// its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then it pushes the saved settings back:
// 0x17F790(word 0x339A0C), 0x17F7A0(word 0x339A10), 0x17F7B0(word 0x339A14), 0x17F6D0(float 0x339A18), 0x17F6F8(float
// 0x339A1C). Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d0d88 {
PS2X_DECOMP(0x1D0D88, SendPending6B43C8Restore339A0C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43C8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x17F790u, {g.ld32(0x339A0Cu)});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x17F7A0u, {g.ld32(0x339A10u)});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x17F7B0u, {g.ld32(0x339A14u)});
    setReg(ctx, 2, 0x340000u);
    ctx->f[12] = asFloat(g.ld32(0x339A18u));
    call(rdram, ctx, runtime, 0x17F6D0u);
    setReg(ctx, 2, 0x340000u);
    ctx->f[12] = asFloat(g.ld32(0x339A1Cu));
    call(rdram, ctx, runtime, 0x17F6F8u);
    ret(ctx, 1);
}
} // namespace fn_001d0d88

// ===== 0x1D0E08 Read17F6Settings339A20 (was 001d0e08_Read17F6Settings339A20.cpp) =====
// 0x1D0E08 Read17F6Settings339A20(): stores the results of five getters: 0x17F658() -> 0x339A20, 0x17F668() ->
// 0x339A24, 0x17F678() -> 0x339A28, 0x17F688() -> 0x339A2C, 0x17F698() -> 0x339A30. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d0e08 {
PS2X_DECOMP(0x1D0E08, Read17F6Settings339A20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static const uint32_t kGetters[5] = {0x17F658u, 0x17F668u, 0x17F678u, 0x17F688u, 0x17F698u};
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t v = call(rdram, ctx, runtime, kGetters[i]);
        g.st32(0x339A20u + i * 4u, v);
    }
    setReg(ctx, 3, 0x340000u);
    ret(ctx, 1);
}
} // namespace fn_001d0e08

// ===== 0x1D0E60 SendPending6B43C8Restore339A20 (was 001d0e60_SendPending6B43C8Restore339A20.cpp) =====
// 0x1D0E60 SendPending6B43C8Restore339A20(): an event handler. If the object at 0x6B43C8 is not the one at 0x701A70 and
// its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then it pushes the saved settings back:
// 0x17F7C0, 0x17F7D0, 0x17F820, 0x17F840 and 0x17F878 with the words at 0x339A20..0x339A30. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d0e60 {
PS2X_DECOMP(0x1D0E60, SendPending6B43C8Restore339A20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43C8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    static const uint32_t setters[5] = {0x17F7C0u, 0x17F7D0u, 0x17F820u, 0x17F840u, 0x17F878u};
    for (uint32_t i = 0; i < 5; ++i)
    {
        setReg(ctx, 2, 0x340000u);
        call(rdram, ctx, runtime, setters[i], {g.ld32(0x339A20u + i * 4u)});
    }
    ret(ctx, 1);
}
} // namespace fn_001d0e60

// ===== 0x1D0EE0 HookChildren6A0B50 (was 001d0ee0_HookChildren6A0B50.cpp) =====
// 0x1D0EE0 HookChildren6A0B50(obj): returns 0 for no obj. Else the child named by 0x6A0B50 (0x1B2650(obj, name)) gets
// the handler 0x1D0F78 (0x1AF228(child, 0, handler)) when found; the child named by 0x6A0B70 is kept at 0x339A34 and,
// when found, gets 0x1D0FE0 for event 3. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d0ee0 {
PS2X_DECOMP(0x1D0EE0, HookChildren6A0B50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 5, 0x6A0B50u);
    call(rdram, ctx, runtime, 0x1B2650u);
    setReg(ctx, 6, 0x1D0000u);
    const uint64_t first = reg64(ctx, 2);
    if (first != 0)
    {
        setReg64(ctx, 4, first);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0x1D0F78u);
        call(rdram, ctx, runtime, 0x1AF228u);
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, 0x6A0B70u);
    call(rdram, ctx, runtime, 0x1B2650u);
    const uint64_t second = reg64(ctx, 2);
    setReg64(ctx, 4, second);
    g.st32(0x339A34u, static_cast<uint32_t>(second));
    if (second != 0)
    {
        setReg(ctx, 5, 3);
        setReg(ctx, 6, 0x1D0FE0u);
        call(rdram, ctx, runtime, 0x1AF228u);
    }
    ret(ctx, 1);
}
} // namespace fn_001d0ee0

// ===== 0x1D0F78 Resume1AFB78AndSend6B43B8 (was 001d0f78_Resume1AFB78AndSend6B43B8.cpp) =====
// 0x1D0F78 Resume1AFB78AndSend6B43B8(): 0x1AFB78(word at 0x339168, 1, 1); then if the object at 0x6B43B8 is not the
// one at 0x701A70 and its first word is set, 0x1FF460(&{obj, 0}, ...) with the record on the stack (0x20-byte frame,
// return address at +0x10); then 0x1D1018(...). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d0f78 {
PS2X_DECOMP(0x1D0F78, Resume1AFB78AndSend6B43B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 3, obj);
    setReg(ctx, 2, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1D1018u);
    ret(ctx, 0);
}
} // namespace fn_001d0f78

// ===== 0x1D0FE0 VcallCurrent339A34Slot78 (was 001d0fe0_VcallCurrent339A34Slot78.cpp) =====
// 0x1D0FE0 VcallCurrent339A34Slot78(): if there is an object at 0x339A34, calls its virtual function in the slot at
// +0x78 of its table (word at obj+0x258): {s16 this-adjust, function at +0x7C}, with this = obj + adjust and a1 = obj.
// Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d0fe0 {
PS2X_DECOMP(0x1D0FE0, VcallCurrent339A34Slot78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = g.ld32(0x339A34u);
    setReg(ctx, 5, obj);
    if (obj != 0)
    {
        const uint32_t table = g.ld32(obj + 0x258u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x78u));
        const uint32_t fn = g.ld32(table + 0x7Cu);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
        call(rdram, ctx, runtime, fn);
    }
    ret(ctx, 1);
}
} // namespace fn_001d0fe0

// ===== 0x1D1018 Startup4_1D1018 (was 001d1018_Startup4_1D1018.cpp) =====
// 0x1D1018 Startup4_1D1018(...): 0x1F4920(...), 0x17E458(), 0x17F510(), then 0x1CF978(0, 0).
#include "ps2x_decomp.h"
#include <cstdlib>

// port 5544: Level Select's story switches, items and chosen area, handed over one step at a time (ps2_runtime.cpp)
bool ps2xLevelSelectStep5544(PS2Runtime *rt, uint8_t *rdram, R5900Context *ctx, uint32_t back, uint32_t args[5]);

PS2X_DECOMP(0x1D1018, Startup4_1D1018, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F4920u);
    call(rdram, ctx, runtime, 0x17E458u);
    call(rdram, ctx, runtime, 0x17F510u);
    // port 5544: LEVEL SELECT. The recompiled code had each starting item given by sending this call to the item
    // maker with its return inside this function (0x1D1038); hand-written code has no such point, so the items are
    // asked for here, one real call each (an item may load from the disc and wait), then the area's zone and entrance
    // come back in a0 / a1 for the game's own call. Level Select off: a0 / a1 stay 0, as the game has it.
    // PS2X_5544_OFF=1: as before (0x1CF978(0, 0) only, the PC fix then can't give items).
    static const bool s_off5544 = [] { const char *e = std::getenv("PS2X_5544_OFF"); return e && e[0] == '1'; }();
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, 0u);
    if (!s_off5544)
    {
        uint32_t item[5] = {};
        while (ps2xLevelSelectStep5544(runtime, rdram, ctx, 0x1D1044u, item))
        {
            call(rdram, ctx, runtime, 0x18DBA8u, {item[0], item[1], item[2], item[3], item[4]}); // GiveItem_18DBA8
            setReg(ctx, 4, 0u);
            setReg(ctx, 5, 0u);
        }
    }
    call(rdram, ctx, runtime, 0x1CF978u, {reg(ctx, 4), reg(ctx, 5)});
    retVoid(ctx);
}

// ===== 0x1D1050 HookNamed6A0BC8 (was 001d1050_HookNamed6A0BC8.cpp) =====
// 0x1D1050 HookNamed6A0BC8(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0BC8 (a name));
// if found, 0x1AF228(obj, 0, 0x1D10A8 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001d1050 {
PS2X_DECOMP(0x1D1050, HookNamed6A0BC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0BC8u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D10A8u);
    setReg(ctx, 5, 0u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001d1050

// ===== 0x1D10A8 Resume339168Handlers (was 001d10a8_Resume339168Handlers.cpp) =====
// 0x1D10A8 Resume339168Handlers(...): 0x180F38(...); if the word at +0x14C of the object at 0x339168 is set,
// 0x1D2840(0x6A0BE0, 0); then 0x18B320(word at 0x338ACC), 0x190260(word at 0x338B2C) and 0x1B2430(object at
// 0x339168, 0). Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d10a8 {
PS2X_DECOMP(0x1D10A8, Resume339168Handlers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x180F38u);
    const uint32_t obj = g.ld32(0x339168u);
    setReg(ctx, 2, obj);
    const uint32_t flag = g.ld32(obj + 0x14Cu);
    setReg(ctx, 3, flag);
    setReg(ctx, 4, 0x6A0000u);
    if (flag != 0)
        call(rdram, ctx, runtime, 0x1D2840u, {0x6A0BE0u, 0u});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x18B320u, {g.ld32(0x338ACCu)});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x190260u, {g.ld32(0x338B2Cu)});
    call(rdram, ctx, runtime, 0x1B2430u, {g.ld32(0x339168u), 0u});
    ret(ctx, 1);
}
} // namespace fn_001d10a8

// ===== 0x1D1110 ResetEntries339B18 (was 001d1110_ResetEntries339B18.cpp) =====
// 0x1D1110 ResetEntries339B18(): for each of the 10 entries (0x12C bytes each) of the table at 0x339B18 (pointer read
// again for each store): word +0x60, byte +0x40 and halves +0x64, +0xA4, +0xE4 = 0; the object at +0x128, when set,
// is released with 0x228388(it); +0x128 = 0.
#include "ps2x_decomp.h"
namespace fn_001d1110 {
PS2X_DECOMP(0x1D1110, ResetEntries339B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t last = 0;
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t off = i * 0x12Cu;
        g.st32(g.ld32(0x339B18u) + off + 0x60u, 0);
        g.st8(g.ld32(0x339B18u) + off + 0x40u, 0);
        g.st16(g.ld32(0x339B18u) + off + 0x64u, 0);
        g.st16(g.ld32(0x339B18u) + off + 0xA4u, 0);
        g.st16(g.ld32(0x339B18u) + off + 0xE4u, 0);
        const uint32_t obj = g.ld32(g.ld32(0x339B18u) + off + 0x128u);
        setReg(ctx, 4, obj);
        if (obj != 0)
            call(rdram, ctx, runtime, 0x228388u);
        last = g.ld32(0x339B18u) + off;
        g.st32(last + 0x128u, 0);
    }
    ret(ctx, last);
}
} // namespace fn_001d1110

// ===== 0x1D11C8 Title_1D11C8 (was 001d11c8_Title_1D11C8.cpp) =====
// 0x1D11C8 Title_1D11C8(i): *0x339B48 = 1; for entry i (300 bytes at *0x339B18, its text at +0x40): mode 1
// (*0x339B30) draws a set text with 0x1D2F30(text, 0x1D2018, 0); mode 2 first fills an empty text from
// 0x313F10(text, 0x6A0CC0, 0x1F3750(table), i + 1) and draws it with 0x1D2F80(text, *0x339B40, *0x339B44, 0x1D2018, 0).
#include "ps2x_decomp.h"
namespace fn_001d11c8 {
PS2X_DECOMP(0x1D11C8, Title_1D11C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    const uint32_t off = i * 300u;
    const uint32_t entry = g.ld32(0x339B18u) + off, text = entry + 0x40u;
    const uint32_t mode = g.ld32(0x339B30u);
    g.st32(0x339B48u, 1);
    setReg(ctx, 4, entry);
    setReg(ctx, 5, mode);
    setReg(ctx, 2, mode == 1 ? 1u : 2u);
    if (mode == 1)
    {
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(text)))));
        setReg(ctx, 5, 0x1D0000u);
        if (g.ld8(text) != 0)
            call(rdram, ctx, runtime, 0x1D2F30u, {text, 0x1D2018u, 0});
    }
    else if (mode == 2)
    {
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(text)))));
        setReg(ctx, 4, g.ld32(0x339B18u));
        if (g.ld8(text) == 0)
        {
            const uint32_t name = call(rdram, ctx, runtime, 0x1F3750u, {g.ld32(0x339B18u)});
            call(rdram, ctx, runtime, 0x313F10u, {text, 0x6A0CC0u, name, i + 1u});
        }
        call(rdram, ctx, runtime, 0x1D2F80u,
             {g.ld32(0x339B18u) + off + 0x40u, g.ld32(0x339B40u), g.ld32(0x339B44u), 0x1D2018u, 0});
    }
    retVoid(ctx);
}
} // namespace fn_001d11c8

// ===== 0x1D12C8 ListSaveSlots_1D12C8 (was 001d12c8_ListSaveSlots_1D12C8.cpp) =====
// 0x1D12C8 ListSaveSlots_1D12C8(): rebuilds the ten save-slot entries (0x12C bytes each, at *0x339B18).
// It looks up three strings (*0x339A54 "no data", *0x339A58 and *0x339A50, 0x1F3648), stores 0x1D65F8's result at
// 0x339B1C and refreshes the slots (0x1D1110). For slot n = 1..10 it formats the slot's file name (0x313F10 with the
// format at 0x6A0CC0 and 0x1F3750's value) and reads its header (0x1D6610, into +0x124). With a header the name goes
// to +0x40; when the slot also holds a game, +0x60 gets the header's place name, the play time (float seconds at
// header +0x20) is split into hours, minutes and seconds (0x26C4A8 rounding) and written to +0x64 and +0xA4, the
// save count (header +0x24) to +0xE4, and +0x128 gets the picture loaded from the header's path (0x1B4390). The
// slot's title line (+0) is then formatted from the chosen string and n. At the end the list's cursor 0x339B34 is
// reset to 0, the line at *0x339B20 is cleared and set to the first slot's title (format 0x6A0CB0).
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001d12c8 {
PS2X_DECOMP(0x1D12C8, ListSaveSlots_1D12C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x180);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x160u, 0x150u, 0x140u, 0x130u, 0x120u, 0x110u, 0x100u, 0xF0u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0xE0u), q[16]);
        g.st64(f.at(0xE8u), q[17]);
        g.st64(f.at(0xD0u), reg64(ctx, 31));
        g.stf(f.at(0x178u), ctx->f[21]);
        g.stf(f.at(0x170u), ctx->f[20]);
    }
    const uint32_t name = f.at(0), path = f.at(0x40u), strings = f.at(0xC0u);
    g.st32(strings + 0u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x339A54u), 0}));
    g.st32(strings + 4u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x339A58u), 0}));
    g.st32(strings + 8u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x339A50u), 0}));
    g.st32(0x339B1Cu, call(rdram, ctx, runtime, 0x1D65F8u, {}));
    call(rdram, ctx, runtime, 0x1D1110u, {});
    g.st32(strings + 0xCu, path);
    for (uint32_t index = 0; index < 10; )
    {
        const uint32_t number = index + 1;
        const uint32_t value = call(rdram, ctx, runtime, 0x1F3750u, {});
        uint32_t title = g.ld32(strings + 0u);
        call(rdram, ctx, runtime, 0x313F10u, {name, 0x6A0CC0u, value, number});
        const uint32_t offset = index * 0x12Cu;
        const uint32_t header = call(rdram, ctx, runtime, 0x1D6610u, {name, g.ld32(0x339B18u) + offset + 0x124u});
        if (header != 0)
        {
            call(rdram, ctx, runtime, 0x3129C8u, {g.ld32(0x339B18u) + offset + 0x40u, name});
            title = g.ld32(strings + 4u);
            if (g.ld32(g.ld32(0x339B18u) + offset + 0x124u) != 0)
            {
                const uint32_t place = call(rdram, ctx, runtime, 0x1F3648u, {header, 0});
                title = g.ld32(strings + 8u);
                g.st32(g.ld32(0x339B18u) + offset + 0x60u, place);
                float time = g.ldf(header + 0x20u);
                ctx->f[12] = FPU_DIV_S(time, 3600.0f);
                call(rdram, ctx, runtime, 0x26C4A8u, {});
                const int32_t hours = cvtWS(ctx->f[0]);
                time = FPU_SUB_S(time, FPU_MUL_S(FPU_MUL_S(static_cast<float>(hours), 60.0f), 60.0f));
                ctx->f[12] = FPU_DIV_S(time, 60.0f);
                call(rdram, ctx, runtime, 0x26C4A8u, {});
                const int32_t minutes = cvtWS(ctx->f[0]);
                ctx->f[12] = FPU_SUB_S(time, FPU_MUL_S(static_cast<float>(minutes), 60.0f));
                call(rdram, ctx, runtime, 0x26C4A8u, {});
                const int32_t seconds = cvtWS(ctx->f[0]);
                const uint32_t h = static_cast<uint32_t>(hours), m = static_cast<uint32_t>(minutes),
                               s = static_cast<uint32_t>(seconds);
                call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B18u) + offset + 0x64u, 0x6A0CC8u, h, m, s});
                call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B18u) + offset + 0xA4u, 0x6A0CE8u, h, m, s});
                const int32_t saves = static_cast<int16_t>(g.ld16(header + 0x24u));
                call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B18u) + offset + 0xE4u, 0x6A0D08u, static_cast<uint32_t>(saves)});
                call(rdram, ctx, runtime, 0x313F10u, {g.ld32(strings + 0xCu), 0x6A0D18u, header});
                const uint32_t picture = call(rdram, ctx, runtime, 0x1B4390u, {g.ld32(strings + 0xCu), 1});
                g.st32(g.ld32(0x339B18u) + offset + 0x128u, picture);
            }
        }
        call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B18u) + offset, title, number});
        index = number;
    }
    g.st32(0x339B34u, 0);
    g.st16(g.ld32(0x339B20u), 0);
    const uint32_t first = g.ld32(0x339B34u) * 0x12Cu;
    call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B20u), 0x6A0CB0u, g.ld32(0x339B18u) + first});
    retVoid(ctx); // v0 is what the last call left
}
} // namespace fn_001d12c8

// ===== 0x1D1598 InitWorkBuffers339B18 (was 001d1598_InitWorkBuffers339B18.cpp) =====
// 0x1D1598 InitWorkBuffers339B18(): once (while the word at 0x339B18 is 0): 0x339B18 = a cleared 0xBB8-byte block
// (0x202220, 0x3124F4), 0x339B1C = 0, 0x339B20 = a 0x40-byte block; copies the name in the word at 0x339B4C
// (0x206D58(name, 0)) and, when it has a '*', puts 'n' there and after it '4' or 'w' (0x1B22E8() 0 or not); then
// 0x339B10 = 0x1B42C0(word +0x148 of the object in the word at 0x339168, copy) and frees the copy (0x202350) when it
// is set. 0x30-byte frame: return address at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"
namespace fn_001d1598 {
PS2X_DECOMP(0x1D1598, InitWorkBuffers339B18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 17, 0x340000u);
    const uint32_t done = g.ld32(0x339B18u);
    setReg(ctx, 2, done);
    if (done == 0)
    {
        setReg(ctx, 16, 0x340000u);
        call(rdram, ctx, runtime, 0x202220u, {0xBB8u});
        const uint32_t work = reg(ctx, 2);
        g.st32(0x339B18u, work);
        call(rdram, ctx, runtime, 0x3124F4u, {work, 0u, 0xBB8u});
        g.st32(0x339B1Cu, 0);
        setReg(ctx, 3, 0x340000u);
        call(rdram, ctx, runtime, 0x202220u, {0x40u});
        g.st32(0x339B20u, reg(ctx, 2));
        setReg(ctx, 3, 0x340000u);
        call(rdram, ctx, runtime, 0x206D58u, {g.ld32(0x339B4Cu), 0u});
        const uint64_t copy = reg64(ctx, 2);
        setReg64(ctx, 16, copy);
        setReg64(ctx, 4, copy);
        setReg(ctx, 5, 0x2Au);
        call(rdram, ctx, runtime, 0x3126DCu);
        const uint32_t star = reg(ctx, 2);
        setReg(ctx, 3, 0x6Eu);
        if (reg64(ctx, 2) != 0)
        {
            setReg(ctx, 17, star + 1);
            g.st8(star, 0x6Eu);
            call(rdram, ctx, runtime, 0x1B22E8u);
            const uint8_t c = reg64(ctx, 2) == 0 ? 0x34u : 0x77u;
            setReg(ctx, 3, c);
            g.st8(star + 1, c);
        }
        const uint32_t owner = g.ld32(0x339168u);
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, owner);
        setReg64(ctx, 5, copy);
        setReg(ctx, 4, g.ld32(owner + 0x148u));
        call(rdram, ctx, runtime, 0x1B42C0u);
        g.st32(0x339B10u, reg(ctx, 2));
        setReg(ctx, 3, 0x340000u);
        if (copy != 0)
        {
            setReg64(ctx, 4, copy);
            call(rdram, ctx, runtime, 0x202350u);
        }
    }
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
} // namespace fn_001d1598

// ===== 0x1D1668 OpenTitle_1D1668 (was 001d1668_OpenTitle_1D1668.cpp) =====
// 0x1D1668 OpenTitle_1D1668(mode): *0x339A68 = 1 and 0x180E70() when 0x180F90() is set; 0x1D1598(); *0x339B34 = 0,
// *0x339B30 = mode, 0x1D2DD0(0x339B38, 0x339B3C), 0x1D2E90(0x339B40, 0x339B44), 0x1D12C8(), 0x1D2CC0(), *0x339A64 =
// 1.0f; mode 1 sets *0x339B14 = 0x6A0D38 and runs 0x1D2FF8(0x1D2018, 0), mode 2 sets 0x6A0D48 and runs
// 0x1D3048(0x1D2018, 0); then *0x339B48 = 0.
#include "ps2x_decomp.h"
namespace fn_001d1668 {
PS2X_DECOMP(0x1D1668, OpenTitle_1D1668, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mode = arg(ctx, 0);
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 0x340000u);
        g.st32(0x339A68u, 1);
        call(rdram, ctx, runtime, 0x180E70u, {});
    }
    call(rdram, ctx, runtime, 0x1D1598u, {});
    g.st32(0x339B34u, 0);
    g.st32(0x339B30u, mode);
    call(rdram, ctx, runtime, 0x1D2DD0u, {0x339B38u, 0x339B3Cu});
    call(rdram, ctx, runtime, 0x1D2E90u, {0x339B40u, 0x339B44u});
    call(rdram, ctx, runtime, 0x1D12C8u, {});
    call(rdram, ctx, runtime, 0x1D2CC0u, {});
    ctx->f[0] = 1.0f;
    setReg(ctx, 3, 0x340000u);
    g.stf(0x339A64u, 1.0f);
    const uint32_t now = g.ld32(0x339B30u);
    setReg(ctx, 4, now);
    setReg(ctx, 2, 1);
    if (now == 1)
    {
        g.st32(0x339B14u, 0x6A0D38u);
        call(rdram, ctx, runtime, 0x1D2FF8u, {0x1D2018u, 0});
    }
    else if (now == 2)
    {
        g.st32(0x339B14u, 0x6A0D48u);
        call(rdram, ctx, runtime, 0x1D3048u, {0x1D2018u, 0});
    }
    setReg(ctx, 2, 0x340000u);
    g.st32(0x339B48u, 0);
    retVoid(ctx);
}
} // namespace fn_001d1668

// ===== 0x1D1770 EndScene_1D1770 (was 001d1770_EndScene_1D1770.cpp) =====
// 0x1D1770 EndScene_1D1770(freeAll): sets *0x339B48 = 1; in mode 2 (*0x339B30) it calls method 0xC (vtable at +0x24,
// with 3) of the handle 0x1F4F58(0x1F48D0(), *0x339A3C, 0) when there is one and 0x1D2E38(0, 0). Then 0x1D1110 and
// 0x1D2D10, *0x339A64 = -1.0; with freeAll and a buffer at *0x339B18: 0x1D1110 again, frees *0x339B18 and *0x339B20
// (0x2022E0) and *0x339B10 (0x228388) and clears them and *0x339B1C. Finally 0x180ED8 when *0x339A68 is set
// (cleared first).
#include "ps2x_decomp.h"
namespace fn_001d1770 {
PS2X_DECOMP(0x1D1770, EndScene_1D1770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t freeAll = arg(ctx, 0);
    g.st32(0x339B48u, 1);
    const uint32_t mode = g.ld32(0x339B30u);
    if (mode == 2)
    {
        const uint32_t name = g.ld32(0x339A3Cu);
        setReg(ctx, 5, 0x340000u);
        setReg(ctx, 6, 2);
        uint32_t h = call(rdram, ctx, runtime, 0x1F48D0u, {});
        setReg(ctx, 6, 0);
        if (h != 0)
        {
            h = call(rdram, ctx, runtime, 0x1F4F58u, {h, name, 0});
            setReg(ctx, 6, h);
            setReg(ctx, 5, 3);
            if (h != 0)
            {
                const uint32_t vt = g.ld32(h + 0x24u);
                const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
                const uint32_t fn = g.ld32(vt + 0xCu);
                setReg(ctx, 2, vt);
                setReg(ctx, 3, fn);
                call(rdram, ctx, runtime, fn, {h + off, 3, h});
            }
        }
        call(rdram, ctx, runtime, 0x1D2E38u, {0, 0});
    }
    else
    {
        setReg(ctx, 2, 2);
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 5, 0x340000u);
        setReg(ctx, 6, mode);
    }
    call(rdram, ctx, runtime, 0x1D1110u, {});
    call(rdram, ctx, runtime, 0x1D2D10u, {});
    g.stf(0x339A64u, -1.0f);
    ctx->f[0] = -1.0f;
    if (freeAll != 0 && g.ld32(0x339B18u) != 0)
    {
        call(rdram, ctx, runtime, 0x1D1110u, {});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(0x339B18u)});
        g.st32(0x339B1Cu, 0);
        const uint32_t b = g.ld32(0x339B20u);
        g.st32(0x339B18u, 0);
        call(rdram, ctx, runtime, 0x2022E0u, {b});
        g.st32(0x339B20u, 0);
        call(rdram, ctx, runtime, 0x228388u, {g.ld32(0x339B10u)});
        g.st32(0x339B10u, 0);
    }
    setReg(ctx, 3, 0x340000u);
    const uint32_t pending = g.ld32(0x339A68u);
    setReg(ctx, 2, pending);
    if (pending != 0)
    {
        g.st32(0x339A68u, 0);
        call(rdram, ctx, runtime, 0x180ED8u, {});
    }
    retVoid(ctx);
}
} // namespace fn_001d1770

// ===== 0x1D1890 UpdateTextPanel_1D1890 (was 001d1890_UpdateTextPanel_1D1890.cpp) =====
// 0x1D1890 UpdateTextPanel_1D1890(buttons, f12 dt): runs the open text panel *0x339B18 (300-byte pages). While it is
// not yet shown (*0x339A68 = 0) and the fade speed *0x339A64 is 0 or more it asks 0x180F90() and, when allowed,
// starts it (0x180E70(), *0x339A68 = 1). The fade *0x339A60 += dt * rate *0x339A5C * speed: at 1 or more it stays 1
// and the speed stops; at 0 or less the panel closes (0x1D1110(), the page and text buffers *0x339B18 / *0x339B20
// freed with 0x2022E0, *0x339B1C cleared, the texture *0x339B10 released with 0x228388). Else buttons 1 / 2 turn
// the page *0x339B34 back / on (of 10, by remainder) and print it (0x314E00(text *0x339B20 with its first halfword
// cleared, 0x6A0CB0, page)); unless *0x339B48 is set, 0x20 = 0x1D11C8(page) and 0x80 = 0x1D1770(0).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001d1890 {
PS2X_DECOMP(0x1D1890, UpdateTextPanel_1D1890, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buttons = arg(ctx, 0);
    const float dt = ctx->f[12];
    const uint32_t panel = 0x339B18u, shown = 0x339A68u, speed = 0x339A64u, fade = 0x339A60u, page = 0x339B34u;
    if (g.ld32(panel) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    if (g.ld32(shown) == 0)
    {
        const float s = g.ldf(speed);
        ctx->f[0] = 0.0f;
        ctx->f[1] = s;
        if (setCC(ctx, FPU_C_LE_S(0.0f, s)) && call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
        {
            g.st32(shown, 1);
            call(rdram, ctx, runtime, 0x180E70u, {});
        }
    }
    {
        const float s = g.ldf(speed);
        const float sum = FPU_ADD_S(g.ldf(fade), FPU_MUL_S(FPU_MUL_S(dt, g.ldf(0x339A5Cu)), s));
        g.stf(fade, sum);
        ctx->f[0] = sum;
        ctx->f[2] = s;
        ctx->f[3] = 1.0f;
        if (setCC(ctx, FPU_C_LE_S(1.0f, sum)))
        {
            g.stf(fade, 1.0f);
            g.st32(speed, 0);
        }
        else
        {
            ctx->f[1] = 0.0f;
            if (setCC(ctx, FPU_C_LE_S(sum, 0.0f)))
            {
                const uint32_t open = g.ld32(panel);
                g.stf(speed, 0.0f);
                g.stf(fade, 0.0f);
                if (open == 0)
                {
                    ret(ctx, 0);
                    return;
                }
                call(rdram, ctx, runtime, 0x1D1110u, {});
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(panel)});
                g.st32(0x339B1Cu, 0);
                g.st32(panel, 0);
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(0x339B20u)});
                g.st32(0x339B20u, 0);
                call(rdram, ctx, runtime, 0x228388u, {g.ld32(0x339B10u)});
                g.st32(0x339B10u, 0);
                retVoid(ctx);
                return;
            }
        }
    }
    auto turn = [&](int32_t by)
    {
        const int32_t next = (static_cast<int32_t>(g.ld32(page)) + by) % 10;
        g.st32(page, static_cast<uint32_t>(next));
        g.st16(g.ld32(0x339B20u), 0);
        const uint32_t at = g.ld32(panel) + g.ld32(page) * 300u;
        setReg(ctx, 8, 0x340000u);
        setReg(ctx, 9, 300u);
        call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B20u), 0x6A0CB0u, at});
    };
    setReg(ctx, 7, 0x340000u);
    if (buttons & 1u)
        turn(9);
    setReg(ctx, 7, 0x340000u);
    if (buttons & 2u)
        turn(11);
    uint32_t busy = g.ld32(0x339B48u);
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    if (buttons & 0x20u)
        call(rdram, ctx, runtime, 0x1D11C8u, {g.ld32(page)});
    busy = g.ld32(0x339B48u);
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    if (!(buttons & 0x80u))
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1D1770u, {0});
    retVoid(ctx);
}
} // namespace fn_001d1890

// ===== 0x1D1AC8 DrawSaveList_1D1AC8 (was 001d1ac8_DrawSaveList_1D1AC8.cpp) =====
// 0x1D1AC8 DrawSaveList(view): draws the save-file list screen. Nothing without the list [0x339B18] (0x12C-byte
// entries, the current one [0x339B34]). With the text context of GetCurrent702D34 0x216EA0 (0) it fades the two text
// colours 0x6A0D60 / 0x6A0D68 by [0x339A60] (alpha * fade, truncated), saves the eight render states 9 14 6 8 2 12 10
// 11 into a stack table and sets them (the hooks [0x730FEC] / [0x730FE8]), draws a 512 x 512 backdrop in white with
// alpha 255 * fade (state 1 = [0x339B10], SetSpriteQuad_1B38A8, CallHook730FF8_4) at scale 1 / view+0x80. The layout
// is 0x339A70, or 0x339AC0 when [0x33830C]+0x198 is set. Two headers are formatted from the names [0x339B28] /
// [0x339B2C] (HashNameNoCase_1F36B8, sprintfWide 0x314E00 with 0x6A0D58), the current entry's +0x60 tag is shown
// (ApplyWithTag 0x2173B0, size 11) and its +0xA4 / +0xE4 texts added (StrCat16 0x317630). The title [0x339B14] (14),
// [0x339B24] and both headers (11) are drawn (DrawTextAt_2172B0), then the ten entries (ApplyWithTag, size 14, one
// line +0x14 apart; the current one as [0x339B20] in the second colour). When the current entry has a picture (+0x128)
// it is drawn at the layout's +0x40 rectangle. Returns what the last call returned (0 / the entry's address when
// there is nothing more to draw).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001d1ac8 {
PS2X_DECOMP(0x1D1AC8, DrawSaveList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0);
    const Frame frame(ctx, 0x430);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{18, 0x3F0}, {30, 0x390}, {16, 0x410}, {17, 0x400}, {19, 0x3E0},
                              {20, 0x3D0}, {21, 0x3C0}, {22, 0x3B0}, {23, 0x3A0}, {31, 0x380}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x428u), ctx->f[21]);
    g.stf(frame.at(0x420u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[21] = g.ldf(frame.at(0x428u));
        ctx->f[20] = g.ldf(frame.at(0x420u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint32_t kList = 0x339B18u, kCurrent = 0x339B34u, kFade = 0x339A60u, kHooks = 0x730FD8u;
    constexpr uint32_t kHash = 0x1F3648u, kTag = 0x2173B0u, kText = 0x2172B0u, kQuad = 0x1B38A8u, kSend = 0x1B3FE0u;
    constexpr uint32_t kEntry = 0x12Cu;
    const auto entry = [&]() { return g.ld32(kList) + mult(g.ld32(kCurrent), kEntry); };
    const auto hash = [&](uint32_t name) {
        args({name, 0u});
        return callAt(kHash); // HashNameNoCase_1F36B8
    };

    if (g.ld32(kList) == 0)
        return finish(0u);
    args({0u});
    const uint32_t text = callAt(0x216EA0u); // GetCurrent702D34
    // the two colours, their alpha faded
    const float fade = g.ldf(kFade);
    const uint32_t colour = sp + 0x110u, current = sp + 0x120u;
    const uint32_t c0 = g.ld32(0x6A0D60u), c1 = g.ld32(0x6A0D68u);
    g.st32(colour, c0);
    g.st32(current, c1);
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / div.s (by a zero view+0x80) / cvt.w.s with host float rules
    const float scale = div_s(1.0f, g.ldf(view + 0x80u));
    const int32_t a0Faded = cvtws(mul_s(cvtsw(g.ld8(colour + 3u)), fade));
    const int32_t a1Faded = cvtws(mul_s(cvtsw(g.ld8(current + 3u)), fade));
    g.st8(colour + 3u, static_cast<uint8_t>(a0Faded));
    g.st8(current + 3u, static_cast<uint8_t>(a1Faded));
    args({9u, sp + 0x360u, static_cast<uint32_t>(a1Faded), 0x6A0D60u, c1});
    callAt(g.ld32(kHooks + 0x14u)); // get state 9
    const uint32_t states[7] = {0xEu, 6u, 8u, 2u, 0xCu, 0xAu, 0xBu};
    for (uint32_t k = 0; k < 7u; ++k)
    {
        args({states[k], sp + 0x364u + 4u * k});
        callAt(g.ld32(kHooks + 0x14u));
    }
    const uint32_t sets[7][2] = {{9u, 2u}, {0xEu, 0u}, {6u, 0u}, {8u, 0u}, {0xCu, 1u}, {0xAu, 5u}, {0xBu, 6u}};
    for (const auto &st : sets)
    {
        args({st[0], st[1]});
        callAt(g.ld32(kHooks + 0x10u));
    }
    // the backdrop
    args({sp + 0x140u, 0u, 4u});
    callAt(0x3124F4u); // memset
    g.st8(sp + 0x142u, 0xFFu);
    g.st8(sp + 0x140u, 0xFFu);
    g.st8(sp + 0x141u, 0xFFu);
    const int32_t back = cvtws(mul_s(g.ldf(kFade), 255.0f));
    g.st8(sp + 0x143u, static_cast<uint8_t>(back));
    g.st32(sp + 0x130u, g.ld32(sp + 0x140u));
    args({1u, g.ld32(0x339B10u)});
    callAt(g.ld32(kHooks + 0x10u));
    const auto quad = [&](float x, float y, float w, float h) {
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = w;
        ctx->f[15] = h;
        ctx->f[16] = g.ldf(kHooks + 8u);
        ctx->f[17] = scale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp + 8u, 1.0f);
        g.stf(sp, 1.0f);
        args({sp + 0x10u, sp + 0x130u, 0u});
        callAt(kQuad); // SetSpriteQuad_1B38A8
        args({sp + 0x10u, 4u});
        return callAt(kSend); // CallHook730FF8_4
    };
    quad(0.0f, 0.0f, 512.0f, 512.0f);

    // the layout, the headers and the current entry's tag and texts
    const uint32_t layout = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? 0x339AC0u : 0x339A70u;
    const uint32_t head0 = sp + 0x150u, head1 = sp + 0x250u;
    const uint32_t h0 = hash(g.ld32(0x339B28u));
    args({head0, 0x6A0D58u, h0});
    callAt(0x314E00u); // sprintfWide
    const uint32_t h1 = hash(g.ld32(0x339B2Cu));
    args({head1, 0x6A0D58u, h1});
    callAt(0x314E00u);
    const uint32_t tag = g.ld32(entry() + 0x60u);
    if (tag != 0)
    {
        ctx->f[12] = 11.0f;
        args({text, tag, layout + 0x20u, colour, 0u});
        callAt(kTag); // ApplyWithTag
        args({head0, entry() + 0xA4u});
        callAt(0x317630u); // StrCat16
        args({head1, entry() + 0xE4u});
        callAt(0x317630u);
    }
    const uint32_t title = hash(g.ld32(0x339B14u));
    ctx->f[12] = 14.0f;
    args({text, title, layout, colour});
    callAt(kText); // DrawTextAt_2172B0
    const uint32_t sub = hash(g.ld32(0x339B24u));
    ctx->f[12] = 11.0f;
    args({text, sub, layout + 0x18u, colour});
    callAt(kText);
    ctx->f[12] = 11.0f;
    args({text, head0, layout + 0x30u, colour});
    callAt(kText);
    ctx->f[12] = 11.0f;
    args({text, head1, layout + 0x38u, colour});
    callAt(kText);
    // the ten entries, one line apart
    const uint32_t at = sp + 0x350u;
    for (uint32_t k = 0; k < 16u; k += 4u)
        g.st32(at + k, g.ld32(layout + 8u + k));
    for (uint32_t i = 0; i < 10u; ++i)
    {
        uint32_t name = g.ld32(kList) + kEntry * i, col = colour;
        if (g.ld32(kCurrent) == i)
        {
            name = g.ld32(0x339B20u);
            col = current;
        }
        ctx->f[12] = 14.0f;
        args({text, name, at, col, 1u});
        callAt(kTag);
        // PS2RECOMP-QUIRK: add.s with host float rules
        ctx->f[0] = add_s(g.ldf(at + 4u), g.ldf(layout + 0x14u));
        g.stf(at + 4u, ctx->f[0]);
    }
    // the current entry's picture
    const uint32_t row = entry();
    const uint32_t picture = g.ld32(row + 0x128u);
    setReg(ctx, 7, 0x730000u);
    if (picture == 0)
        return finish(row);
    args({1u, picture});
    callAt(g.ld32(kHooks + 0x10u));
    ctx->f[0] = 1.0f;
    return finish(quad(g.ldf(layout + 0x40u), g.ldf(layout + 0x44u), g.ldf(layout + 0x48u), g.ldf(layout + 0x4Cu)));
}
} // namespace fn_001d1ac8

// ===== 0x1D2018 HandleSaveMenuEvent_1D2018 (was 001d2018_HandleSaveMenuEvent_1D2018.cpp) =====
// 0x1D2018 HandleSaveMenuEvent_1D2018(menu, event): reacts to an event (kind *event) in the save menu (mode *menu).
// Kinds 13 and 14 first clear the flag at 0x339B48. In mode 0, kind 4 starts the mode (StartMode_339B30), clears
// the event and returns 1. In modes 10 and 11, kind 13 lists the save slots (ListSaveSlots_1D12C8) and kind 14 ends
// the scene (EndScene_1D1770(0)); both return 0, as do other kinds. In any other mode (mode 0 with a kind other than
// 4 too), kind 13 ends the scene (EndScene_1D1770(mode == 3)), and then the callback at 0x339B38 (when set) gets
// (menu, event, [0x339B3C]) and its answer is returned; without one it returns 0.
// (Its funcs2 start 0x1D2008 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"
namespace fn_001d2018 {
PS2X_DECOMP(0x1D2018, HandleSaveMenuEvent_1D2018, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t menu = reg64(ctx, 4), event = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 16, event);
    setReg64(ctx, 17, menu);
    setReg(ctx, 18, 0u);
    uint64_t result = 0;

    const uint32_t first = g.ld32(static_cast<uint32_t>(event)) - 0xDu;
    setReg(ctx, 2, first < 2u ? 1u : 0u);
    if (first < 2u)
    {
        setReg(ctx, 2, 0x340000u);
        g.st32(0x339B48u, 0u);
    }
    const auto body = [&]() {
        const uint32_t mode = g.ld32(static_cast<uint32_t>(menu));
        const uint32_t kind = g.ld32(static_cast<uint32_t>(event));
        setReg(ctx, 4, mode);
        setReg(ctx, 3, kind);
        if (mode == 0)
        {
            setReg(ctx, 2, 4u);
            if (kind == 4u)
            {
                setReg(ctx, 2, mode - 0xAu);
                setReg(ctx, 18, 1u);
                callAt(0x1D2118u); // StartMode_339B30(menu, event)
                result = 1;
                g.st32(static_cast<uint32_t>(event), 0u);
                return;
            }
        }
        setReg(ctx, 2, mode - 0xAu);
        if (mode - 0xAu < 2u)
        {
            setReg(ctx, 2, 0xEu); // (set in the delay slot of the kind 13 test)
            if (kind == 0xDu)
            {
                callAt(0x1D12C8u); // ListSaveSlots_1D12C8(mode, event)
                return;
            }
            setReg(ctx, 2, 0u);
            if (kind == 0xEu)
            {
                setReg(ctx, 4, 0u);
                callAt(0x1D1770u); // EndScene_1D1770(0)
            }
            return;
        }
        setReg(ctx, 2, 0xDu);
        if (kind == 0xDu)
        {
            setReg(ctx, 2, 0x340000u);
            setReg(ctx, 4, mode == 3u ? 1u : 0u);
            callAt(0x1D1770u); // EndScene_1D1770(mode == 3)
        }
        setReg(ctx, 2, 0x340000u);
        const uint32_t callback = g.ld32(0x339B38u);
        setReg(ctx, 3, callback);
        if (callback == 0)
            return;
        setReg64(ctx, 4, menu);
        setReg(ctx, 6, g.ld32(0x339B3Cu));
        setReg64(ctx, 5, event);
        result = callAt(callback); // callback(menu, event, [0x339B3C])
        setReg64(ctx, 18, result);
    };
    body();
    setReg64(ctx, 2, result);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001d2018

// ===== 0x1D2118 StartMode_339B30 (was 001d2118_StartMode_339B30.cpp) =====
// 0x1D2118 StartMode_339B30(): by the mode at 0x339B30: 1 -> the word at 0x339B14 = 0x6A0D38 and
// 0x1D2FF8(0x1D2018, 0); 2 -> the word at 0x339B14 = 0x6A0D48 and 0x1D3048(0x1D2018, 0); otherwise returns 2.
#include "ps2x_decomp.h"
namespace fn_001d2118 {
PS2X_DECOMP(0x1D2118, StartMode_339B30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t mode = static_cast<int32_t>(g.ld32(0x339B30u));
    if (mode == 1)
    {
        g.st32(0x339B14u, 0x6A0D38u);
        call(rdram, ctx, runtime, 0x1D2FF8u, {0x1D2018u, 0u});
    }
    else if (mode == 2)
    {
        g.st32(0x339B14u, 0x6A0D48u);
        call(rdram, ctx, runtime, 0x1D3048u, {0x1D2018u, 0u});
    }
    else
    {
        setReg(ctx, 4, static_cast<uint32_t>(mode));
        ret(ctx, 2);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_001d2118

// ===== 0x1D2190 Call1D1668With1 (was 001d2190_Call1D1668With1.cpp) =====
// 0x1D2190 Call1D1668With1(): 0x1D1668(1).
#include "ps2x_decomp.h"
namespace fn_001d2190 {
PS2X_DECOMP(0x1D2190, Call1D1668With1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D1668u, {1});
    retVoid(ctx);
}
} // namespace fn_001d2190

// ===== 0x1D21B0 Call1D1668With2 (was 001d21b0_Call1D1668With2.cpp) =====
// 0x1D21B0 Call1D1668With2(): 0x1D1668(2).
#include "ps2x_decomp.h"
namespace fn_001d21b0 {
PS2X_DECOMP(0x1D21B0, Call1D1668With2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D1668u, {2});
    retVoid(ctx);
}
} // namespace fn_001d21b0

// ===== 0x1D21D0 IsTimer339A64Running (was 001d21d0_IsTimer339A64Running.cpp) =====
// 0x1D21D0 IsTimer339A64Running(): 1 if the word at 0x339B18 is set and the float at 0x339A64 is > -1.0, else 0
// (f0 = that float when it was read).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.lt.s does (NaN never ordered, Inf is Inf); the EE
// FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001d21d0 {
PS2X_DECOMP(0x1D21D0, IsTimer339A64Running, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t result = 0;
    if (g.ld32(0x339B18u) != 0)
    {
        const float t = g.ldf(0x339A64u);
        ctx->f[1] = -1.0f;
        ctx->f[0] = t;
        if (setCC(ctx, FPU_C_LT_S(-1.0f, t)))
            result = 1;
    }
    ret(ctx, result);
}
} // namespace fn_001d21d0

// ===== 0x1D2208 HandleLoadMenuEvent_1D2208 (was 001d2208_HandleLoadMenuEvent_1D2208.cpp) =====
// 0x1D2208 HandleLoadMenuEvent_1D2208(menu, event, extra): the load menu's answer to events 13 and 14 (*event);
// other events return 0 at once. In mode 12 (*menu) it first sets the flag at 0x339B60.
// - Event 13: the object at 0x339168 ends its action (EndAction_1AFB78(obj, 1, 1)) and the loaded chunk
//   [0x339B70] is checked (LoadChunkIfValid on the store FindOrCreate_6B4144); nothing more happens without a valid
//   one. It reads the flag "0x6A0DC0"/"0x6A0DC8" (kind 1) and, when it is set, lets go of the holder at 0x6F86D0 (unless it is the shared one
//   at 0x701A70 or empty), resets that flag (mode 1, 0), sets float 5 to 0 (SetFloat6BF9A0), links the named pairs
//   and clears 0x6F882C. Otherwise it reads tables 1 and 2 into the names at 0x6A0DD0 (kind 7) and, when both are
//   set, lets go of the same holder and reads tables 0xB and 0xC as two points (kind 8, at 0x6A0D88; sp+0x40 and
//   sp+0x30). When both points read, it builds a camera vector from the second one (crossed with (0, 1, 0)), clears
//   its flags (ClearFlags20003) and sets it (SetCamera6BEEF0). Then it hands both names to Call179FF8_6A0888.
// - Both events then call the callback at 0x339B78 (when set) with (menu, event, extra), free the chunk [0x339B70]
//   and clear 0x339B70 and 0x339B74. Returns 0.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001d2208 {
PS2X_DECOMP(0x1D2208, HandleLoadMenuEvent_1D2208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x110);
    static const struct { int reg; uint32_t at; } saves[] = {{21, 0xB0}, {23, 0x90}, {16, 0x100}, {17, 0xF0}, {18, 0xE0}, {19, 0xD0}, {20, 0xC0}, {22, 0xA0}, {30, 0x80}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x70u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t menu = reg64(ctx, 4), event = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 21, event);
    setReg64(ctx, 23, menu);
    g.st32(sp + 0x60u, arg(ctx, 2));
    const uint32_t ev = static_cast<uint32_t>(event), mn = static_cast<uint32_t>(menu);

    // lets go of the holder at 0x6F86D0 unless it is the shared one or empty; a0/v0 as the game leaves them
    const auto releaseHolder = [&](uint32_t v0OnShared) {
        setReg(ctx, 4, 0x700000u);
        const uint32_t holder = g.ld32(0x6F86D0u);
        const uint32_t shared = g.ld32(0x701A70u);
        setReg(ctx, 5, holder);
        setReg(ctx, 3, shared);
        if (holder == shared)
        {
            if (v0OnShared)
                setReg(ctx, 2, v0OnShared);
            return;
        }
        setReg(ctx, 2, g.ld32(holder));
        setReg(ctx, 4, sp);
        if (g.ld32(holder) == 0)
            return;
        g.st32(sp, holder);
        g.st32(sp + 4u, 0u);
        callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
    };
    // the store's entry for name (FindOrCreate_6B4144, FindOrAddByName(store, name, create)); 0 when either fails
    // (storeInDelay: the game copies the store to a0 in the test's delay slot, so a0 is 0 without one)
    const auto findEntry = [&](uint32_t name, uint32_t create, bool storeInDelay) -> uint64_t {
        const uint64_t store = callAt(0x1F48D0u); // FindOrCreate_6B4144()
        if (storeInDelay)
            setReg64(ctx, 4, store);
        if (store == 0)
            return 0;
        setReg64(ctx, 4, store);
        setReg(ctx, 5, name);
        setReg(ctx, 6, create);
        const uint64_t entry = callAt(0x1F4F58u); // FindOrAddByName(store, name, create)
        setReg64(ctx, 4, entry);
        return entry;
    };

    const auto body = [&]() -> bool { // false: other events, return at once
        const uint32_t kind = g.ld32(ev) - 0xDu;
        setReg(ctx, 2, kind < 2u ? 1u : 0u);
        if (kind >= 2u)
            return false;
        uint32_t current;
        setReg(ctx, 2, 0xCu);
        if (g.ld32(mn) != 0xCu)
            current = g.ld32(ev);
        else
        {
            setReg(ctx, 3, 0x340000u);
            setReg(ctx, 2, 1u);
            g.st32(0x339B60u, 1u);
            current = g.ld32(ev);
        }
        setReg(ctx, 3, current);
        setReg(ctx, 2, 0xDu);
        setReg(ctx, 22, 0x340000u);
        setReg(ctx, 30, 0x340000u);
        if (current != 0xDu)
            return true;

        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 5, 1u);
        setReg(ctx, 4, g.ld32(0x339168u));
        setReg(ctx, 6, 1u);
        callAt(0x1AFB78u); // EndAction_1AFB78(obj, 1, 1)
        const uint32_t chunk = g.ld32(0x339B70u);
        setReg(ctx, 16, chunk);
        setReg64(ctx, 4, callAt(0x1F48D0u)); // FindOrCreate_6B4144()
        setReg(ctx, 5, chunk);
        const uint64_t valid = callAt(0x1F55D8u); // LoadChunkIfValid(store, chunk)
        setReg(ctx, 17, 0x6A0000u);
        if (valid == 0)
            return true;
        {
            setReg(ctx, 16, 0x6A0000u);
            g.st32(sp + 0x50u, 0u);
            setReg(ctx, 18, sp + 0x50u);
            setReg(ctx, 19, 0x6A0000u);
            setReg(ctx, 20, 0x6A0000u);
            bool read = false;
            {
                const bool store = callAt(0x1F48D0u) != 0; // FindOrCreate_6B4144()
                setReg(ctx, 16, 0x6A0DC0u);
                setReg(ctx, 17, 0x6A0DC8u);
                if (store)
                {
                    setReg64(ctx, 4, reg64(ctx, 2));
                    setReg(ctx, 5, 0x6A0DC0u);
                    setReg(ctx, 6, 0u);
                    const uint64_t entry = callAt(0x1F4F58u); // FindOrAddByName(store, name, 0)
                    setReg64(ctx, 4, entry);
                    if (entry != 0)
                    {
                        setReg(ctx, 5, 0x6A0DC8u);
                        setReg(ctx, 6, sp + 0x50u);
                        read = callAt(0x1F4D20u) != 0; // Call1F5340Kind1(entry, 0x6A0DC8, &flag)
                    }
                }
            }
            setReg(ctx, 2, read ? 1u : 0u);
            const uint32_t flag = g.ld32(sp + 0x50u);
            setReg(ctx, 2, flag);
            if (read && flag != 0)
            {
                setReg(ctx, 2, 0x700000u);
                releaseHolder(0u);
                setReg(ctx, 16, 0x6A0DC0u);
                if (callAt(0x1F48D0u) != 0) // FindOrCreate_6B4144()
                {
                    setReg(ctx, 17, 0x6A0DC8u);
                    setReg64(ctx, 4, reg64(ctx, 2));
                    setReg(ctx, 5, 0x6A0DC0u);
                    setReg(ctx, 6, 1u);
                    const uint64_t entry = callAt(0x1F4F58u); // FindOrAddByName(store, name, 1)
                    setReg64(ctx, 4, entry);
                    if (entry != 0)
                    {
                        setReg(ctx, 5, 0x6A0DC8u);
                        setReg(ctx, 6, 0u);
                        callAt(0x1F4BB8u); // Call1F5080Mode1Ref(entry, 0x6A0DC8, 0)
                    }
                }
                else
                    setReg(ctx, 17, 0x6A0DC8u);
                ctx->f[12] = 0.0f;
                setReg(ctx, 4, 5u);
                callAt(0x17E440u); // SetFloat6BF9A0(5, 0)
                callAt(0x1CF748u); // LinkNamedPairs()
                setReg(ctx, 2, 0x700000u);
                g.st32(0x6F882Cu, 0u);
                return true;
            }
        }
        // the two names (tables 1 and 2, kind 7)
        g.st32(sp + 0x54u, 0u);
        setReg(ctx, 18, sp + 0x54u);
        g.st32(sp + 0x58u, 0u);
        for (uint32_t which = 1; which <= 2; ++which)
        {
            const uint32_t into = sp + 0x50u + 4u * which;
            setReg(ctx, 18, into);
            setReg(ctx, 4, which);
            const uint64_t table = callAt(0x139120u); // GetTable68EA90(which)
            setReg64(ctx, 17, table);
            setReg(ctx, 16, 0x6A0DD0u);
            if (which == 1)
                setReg(ctx, 19, 0x6A0000u);
            const uint64_t entry = findEntry(0x6A0DD0u, 0u, which == 2);
            if (entry != 0)
            {
                setReg64(ctx, 5, table);
                setReg(ctx, 6, into);
                callAt(0x1F4DD0u); // Call1F5340Kind7(entry, table, into)
            }
        }
        const uint32_t first = g.ld32(sp + 0x54u);
        setReg(ctx, 2, first);
        setReg(ctx, 2, g.ld32(sp + 0x58u));
        if (first == 0)
            return true;
        if (g.ld32(sp + 0x58u) == 0)
        {
            setReg(ctx, 2, 0x700000u);
            return true;
        }
        setReg(ctx, 2, 0x700000u);
        releaseHolder(sp + 0x5Cu);
        // the two points (tables 0xB and 0xC, kind 8)
        const uint32_t extra = sp + 0x5Cu;
        bool both = true, firstRead = false;
        for (uint32_t which = 0xB; which <= 0xC; ++which)
        {
            setReg(ctx, 2, extra);
            g.st32(extra, 0u);
            setReg(ctx, 4, which);
            const uint64_t table = callAt(0x139120u); // GetTable68EA90(which)
            if (which == 0xB)
            {
                setReg(ctx, 20, extra);
                setReg(ctx, 19, 0x6A0000u);
            }
            setReg64(ctx, 17, table);
            setReg(ctx, 16, 0x6A0D88u);
            const uint64_t entry = findEntry(0x6A0D88u, 0u, which == 0xC);
            bool read = false;
            if (entry != 0)
            {
                setReg64(ctx, 5, table);
                setReg(ctx, 6, which == 0xB ? sp + 0x40u : sp + 0x30u);
                setReg(ctx, 7, extra);
                read = callAt(0x1F4E20u) != 0; // Call1F5340Kind8(entry, table, point, &extra)
            }
            if (which == 0xB)
            {
                firstRead = read;
                setReg(ctx, 18, read ? 1u : 0u);
            }
            else
            {
                setReg(ctx, 2, read ? 1u : 0u);
                both = read && firstRead;
            }
        }
        setReg(ctx, 4, g.ld32(sp + 0x54u));
        if (both)
        {
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[0] = 1.0f;
            g.st32(sp + 0x20u, 0u);
            g.stf(sp + 0x24u, 1.0f);
            g.st32(sp + 0x28u, 0u);
            float f5 = g.ldf(sp + 0x38u);
            const float f1 = g.ldf(sp + 0x20u);
            float f3 = g.ldf(sp + 0x30u);
            float f0 = g.ldf(sp + 0x34u);
            const float f4 = mul_s(f5, f1);
            float f2 = mul_s(f3, f1);
            f0 = mul_s(f0, f1);
            f2 = sub_s(f2, f4);
            f3 = sub_s(f0, f3);
            f5 = sub_s(f5, f0);
            ctx->f[0] = f0, ctx->f[1] = f1, ctx->f[2] = f2, ctx->f[3] = f3, ctx->f[4] = f4, ctx->f[5] = f5;
            g.stf(sp + 0x14u, f2);
            g.stf(sp + 0x18u, f3);
            g.stf(sp + 0x10u, f5);
            setReg(ctx, 16, sp + 0x10u);
            setReg(ctx, 4, sp + 0x10u);
            callAt(0x24B650u); // ClearFlags20003(vector)
            setReg(ctx, 4, sp + 0x10u);
            callAt(0x14AF08u); // SetCamera6BEEF0(vector)
            setReg(ctx, 4, g.ld32(sp + 0x54u));
        }
        setReg(ctx, 5, g.ld32(sp + 0x58u));
        callAt(0x1CF978u); // Call179FF8_6A0888(first, second)
        return true;
    };
    if (body())
    {
        const uint32_t callback = g.ld32(0x339B78u);
        setReg(ctx, 2, callback);
        setReg(ctx, 6, g.ld32(sp + 0x60u));
        if (callback != 0)
        {
            setReg64(ctx, 4, menu);
            setReg64(ctx, 5, event);
            callAt(callback); // callback(menu, event, extra)
        }
        const uint32_t chunk = g.ld32(0x339B70u);
        setReg(ctx, 4, chunk);
        if (chunk != 0)
            callAt(0x2022E0u); // OperatorDelete(chunk)
        g.st32(0x339B70u, 0u);
        g.st32(0x339B74u, 0u);
    }
    setReg(ctx, 2, 0u);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x70u)), 8);
    retVoid(ctx);
}
} // namespace fn_001d2208

// ===== 0x1D2600 OpenMessage_1D2600 (was 001d2600_OpenMessage_1D2600.cpp) =====
// 0x1D2600 OpenMessage_1D2600(name, arg, extra): plays the open sound *0x6B4428 (0x1FF460(&{sound, 0}) unless null
// *0x701A70 or empty), takes a handle 0x1F48D0() and a 128 KB buffer 0x202490(0x20000, 2) (stops when either is 0),
// bumps counter 5 by extra for a moment (0x17E428 / 0x17E440 / 0x17E530), makes the message box *0x339B5C once
// (0x1D5C00(0x2023C0(0xA0, 2))), clears *0x339B60, gets a new entry from it (method at vtable *(+8) +0xA0), copies
// name into it (0x3129C8), +0x24 = the bumped count, +0x20 = counter 7, loads the file 0x1F5520(handle, buffer,
// 0x20000), keeps arg in *0x339B78, restores counter 5, plays sound *0x6F86C8, frees the old buffer *0x339B70 and
// keeps the new one (*0x339B6C = *0x339B70 = buffer, *0x339B74 = 0x20000, callback *0x339B68 = 0x1D3270), sets the
// box's +4 = 8 and calls its method at +0x40 (box, buffer, 0x20000).
#include "ps2x_decomp.h"
namespace fn_001d2600 {
PS2X_DECOMP(0x1D2600, OpenMessage_1D2600, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), argument = arg(ctx, 1), extra = arg(ctx, 2);
    Frame f(ctx, 0xB0);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t offs[8] = {0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0xA0u), ctx->f[20]);
    }
    const uint32_t sound = f.at(0);
    auto play = [&](uint32_t which)
    {
        if (which == g.ld32(0x701A70u) || g.ld32(which) == 0)
            return;
        g.st32(sound, which);
        g.st32(sound + 4u, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {sound});
    };
    {
        const uint32_t open = g.ld32(0x6B4428u);
        setReg(ctx, 7, open);
        if (open != g.ld32(0x701A70u))
            setReg(ctx, 4, sound); // the game's delay-slot a0 = sp, kept when the sound is empty
        play(open);
    }
    const uint32_t handle = call(rdram, ctx, runtime, 0x1F48D0u, {});
    if (handle == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t buffer = call(rdram, ctx, runtime, 0x202490u, {0x20000u, 2u});
    if (buffer == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x17E428u, {5});
    const int32_t before = cvtWS(ctx->f[0]);
    const uint32_t bumped = static_cast<uint32_t>(before) + extra;
    const float restore = static_cast<float>(before);
    ctx->f[12] = static_cast<float>(static_cast<int32_t>(bumped));
    call(rdram, ctx, runtime, 0x17E440u, {5});
    call(rdram, ctx, runtime, 0x17E530u, {});
    ctx->f[12] = restore;
    call(rdram, ctx, runtime, 0x17E440u, {5});
    const uint32_t boxAt = 0x339B5Cu;
    if (g.ld32(boxAt) == 0)
    {
        const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0xA0u, 2u});
        g.st32(boxAt, call(rdram, ctx, runtime, 0x1D5C00u, {mem}));
    }
    uint32_t box = g.ld32(boxAt);
    g.st32(0x339B60u, 0);
    uint32_t vtable = g.ld32(box + 8u);
    const uint32_t entry = call(rdram, ctx, runtime, g.ld32(vtable + 0xA4u),
                                {box + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0xA0u)))), box});
    call(rdram, ctx, runtime, 0x3129C8u, {entry, name});
    call(rdram, ctx, runtime, 0x17E428u, {7});
    g.st16(entry + 0x24u, static_cast<uint16_t>(bumped));
    g.stf(entry + 0x20u, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1F5520u, {handle, buffer, 0x20000u});
    g.st32(0x339B78u, argument);
    ctx->f[12] = restore;
    call(rdram, ctx, runtime, 0x17E440u, {5});
    call(rdram, ctx, runtime, 0x17E530u, {});
    {
        const uint32_t which = g.ld32(0x6F86C8u);
        play(which);
    }
    if (const uint32_t oldBuffer = g.ld32(0x339B70u); oldBuffer != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {oldBuffer});
    g.st32(0x339B68u, 0x1D3270u);
    g.st32(0x339B6Cu, buffer);
    g.st32(0x339B74u, 0x20000u);
    g.st32(0x339B70u, buffer);
    g.st32(g.ld32(boxAt) + 4u, 8);
    box = g.ld32(boxAt);
    vtable = g.ld32(box + 8u);
    setReg(ctx, 8, 8);
    setReg(ctx, 9, g.ld32(boxAt));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x44u),
         {box + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x40u)))), buffer, 0x20000u, box});
    retVoid(ctx);
}
} // namespace fn_001d2600

// ===== 0x1D2840 ApplySettingsAndOpen_1D2840 (was 001d2840_ApplySettingsAndOpen_1D2840.cpp) =====
// 0x1D2840 ApplySettingsAndOpen(name, arg): writes the settings back to the option store, then opens a message.
// First it releases the pending handle at [0x6F86C8] (NotifyAndRelease 0x1FF460 on {handle, 0}) unless it is the
// empty one [0x701A70] or holds nothing. It converts the name's hashed string (HashNameNoCase_1F36B8 0x1F3648,
// Utf16ToUtf8_206C30 into a 0x100-byte stack buffer; the text is not used again), reads the 14 values of
// LookupValue_17E5F0 and the 22 of LookupValue_17E820, and the slot count from float 9 (GetFloat6BF9A0 0x17E428,
// truncated, 10 and up become 9). Each value is stored under its table (GetTable3388B8 / GetTable3388F0) in the store
// key [0x339B54] / [0x339B58] (FindOrCreate_6B4144 0x1F48D0, FindOrAddByName 0x1F4F58 with create 1,
// Call1F5080Mode1Ref 0x1F4BB8), plus 0x6A0DC8 = 1 under 0x6A0DC0. Then the float table is cleared, float 9 set back
// to the count and applied and published (0x17E458, 0x17E440, 0x17E530, 0x17F0F0), and for each slot 1..count the
// name the hook [0x73108C] formats from 0x6A0DE0 is stored as 1 under [0x339B50]. Ends with OpenMessage_1D2600(name,
// arg, 0) and returns what it returns.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001d2840 {
PS2X_DECOMP(0x1D2840, ApplySettingsAndOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), param = arg(ctx, 1);
    const Frame frame(ctx, 0x280);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{23, 0x1F0}, {30, 0x1E0}, {16, 0x260}, {17, 0x250}, {18, 0x240},
                              {19, 0x230}, {20, 0x220}, {21, 0x210}, {22, 0x200}, {31, 0x1D0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x270u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0x270u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kFindOrCreate = 0x1F48D0u, kFindOrAdd = 0x1F4F58u, kSetRef = 0x1F4BB8u;
    // store value under the key (the key word is read before FindOrCreate, as the game does)
    const auto store = [&](uint32_t key, uint32_t table, uint32_t value) {
        const uint32_t root = callAt(kFindOrCreate);
        if (root == 0)
            return;
        args({root, key, 1u});
        const uint32_t entry = callAt(kFindOrAdd);
        if (entry == 0)
            return;
        args({entry, table, value});
        callAt(kSetRef);
    };

    const uint32_t pending = g.ld32(0x6F86C8u);
    setReg(ctx, 6, pending);
    if (pending != g.ld32(0x701A70u) && g.ld32(pending) != 0)
    {
        g.st32(sp, pending);
        g.st32(sp + 4u, 0u);
        args({sp});
        callAt(0x1FF460u); // NotifyAndRelease
    }
    args({name, 0u});
    const uint32_t hashed = callAt(0x1F3648u); // HashNameNoCase_1F36B8
    args({hashed, sp + 0x10u, 0x100u});
    callAt(0x206C30u); // Utf16ToUtf8_206C30
    for (uint32_t i = 0; i < 14u; ++i)
    {
        args({i});
        g.st32(sp + 0x110u + 4u * i, callAt(0x17E5F0u)); // LookupValue_17E5F0
    }
    for (uint32_t i = 0; i < 22u; ++i)
    {
        args({i});
        g.st32(sp + 0x150u + 4u * i, callAt(0x17E820u)); // LookupValue_17E820
    }
    args({9u});
    callAt(0x17E428u); // GetFloat6BF9A0
    int32_t slots = cvtws(ctx->f[0]);
    if (!(slots < 10))
        slots = 9;
    callAt(0x1F4920u); // Find1F4E98ThenMethodC
    for (uint32_t i = 0; i < 14u; ++i)
    {
        args({i});
        const uint32_t table = callAt(0x17E5D8u); // GetTable3388B8
        store(g.ld32(0x339B54u), table, g.ld32(sp + 0x110u + 4u * i));
    }
    const float count = cvtsw(slots);
    for (uint32_t i = 0; i < 22u; ++i)
    {
        args({i});
        const uint32_t table = callAt(0x17E808u); // GetTable3388F0
        store(g.ld32(0x339B58u), table, g.ld32(sp + 0x150u + 4u * i));
    }
    store(0x6A0DC0u, 0x6A0DC8u, 1u);
    callAt(0x17E458u); // ClearTable6BF9A0
    args({9u});
    ctx->f[12] = count;
    callAt(0x17E440u); // SetFloat6BF9A0
    callAt(0x17E530u); // ApplyFloatTable_17E530
    callAt(0x17F0F0u); // PublishSettings_17F0F0
    const uint32_t text = sp + 0x1B0u;
    for (int32_t i = 1; i <= slots; ++i)
    {
        args({text, 0x6A0DE0u, static_cast<uint32_t>(i)});
        callAt(g.ld32(0x73108Cu)); // the format hook
        store(g.ld32(0x339B50u), text, 1u);
    }
    args({name, param, 0u});
    return finish(callAt(0x1D2600u)); // OpenMessage_1D2600
}
} // namespace fn_001d2840

// ===== 0x1D2B10 BuildCrcTable_1D2B10 (was 001d2b10_BuildCrcTable_1D2B10.cpp) =====
// 0x1D2B10 BuildCrcTable_1D2B10(table): the 256-word CRC-32 table (polynomial 0x04C11DB7, bit-reflected in and out):
// entry i = reflect32(8 shift steps of reflect8(i) << 24).
#include "ps2x_decomp.h"
namespace fn_001d2b10 {
PS2X_DECOMP(0x1D2B10, BuildCrcTable_1D2B10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    constexpr uint32_t kPoly = 0x04C11DB7u;
    auto reflect = [](uint32_t v, int bits)
    {
        uint32_t r = 0;
        for (int b = 1; b <= bits; ++b, v >>= 1)
            if (v & 1u)
                r |= 1u << (bits - b);
        return r;
    };
    for (uint32_t i = 0; i < 0x100u; ++i)
    {
        uint32_t v = reflect(i, 8) << 24;
        for (int k = 0; k < 8; ++k)
            v = (v & 0x80000000u) ? (v << 1) ^ kPoly : v << 1;
        g.st32(table + (i << 2), reflect(v, 32));
    }
    ret(ctx, 0);
}
} // namespace fn_001d2b10

// ===== 0x1D2C00 Toggle6F86C8Pair (was 001d2c00_Toggle6F86C8Pair.cpp) =====
// 0x1D2C00 Toggle6F86C8Pair(on, id): as 0x1D0380 with 0x6F86C8 and 0x6F86D0.
#include "ps2x_decomp.h"
namespace fn_001d2c00 {
PS2X_DECOMP(0x1D2C00, Toggle6F86C8Pair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F86C8u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F86D0u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F86D0u, 2u});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F86C8u, 2u});
    }
    retVoid(ctx);
}
} // namespace fn_001d2c00

// ===== 0x1D2C60 Global339B5C_1D2C60 (was 001d2c60_Global339B5C_1D2C60.cpp) =====
// 0x1D2C60 Global339B5C_1D2C60(): the word at 0x339B5C.
#include "ps2x_decomp.h"
namespace fn_001d2c60 {
PS2X_DECOMP(0x1D2C60, Global339B5C_1D2C60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339B5Cu));
}
} // namespace fn_001d2c60

// ===== 0x1D2C70 InitVtable6A0DF0 (was 001d2c70_InitVtable6A0DF0.cpp) =====
// 0x1D2C70 InitVtable6A0DF0(obj): obj+0 = 0, +8 = 0x6A0DF0 (a table of methods), +4 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001d2c70 {
PS2X_DECOMP(0x1D2C70, InitVtable6A0DF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 8, 0x6A0DF0u);
    g.st32(obj + 4, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001d2c70

// ===== 0x1D2C90 DeletingDtor_6A0DF0 (was 001d2c90_DeletingDtor_6A0DF0.cpp) =====
// 0x1D2C90 DeletingDtor_6A0DF0(obj, flags): obj's vtable (+8) = 0x6A0DF0, then frees obj (0x2022E0) when bit 0 of
// flags is set.
#include "ps2x_decomp.h"
namespace fn_001d2c90 {
PS2X_DECOMP(0x1D2C90, DeletingDtor_6A0DF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 8u, 0x6A0DF0u);
    setReg(ctx, 2, 0x6A0DF0u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001d2c90

// ===== 0x1D2CC0 EnsureObject339B5C (was 001d2cc0_EnsureObject339B5C.cpp) =====
// 0x1D2CC0 EnsureObject339B5C(): if there is no object at 0x339B5C, it becomes 0x1D5C00(0x2023C0(0xA0, 2)) (allocates
// 0xA0 bytes and builds one); then the word at 0x339B60 = 0. v0 is left as 0x340000 (as the game's code leaves it).
#include "ps2x_decomp.h"
namespace fn_001d2cc0 {
PS2X_DECOMP(0x1D2CC0, EnsureObject339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x339B5Cu) == 0)
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0xA0u, 2u});
        setReg64(ctx, 4, reg64(ctx, 2));
        const uint32_t obj = call(rdram, ctx, runtime, 0x1D5C00u);
        g.st32(0x339B5Cu, obj);
    }
    g.st32(0x339B60u, 0);
    ret(ctx, 0x340000u);
}
} // namespace fn_001d2cc0

// ===== 0x1D2D10 SetFlag_339B60 (was 001d2d10_SetFlag_339B60.cpp) =====
// 0x1D2D10 SetFlag_339B60(): the word at 0x339B60 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_001d2d10 {
PS2X_DECOMP(0x1D2D10, SetFlag_339B60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339B60u, 1);
    ret(ctx, 1);
}
} // namespace fn_001d2d10

// ===== 0x1D2D28 CallCurrent_339B5C (was 001d2d28_CallCurrent_339B5C.cpp) =====
// 0x1D2D28 CallCurrent_339B5C(): for the object o at (word at 0x339B5C), when set, returns its method at (o+8)+0x84
// (this-offset the s16 at +0x80) called with (o + offset, o); otherwise 0.
#include "ps2x_decomp.h"
namespace fn_001d2d28 {
PS2X_DECOMP(0x1D2D28, CallCurrent_339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = g.ld32(0x339B5Cu);
    if (o == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t cls = g.ld32(o + 8u);
    setReg(ctx, 5, o);
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x80u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0x84u));
    retVoid(ctx);
}
} // namespace fn_001d2d28

// ===== 0x1D2D68 Replace339B64With206D58 (was 001d2d68_Replace339B64With206D58.cpp) =====
// 0x1D2D68 Replace339B64With206D58(x): if there is an object at 0x339B64, 0x202350(it) (frees it); then the word at
// 0x339B64 = 0x206D58(x, 0), returned.
#include "ps2x_decomp.h"
namespace fn_001d2d68 {
PS2X_DECOMP(0x1D2D68, Replace339B64With206D58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    const uint32_t old = g.ld32(0x339B64u);
    if (old != 0)
        call(rdram, ctx, runtime, 0x202350u, {old});
    setReg64(ctx, 4, x);
    setReg(ctx, 5, 0);
    const uint32_t obj = call(rdram, ctx, runtime, 0x206D58u);
    g.st32(0x339B64u, obj);
    retVoid(ctx);
}
} // namespace fn_001d2d68

// ===== 0x1D2DB8 GetWord_339B64 (was 001d2db8_GetWord_339B64.cpp) =====
// 0x1D2DB8 GetWord_339B64(): the word at 0x339B64.
#include "ps2x_decomp.h"
namespace fn_001d2db8 {
PS2X_DECOMP(0x1D2DB8, GetWord_339B64, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339B64u));
}
} // namespace fn_001d2db8

// ===== 0x1D2DD0 GetPair_339B68 (was 001d2dd0_GetPair_339B68.cpp) =====
// 0x1D2DD0 GetPair_339B68(pa, pb): *pa = word at 0x339B68, *pb = word at 0x339B6C; returns the first.
#include "ps2x_decomp.h"
namespace fn_001d2dd0 {
PS2X_DECOMP(0x1D2DD0, GetPair_339B68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = g.ld32(0x339B68u);
    g.st32(arg(ctx, 0), a);
    g.st32(arg(ctx, 1), g.ld32(0x339B6Cu));
    ret(ctx, a);
}
} // namespace fn_001d2dd0

// ===== 0x1D2E08 CallHook339B68 (was 001d2e08_CallHook339B68.cpp) =====
// 0x1D2E08 CallHook339B68(a, b): when the function pointer at 0x339B68 is set, returns its result for (a, b, word at
// 0x339B6C); otherwise 0.
#include "ps2x_decomp.h"
namespace fn_001d2e08 {
PS2X_DECOMP(0x1D2E08, CallHook339B68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x339B68u);
    if (fn == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 6, g.ld32(0x339B6Cu));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d2e08

// ===== 0x1D2E38 Replace339B70 (was 001d2e38_Replace339B70.cpp) =====
// 0x1D2E38 Replace339B70(p, n): if the word at 0x339B70 is set, 0x2022E0(it) (frees it); then 0x339B70 = p and
// 0x339B74 = n. v0 is left as 0x340000 (as the game's code leaves it).
#include "ps2x_decomp.h"
namespace fn_001d2e38 {
PS2X_DECOMP(0x1D2E38, Replace339B70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t old = g.ld32(0x339B70u);
    setReg(ctx, 4, old);
    if (old != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    g.st32(0x339B70u, p);
    g.st32(0x339B74u, n);
    ret(ctx, 0x340000u);
}
} // namespace fn_001d2e38

// ===== 0x1D2E90 GetGlobalPair339B70 (was 001d2e90_GetGlobalPair339B70.cpp) =====
// 0x1D2E90 GetGlobalPair339B70(obj, p): *a = the word at 0x339B70, *b = the one at 0x339B74; returns the first.
#include "ps2x_decomp.h"
namespace fn_001d2e90 {
PS2X_DECOMP(0x1D2E90, GetGlobalPair339B70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(0x339B70u);
    g.st32(obj, t1);
    const uint32_t t2 = g.ld32(0x339B74u);
    g.st32(p, t2);
    ret(ctx, t1);
}
} // namespace fn_001d2e90

// ===== 0x1D2EB0 Release339B5C (was 001d2eb0_Release339B5C.cpp) =====
// 0x1D2EB0 Release339B5C(): with p = the object at 0x339B5C: if p is set, its virtual function in slot 0x70 of its
// table (word at p+8): {s16 this-adjust, function at +0x74}, as fn(p + adjust, p). Then if the word at 0x339B60 is set:
// if p (read again) is set, slot 0x08 (function at +0x0C) as fn(p + adjust, 3, p) (deletes it) and 0x339B5C = 0; then
// 0x339B60 = 0.
#include "ps2x_decomp.h"
namespace fn_001d2eb0 {
PS2X_DECOMP(0x1D2EB0, Release339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x339B5Cu);
    setReg(ctx, 5, p);
    if (p != 0)
    {
        const uint32_t table = g.ld32(p + 8u);
        setReg(ctx, 2, table);
        const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x70u));
        const uint32_t fn = g.ld32(table + 0x74u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, p + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
        call(rdram, ctx, runtime, fn);
    }
    const uint32_t owned = g.ld32(0x339B60u);
    setReg(ctx, 2, owned);
    const uint32_t q = g.ld32(0x339B5Cu);
    setReg(ctx, 6, q);
    if (owned != 0)
    {
        setReg(ctx, 5, 3);
        if (q != 0)
        {
            const uint32_t table = g.ld32(q + 8u);
            setReg(ctx, 2, table);
            const int16_t adjust = static_cast<int16_t>(g.ld16(table + 8u));
            const uint32_t fn = g.ld32(table + 0xCu);
            setReg(ctx, 3, fn);
            setReg(ctx, 4, q + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
            call(rdram, ctx, runtime, fn);
            g.st32(0x339B5Cu, 0);
        }
        g.st32(0x339B60u, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001d2eb0

// ===== 0x1D2F30 StartState3_339B5C (was 001d2f30_StartState3_339B5C.cpp) =====
// 0x1D2F30 StartState3_339B5C(a, b, c): for the object o at (word at 0x339B5C): the words at 0x339B6C = c and
// 0x339B68 = b, o+4 = 3, then o's method at (o+8)+0x24 (this-offset the s16 at +0x20) with (o + offset, a, o)
// (o read again first).
#include "ps2x_decomp.h"
namespace fn_001d2f30 {
PS2X_DECOMP(0x1D2F30, StartState3_339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCurrent = 0x339B5Cu;
    const uint32_t o = g.ld32(kCurrent);
    setReg(ctx, 8, o);
    setReg(ctx, 9, 0x340000u);
    setReg(ctx, 7, 0x340000u);
    g.st32(0x339B6Cu, arg(ctx, 2));
    g.st32(0x339B68u, arg(ctx, 1));
    g.st32(o + 4u, 3);
    setReg64(ctx, 5, reg64(ctx, 4));
    const uint32_t cur = g.ld32(kCurrent);
    const uint32_t cls = g.ld32(cur + 8u);
    setReg(ctx, 6, cur);
    setReg(ctx, 2, cls);
    setReg(ctx, 4, cur + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x20u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0x24u));
    retVoid(ctx);
}
} // namespace fn_001d2f30

// ===== 0x1D2F80 Start339B5CSlot28 (was 001d2f80_Start339B5CSlot28.cpp) =====
// 0x1D2F80 Start339B5CSlot28(a, b, c, d, e): 0x339B68 = d, 0x339B6C = e, (object at 0x339B5C)+4 = 4; then calls the
// object's virtual function in the slot at +0x28 of its table (word at obj+8): {s16 this-adjust, function at +0x2C},
// as fn(obj + adjust, a, b, c) (t0 = obj, t1 = t3 = 0x340000, t2 = obj as first read, as the game leaves them).
#include "ps2x_decomp.h"
namespace fn_001d2f80 {
PS2X_DECOMP(0x1D2F80, Start339B5CSlot28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6);
    const uint32_t first = g.ld32(0x339B5Cu);
    g.st32(0x339B68u, arg(ctx, 3));
    g.st32(0x339B6Cu, arg(ctx, 4));
    g.st32(first + 4u, 4);
    setReg64(ctx, 7, c);
    setReg64(ctx, 6, b);
    setReg64(ctx, 5, a);
    const uint32_t obj = g.ld32(0x339B5Cu);
    const uint32_t table = g.ld32(obj + 8u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x28u));
    const uint32_t fn = g.ld32(table + 0x2Cu);
    setReg(ctx, 3, fn);
    setReg(ctx, 8, obj);
    setReg(ctx, 9, 0x340000u);
    setReg(ctx, 10, first);
    setReg(ctx, 11, 0x340000u);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d2f80

// ===== 0x1D2FF8 StartState10_339B5C (was 001d2ff8_StartState10_339B5C.cpp) =====
// 0x1D2FF8 StartState10_339B5C(a, b): for the object o at (word at 0x339B5C): the words at 0x339B6C = b and 0x339B68
// = a, o+4 = 10, then o's method at (o+8)+0x54 (this-offset the s16 at +0x50) with (o + offset, 1, o) (o read again).
#include "ps2x_decomp.h"
namespace fn_001d2ff8 {
PS2X_DECOMP(0x1D2FF8, StartState10_339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCurrent = 0x339B5Cu;
    const uint32_t o = g.ld32(kCurrent);
    setReg(ctx, 7, o);
    setReg(ctx, 8, 0x340000u);
    g.st32(0x339B6Cu, arg(ctx, 1));
    g.st32(0x339B68u, arg(ctx, 0));
    setReg(ctx, 5, 1);
    g.st32(o + 4u, 10);
    const uint32_t cur = g.ld32(kCurrent);
    const uint32_t cls = g.ld32(cur + 8u);
    setReg(ctx, 6, cur);
    setReg(ctx, 2, cls);
    setReg(ctx, 4, cur + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x50u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0x54u));
    retVoid(ctx);
}
} // namespace fn_001d2ff8

// ===== 0x1D3048 StartState11_339B5C (was 001d3048_StartState11_339B5C.cpp) =====
// 0x1D3048 StartState11_339B5C(a, b): as 0x1D2FF8 with o+4 = 11 and 0 in place of 1.
#include "ps2x_decomp.h"
namespace fn_001d3048 {
PS2X_DECOMP(0x1D3048, StartState11_339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCurrent = 0x339B5Cu;
    const uint32_t o = g.ld32(kCurrent);
    setReg(ctx, 7, o);
    setReg(ctx, 8, 0x340000u);
    g.st32(0x339B6Cu, arg(ctx, 1));
    g.st32(0x339B68u, arg(ctx, 0));
    setReg(ctx, 5, 0);
    g.st32(o + 4u, 11);
    const uint32_t cur = g.ld32(kCurrent);
    const uint32_t cls = g.ld32(cur + 8u);
    setReg(ctx, 6, cur);
    setReg(ctx, 2, cls);
    setReg(ctx, 4, cur + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x50u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0x54u));
    retVoid(ctx);
}
} // namespace fn_001d3048

// ===== 0x1D3098 StartState13_339B5C (was 001d3098_StartState13_339B5C.cpp) =====
// 0x1D3098 StartState13_339B5C(a, b): for the object o at (word at 0x339B5C): the words at 0x339B6C = b and 0x339B68
// = a, o+4 = 13, then o's method at (o+8)+0x64 (this-offset the s16 at +0x60) with (o + offset, o) (o read again).
#include "ps2x_decomp.h"
namespace fn_001d3098 {
PS2X_DECOMP(0x1D3098, StartState13_339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCurrent = 0x339B5Cu;
    const uint32_t o = g.ld32(kCurrent);
    setReg(ctx, 7, o);
    setReg(ctx, 8, 0x340000u);
    setReg(ctx, 6, 0x340000u);
    g.st32(0x339B6Cu, arg(ctx, 1));
    g.st32(0x339B68u, arg(ctx, 0));
    g.st32(o + 4u, 13);
    const uint32_t cur = g.ld32(kCurrent);
    const uint32_t cls = g.ld32(cur + 8u);
    setReg(ctx, 5, cur);
    setReg(ctx, 2, cls);
    setReg(ctx, 4, cur + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x60u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0x64u));
    retVoid(ctx);
}
} // namespace fn_001d3098

// ===== 0x1D30F0 Start339B5CMode7 (was 001d30f0_Start339B5CMode7.cpp) =====
// 0x1D30F0 Start339B5CMode7(handler): 0x1F4920(); 0x339B78 = handler; makes the shared object at 0x339B5C when there is
// none (0x1D5C00(0x2023C0(0xA0, 2))); 0x339B60 = 0; frees the buffer at 0x339B70 (0x2022E0) when set; 0x339B68 =
// 0x1D2208, 0x339B74 = 0x20000, 0x339B70 = 0x339B6C = 0; the object's mode (+4) = 7; then its virtual function in slot
// 0x38 of its table (word at obj+8): {s16 this-adjust, function at +0x3C}, as fn(obj + adjust, obj).
#include "ps2x_decomp.h"
namespace fn_001d30f0 {
PS2X_DECOMP(0x1D30F0, Start339B5CMode7, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t handler = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1F4920u);
    const uint32_t had = g.ld32(0x339B5Cu);
    setReg(ctx, 3, had);
    g.st32(0x339B78u, handler);
    if (had == 0)
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0xA0u, 2u});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1D5C00u);
        g.st32(0x339B5Cu, reg(ctx, 2));
    }
    const uint32_t buf = g.ld32(0x339B70u);
    setReg(ctx, 4, buf);
    g.st32(0x339B60u, 0);
    if (buf != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    const uint32_t old = g.ld32(0x339B5Cu);
    g.st32(0x339B68u, 0x1D2208u);
    g.st32(0x339B74u, 0x20000u);
    g.st32(0x339B70u, 0);
    g.st32(0x339B6Cu, 0);
    g.st32(old + 4u, 0x7u);
    const uint32_t obj = g.ld32(0x339B5Cu);
    setReg(ctx, 8, old);
    setReg(ctx, 5, obj);
    setReg(ctx, 6, 0x340000u);
    setReg(ctx, 7, 0x340000u);
    const uint32_t table = g.ld32(obj + 8u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x38u));
    const uint32_t fn = g.ld32(table + 0x38u + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d30f0

// ===== 0x1D31B0 Start339B5CMode12 (was 001d31b0_Start339B5CMode12.cpp) =====
// 0x1D31B0 Start339B5CMode12(handler): 0x1F4920(); 0x339B78 = handler; makes the shared object at 0x339B5C when there
// is none (0x1D5C00(0x2023C0(0xA0, 2))); 0x339B60 = 0; frees the buffer at 0x339B70 (0x2022E0) when set; 0x339B68 =
// 0x1D2208, 0x339B74 = 0x20000, 0x339B70 = 0x339B6C = 0; the object's mode (+4) = 12; then its virtual function in slot
// 0x58 of its table (word at obj+8): {s16 this-adjust, function at +0x5C}, as fn(obj + adjust, obj).
#include "ps2x_decomp.h"
namespace fn_001d31b0 {
PS2X_DECOMP(0x1D31B0, Start339B5CMode12, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t handler = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1F4920u);
    const uint32_t had = g.ld32(0x339B5Cu);
    setReg(ctx, 3, had);
    g.st32(0x339B78u, handler);
    if (had == 0)
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0xA0u, 2u});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1D5C00u);
        g.st32(0x339B5Cu, reg(ctx, 2));
    }
    const uint32_t buf = g.ld32(0x339B70u);
    setReg(ctx, 4, buf);
    g.st32(0x339B60u, 0);
    if (buf != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    const uint32_t old = g.ld32(0x339B5Cu);
    g.st32(0x339B68u, 0x1D2208u);
    g.st32(0x339B74u, 0x20000u);
    g.st32(0x339B70u, 0);
    g.st32(0x339B6Cu, 0);
    g.st32(old + 4u, 0xCu);
    const uint32_t obj = g.ld32(0x339B5Cu);
    setReg(ctx, 8, old);
    setReg(ctx, 5, obj);
    setReg(ctx, 6, 0x340000u);
    setReg(ctx, 7, 0x340000u);
    const uint32_t table = g.ld32(obj + 8u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x58u));
    const uint32_t fn = g.ld32(table + 0x58u + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d31b0

// ===== 0x1D3270 OnEvent13Or14 (was 001d3270_OnEvent13Or14.cpp) =====
// 0x1D3270 OnEvent13Or14(obj, event): only for event kinds 13 and 14 (word at event+0; others return 0): calls the
// handler in the word at 0x339B78 (when set) with (obj, event) and returns what it gave (0 without one); for kind 13
// it also adds 1 to setting 5: 0x17E440(5, (float)((int)0x17E428(5) + 1)).
#include "upper_fpu.h"
namespace fn_001d3270 {
PS2X_DECOMP(0x1D3270, OnEvent13Or14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t event = arg(ctx, 1);
    if (g.ld32(event) - 0xDu >= 2u)
    {
        ret(ctx, 0);
        return;
    }
    uint64_t result = 0;
    const uint32_t fn = g.ld32(0x339B78u);
    setReg(ctx, 2, fn);
    if (fn != 0)
    {
        call(rdram, ctx, runtime, fn);
        result = reg64(ctx, 2);
    }
    const uint32_t kind = g.ld32(event);
    setReg(ctx, 3, kind);
    if (kind == 0xDu)
    {
        call(rdram, ctx, runtime, 0x17E428u, {5u});
        const int32_t level = cvtws(ctx->f[0]);
        ctx->f[1] = asFloat(static_cast<uint32_t>(level));
        setReg(ctx, 2, static_cast<uint32_t>(level + 1));
        ctx->f[12] = cvtsw(level + 1);
        call(rdram, ctx, runtime, 0x17E440u, {5u});
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_001d3270

// ===== 0x1D3308 SendPending6F86C8Then1D2600 (was 001d3308_SendPending6F86C8Then1D2600.cpp) =====
// 0x1D3308 SendPending6F86C8Then1D2600(a, b): if the object at 0x6F86C8 is not the one at 0x701A70 and its first word
// is set, 0x1FF460(&{obj, 0}, b, obj) with the record on the stack (0x40-byte frame: return address at +0x10, s1 at
// +0x20, s0 at +0x30); then 0x1D2600(a, b, 1).
#include "ps2x_decomp.h"
namespace fn_001d3308 {
PS2X_DECOMP(0x1D3308, SendPending6F86C8Then1D2600, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(&s[0], &ctx->r[16], 16);
    std::memcpy(&s[2], &ctx->r[17], 16);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6F86C8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 6, obj);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 2, none);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, b);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1D2600u);
    retVoid(ctx);
}
} // namespace fn_001d3308

// ===== 0x1D3380 Crc32_1D3380 (was 001d3380_Crc32_1D3380.cpp) =====
// 0x1D3380 Crc32_1D3380(data, length): the standard reflected CRC-32 of length bytes: builds the 256-entry table on
// the stack with 0x1D2B10(table), starts from 0xFFFFFFFF and returns the inverted result (0 for no bytes). The
// function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001d3380 {
PS2X_DECOMP(0x1D3380, Crc32_1D3380, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t data = arg(ctx, 0);
    const uint32_t length = arg(ctx, 1);
    Frame f(ctx, 0x430);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x420u), q[0]);
        g.st64(f.at(0x428u), q[1]);
        g.st64(f.at(0x410u), q[2]);
        g.st64(f.at(0x418u), q[3]);
        g.st64(f.at(0x400u), reg64(ctx, 31));
    }
    const uint32_t table = f.at(0);
    call(rdram, ctx, runtime, 0x1D2B10u, {table});
    uint32_t crc = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < length; ++i)
    {
        const uint32_t index = (crc & 0xFFu) ^ g.ld8(data++);
        crc = (crc >> 8) ^ g.ld32(table + index * 4u);
    }
    ret(ctx, ~crc);
}
} // namespace fn_001d3380

// ===== 0x1D33F8 Call1D2C00On (was 001d33f8_Call1D2C00On.cpp) =====
// 0x1D33F8 Call1D2C00On(): 0x1D2C00(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d33f8 {
PS2X_DECOMP(0x1D33F8, Call1D2C00On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D2C00u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d33f8
