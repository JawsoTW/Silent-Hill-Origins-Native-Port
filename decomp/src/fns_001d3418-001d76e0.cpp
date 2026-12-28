// Hand-written game functions 0x1D3418 to 0x1D76E0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1D3418 Call1D2C00Off
//   0x1D3438 BuildSaveRecords_1D3438
//   0x1D3598 BuildGameSaveRecords_1D3598
//   0x1D3950 BuildNamedSaveRecords_1D3950
//   0x1D3AC8 QueueStartSteps_1D3AC8
//   0x1D3BC8 FindLargest56_6F8834
//   0x1D3C88 MakeSaveIcon_1D3C88
//   0x1D3F90 StepSaveTask_1D3F90
//   0x1D40E0 StepEventScript_1D40E0
//   0x1D5280 StepSaveMenu_1D5280
//   0x1D5578 StepEventState_1D5578
//   0x1D59F8 OpenNamedSet_1D59F8
//   0x1D5B98 InitSound_1D5B98
//   0x1D5C00 InitTexDict6A12B0
//   0x1D5CE8 Dtor6A12B0
//   0x1D5D98 VcallSlot20
//   0x1D5DC0 VcallSlot28
//   0x1D5DE8 SetupTexDictName
//   0x1D5ED8 Call1D62E8Then1D5F08
//   0x1D5F08 SetMode90
//   0x1D5F98 Call1F3750Then1D2190
//   0x1D5FC0 Call1F3750Then1D21B0
//   0x1D5FE8 DoNothing_1D5FE8
//   0x1D5FF0 QueueSaveSteps_1D5FF0
//   0x1D6100 OnEvent1D6100
//   0x1D6180 AddRecord98
//   0x1D6228 FindRecord98
//   0x1D62E8 ResetSlots98
//   0x1D6368 ClearSlots98
//   0x1D63F8 FormatWith6A1098
//   0x1D6438 FormatWith6A1098And339B80
//   0x1D6478 FormatWith6A1098And339B84
//   0x1D64B8 DoNothing_1D64B8
//   0x1D64C0 Return1_1D64C0
//   0x1D64C8 VcallOf1D2C60Slot88
//   0x1D6510 VcallSlot90Zeros
//   0x1D6550 VcallSlot78With6F8818
//   0x1D65A8 SwapGlobal6F882C
//   0x1D65B8 SwapGlobal6F8830
//   0x1D65C8 Swap9C_1D65C8
//   0x1D65D8 Field28Address_1D65D8
//   0x1D65E8 SetDword0A4
//   0x1D65F8 GetWord_6F883C
//   0x1D6610 FindEntry6F8838
//   0x1D66F8 Entry38Plus18
//   0x1D6718 LoadChunks6F8840
//   0x1D67E0 Toggle6F8848Timer
//   0x1D6858 New1D68A8Plus44
//   0x1D68A0 Return3_1D68A0
//   0x1D68A8 Ctor6A13C0
//   0x1D6900 Dtor6A13C0
//   0x1D6980 Call13C2F0At40
//   0x1D69A0 Call1D6A10
//   0x1D69C0 SendPending6B46C8
//   0x1D6A10 Call1D3308_1D69C0
//   0x1D6A38 Call1D67E0On
//   0x1D6A58 Call1D67E0Off
//   0x1D6A78 SelectSet6F8878
//   0x1D6B40 SelectSet6F8890
//   0x1D6C08 StepFrame_1D6C08
//   0x1D72B8 LoadSounds_1D72B8
//   0x1D73E8 SetFlags_1D73E8
//   0x1D7550 Global339CE0
//   0x1D7560 ResetScales339CCC
//   0x1D7588 SetScale339CCC
//   0x1D75D8 ClearIfZero_339CEC
//   0x1D75F8 SetGlobal339CEC
//   0x1D7608 Set_339C80
//   0x1D7618 SetMode339CEC_2
//   0x1D7628 ClearMode339CECIfIdle
//   0x1D7648 Register706And707
//   0x1D7688 GetWord_339CE8
//   0x1D7698 Call1D73E8On
//   0x1D76B8 Call1D73E8Off
//   0x1D76E0 CheckCheatCode_1D76E0

// ===== 0x1D3418 Call1D2C00Off (was 001d3418_Call1D2C00Off.cpp) =====
// 0x1D3418 Call1D2C00Off(): 0x1D2C00(0, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d3418 {
PS2X_DECOMP(0x1D3418, Call1D2C00Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D2C00u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d3418

// ===== 0x1D3438 BuildSaveRecords_1D3438 (was 001d3438_BuildSaveRecords_1D3438.cpp) =====
// 0x1D3438 BuildSaveRecords(save, text): sets the two globals (SwapGlobal6F882C with 0x6A0F18, SwapGlobal6F8830
// with 0x6A0F38) and adds the records of a save (AddRecord98(save, kind, data, extra, size, 0)): kind 0x14 with
// 0x6A0F50 unless save+4 is 1, kinds 1, 3 and 4 with the text, kind 0x14 with 0x6A0F68 unless save+4 is 1, and then,
// with the text formatted into a local buffer (FormatWith6A1098), kind 7 (with save+0x1C, 0x34 bytes), 6 and 0x10.
#include "ps2x_decomp.h"
namespace fn_001d3438 {
PS2X_DECOMP(0x1D3438, BuildSaveRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t save = arg(ctx, 0), text = arg(ctx, 1);
    const Frame frame(ctx, 0x440);
    std::memcpy(mem(rdram, frame.at(0x420u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x430u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x410u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x400u)), &ctx->r[31], 8);
    setReg(ctx, 17, text);
    setReg(ctx, 16, save);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t buffer = frame.at(0u);
    const auto addRecord = [&](uint32_t kind, uint32_t data, uint32_t extra, uint32_t size) {
        setReg(ctx, 4, save);
        setReg(ctx, 5, kind);
        setReg(ctx, 6, data);
        setReg(ctx, 7, extra);
        setReg(ctx, 8, size);
        setReg(ctx, 9, 0u);
        callAt(0x1D6180u); // AddRecord98(save, kind, data, extra, size, 0)
    };

    setReg(ctx, 5, 0x6A0F18u);
    callAt(0x1D65A8u); // SwapGlobal6F882C(save, 0x6A0F18)
    setReg(ctx, 18, 1u);
    setReg(ctx, 4, save);
    setReg(ctx, 5, 0x6A0F38u);
    callAt(0x1D65B8u); // SwapGlobal6F8830(save, 0x6A0F38)
    setReg(ctx, 3, g.ld32(save + 4u));
    setReg(ctx, 6, 0x6A0000u);
    if (g.ld32(save + 4u) != 1u)
        addRecord(0x14u, 0x6A0F50u, 0u, 0u);
    addRecord(1u, text, 0u, 0u);
    addRecord(3u, text, 0u, 0u);
    addRecord(4u, text, 0u, 0u);
    setReg(ctx, 3, g.ld32(save + 4u));
    setReg(ctx, 6, 0x6A0000u);
    if (g.ld32(save + 4u) != 1u)
        addRecord(0x14u, 0x6A0F68u, 0u, 0u);
    setReg(ctx, 6, buffer);
    setReg(ctx, 5, text);
    setReg(ctx, 4, save);
    callAt(0x1D63F8u); // FormatWith6A1098(save, text, buffer)
    addRecord(7u, buffer, save + 0x1Cu, 0x34u);
    addRecord(6u, buffer, 0u, 0u);
    addRecord(0x10u, buffer, 0u, 0u);

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x430u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x420u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x410u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x400u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001d3438

// ===== 0x1D3598 BuildGameSaveRecords_1D3598 (was 001d3598_BuildGameSaveRecords_1D3598.cpp) =====
// 0x1D3598 BuildGameSaveRecords(save, text, data, size): builds the records of a full game save. It sets the save's
// globals (SwapGlobal6F882C 0x6A0F80, SwapGlobal6F8830 0x6A0FA0, Swap9C_1D65C8 0x6A0FB8), makes the icon
// (MakeSaveIcon_1D3C88(save, text)), stores the size at save+0x1C with the CRCs of the data (+0x20) and of the 0x28
// bytes at save+0x28 (+0x24), and then adds its records (AddRecord98(save, kind, data, extra, size, more)) in the
// game's order, using the text, the text printed with the format at 0x6A0FD8, and three names formatted into a local
// buffer (FormatWith6A1098And339B80 / ...339B84 / FormatWith6A1098).
#include "ps2x_decomp.h"
namespace fn_001d3598 {
PS2X_DECOMP(0x1D3598, BuildGameSaveRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t save = arg(ctx, 0), text = arg(ctx, 1), data = arg(ctx, 2), size = arg(ctx, 3);
    const Frame frame(ctx, 0x460);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x440}, {16, 0x450}, {18, 0x430}, {19, 0x420}, {20, 0x410}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x400u)), &ctx->r[31], 8);
    setReg(ctx, 17, text);
    setReg(ctx, 16, save);
    setReg(ctx, 18, size);
    setReg(ctx, 19, data);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t buffer = frame.at(0u);
    const auto call2 = [&](uint32_t fn, uint32_t a0, uint32_t a1) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        return callAt(fn);
    };
    const auto addRecord = [&](uint32_t kind, uint32_t what, uint32_t extra = 0, uint32_t n = 0, uint32_t more = 0) {
        setReg(ctx, 4, save);
        setReg(ctx, 5, kind);
        setReg(ctx, 6, what);
        setReg(ctx, 7, extra);
        setReg(ctx, 8, n);
        setReg(ctx, 9, more);
        callAt(0x1D6180u); // AddRecord98(save, kind, what, extra, n, more)
    };
    const auto format = [&](uint32_t fn) {
        setReg(ctx, 6, buffer);
        call2(fn, save, text);
    };

    call2(0x1D65A8u, save, 0x6A0F80u); // SwapGlobal6F882C
    setReg(ctx, 20, save + 0x1Cu);
    call2(0x1D65B8u, save, 0x6A0FA0u); // SwapGlobal6F8830
    call2(0x1D65C8u, save, 0x6A0FB8u); // Swap9C_1D65C8
    call2(0x1D3C88u, save, text);      // MakeSaveIcon_1D3C88(save, text)
    g.st32(save + 0x1Cu, size);
    g.st32(save + 0x20u, call2(0x1D3380u, data, size));      // Crc32_1D3380(data, size)
    g.st32(save + 0x24u, call2(0x1D3380u, save + 0x28u, 0x28u)); // Crc32_1D3380(save+0x28, 0x28)
    addRecord(0x14u, 0x6A0F50u);
    for (const uint32_t kind : {1u, 3u, 4u, 0x16u})
        addRecord(kind, text);
    addRecord(0x11u, text, 0u, size);
    addRecord(0x15u, text);
    addRecord(0xDu, text);
    setReg(ctx, 6, text);
    call2(0x313F10u, buffer, 0x6A0FD8u); // sprintf(buffer, 0x6A0FD8, text)
    addRecord(3u, buffer);
    addRecord(4u, buffer);
    addRecord(0xEu, text);
    addRecord(0x14u, 0x6A0FE0u);
    addRecord(1u, text);
    addRecord(8u, text);
    format(0x1D6438u); // FormatWith6A1098And339B80(save, text, buffer)
    addRecord(9u, buffer);
    addRecord(0xAu, buffer, g.ld32(save + 0x10u), 0x3C4u);
    format(0x1D6478u); // FormatWith6A1098And339B84(save, text, buffer)
    addRecord(9u, buffer);
    addRecord(0xAu, buffer, g.ld32(save + 0x14u), g.ld32(save + 0x18u));
    format(0x1D63F8u); // FormatWith6A1098(save, text, buffer)
    addRecord(9u, buffer);
    addRecord(0xAu, buffer, save + 0x50u, 0x34u);
    addRecord(0xAu, buffer, data, size, 0x34u);
    addRecord(0xAu, buffer, save + 0x1Cu, 0x34u);
    addRecord(7u, buffer, save + 0x1Cu, 0x34u);
    addRecord(6u, buffer);
    addRecord(0x10u, buffer);

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x400u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001d3598

// ===== 0x1D3950 BuildNamedSaveRecords_1D3950 (was 001d3950_BuildNamedSaveRecords_1D3950.cpp) =====
// 0x1D3950 BuildNamedSaveRecords(save): like BuildSaveRecords (0x1D3438) but with a text it makes itself: the
// value of Global33EAD0 printed with the format at 0x6A1070 into a local buffer. It sets the two globals
// (SwapGlobal6F882C with 0x6A0F18, SwapGlobal6F8830 with 0x6A0F38) and adds the records (AddRecord98(save, kind,
// data, extra, size, 0)): 0x14 with 0x6A0F50, then 1, 3, 4 and 0x16 with the text, 0x14 with 0x6A0F68, and 0x17,
// 7 (with save+0x1C, 0x34 bytes), 6 and 0x10 with the text.
#include "ps2x_decomp.h"
namespace fn_001d3950 {
PS2X_DECOMP(0x1D3950, BuildNamedSaveRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t save = arg(ctx, 0);
    const Frame frame(ctx, 0x420);
    std::memcpy(mem(rdram, frame.at(0x410u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x400u)), &ctx->r[31], 8);
    setReg(ctx, 16, save);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t text = frame.at(0u);
    const auto addRecord = [&](uint32_t kind, uint32_t data, uint32_t extra, uint32_t size) {
        setReg(ctx, 4, save);
        setReg(ctx, 5, kind);
        setReg(ctx, 6, data);
        setReg(ctx, 7, extra);
        setReg(ctx, 8, size);
        setReg(ctx, 9, 0u);
        callAt(0x1D6180u); // AddRecord98(save, kind, data, extra, size, 0)
    };

    callAt(0x1F3750u); // Global33EAD0
    setReg64(ctx, 6, reg64(ctx, 2));
    setReg(ctx, 4, text);
    setReg(ctx, 5, 0x6A1070u);
    callAt(0x313F10u); // sprintf(text, 0x6A1070, value)
    setReg(ctx, 4, save);
    setReg(ctx, 5, 0x6A0F18u);
    callAt(0x1D65A8u); // SwapGlobal6F882C(save, 0x6A0F18)
    setReg(ctx, 4, save);
    setReg(ctx, 5, 0x6A0F38u);
    callAt(0x1D65B8u); // SwapGlobal6F8830(save, 0x6A0F38)
    addRecord(0x14u, 0x6A0F50u, 0u, 0u);
    for (const uint32_t kind : {1u, 3u, 4u, 0x16u})
        addRecord(kind, text, 0u, 0u);
    addRecord(0x14u, 0x6A0F68u, 0u, 0u);
    addRecord(0x17u, text, 0u, 0u);
    addRecord(7u, text, save + 0x1Cu, 0x34u);
    addRecord(6u, text, 0u, 0u);
    addRecord(0x10u, text, 0u, 0u);

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x410u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x400u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001d3950

// ===== 0x1D3AC8 QueueStartSteps_1D3AC8 (was 001d3ac8_QueueStartSteps_1D3AC8.cpp) =====
// 0x1D3AC8 QueueStartSteps(script): queues the steps that start a save-data script. The current name
// (Global33EAD0 0x1F3750) is formatted with 0x6A1070 (sprintf 0x313F10), the two globals are swapped with 0
// (SwapGlobal6F882C / 6F8830), and the steps 0x14 (0x6A0F50), 1, 3, 4, 0x16 (the formatted name) and 0x11 (0x6A0EC0)
// are added (AddRecord98_1D6180 with 0, 0, 0). Returns what the last one returned.
#include "ps2x_decomp.h"
namespace fn_001d3ac8 {
PS2X_DECOMP(0x1D3AC8, QueueStartSteps, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t script = arg(ctx, 0);
    const Frame frame(ctx, 0x420);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x410u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x400u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x410u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x400u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto callWith = [&](uint32_t fn, std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
        return callAt(fn);
    };

    const uint32_t name = callAt(0x1F3750u); // Global33EAD0 (script)
    callWith(0x313F10u, {sp, 0x6A1070u, name}); // sprintf
    callWith(0x1D65A8u, {script, 0u});          // SwapGlobal6F882C
    callWith(0x1D65B8u, {script, 0u});          // SwapGlobal6F8830
    const uint32_t steps[6][2] = {{0x14u, 0x6A0F50u}, {1u, sp}, {3u, sp}, {4u, sp}, {0x16u, sp}, {0x11u, 0x6A0EC0u}};
    uint32_t last = 0;
    for (const auto &st : steps)
        last = callWith(0x1D6180u, {script, st[0], st[1], 0u, 0u, 0u}); // AddRecord98 (a3, t0, t1 = 0)
    return finish(last);
}
} // namespace fn_001d3ac8

// ===== 0x1D3BC8 FindLargest56_6F8834 (was 001d3bc8_FindLargest56_6F8834.cpp) =====
// 0x1D3BC8 FindLargest56_6F8834(): among the count (0x6F883C) records of 0x38 bytes at (0x6F8834), the index of the
// one with the largest 56-bit value at +9 (u16 at +0xE high, then bytes +0xD..+9), compared with the best so far kept
// on the stack (cleared with memset(sp, 0, 8)); -1 if none is above 0. (0x30-byte frame: best at +0, return address
// +0x10, s0 +0x20.)
#include "ps2x_decomp.h"
namespace fn_001d3bc8 {
PS2X_DECOMP(0x1D3BC8, FindLargest56_6F8834, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20), q[0]);
        g.st64(f.at(0x28), q[1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st64(f.at(0), 0);
    setReg(ctx, 4, f.at(0));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 8);
    call(rdram, ctx, runtime, 0x3124F4u);
    uint32_t best = 0xFFFFFFFFu;
    const int32_t n = static_cast<int32_t>(g.ld32(0x6F883Cu));
    if (n > 0)
    {
        uint32_t r = g.ld32(0x6F8834u);
        for (int32_t k = 0; k < n; ++k, r += 0x38u)
        {
            uint64_t v = g.ld16(r + 0xEu);
            v = (v << 8) | g.ld8(r + 0xDu);
            v = (v << 8) | g.ld8(r + 0xCu);
            v = (v << 8) | g.ld8(r + 0xBu);
            v = (v << 8) | g.ld8(r + 0xAu);
            v = (v << 8) | g.ld8(r + 9u);
            if (g.ld64(f.at(0)) < v)
            {
                g.st64(f.at(0), v);
                best = static_cast<uint32_t>(k);
            }
        }
    }
    ret(ctx, best);
}
} // namespace fn_001d3bc8

// ===== 0x1D3C88 MakeSaveIcon_1D3C88 (was 001d3c88_MakeSaveIcon_1D3C88.cpp) =====
// 0x1D3C88 MakeSaveIcon_1D3C88(save, info): opens the save directory (0x2053E8 with the name at 0x6A1078 and
// save +0x18, result to +0x14) and builds the 0x3C4-byte icon header (0x2023C0, at +0x10, cleared by 0x3124F4):
// the magic word from 0x6A1088, the title formatted from 0x1D2DB8's value and info +0xC (format 0x6A1090) with its
// first line break turned into a space and its position (in 2-byte characters, 0x20 without one) at +0x6, the
// title converted to +0xC0 (0x2F0950), +0xC = 0, the background colours / light directions / light colours copied
// from 0x339BC0 (0x40 bytes), 0x339C00 and 0x339C30 (0x30 bytes each) to +0x10, the ambient colour (0.5, 0.5, 0.5, 0)
// to +0xB0, and the icon file name at *0x339B84 copied to +0x104, +0x144 and +0x184.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001d3c88 {
PS2X_DECOMP(0x1D3C88, MakeSaveIcon_1D3C88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t save = arg(ctx, 0), info = arg(ctx, 1);
    Frame f(ctx, 0x190);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t slots[7] = {0x180u, 0x170u, 0x160u, 0x150u, 0x140u, 0x130u, 0x120u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x110u), reg64(ctx, 31));
    }
    g.st32(save + 0x14u, call(rdram, ctx, runtime, 0x2053E8u, {0x6A1078u, save + 0x18u, 0}));
    const uint32_t made = call(rdram, ctx, runtime, 0x2023C0u, {0x3C4u, 2});
    g.st32(save + 0x10u, made);
    call(rdram, ctx, runtime, 0x3124F4u, {made, 0, 0x3C4u});
    g.st32(g.ld32(save + 0x10u), g.ld32(0x6A1088u));
    const uint32_t value = call(rdram, ctx, runtime, 0x1D2DB8u, {g.ld32(save + 0x10u)});
    const uint32_t title = f.at(0);
    call(rdram, ctx, runtime, 0x313F10u, {title, 0x6A1090u, value, info + 0xCu});
    g.st16(g.ld32(save + 0x10u) + 6u, 0x20u);
    for (uint32_t i = 0;; ++i)
    {
        const uint8_t c = g.ld8(title + i);
        if (c == 0)
            break;
        if (c == '\n')
        {
            g.st8(title + i, ' ');
            g.st16(g.ld32(save + 0x10u) + 6u, i * 2u); // the line break, in 2-byte characters
            break;
        }
    }
    call(rdram, ctx, runtime, 0x2F0950u, {g.ld32(save + 0x10u) + 0xC0u, title});
    g.st32(g.ld32(save + 0x10u) + 0xCu, 0);
    {
        const uint32_t icon = g.ld32(save + 0x10u);
        for (uint32_t k = 0; k < 0x40u; k += 8)
            g.st64(icon + 0x10u + k, g.ld64(0x339BC0u + k));
    }
    {
        const uint32_t icon = g.ld32(save + 0x10u);
        for (uint32_t k = 0; k < 0x30u; k += 8)
            g.st64(icon + 0x50u + k, g.ld64(0x339C00u + k));
    }
    {
        const uint32_t icon = g.ld32(save + 0x10u);
        for (uint32_t k = 0; k < 0x30u; k += 8)
            g.st64(icon + 0x80u + k, g.ld64(0x339C30u + k));
    }
    {
        const uint32_t icon = g.ld32(save + 0x10u);
        const uint32_t ambient = f.at(0x100u);
        g.stf(ambient + 8u, 0.5f);
        g.stf(ambient + 0u, 0.5f);
        g.stf(ambient + 4u, 0.5f);
        g.st32(ambient + 0xCu, 0);
        g.st64(icon + 0xB0u, g.ld64(ambient));
        g.st64(icon + 0xB8u, g.ld64(ambient + 8u));
    }
    setReg(ctx, 6, 0x339C30u); // a2 keeps the last copy's source
    for (const uint32_t at : {0x104u, 0x144u, 0x184u})
        call(rdram, ctx, runtime, 0x3129C8u, {g.ld32(save + 0x10u) + at, g.ld32(0x339B84u)});
    retVoid(ctx); // v0 is what the last call left
}
} // namespace fn_001d3c88

// ===== 0x1D3F90 StepSaveTask_1D3F90 (was 001d3f90_StepSaveTask_1D3F90.cpp) =====
// 0x1D3F90 StepSaveTask(task): one step of a save task, only while task+0 is clear. It polls the card
// (Call2F1AA0On(&result, &detail)). Nothing yet (0): DoNothing_1D64B8(task, result). Done (1): StepSaveMenu_1D5280.
// Failed (-1): with task+0x90 at 0 it runs the event script (StepEventScript_1D40E0(task, result, detail)); at 1 it
// sets the word at 0x339B88 to 1, calls the task's method +0x90 (task+8 table) with 0x6A10A0 and asks the card
// for its state (GetOrCreate2F0F60 on the card at 0x6F8800 and 0x6F8808): state 0x2F posts a request
// (PostRequest3(card, result)) and task+0x90 becomes 2, any other state goes on to StepSaveMenu_1D5280.
#include "ps2x_decomp.h"
namespace fn_001d3f90 {
PS2X_DECOMP(0x1D3F90, StepSaveTask, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t task = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg(ctx, 16, task);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const auto onResult = [&](uint32_t fn) {
        setReg(ctx, 4, task);
        setReg(ctx, 5, g.ld32(sp));
        callAt(fn);
    };

    const auto body = [&]() {
        setReg(ctx, 2, g.ld32(task));
        if (g.ld32(task) != 0)
            return;
        setReg(ctx, 4, sp);
        setReg(ctx, 5, sp + 4u);
        callAt(0x2F1B48u); // Call2F1AA0On(&result, &detail)
        // the answer is tested on the whole 64-bit register (bgtz / beq with -1), as on the EE
        const int64_t state = static_cast<int64_t>(reg64(ctx, 2));
        setReg64(ctx, 6, static_cast<uint64_t>(state));
        if (state == 0)
        {
            setReg(ctx, 6, g.ld32(sp + 4u));
            onResult(0x1D64B8u); // DoNothing_1D64B8(task, result)
            return;
        }
        setReg(ctx, 2, 1u);
        if (state > 0)
        {
            if (state == 1)
            {
                setReg(ctx, 6, g.ld32(sp + 4u));
                onResult(0x1D5280u); // StepSaveMenu_1D5280(task, result)
            }
            return;
        }
        setReg(ctx, 2, 0xFFFFFFFFu);
        if (state != -1)
            return;
        const uint32_t phase = g.ld32(task + 0x90u);
        setReg(ctx, 3, phase);
        setReg(ctx, 2, 1u);
        if (phase == 1u)
        {
            setReg(ctx, 2, 0x340000u);
            g.st32(0x339B88u, 1u);
            const uint32_t vt = g.ld32(task + 8u);
            setReg(ctx, 3, vt);
            setReg(ctx, 5, 0x6A10A0u);
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, 0u);
            setReg(ctx, 8, 0u);
            setReg(ctx, 9, 0u);
            setReg(ctx, 17, 0x700000u);
            setReg(ctx, 2, g.ld32(vt + 0x94u));
            setReg(ctx, 4, task + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x90u))));
            callAt(g.ld32(vt + 0x94u)); // task's method +0x90 (0x6A10A0)
            setReg(ctx, 4, g.ld32(0x6F8800u));
            setReg(ctx, 5, 0x6F8808u);
            const uint32_t cardState = callAt(0x2F1B98u); // GetOrCreate2F0F60(card, 0x6F8808)
            setReg64(ctx, 6, reg64(ctx, 2));
            setReg(ctx, 3, 0x2Fu);
            setReg(ctx, 2, cardState & 0xFFFFu);
            setReg(ctx, 5, g.ld32(sp));
            if ((cardState & 0xFFFFu) != 0x2Fu)
            {
                setReg(ctx, 4, task);
                callAt(0x1D5280u); // StepSaveMenu_1D5280(task, result)
                return;
            }
            setReg(ctx, 4, g.ld32(0x6F8800u));
            callAt(0x2F0E00u); // PostRequest3(card, result)
            setReg(ctx, 3, 2u);
            g.st32(task + 0x90u, 2u);
            return;
        }
        setReg(ctx, 2, static_cast<int32_t>(phase) < 2 ? 1u : 0u);
        if (static_cast<int32_t>(phase) >= 2 || phase != 0)
            return;
        setReg(ctx, 6, g.ld32(sp + 4u));
        onResult(0x1D40E0u); // StepEventScript_1D40E0(task, result, detail)
    };
    body();

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001d3f90

// ===== 0x1D40E0 StepEventScript_1D40E0 (was 001d40e0_StepEventScript_1D40E0.cpp) =====
// 0x1D40E0 StepEventScript(script, arg): runs the current step of an event script. The script holds +0x84 a table of
// 0x98-byte steps ({op, name +4, +0x84 / +0x88 / +0x8C values, +0x94 done}), +0x88 their count and +0x8C the current
// one. With no steps it only checks the request [0x6F8800] (GetOrCreate2F0F60 with 0x6F8808) and runs the save menu
// (StepSaveMenu_1D5280 with arg) when it answers 0x9003. A finished step moves on. Moving on past the last step ends
// the run: state 0xD (StepEventState_1D5578), the two swaps (+0x94 / +0x98, SwapGlobal6F882C / 6F8830), and every
// step's done flag and the count are cleared. Otherwise the step's op (0-23) posts a request to [0x6F8800] (ops 1-5,
// 7-12, 22), manages the entry tables [0x6F8834] (0x38 bytes, names at +0x18), [0x6F8838] (0x34 bytes) and their
// count [0x6F883C], checks the save data (op 6 / 16: 0xDEADF00D marks and Crc32_1D3380), marks matching records done
// (FindRecord98_1D6228, ops 13 / 14), queues new steps (op 18: op 12 for every entry without flag 0x20), calls the
// script's handler (op 20: [+8]+0x94 on script + [+8]+0x90), or sets a state (ops 15, 17, 19, 21, 23).
// Returns what the last call returned, the next step index (1 after ops 4 / 17 / 19), -1 (op 15 without a match)
// or the table address.
#include "ps2x_decomp.h"
namespace fn_001d40e0 {
PS2X_DECOMP(0x1D40E0, StepEventScript, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t script = arg(ctx, 0), arg1 = arg(ctx, 1);
    const Frame frame(ctx, 0x4C0);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{16, 0x4B0}, {17, 0x4A0}, {18, 0x490}, {19, 0x480}, {20, 0x470},
                              {21, 0x460}, {22, 0x450}, {23, 0x440}, {30, 0x430}, {31, 0x420}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
    };
    const auto finishWith = [&](uint32_t v0) {
        setReg(ctx, 2, v0);
        finish();
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto callWith = [&](uint32_t fn, std::initializer_list<uint32_t> v) { args(v); return callAt(fn); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    enum { A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10 };
    constexpr uint32_t kRequest = 0x6F8800u, kEntries = 0x6F8834u, kBlocks = 0x6F8838u, kCount = 0x6F883Cu;
    constexpr uint32_t kStateStep = 0x1D5578u, kFindRecord = 0x1D6228u, kSprintf = 0x313F10u, kStrcpy = 0x3129C8u;
    constexpr uint32_t kFormat = 0x6A1098u, kMark = 0xDEADF00Du;
    const auto steps = [&]() { return g.ld32(script + 0x84u); };
    const auto count = [&]() { return static_cast<int32_t>(g.ld32(script + 0x88u)); };
    const auto setState = [&](uint32_t state) { return callWith(kStateStep, {script, state}); }; // StepEventState_1D5578

    // the end of the run: state 0xD, the swaps, every step's done flag and the count cleared
    const auto endRun = [&]() {
        setState(0xDu);
        const uint32_t swapA = g.ld32(script + 0x94u);
        g.st32(script + 0x8Cu, 0u);
        if (swapA != 0)
            callWith(0x1D65A8u, {script, swapA}); // SwapGlobal6F882C
        const uint32_t swapB = g.ld32(script + 0x98u);
        if (swapB != 0)
            callWith(0x1D65B8u, {script, swapB}); // SwapGlobal6F8830
        g.st32(script + 0x90u, 0u);
        if (count() <= 0)
        {
            setReg(ctx, 2, static_cast<uint32_t>(count()));
            g.st32(script + 0x88u, 0u);
            return finish();
        }
        for (int32_t i = 0; i < count(); ++i)
            g.st32(steps() + 0x98u * static_cast<uint32_t>(i) + 0x94u, 0u);
        g.st32(script + 0x88u, 0u);
        return finishWith(0u);
    };
    // moves on to step next; past the last one the run ends. Returns next, or 1 for the copies that move on from the
    // index read at the start (they keep the comparison in v0)
    const auto advanceTo = [&](uint32_t next, bool fromStart) {
        const int32_t n = count();
        g.st32(script + 0x8Cu, next);
        if (static_cast<int32_t>(next) < n)
            return finishWith(fromStart ? 1u : next);
        return endRun();
    };
    const auto advance = [&](uint32_t next) { return advanceTo(next, true); };
    const auto advanceReload = [&]() { return advanceTo(g.ld32(script + 0x8Cu) + 1u, false); };
    // the index of the first entry of [0x6F8834] named name (strcmp 0x31287C), or -1
    const auto findEntry = [&](uint32_t name) {
        int32_t found = -1;
        if (static_cast<int32_t>(g.ld32(kCount)) <= 0)
            return found;
        for (int32_t i = 0;;)
        {
            args({name, g.ld32(kEntries) + 0x38u * static_cast<uint32_t>(i) + 0x18u});
            callAt(0x31287Cu);
            if (reg64(ctx, 2) == 0)
                found = i;
            ++i;
            if (i >= static_cast<int32_t>(g.ld32(kCount)) || found != -1)
                return found;
        }
    };
    // FindRecord98 (script, kind, name) and its done flag set
    const auto markRecord = [&](uint32_t kind, uint32_t name) {
        const uint32_t record = callWith(kFindRecord, {script, kind, name});
        if (record != 0)
            g.st32(record + 0x94u, 1u);
    };
    // the first step of op type with its name replaced by the text at sp (strcpy, even to 4 without one)
    const auto renameStep = [&](uint32_t type) {
        const int32_t n = count();
        uint32_t found = 0, k = 0;
        setReg(ctx, A2, static_cast<uint32_t>(n));
        if (n > 0)
        {
            uint32_t p = steps();
            for (;;)
            {
                const uint32_t op = g.ld32(p);
                ++k;
                if (op == type)
                    found = p;
                p += 0x98u;
                if (static_cast<int32_t>(k) >= n || found != 0)
                    break;
            }
        }
        setReg(ctx, A3, k);
        callWith(kStrcpy, {found + 4u, sp});
    };

    const int32_t n = count();
    setReg(ctx, A2, static_cast<uint32_t>(n));
    if (n == 0)
    {
        const uint32_t answer = callWith(0x2F1B98u, {g.ld32(kRequest), 0x6F8808u}); // GetOrCreate2F0F60
        setReg(ctx, A2, answer);
        if ((answer & 0xFFFFu) == 0x9003u)
            callWith(0x1D5280u, {script, arg1}); // StepSaveMenu_1D5280
        return finish();
    }
    const uint32_t idx = g.ld32(script + 0x8Cu);
    setReg(ctx, T1, idx);
    setReg(ctx, A0, steps());
    const uint32_t step = steps() + mult(idx, 0x98u);
    const uint32_t name = step + 4u;
    if (g.ld32(step + 0x94u) != 0) // done: move on
    {
        const uint32_t next = idx + 1u;
        g.st32(script + 0x8Cu, next);
        if (static_cast<int32_t>(next) < n)
            return finishWith(next);
        return endRun();
    }
    const uint32_t op = g.ld32(step);
    if (op >= 24u)
        return finishWith(0x6A0000u);
    setReg(ctx, A0, g.ld32(0x6A10C0u + 4u * op));
    switch (op)
    {
    case 0:
        return finishWith(0x6A10C0u);
    case 1:
        callWith(0x2F0F60u, {g.ld32(kRequest), 0x6F8808u}); // PostRequest2
        return finish();
    case 2:
        callWith(0x2F0EB0u, {g.ld32(kRequest)}); // PostRequest4
        return finish();
    case 3: // drop both tables, then ask for the entries
    {
        callWith(0x2022E0u, {g.ld32(kEntries)}); // OperatorDelete
        setReg(ctx, A0, g.ld32(kBlocks));
        g.st32(kEntries, 0u);
        callAt(0x2022E0u);
        setReg(ctx, A0, 0u);
        g.st32(kBlocks, 0u);
        callAt(0x2022E0u);
        setReg(ctx, T0, 0u);
        setReg(ctx, T1, kCount);
        callWith(0x2F1440u, {g.ld32(kRequest), name, 0u, ~0u}); // PostRequestANamed
        return finish();
    }
    case 4: // the entry table for [0x6F883C] entries, filled by the request
    {
        const uint32_t entries = g.ld32(kCount);
        if (entries == 0)
            return advance(idx + 1u);
        const uint32_t table = callWith(0x202490u, {mult(entries, 0x38u), 2u});
        setReg(ctx, A3, g.ld32(kCount));
        setReg(ctx, T0, table);
        g.st32(kEntries, table);
        setReg(ctx, T1, kCount);
        callWith(0x2F1440u, {g.ld32(kRequest), name, 0u});
        return finish();
    }
    case 5:
        callWith(0x2F1668u, {g.ld32(kRequest), name, 0u}); // PostRequestCNamed
        return finish();
    case 6: // save data checks, then the op 7 request
    {
        if (g.ld32(script + 0x20u) == kMark || g.ld32(script + 0x1Cu) == kMark || g.ld32(script + 0x24u) == kMark)
        {
            setState(8u);
            return finish();
        }
        if (callWith(0x1D3380u, {script + 0x28u, 0x28u}) != g.ld32(script + 0x24u)) // Crc32_1D3380
        {
            setState(8u);
            return finish();
        }
        g.st32(sp + 0x400u, 0u);
        g.st32(sp + 0x404u, 0u);
        callWith(0x1D2E90u, {sp + 0x400u, sp + 0x404u}); // GetGlobalPair339B70
        if (g.ld32(step + 0x84u) == g.ld32(sp + 0x400u))
        {
            callWith(0x1D2E38u, {0u, 0u}); // Replace339B70
            g.st32(step + 0x84u, 0u);
        }
        g.st32(step + 0x8Cu, 0x34u);
        g.st32(step + 0x88u, g.ld32(script + 0x1Cu));
    }
        [[fallthrough]];
    case 7: // a buffer of +0x88 bytes (made when missing) for the request
    {
        if (g.ld32(step + 0x84u) == 0)
        {
            const uint32_t buffer = callWith(0x202490u, {g.ld32(step + 0x88u), 2u});
            g.st32(step + 0x84u, buffer);
            callWith(0x1D2E38u, {buffer, g.ld32(step + 0x88u)});
        }
        setReg(ctx, T0, g.ld32(step + 0x88u));
        callWith(0x2F1020u, {g.ld32(kRequest), name, g.ld32(step + 0x84u), g.ld32(step + 0x8Cu)}); // PostRequest5Named
        return finish();
    }
    case 8:
        callWith(0x2F1570u, {g.ld32(kRequest), name}); // PostRequestBNamed
        return finish();
    case 9:
        callWith(0x2F1260u, {g.ld32(kRequest), name}); // PostRequest7Named
        return finish();
    case 10:
        setReg(ctx, T0, g.ld32(step + 0x88u));
        callWith(0x2F1140u, {g.ld32(kRequest), name, g.ld32(step + 0x84u), g.ld32(step + 0x8Cu)}); // PostRequest6Named
        return finish();
    case 11:
        callWith(0x2F1768u, {g.ld32(kRequest), name, g.ld32(step + 0x84u)}); // PostRequest9TwoNames
        return finish();
    case 12:
        callWith(0x2F1358u, {g.ld32(kRequest), name}); // PostRequest8Named
        return finish();
    case 13: // a known entry: its kind 8 record done and state 7; else the kind 3 / 4 records of "<name>" and kind 14
        if (findEntry(name) != -1)
        {
            markRecord(8u, name);
            setState(7u);
        }
        else
        {
            callWith(kSprintf, {sp, 0x6A0FD8u, name});
            markRecord(3u, sp);
            markRecord(4u, sp);
            markRecord(0xEu, name);
        }
        return advanceReload();
    case 14: // the kind 9 records of the two current names and of the step's name, when they are entries
    {
        for (uint32_t key : {0x339B80u, 0x339B84u})
        {
            const int32_t found = findEntry(g.ld32(key));
            if (key == 0x339B80u || found != -1) // the first name is loaded in a delay slot, the second only when found
                setReg(ctx, A3, g.ld32(key));
            if (found != -1)
            {
                callWith(kSprintf, {sp, kFormat, name});
                markRecord(9u, sp);
            }
        }
        if (findEntry(name) != -1)
        {
            callWith(kSprintf, {sp, kFormat, name, name});
            markRecord(9u, sp);
        }
        return advanceReload();
    }
    case 15:
        if (findEntry(name) == -1)
            return finishWith(~0u);
        setState(9u);
        return finish();
    case 16: // the save pair's checksum must match +0x20
    {
        g.st32(sp + 0x408u, 0u);
        g.st32(sp + 0x40Cu, 0u);
        callWith(0x1D2E90u, {sp + 0x408u, sp + 0x40Cu}); // GetGlobalPair339B70
        if (callWith(0x1D3380u, {g.ld32(sp + 0x408u), g.ld32(sp + 0x40Cu)}) == g.ld32(script + 0x20u))
            return advanceReload();
        setState(8u);
        return finish();
    }
    case 17: // when every block is marked, state 0xA once the timer passes [0x6F8810]
    {
        const int32_t blocks = static_cast<int32_t>(g.ld32(kCount));
        uint32_t k = 0, unmarked = 0;
        setReg(ctx, A0, static_cast<uint32_t>(blocks));
        if (blocks > 0)
        {
            setReg(ctx, T0, static_cast<uint32_t>(blocks));
            setReg(ctx, A2, kMark);
            setReg(ctx, T2, 1u);
            uint32_t p = g.ld32(kBlocks) + 4u;
            for (;;)
            {
                const uint32_t mark = g.ld32(p);
                ++k;
                p += 0x34u;
                if (mark != kMark)
                    unmarked = 1;
                if (static_cast<int32_t>(k) >= blocks || unmarked != 0)
                    break;
            }
        }
        setReg(ctx, A1, unmarked);
        setReg(ctx, A3, k);
        if (unmarked != 0)
            return advance(idx + 1u);
        callWith(0x1D65E8u, {sp + 0x410u}); // SetDword0A4
        if (sext(g.ld32(0x6F8810u)) < g.ld64(sp + 0x410u))
        {
            setState(0xAu);
            return finish();
        }
        return advanceReload();
    }
    case 18: // a step of op 12 for every entry without flag 0x20 ("<name>..."), then one for the name itself
    {
        const auto addStep = [&](uint32_t text) {
            const int32_t c = count();
            if (c >= 0x40)
                return;
            const uint32_t s = steps() + mult(static_cast<uint32_t>(c), 0x98u);
            g.st32(s, 0xCu);
            callWith(kStrcpy, {s + 4u, text});
            for (uint32_t off : {0x94u, 0x84u, 0x88u, 0x8Cu})
                g.st32(s + off, 0u);
            g.st32(script + 0x88u, static_cast<uint32_t>(count() + 1));
        };
        if (static_cast<int32_t>(g.ld32(kCount)) > 0)
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(kCount)); ++i)
            {
                const uint32_t entry = g.ld32(kEntries) + 0x38u * static_cast<uint32_t>(i);
                if ((g.ld16(entry + 0x14u) & 0x20u) != 0)
                    continue;
                callWith(kSprintf, {sp, kFormat, name, entry + 0x18u});
                addStep(sp);
            }
        addStep(name);
        return advanceReload();
    }
    case 19:
        if (g.ld32(kCount) == 0)
        {
            setState(0xBu);
            return finish();
        }
        return advance(idx + 1u);
    case 20: // the script's handler
    {
        const uint32_t type = g.ld32(script + 8u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(type + 0x90u));
        setReg(ctx, T0, 0u);
        setReg(ctx, T1, 0u);
        args({script + static_cast<uint32_t>(static_cast<int32_t>(adjust)), name, 0u, 0u});
        callAt(g.ld32(type + 0x94u));
        return advanceReload();
    }
    case 21:
        setState(0xCu);
        return advanceReload();
    case 22: // the block table for the entries (remade unless it is the step's), then one request per block
    {
        const uint32_t old = g.ld32(kBlocks);
        if (old == 0 || old != g.ld32(step + 0x84u))
        {
            callWith(0x2022E0u, {old}); // OperatorDelete
            g.st32(kBlocks, 0u);
            const uint32_t entries = g.ld32(kCount);
            setReg(ctx, A0, 0x34u);
            if (entries != 0)
            {
                g.st32(kBlocks, callWith(0x202490u, {mult(entries, 0x34u), 2u}));
            }
            g.st32(step + 0x88u, 0u);
            g.st32(step + 0x84u, g.ld32(kBlocks));
        }
        const uint32_t k = g.ld32(step + 0x88u);
        if (static_cast<int32_t>(k) >= static_cast<int32_t>(g.ld32(kCount)))
            return advanceReload();
        const uint32_t text = callWith(0x1D66F8u, {k}); // Entry38Plus18
        callWith(kSprintf, {sp, kFormat, text, text});
        const uint32_t blocksAt = g.ld32(kBlocks);
        const uint32_t offset = mult(g.ld32(step + 0x88u), 0x34u);
        setReg(ctx, T0, 0x34u);
        setReg(ctx, T1, blocksAt);
        callWith(0x2F1020u, {g.ld32(kRequest), sp, blocksAt + offset, 0u}); // PostRequest5Named
        g.st32(step + 0x88u, g.ld32(step + 0x88u) + 1u);
        return finish();
    }
    default: // 23: the largest entry; unmarked, its name goes into the first op 7 and op 6 steps
    {
        const uint32_t best = callWith(0x1D3BC8u, {script}); // FindLargest56_6F8834
        setReg(ctx, A3, best);
        if (reg64(ctx, 2) == ~0ull)
        {
            setReg(ctx, A0, 0x34u);
            setState(0xBu);
            return finish();
        }
        const uint32_t block = mult(best, 0x34u) + g.ld32(kBlocks);
        if (g.ld32(block + 4u) == kMark)
        {
            setReg(ctx, A2, 0x38u);
            setState(8u);
            return advanceReload();
        }
        const uint32_t text = mult(best, 0x38u) + g.ld32(kEntries) + 0x18u;
        callWith(kSprintf, {sp, kFormat, text, text});
        renameStep(7u);
        renameStep(6u);
        return advanceReload();
    }
    }
}
} // namespace fn_001d40e0

// ===== 0x1D5280 StepSaveMenu_1D5280 (was 001d5280_StepSaveMenu_1D5280.cpp) =====
// 0x1D5280 StepSaveMenu_1D5280(menu, mode, request): a negative request carries a message code in its low 16 bits.
// It sets the busy flag 0x339B8C and runs the menu action for the code through 0x1D5578: 0x02 -> 9, 0x11 -> 7,
// 0x13 -> 2 (and clears the busy flag), 0x16 / 0x6F -> 6, 0x1C -> 10, 0x2F -> 3, 0x9001 / 0x9002 -> 5, 0x9003 -> 4
// when 0x339B88 is set (also setting 0x339B90); 0x86 only clears the busy flag. Any code but 0 ends there (v0 keeps
// what the compare chain left). Otherwise, with mode 2 it sets 0x339B88; when +0x90 is set it marks entry 0x15
// (0x1D6228) as shown, runs the menu's two handlers +0x94 / +0x98 (0x1D65A8 / 0x1D65B8), clears +0x90 and returns 1.
// Without it, it steps the cursor +0x8C through the +0x88 entries of 0x98 bytes at +0x84 (stopping at a type 0x16
// entry); after the last one it runs action 13, the two handlers, and empties the list.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001d5280 {
PS2X_DECOMP(0x1D5280, StepSaveMenu_1D5280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), mode = arg(ctx, 1);
    const int32_t request = static_cast<int32_t>(arg(ctx, 2));
    Frame f(ctx, 0x50);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t slots[4] = {0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    auto action = [&](uint32_t what) { call(rdram, ctx, runtime, 0x1D5578u, {menu, what}); };
    if (request < 0)
    {
        const uint32_t code = static_cast<uint32_t>(request) & 0xFFFFu;
        g.st32(0x339B8Cu, 1);
        switch (code)
        {
        case 0x02u: action(9); break;
        case 0x11u: action(7); break;
        case 0x13u: action(2); g.st32(0x339B8Cu, 0); break;
        case 0x16u: case 0x6Fu: action(6); break;
        case 0x1Cu: action(10); break;
        case 0x2Fu: action(3); break;
        case 0x9001u: case 0x9002u: action(5); break;
        case 0x86u: setReg(ctx, 2, 0x86u); g.st32(0x339B8Cu, 0); break;
        case 0x9003u:
            if (g.ld32(0x339B88u) != 0)
            {
                g.st32(0x339B90u, 1);
                action(4);
            }
            else
                setReg(ctx, 2, 0x340000u);
            break;
        default: // v0 keeps the last constant of the compare chain
            if (code < 0x11u) setReg(ctx, 2, 2);
            else if (code < 0x16u) setReg(ctx, 2, 0x13u);
            else if (code < 0x30u) setReg(ctx, 2, 0x1Cu);
            else if (code <= 0x8000u) setReg(ctx, 2, 0x86u);
            else if (code <= 0x8004u) setReg(ctx, 2, 0x6Fu);
            else if (code < 0x9001u) setReg(ctx, 2, 0x9001u);
            else setReg(ctx, 2, 0x340000u);
            break;
        }
        if (code != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    if (mode == 2)
        g.st32(0x339B88u, 1);
    if (g.ld32(menu + 0x90u) != 0)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x1D6228u, {menu, 0x15u, 0});
        setReg(ctx, 2, 1);
        if (entry != 0)
            g.st32(entry + 0x94u, 1);
        if (const uint32_t handler = g.ld32(menu + 0x94u); handler != 0)
            call(rdram, ctx, runtime, 0x1D65A8u, {menu, handler});
        if (const uint32_t handler = g.ld32(menu + 0x98u); handler != 0)
            call(rdram, ctx, runtime, 0x1D65B8u, {menu, handler});
        g.st32(menu + 0x90u, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t cursor = g.ld32(menu + 0x8Cu);
    if (g.ld32(g.ld32(menu + 0x84u) + cursor * 0x98u) == 0x16u)
    {
        ret(ctx, cursor + 1u);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(menu + 0x88u));
    g.st32(menu + 0x8Cu, cursor + 1u);
    if (static_cast<int32_t>(cursor + 1u) < count)
    {
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 6, cursor); // a2 keeps the cursor
    action(0xDu);
    const uint32_t first = g.ld32(menu + 0x94u);
    g.st32(menu + 0x8Cu, 0);
    if (first != 0)
        call(rdram, ctx, runtime, 0x1D65A8u, {menu, first});
    if (const uint32_t handler = g.ld32(menu + 0x98u); handler != 0)
        call(rdram, ctx, runtime, 0x1D65B8u, {menu, handler});
    int32_t left = static_cast<int32_t>(g.ld32(menu + 0x88u));
    g.st32(menu + 0x90u, 0);
    for (int32_t i = 0; i < left; )
    {
        g.st32(g.ld32(menu + 0x84u) + static_cast<uint32_t>(i) * 0x98u + 0x94u, 0);
        ++i;
        left = static_cast<int32_t>(g.ld32(menu + 0x88u));
        if (i >= left)
        {
            left = 0;
            break;
        }
    }
    g.st32(menu + 0x88u, 0);
    ret(ctx, static_cast<uint32_t>(left)); // the loop test leaves 0, or the count when it was not above 0
}
} // namespace fn_001d5280

// ===== 0x1D5578 StepEventState_1D5578 (was 001d5578_StepEventState_1D5578.cpp) =====
// 0x1D5578 StepEventState_1D5578(obj, event): obj {+0 last event, +4 state, +8 vtable (+0x78 / +0x90 this-offsets,
// +0x7C / +0x94 methods), +0x84 entries (0x98 bytes each: +0 kind, +0x88 slot, +0x94), +0x88 entry count, +0x8C
// current entry, +0x90, +0x94 / +0x98 handles, +0x9C}. busy = 0x1D2E08(obj + 4, &event), which may change the event.
// Event 9 in states 4 and 10..13 marks the current entry's slot in the table at *0x6F8838 with 0xDEADF00D when that
// entry's kind is 0x16 and then drops the event. Then by state (a jump table at 0x6A1230):
// 1: events 2, 9 and 11 call method 0x7C(2) and become 14. 3, 7, 10, 12: event 3 becomes 9 and 9 becomes 8.
// 11: event 3 calls method 0x94(0, 0, 0, 0, 0), clears +0x8C, frees the +0x94 / +0x98 handles (0x1D65A8 / 0x1D65B8),
// clears +0x90 and each entry's +0x94, empties the list and becomes 14. 13: events other than 0, 10, 13, 14 call
// method 0x7C(2) and become 13. Event 6 becomes 2 while *0x6F8830 is 0.
// When not busy the event picks a call of method 0x94 (a jump table at 0x6A1270) with a message from 0x6A1120..
// 0x6A1210 (4 picks 3 or 4 by the state); event 13 also resets the state to 0 and 14 only does that. The event
// ends up in obj+0 and is returned.
// the prologue's saves (s0 / s1 as quadwords, ra), which 0x1D2E08 sees next to the event
// method at vtable+fnOff on obj + (int16)vtable[thisOff]
#include "ps2x_decomp.h"
namespace fn_001d5578 {
PS2X_DECOMP(0x1D5578, StepEventState_1D5578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kSlotTable = 0x6F8838u, kGate = 0x6F8830u, kMsg13 = 0x6F882Cu;
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x40);
    const uint32_t eventAt = f.at(0);
    auto saveQ = [&](uint32_t off, int r)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(f.at(off), q[0]);
        g.st64(f.at(off + 8u), q[1]);
    };
    saveQ(0x30u, 16);
    saveQ(0x20u, 17);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    g.st32(eventAt, arg(ctx, 1));
    call(rdram, ctx, runtime, 0x1D2E08u, {obj + 4u, eventAt});
    const uint64_t busy = reg64(ctx, 2);
    auto event = [&]() { return g.ld32(eventAt); };
    auto setEvent = [&](uint32_t e) { g.st32(eventAt, e); };
    auto method = [&](uint32_t thisOff, uint32_t fnOff, std::initializer_list<uint32_t> rest)
    {
        const uint32_t vt = g.ld32(obj + 8u);
        const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + thisOff))));
        const uint32_t fn = g.ld32(vt + fnOff);
        uint32_t a[6] = {self};
        size_t n = 1;
        for (uint32_t v : rest) a[n++] = v;
        switch (n)
        {
        case 2: call(rdram, ctx, runtime, fn, {a[0], a[1]}); break;
        default: call(rdram, ctx, runtime, fn, {a[0], a[1], a[2], a[3], a[4], a[5]}); break;
        }
    };
    const uint32_t state0 = g.ld32(obj + 4u);
    if (event() == 9 && (state0 - 10u < 4u || state0 == 4))
    {
        const uint32_t entries = g.ld32(obj + 0x84u);
        const uint32_t entry = g.ld32(obj + 0x8Cu) * 0x98u + entries;
        setReg(ctx, 4, entries);
        setReg(ctx, 5, 0x16);
        if (g.ld32(entry) == 0x16)
        {
            const uint32_t table = g.ld32(kSlotTable);
            g.st32(g.ld32(entry + 0x88u) * 0x34u + table - 0x30u, 0xDEADF00Du);
            setReg(ctx, 4, table);
            setReg(ctx, 5, 0x34);
            setReg(ctx, 6, 0x700000u);
            setEvent(0);
        }
    }
    const uint32_t state = g.ld32(obj + 4u);
    switch (state)
    {
    case 1:
    {
        const uint32_t e = event();
        if (e == 2 || e == 9 || e == 11)
        {
            method(0x78u, 0x7Cu, {2});
            setEvent(14);
        }
        break;
    }
    case 3: case 7: case 10: case 12:
        if (event() == 3)
            setEvent(9);
        else if (event() == 9)
            setEvent(8);
        break;
    case 11:
        if (event() == 3)
        {
            method(0x90u, 0x94u, {0, 0, 0, 0, 0});
            g.st32(obj + 0x8Cu, 0);
            if (const uint32_t h = g.ld32(obj + 0x94u))
                call(rdram, ctx, runtime, 0x1D65A8u, {obj, h});
            if (const uint32_t h = g.ld32(obj + 0x98u))
                call(rdram, ctx, runtime, 0x1D65B8u, {obj, h});
            g.st32(obj + 0x90u, 0);
            uint32_t off = 0;
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x88u)); ++i, off += 0x98u)
                g.st32(off + g.ld32(obj + 0x84u) + 0x94u, 0);
            g.st32(obj + 0x88u, 0);
            setEvent(14);
        }
        break;
    case 13:
    {
        const uint32_t e = event();
        if (e != 0 && e != 10 && e != 13 && e != 14)
        {
            method(0x78u, 0x7Cu, {2});
            setEvent(13);
        }
        break;
    }
    default:
        break;
    }
    if (event() == 6 && g.ld32(kGate) == 0)
        setEvent(2);
    uint32_t result = event();
    if (busy == 0)
    {
        const uint32_t e = event();
        if (e < 15u)
        {
            static const uint32_t kMsg[] = {0, 0x6A1120u, 0x6A1138u, 0x6A1150u, 0x6A1168u, 0x6A1180u, 0, 0x6A1198u,
                                            0x6A11B0u, 0x6A11D0u, 0x6A11F0u, 0x6A1210u};
            switch (e)
            {
            case 1: method(0x90u, 0x94u, {kMsg[1], 0, 0, 0, 0}); break;
            case 3: method(0x90u, 0x94u, {kMsg[3], 2, 5, 0, 0}); break;
            case 4:
            {
                const uint32_t s = g.ld32(obj + 4u);
                const bool inMenu = s == 1 || s == 3 || s == 7 || s == 12 || s == 10;
                method(0x90u, 0x94u, {kMsg[4], 2, inMenu ? 3u : 4u, 0, 0});
                break;
            }
            case 2: case 5: case 8: case 9: case 10: case 11:
                method(0x90u, 0x94u, {kMsg[e], 3, 2, 0, 0});
                break;
            case 6: method(0x90u, 0x94u, {g.ld32(kGate), 3, 2, 0, 0}); break;
            case 7: method(0x90u, 0x94u, {kMsg[7], 2, 4, 0, 0}); break;
            case 12: method(0x90u, 0x94u, {g.ld32(obj + 0x9Cu), 2, 1, 0, 0}); break;
            case 13:
                method(0x90u, 0x94u, {g.ld32(kMsg13), 1, 0, 0, 0});
                [[fallthrough]];
            case 14:
                g.st32(obj + 4u, 0);
                setEvent(0);
                break;
            default: // 0
                break;
            }
            result = event();
        }
    }
    g.st32(obj, result);
    setReg(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_001d5578

// ===== 0x1D59F8 OpenNamedSet_1D59F8 (was 001d59f8_OpenNamedSet_1D59F8.cpp) =====
// 0x1D59F8 OpenNamedSet(unused, name, e0, e1, e2, e3): replaces the named set kept at 0x339B94. An old set is
// finished first (Finish_1AE140(set, 0)) and the word cleared. With a name, a new set is made (CreateNamedSet_1AD780(
// name, 0, ...)) and kept, its +0xC4 callback set to 0x1D64C8 (SetFieldC4_1AE3E8), and each non-zero entry
// number e0..e3 adds the entry from the table at 0x339B98 (AddEntry_1AE310(set, table[e], 0)), is stored at
// 0x6F8818 + 4i and sets bit i of the mask at 0x6F8828.
#include "ps2x_decomp.h"
namespace fn_001d59f8 {
PS2X_DECOMP(0x1D59F8, OpenNamedSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    const uint32_t entries[4] = {arg(ctx, 2), arg(ctx, 3), static_cast<uint32_t>(reg64(ctx, 8)), static_cast<uint32_t>(reg64(ctx, 9))};
    const Frame frame(ctx, 0x80);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x50}, {16, 0x70}, {17, 0x60}, {19, 0x40}, {20, 0x30}, {21, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg64(ctx, 17, reg64(ctx, 6));
    setReg64(ctx, 19, reg64(ctx, 7));
    setReg64(ctx, 20, reg64(ctx, 8));
    setReg64(ctx, 21, reg64(ctx, 9));
    setReg64(ctx, 16, reg64(ctx, 5));
    setReg(ctx, 18, 0x340000u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t keptAt = 0x339B94u, table = 0x339B98u, mask = 0x6F8828u;

    const uint32_t old = g.ld32(keptAt);
    setReg(ctx, 4, old);
    if (old != 0)
    {
        setReg(ctx, 5, 0u);
        callAt(0x1AE140u); // Finish_1AE140(set, 0)
    }
    g.st32(keptAt, 0u);
    setReg(ctx, 4, name);
    if (name != 0)
    {
        setReg(ctx, 5, 0u);
        g.st32(frame.at(0u), 0u);
        for (int r = 6; r <= 11; ++r)
            setReg(ctx, r, 0u);
        const uint32_t set = callAt(0x1AD780u); // CreateNamedSet_1AD780(name, 0, ...)
        setReg(ctx, 4, set);
        setReg(ctx, 5, 0x1D64C8u);
        g.st32(keptAt, set);
        callAt(0x1AE3E8u); // SetFieldC4_1AE3E8(set, 0x1D64C8)
        for (uint32_t i = 0; i < 4; ++i)
        {
            const uint32_t e = entries[i];
            setReg(ctx, 2, 0x340000u);
            if (e == 0)
                continue;
            setReg(ctx, 3, e * 4u + table);
            setReg(ctx, 2, table);
            setReg(ctx, 4, g.ld32(keptAt));
            setReg(ctx, 6, 0u);
            setReg(ctx, 5, g.ld32(e * 4u + table));
            callAt(0x1AE310u); // AddEntry_1AE310(set, table[e], 0)
            setReg(ctx, 4, 0x700000u);
            setReg(ctx, 3, 0x700000u);
            g.st32(0x6F8818u + 4u * i, e);
            const uint32_t bits = g.ld32(mask) | (1u << i);
            setReg(ctx, 2, bits);
            g.st32(mask, bits);
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001d59f8

// ===== 0x1D5B98 InitSound_1D5B98 (was 001d5b98_InitSound_1D5B98.cpp) =====
// 0x1D5B98 InitSound_1D5B98(): 0x1F60C0(0x6A0F08, 0, 0x6A0EC0), 0x2F0AA8(0), the word at 0x6F8800 =
// 0x2F0D28(&{2, 2, 0}, 0x6F8700) (the record on the stack: 0x30-byte frame, return address at +0x20), then
// 0x2F0DC8(0x7F); returns 1. (Names are guesses.)
#include "ps2x_decomp.h"
namespace fn_001d5b98 {
PS2X_DECOMP(0x1D5B98, InitSound_1D5B98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F60C0u, {0x6A0F08u, 0u, 0x6A0EC0u});
    call(rdram, ctx, runtime, 0x2F0AA8u, {0u});
    g.st32(f.at(4), 2);
    g.st32(f.at(0), 2);
    g.st32(f.at(8), 0);
    call(rdram, ctx, runtime, 0x2F0D28u, {f.at(0), 0x6F8700u});
    g.st32(0x6F8800u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x2F0DC8u, {0x7Fu});
    ret(ctx, 1);
}
} // namespace fn_001d5b98

// ===== 0x1D5C00 InitTexDict6A12B0 (was 001d5c00_InitTexDict6A12B0.cpp) =====
// 0x1D5C00 InitTexDict6A12B0(obj): 0x1D2C70(obj) (the base class), +8 = 0x6A12B0 (its table); 0x2F0DC8(0x40),
// +0xC = 0x3211B0(0x321210(), 0x41); clears +0x10, +0x14, +0x18, +0x88, +0x8C and the words at 0x6F8838, 0x6F8834;
// +0x84 = a cleared 0x2600-byte block (0x202490(0x2600, 2), 0x3124F4); 0x1D6368(obj); +0x50, +0x54, +0x58 =
// 0xDEADF00D, clears 0x34 bytes at +0x1C, the words at 0x6F8828..0x6F8830 and +0x94..+0x9C. Returns obj (whole
// register). 0x20-byte frame: return address at +0, s0 at +0x10.
#include "ps2x_decomp.h"
namespace fn_001d5c00 {
PS2X_DECOMP(0x1D5C00, InitTexDict6A12B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    call(rdram, ctx, runtime, 0x1D2C70u);
    g.st32(obj + 8u, 0x6A12B0u);
    setReg(ctx, 3, 0x6A12B0u);
    call(rdram, ctx, runtime, 0x2F0DC8u, {0x40u});
    call(rdram, ctx, runtime, 0x321210u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0x41u);
    call(rdram, ctx, runtime, 0x3211B0u);
    g.st32(obj + 0xCu, reg(ctx, 2));
    g.st32(obj + 0x10u, 0);
    g.st32(0x6F8838u, 0);
    g.st32(0x6F8834u, 0);
    for (const uint32_t off : {0x88u, 0x8Cu, 0x14u, 0x18u})
        g.st32(obj + off, 0);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, 0x700000u);
    call(rdram, ctx, runtime, 0x202490u, {0x2600u, 2u});
    const uint32_t block = reg(ctx, 2);
    g.st32(obj + 0x84u, block);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x2600u);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x1D6368u);
    g.st32(obj + 0x58u, 0xDEADF00Du);
    g.st32(obj + 0x50u, 0xDEADF00Du);
    g.st32(obj + 0x54u, 0xDEADF00Du);
    setReg(ctx, 2, 0xDEADF00Du);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x1Cu, 0u, 0x34u});
    g.st32(0x6F882Cu, 0);
    g.st32(0x6F8828u, 0);
    g.st32(0x6F8830u, 0);
    for (const uint32_t off : {0x94u, 0x98u, 0x9Cu})
        g.st32(obj + off, 0);
    std::memcpy(&ctx->r[16], s0, 16);
    setReg(ctx, 3, 0x700000u);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001d5c00

// ===== 0x1D5CE8 Dtor6A12B0 (was 001d5ce8_Dtor6A12B0.cpp) =====
// 0x1D5CE8 Dtor6A12B0(obj, flags): destructor: obj+8 = 0x6A12B0 (its table); frees (0x2022E0) the buffers at obj+0x10
// and obj+0x14 and the shared ones at 0x6F8834 and 0x6F8838 (then 0x6F8834..0x6F883C = 0), then obj+0x84's;
// 0x3211B0(0x321210(), obj+0xC word); 0x2F0DC8(0x7F); then 0x1D2C90(obj, flags) (the base class).
#include "ps2x_decomp.h"
namespace fn_001d5ce8 {
PS2X_DECOMP(0x1D5CE8, Dtor6A12B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x6A12B0u);
    g.st32(obj + 8u, 0x6A12B0u);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x10u)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x14u)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(0x6F8834u)});
    const uint32_t shared = g.ld32(0x6F8838u);
    g.st32(0x6F8834u, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {shared});
    setReg(ctx, 2, 0x700000u);
    g.st32(0x6F8838u, 0);
    g.st32(0x6F883Cu, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x84u)});
    call(rdram, ctx, runtime, 0x321210u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, g.ld32(obj + 0xCu));
    call(rdram, ctx, runtime, 0x3211B0u);
    call(rdram, ctx, runtime, 0x2F0DC8u, {0x7Fu});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1D2C90u);
    retVoid(ctx);
}
} // namespace fn_001d5ce8

// ===== 0x1D5D98 VcallSlot20 (was 001d5d98_VcallSlot20.cpp) =====
// 0x1D5D98 VcallSlot20(obj, ...): calls the virtual function in the slot at +0x20 of obj's table (word at obj+8):
// {s16 this-adjust at +0x20, function at +0x24}, with obj + adjust as this (a2 = the function, as the game leaves it).
#include "ps2x_decomp.h"
namespace fn_001d5d98 {
PS2X_DECOMP(0x1D5D98, VcallSlot20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = g.ld32(obj + 8u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x20u));
    const uint32_t fn = g.ld32(table + 0x24u);
    setReg(ctx, 6, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d5d98

// ===== 0x1D5DC0 VcallSlot28 (was 001d5dc0_VcallSlot28.cpp) =====
// 0x1D5DC0 VcallSlot28(obj, ...): calls the virtual function in the slot at +0x28 of obj's table (word at obj+8):
// {s16 this-adjust at +0x28, function at +0x2C}, with obj + adjust as this (t0 = the table, as the game leaves it).
#include "ps2x_decomp.h"
namespace fn_001d5dc0 {
PS2X_DECOMP(0x1D5DC0, VcallSlot28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = g.ld32(obj + 8u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x28u));
    const uint32_t fn = g.ld32(table + 0x2Cu);
    setReg(ctx, 8, table);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d5dc0

// ===== 0x1D5DE8 SetupTexDictName (was 001d5de8_SetupTexDictName.cpp) =====
// 0x1D5DE8 SetupTexDictName(obj, name): 0x1D65A8(obj, 0x6A0FF8), 0x1D65B8(obj, 0x6A1018), formats 0x6A0FD8 with name
// into a 0x400-byte buffer on the stack (0x313F10; 0x430-byte frame, return address at +0x400, s1 at +0x410, s0 at
// +0x420), then sets five entries with 0x1D6180(obj, kind, text, 0, 0, 0): 1 = name, 3 and 4 = the buffer, 0x14 =
// 0x6A1038, 0x12 = name.
#include "ps2x_decomp.h"
namespace fn_001d5de8 {
PS2X_DECOMP(0x1D5DE8, SetupTexDictName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), name = reg64(ctx, 5);
    Frame f(ctx, 0x430);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x420), s[0]);
    g.st64(f.at(0x428), s[1]);
    g.st64(f.at(0x410), s[2]);
    g.st64(f.at(0x418), s[3]);
    g.st64(f.at(0x400), reg64(ctx, 31));
    setReg64(ctx, 16, obj);
    setReg64(ctx, 17, name);
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, 0x6A0FF8u);
    call(rdram, ctx, runtime, 0x1D65A8u);
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, 0x6A1018u);
    call(rdram, ctx, runtime, 0x1D65B8u);
    setReg(ctx, 4, f.at(0));
    setReg(ctx, 5, 0x6A0FD8u);
    setReg64(ctx, 6, name);
    call(rdram, ctx, runtime, 0x313F10u);
    // One entry: 0x1D6180(obj, kind, text, 0, 0, 0).
    const auto entry = [&](uint32_t kind, uint64_t text)
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, kind);
        setReg64(ctx, 6, text);
        setReg(ctx, 7, 0);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        call(rdram, ctx, runtime, 0x1D6180u);
    };
    entry(1, name);
    entry(3, f.at(0));
    entry(4, f.at(0));
    entry(0x14u, 0x6A1038u);
    entry(0x12u, name);
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
} // namespace fn_001d5de8

// ===== 0x1D5ED8 Call1D62E8Then1D5F08 (was 001d5ed8_Call1D62E8Then1D5F08.cpp) =====
// 0x1D5ED8 Call1D62E8Then1D5F08(obj, ...): 0x1D62E8(obj, ...), then 0x1D5F08(obj, 1).
#include "ps2x_decomp.h"
namespace fn_001d5ed8 {
PS2X_DECOMP(0x1D5ED8, Call1D62E8Then1D5F08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1D62E8u);
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x1D5F08u);
    retVoid(ctx);
}
} // namespace fn_001d5ed8

// ===== 0x1D5F08 SetMode90 (was 001d5f08_SetMode90.cpp) =====
// 0x1D5F08 SetMode90(obj, mode): mode 1 -> obj+0x98 = 0x1D65B8(obj, 0x6A1050); mode 0 -> if obj+0x94 is set,
// 0x1D65A8(obj, it), then if obj+0x98 is set, 0x1D65B8(obj, it); then (every mode) obj+0x90 = mode.
#include "ps2x_decomp.h"
namespace fn_001d5f08 {
PS2X_DECOMP(0x1D5F08, SetMode90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), mode = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 1);
    if (mode == 1)
    {
        call(rdram, ctx, runtime, 0x1D65B8u, {obj, 0x6A1050u});
        g.st32(obj + 0x98u, reg(ctx, 2));
    }
    else
    {
        setReg(ctx, 2, static_cast<int64_t>(mode) < 2 ? 1u : 0u);
        if (mode == 0)
        {
            const uint32_t a = g.ld32(obj + 0x94u);
            setReg(ctx, 5, a);
            if (a != 0)
                call(rdram, ctx, runtime, 0x1D65A8u);
            const uint32_t b = g.ld32(obj + 0x98u);
            setReg(ctx, 5, b);
            if (b != 0)
            {
                setReg64(ctx, 4, obj64);
                call(rdram, ctx, runtime, 0x1D65B8u);
            }
        }
    }
    g.st32(obj + 0x90u, static_cast<uint32_t>(mode));
    retVoid(ctx);
}
} // namespace fn_001d5f08

// ===== 0x1D5F98 Call1F3750Then1D2190 (was 001d5f98_Call1F3750Then1D2190.cpp) =====
// 0x1D5F98 Call1F3750Then1D2190(...): 0x1F3750(...), then 0x1D2190 with the registers as that call left them.
#include "ps2x_decomp.h"
namespace fn_001d5f98 {
PS2X_DECOMP(0x1D5F98, Call1F3750Then1D2190, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F3750u);
    call(rdram, ctx, runtime, 0x1D2190u);
    retVoid(ctx);
}
} // namespace fn_001d5f98

// ===== 0x1D5FC0 Call1F3750Then1D21B0 (was 001d5fc0_Call1F3750Then1D21B0.cpp) =====
// 0x1D5FC0 Call1F3750Then1D21B0(...): 0x1F3750(...), then 0x1D21B0 with the registers as that call left them.
#include "ps2x_decomp.h"
namespace fn_001d5fc0 {
PS2X_DECOMP(0x1D5FC0, Call1F3750Then1D21B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F3750u);
    call(rdram, ctx, runtime, 0x1D21B0u);
    retVoid(ctx);
}
} // namespace fn_001d5fc0

// ===== 0x1D5FE8 DoNothing_1D5FE8 (was 001d5fe8_DoNothing_1D5FE8.cpp) =====
// 0x1D5FE8 DoNothing_1D5FE8(): an empty function (jr ra; nop) that a vtable points at. Leaves every register as it is.
#include "ps2x_decomp.h"
namespace fn_001d5fe8 {
PS2X_DECOMP(0x1D5FE8, DoNothing_1D5FE8, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    retVoid(ctx);
}
} // namespace fn_001d5fe8

// ===== 0x1D5FF0 QueueSaveSteps_1D5FF0 (was 001d5ff0_QueueSaveSteps_1D5FF0.cpp) =====
// 0x1D5FF0 QueueSaveSteps(script, withExtra): queues the steps of a save-data script. The current name
// (Global33EAD0 0x1F3750) is formatted with 0x6A1070 (sprintf 0x313F10), the two globals are swapped with 0
// (SwapGlobal6F882C / 6F8830), and the steps 0x14 (0x6A0F50), 1, 3, 4, 0x16 and, with withExtra, 0x13 (the
// formatted name) are added (AddRecord98_1D6180 with 0, 0, 0). Returns what the last one returned.
#include "ps2x_decomp.h"
namespace fn_001d5ff0 {
PS2X_DECOMP(0x1D5FF0, QueueSaveSteps, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t script = arg(ctx, 0), withExtra = arg(ctx, 1);
    const Frame frame(ctx, 0x430);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x420u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x410u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x400u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x420u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x410u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x400u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto callWith = [&](uint32_t fn, std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
        return callAt(fn);
    };

    const uint32_t name = callAt(0x1F3750u); // Global33EAD0 (script, withExtra)
    callWith(0x313F10u, {sp, 0x6A1070u, name}); // sprintf
    callWith(0x1D65A8u, {script, 0u});          // SwapGlobal6F882C
    callWith(0x1D65B8u, {script, 0u});          // SwapGlobal6F8830
    const uint32_t steps[5][2] = {{0x14u, 0x6A0F50u}, {1u, sp}, {3u, sp}, {4u, sp}, {0x16u, sp}};
    uint32_t last = 0;
    for (const auto &st : steps)
        last = callWith(0x1D6180u, {script, st[0], st[1], 0u, 0u, 0u}); // AddRecord98 (a3, t0, t1 = 0)
    setReg(ctx, 4, script);
    if (withExtra != 0)
        last = callWith(0x1D6180u, {script, 0x13u, sp, 0u, 0u, 0u});
    return finish(last);
}
} // namespace fn_001d5ff0

// ===== 0x1D6100 OnEvent1D6100 (was 001d6100_OnEvent1D6100.cpp) =====
// 0x1D6100 OnEvent1D6100(obj, event): event 2 -> 0x1D6368(obj, 2) then 0x1D5578(obj, 0xE); event 3 -> 0x1D62E8(obj, 3);
// event 5 -> the virtual function in slot 0x68 of obj's table (word at obj+8): {s16 this-adjust, function at +0x6C},
// as fn(obj + adjust, 5); anything else does nothing (v0 = 5).
#include "ps2x_decomp.h"
namespace fn_001d6100 {
PS2X_DECOMP(0x1D6100, OnEvent1D6100, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), event = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    if (event == 2)
    {
        setReg(ctx, 2, 2);
        call(rdram, ctx, runtime, 0x1D6368u);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x1D5578u, {obj, 0xEu});
    }
    else if (event == 3)
    {
        setReg(ctx, 2, 5);
        call(rdram, ctx, runtime, 0x1D62E8u);
    }
    else if (event == 5)
    {
        const uint32_t table = g.ld32(obj + 8u);
        setReg(ctx, 2, table);
        const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x68u));
        const uint32_t fn = g.ld32(table + 0x6Cu);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
        call(rdram, ctx, runtime, fn);
    }
    else
    {
        setReg(ctx, 2, 5);
    }
    retVoid(ctx);
}
} // namespace fn_001d6100

// ===== 0x1D6180 AddRecord98 (was 001d6180_AddRecord98.cpp) =====
// 0x1D6180 AddRecord98(obj, id, name, a, b, c): if obj+0x88 (count) < 64: record = obj+0x84 + count * 0x98 gets
// {id, name (strcpy at +4), +0x84 a, +0x88 b, +0x8C c, +0x94 0}, count += 1, returns the old count; else -1.
// (0x60-byte frame: return address +0, s4..s0 at +0x10..+0x50.)
#include "ps2x_decomp.h"
namespace fn_001d6180 {
PS2X_DECOMP(0x1D6180, AddRecord98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a1 = reg64(ctx, 5), a2 = reg64(ctx, 6);
    const uint32_t o = arg(ctx, 0);
    const uint32_t a = arg(ctx, 3), b = static_cast<uint32_t>(reg64(ctx, 8)), c = static_cast<uint32_t>(reg64(ctx, 9));
    Frame f(ctx, 0x60);
    const int saved[5] = {20, 19, 18, 17, 16};
    for (int k = 0; k < 5; ++k)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[saved[k]], 16);
        g.st64(f.at(0x10u + 0x10u * k), q[0]);
        g.st64(f.at(0x18u + 0x10u * k), q[1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    const uint32_t n = g.ld32(o + 0x88u);
    if (!(static_cast<int32_t>(n) < 0x40))
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t rec = g.ld32(o + 0x84u) + n * 0x98u;
    g.st32(rec, static_cast<uint32_t>(a1));
    setReg64(ctx, 10, a1);
    setReg64(ctx, 5, a2);
    setReg(ctx, 2, n * 0x98u);
    setReg(ctx, 3, 0xFFFFFFFFu);
    setReg(ctx, 4, rec + 4u);
    call(rdram, ctx, runtime, 0x3129C8u);
    g.st32(rec + 0x84u, a);
    g.st32(rec + 0x88u, b);
    g.st32(rec + 0x8Cu, c);
    g.st32(rec + 0x94u, 0);
    const uint32_t old = g.ld32(o + 0x88u);
    g.st32(o + 0x88u, old + 1u);
    ret(ctx, old);
}
} // namespace fn_001d6180

// ===== 0x1D6228 FindRecord98 (was 001d6228_FindRecord98.cpp) =====
// 0x1D6228 FindRecord98(set, id, name): the first of the set's records (count at +0x88, 0x98 bytes each at +0x84)
// whose id (+0) is id (whole register) and, when name is set, whose name (+4) gives strcmp(name, it) == 0; 0 if none.
// (0x80-byte frame: return address +0, s6..s0 at +0x10..+0x70.)
#include "ps2x_decomp.h"
namespace fn_001d6228 {
PS2X_DECOMP(0x1D6228, FindRecord98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRecords = 0x84, kCount = 0x88, kRecordSize = 0x98, kName = 4;
    const uint32_t set = arg(ctx, 0);
    const uint64_t id = reg64(ctx, 5), name = reg64(ctx, 6);
    Frame f(ctx, 0x80);
    const int saved[7] = {22, 21, 20, 19, 18, 17, 16};
    for (int k = 0; k < 7; ++k)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[saved[k]], 16);
        g.st64(f.at(0x10u + 0x10u * k), q[0]);
        g.st64(f.at(0x18u + 0x10u * k), q[1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    uint32_t found = 0;
    if (static_cast<int32_t>(g.ld32(set + kCount)) <= 0)
        return ret(ctx, 0);
    for (int32_t i = 0;;)
    {
        const uint32_t rec = g.ld32(set + kRecords) + static_cast<uint32_t>(i) * kRecordSize;
        if (sext(g.ld32(rec)) == id)
        {
            if (name == 0)
                found = rec;
            else
            {
                setReg64(ctx, 4, name);
                setReg(ctx, 5, rec + kName);
                call(rdram, ctx, runtime, 0x31287Cu);
                if (reg64(ctx, 2) == 0)
                    found = rec;
            }
        }
        ++i;
        if (!(i < static_cast<int32_t>(g.ld32(set + kCount))) || found != 0)
            break;
    }
    ret(ctx, found);
}
} // namespace fn_001d6228

// ===== 0x1D62E8 ResetSlots98 (was 001d62e8_ResetSlots98.cpp) =====
// 0x1D62E8 ResetSlots98(obj): obj+0x8C = 0; 0x1D65A8(obj, obj+0x94) and 0x1D65B8(obj, obj+0x98) when set;
// obj+0x90 = 0; clears +0x94 of each of the obj+0x88 records of 0x98 bytes at obj+0x84.
#include "ps2x_decomp.h"
namespace fn_001d62e8 {
PS2X_DECOMP(0x1D62E8, ResetSlots98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    g.st32(o + 0x8Cu, 0);
    uint32_t x = g.ld32(o + 0x94u);
    if (x != 0)
    {
        setReg(ctx, 5, x);
        call(rdram, ctx, runtime, 0x1D65A8u);
    }
    x = g.ld32(o + 0x98u);
    setReg(ctx, 5, x);
    if (x != 0)
    {
        setReg64(ctx, 4, a0);
        call(rdram, ctx, runtime, 0x1D65B8u);
    }
    int32_t n = static_cast<int32_t>(g.ld32(o + 0x88u));
    g.st32(o + 0x90u, 0);
    if (n <= 0)
        return ret(ctx, static_cast<uint32_t>(n));
    uint32_t off = 0;
    int32_t i = 0;
    do
    {
        const uint32_t b = g.ld32(o + 0x84u);
        ++i;
        g.st32(off + b + 0x94u, 0);
        n = static_cast<int32_t>(g.ld32(o + 0x88u));
        off += 0x98u;
    } while (i < n);
    ret(ctx, 0);
}
} // namespace fn_001d62e8

// ===== 0x1D6368 ClearSlots98 (was 001d6368_ClearSlots98.cpp) =====
// 0x1D6368 ClearSlots98(obj): the same as 0x1D62E8, then obj+0x88 = 0.
#include "ps2x_decomp.h"
namespace fn_001d6368 {
PS2X_DECOMP(0x1D6368, ClearSlots98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    g.st32(o + 0x8Cu, 0);
    uint32_t x = g.ld32(o + 0x94u);
    if (x != 0)
    {
        setReg(ctx, 5, x);
        call(rdram, ctx, runtime, 0x1D65A8u);
    }
    x = g.ld32(o + 0x98u);
    setReg(ctx, 5, x);
    if (x != 0)
    {
        setReg64(ctx, 4, a0);
        call(rdram, ctx, runtime, 0x1D65B8u);
    }
    int32_t n = static_cast<int32_t>(g.ld32(o + 0x88u));
    g.st32(o + 0x90u, 0);
    setReg(ctx, 2, static_cast<uint32_t>(n));
    if (n > 0)
    {
        uint32_t off = 0;
        int32_t i = 0;
        do
        {
            const uint32_t b = g.ld32(o + 0x84u);
            ++i;
            g.st32(off + b + 0x94u, 0);
            n = static_cast<int32_t>(g.ld32(o + 0x88u));
            off += 0x98u;
        } while (i < n);
        setReg(ctx, 2, 0);
    }
    g.st32(o + 0x88u, 0);
    retVoid(ctx);
}
} // namespace fn_001d6368

// ===== 0x1D63F8 FormatWith6A1098 (was 001d63f8_FormatWith6A1098.cpp) =====
// 0x1D63F8 FormatWith6A1098(x, buf): 0x313F10(buf, 0x6A1098 (a format string), x, x) (sprintf-like); returns buf
// (whole register).
#include "ps2x_decomp.h"
namespace fn_001d63f8 {
PS2X_DECOMP(0x1D63F8, FormatWith6A1098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 5), buf = reg64(ctx, 6);
    setReg64(ctx, 6, x);
    setReg64(ctx, 4, buf);
    setReg(ctx, 5, 0x6A1098u);
    setReg64(ctx, 7, x);
    call(rdram, ctx, runtime, 0x313F10u);
    setReg64(ctx, 2, buf);
    retVoid(ctx);
}
} // namespace fn_001d63f8

// ===== 0x1D6438 FormatWith6A1098And339B80 (was 001d6438_FormatWith6A1098And339B80.cpp) =====
// 0x1D6438 FormatWith6A1098And339B80(?, x, buf): 0x313F10(buf, 0x6A1098 (a format string), x, word at 0x339B80) (sprintf-like);
// returns buf (whole register).
#include "ps2x_decomp.h"
namespace fn_001d6438 {
PS2X_DECOMP(0x1D6438, FormatWith6A1098And339B80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 5), buf = reg64(ctx, 6);
    setReg(ctx, 7, g.ld32(0x339B80u));
    setReg64(ctx, 6, x);
    setReg64(ctx, 4, buf);
    setReg(ctx, 5, 0x6A1098u);
    call(rdram, ctx, runtime, 0x313F10u);
    setReg64(ctx, 2, buf);
    retVoid(ctx);
}
} // namespace fn_001d6438

// ===== 0x1D6478 FormatWith6A1098And339B84 (was 001d6478_FormatWith6A1098And339B84.cpp) =====
// 0x1D6478 FormatWith6A1098And339B84(?, x, buf): 0x313F10(buf, 0x6A1098 (a format string), x, word at 0x339B84) (sprintf-like);
// returns buf (whole register).
#include "ps2x_decomp.h"
namespace fn_001d6478 {
PS2X_DECOMP(0x1D6478, FormatWith6A1098And339B84, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 5), buf = reg64(ctx, 6);
    setReg(ctx, 7, g.ld32(0x339B84u));
    setReg64(ctx, 6, x);
    setReg64(ctx, 4, buf);
    setReg(ctx, 5, 0x6A1098u);
    call(rdram, ctx, runtime, 0x313F10u);
    setReg64(ctx, 2, buf);
    retVoid(ctx);
}
} // namespace fn_001d6478

// ===== 0x1D64B8 DoNothing_1D64B8 (was 001d64b8_DoNothing_1D64B8.cpp) =====
// 0x1D64B8 DoNothing(): an empty function (jr ra; nop) that a vtable points at. The 59 instructions the function
// table gives it are this one plus the next functions (0x1D64C0 returning 1, 0x1D64C8, 0x1D6510, 0x1D6550 in their
// own files); only these two instructions belong to it. Leaves every register as it is.
#include "ps2x_decomp.h"
namespace fn_001d64b8 {
PS2X_DECOMP(0x1D64B8, DoNothing, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    retVoid(ctx);
}
} // namespace fn_001d64b8

// ===== 0x1D64C0 Return1_1D64C0 (was 001d64c0_Return1_1D64C0.cpp) =====
// 0x1D64C0 Return1_1D64C0(): returns 1 (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001d64c0 {
PS2X_DECOMP(0x1D64C0, Return1_1D64C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x1u);
}
} // namespace fn_001d64c0

// ===== 0x1D64C8 VcallOf1D2C60Slot88 (was 001d64c8_VcallOf1D2C60Slot88.cpp) =====
// 0x1D64C8 VcallOf1D2C60Slot88(x, ...): obj = 0x1D2C60(x, ...); if found (whole register), calls obj's virtual
// function in the slot at +0x88 of its table (word at obj+8): {s16 this-adjust, function at +0x8C}, as
// fn(obj + adjust, x, obj).
#include "ps2x_decomp.h"
namespace fn_001d64c8 {
PS2X_DECOMP(0x1D64C8, VcallOf1D2C60Slot88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1D2C60u);
    const uint64_t obj = reg64(ctx, 2);
    setReg64(ctx, 6, obj);
    setReg64(ctx, 5, x);
    if (obj == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t table = g.ld32(o + 8u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x88u));
    const uint32_t fn = g.ld32(table + 0x8Cu);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d64c8

// ===== 0x1D6510 VcallSlot90Zeros (was 001d6510_VcallSlot90Zeros.cpp) =====
// 0x1D6510 VcallSlot90Zeros(obj): calls the virtual function in the slot at +0x90 of obj's table (word at obj+8):
// {s16 this-adjust, function at +0x94}, with this = obj + adjust and a1-a3, t0, t1 = 0 (t2 = the table).
#include "ps2x_decomp.h"
namespace fn_001d6510 {
PS2X_DECOMP(0x1D6510, VcallSlot90Zeros, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = g.ld32(obj + 8u);
    for (int r = 5; r <= 9; ++r)
        setReg(ctx, r, 0);
    setReg(ctx, 10, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x90u));
    const uint32_t fn = g.ld32(table + 0x94u);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d6510

// ===== 0x1D6550 VcallSlot78With6F8818 (was 001d6550_VcallSlot78With6F8818.cpp) =====
// 0x1D6550 VcallSlot78With6F8818(obj, i): calls obj's virtual function in the slot at +0x78 of its table (word at
// obj+8): {s16 this-adjust, function at +0x7C}, as fn(obj + adjust, word i of the table at 0x6F8818); then obj+0 = 0
// and the word at 0x6F8828 = 0. v0 is left as 0x700000 (as the game's code leaves it).
#include "ps2x_decomp.h"
namespace fn_001d6550 {
PS2X_DECOMP(0x1D6550, VcallSlot78With6F8818, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 5, g.ld32((arg(ctx, 1) << 2) + 0x6F8818u));
    const uint32_t table = g.ld32(obj + 8u);
    setReg(ctx, 3, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x78u));
    const uint32_t fn = g.ld32(table + 0x7Cu);
    setReg(ctx, 2, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    g.st32(obj, 0);
    g.st32(0x6F8828u, 0);
    ret(ctx, 0x700000u);
}
} // namespace fn_001d6550

// ===== 0x1D65A8 SwapGlobal6F882C (was 001d65a8_SwapGlobal6F882C.cpp) =====
// 0x1D65A8 SwapGlobal6F882C(unused, value): puts value (the 2nd argument) in the word at 0x6F882C and returns what
// was there. SwapGlobal6F8830 (0x1D65B8) is the same for the next word.
#include "ps2x_decomp.h"
namespace fn_001d65a8 {
PS2X_DECOMP(0x1D65A8, SwapGlobal6F882C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t old = g.ld32(0x6F882Cu);
    g.st32(0x6F882Cu, arg(ctx, 1));
    ret(ctx, old);
}
} // namespace fn_001d65a8

// ===== 0x1D65B8 SwapGlobal6F8830 (was 001d65b8_SwapGlobal6F8830.cpp) =====
// 0x1D65B8 SwapGlobal6F8830(unused, value): puts value in the word at 0x6F8830 and returns what was there.
#include "ps2x_decomp.h"
namespace fn_001d65b8 {
PS2X_DECOMP(0x1D65B8, SwapGlobal6F8830, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t old = g.ld32(0x6F8830u);
    g.st32(0x6F8830u, arg(ctx, 1));
    ret(ctx, old);
}
} // namespace fn_001d65b8

// ===== 0x1D65C8 Swap9C_1D65C8 (was 001d65c8_Swap9C_1D65C8.cpp) =====
// 0x1D65C8 Swap9C_1D65C8(obj, value): obj+0x9C = value; returns the old value.
#include "ps2x_decomp.h"
namespace fn_001d65c8 {
PS2X_DECOMP(0x1D65C8, Swap9C_1D65C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t old = g.ld32(obj + 0x9Cu);
    g.st32(obj + 0x9Cu, arg(ctx, 1));
    ret(ctx, old);
}
} // namespace fn_001d65c8

// ===== 0x1D65D8 Field28Address_1D65D8 (was 001d65d8_Field28Address_1D65D8.cpp) =====
// 0x1D65D8 Field28Address_1D65D8(obj): returns the address obj + 0x28.
#include "ps2x_decomp.h"
namespace fn_001d65d8 {
PS2X_DECOMP(0x1D65D8, Field28Address_1D65D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, arg(ctx, 0) + 0x28u);
}
} // namespace fn_001d65d8

// ===== 0x1D65E8 SetDword0A4 (was 001d65e8_SetDword0A4.cpp) =====
// 0x1D65E8 SetDword0A4(obj): the 64-bit word at p = 0xA4; returns 1.
#include "ps2x_decomp.h"
namespace fn_001d65e8 {
PS2X_DECOMP(0x1D65E8, SetDword0A4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st64(obj, 0xA4ull);
    ret(ctx, 1);
}
} // namespace fn_001d65e8

// ===== 0x1D65F8 GetWord_6F883C (was 001d65f8_GetWord_6F883C.cpp) =====
// 0x1D65F8 GetWord_6F883C(): the word at 0x6F883C.
#include "ps2x_decomp.h"
namespace fn_001d65f8 {
PS2X_DECOMP(0x1D65F8, GetWord_6F883C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x6F883Cu));
}
} // namespace fn_001d65f8

// ===== 0x1D6610 FindEntry6F8838 (was 001d6610_FindEntry6F8838.cpp) =====
// 0x1D6610 FindEntry6F8838(name, found): *found = 0; looks for name among the entries (count in the word at 0x6F883C;
// entry i's name from 0x1D66F8(i), compared with 0x31287C); on a hit takes record i (0x34 bytes each from the word at
// 0x6F8838) and, unless its +8 is 0xDEADF00D, sets *found = 1 when 0x1D3380(record+0xC, 0x28) equals +8. Returns
// record+0xC (0 when no name matched). 0x70-byte frame: return address at +0, s5..s0 at +0x10..+0x60.
#include "ps2x_decomp.h"
namespace fn_001d6610 {
PS2X_DECOMP(0x1D6610, FindEntry6F8838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4), found64 = reg64(ctx, 5);
    const uint32_t found = static_cast<uint32_t>(found64);
    Frame f(ctx, 0x70);
    uint64_t s[12];
    std::memcpy(s, &ctx->r[16], 96);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(0x60u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x68u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 21, found64);
    setReg64(ctx, 19, name);
    setReg(ctx, 17, 0);
    setReg(ctx, 20, 0);
    setReg(ctx, 18, 0x700000u);
    g.st32(found, 0);
    int32_t i = 0;
    for (;;)
    {
        setReg(ctx, 16, static_cast<uint32_t>(i));
        const int32_t count = static_cast<int32_t>(g.ld32(0x6F883Cu));
        if (i >= count)
        {
            std::memcpy(&ctx->r[16], s, 96);
            setReg(ctx, 2, 0);
            return retVoid(ctx);
        }
        call(rdram, ctx, runtime, 0x1D66F8u, {static_cast<uint32_t>(i)});
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, name);
        call(rdram, ctx, runtime, 0x31287Cu);
        if (reg64(ctx, 2) == 0)
            break;
        ++i;
    }
    const uint32_t record = g.ld32(0x6F8838u) + static_cast<uint32_t>(i) * 0x34u;
    const uint32_t result = record + 0xCu;
    setReg(ctx, 3, static_cast<uint32_t>(i) * 0x34u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 2, result);
    if (record != 0)
    {
        const uint32_t check = g.ld32(record + 8u);
        setReg(ctx, 3, check);
        setReg(ctx, 4, result);
        if (check != 0xDEADF00Du)
        {
            call(rdram, ctx, runtime, 0x1D3380u, {result, 0x28u});
            const uint64_t crc = reg64(ctx, 2);
            setReg(ctx, 3, g.ld32(record + 8u));
            if (sext(g.ld32(record + 8u)) == crc)
            {
                g.st32(found, 1);
            }
        }
    }
    std::memcpy(&ctx->r[16], s, 96);
    setReg(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_001d6610

// ===== 0x1D66F8 Entry38Plus18 (was 001d66f8_Entry38Plus18.cpp) =====
// 0x1D66F8 Entry38Plus18(i): &(table at word 0x6F8834)[i] + 0x18, entries 0x38 bytes.
#include "ps2x_decomp.h"
namespace fn_001d66f8 {
PS2X_DECOMP(0x1D66F8, Entry38Plus18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    ret(ctx, g.ld32(0x6F8834u) + i * 0x38u + 0x18u);
}
} // namespace fn_001d66f8

// ===== 0x1D6718 LoadChunks6F8840 (was 001d6718_LoadChunks6F8840.cpp) =====
// 0x1D6718 LoadChunks6F8840(obj, data): 0x13BF68(obj+0x40), 0x187F28(obj, data); then walks data's chunks of the kind
// in the word at 0x6F8840 (iterator on the stack: 0x1FC700(&it, data, kind) to start, 0x1FC320(&it, 1) for the next;
// 0x40-byte frame, return address at +0x10, s1 at +0x20, s0 at +0x30; it stops at a record whose size word is 0).
// For each record whose +4 is 0, obj+0x84 = 0x206D58(record+8, 0). At the end obj+0 = obj+0x80 + 0x10 and
// 0x188410(obj).
#include "ps2x_decomp.h"
namespace fn_001d6718 {
PS2X_DECOMP(0x1D6718, LoadChunks6F8840, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), data = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 16, data);
    setReg64(ctx, 17, obj64);
    call(rdram, ctx, runtime, 0x13BF68u, {obj + 0x40u});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, data);
    call(rdram, ctx, runtime, 0x187F28u);
    setReg64(ctx, 5, data);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 4, f.at(0));
    setReg(ctx, 6, g.ld32(0x6F8840u));
    call(rdram, ctx, runtime, 0x1FC700u);
    uint32_t rec = g.ld32(f.at(0));
    setReg(ctx, 3, rec);
    if (g.ld32(rec) != 0)
    {
        do
        {
            setReg(ctx, 4, rec);
            setReg(ctx, 3, rec);
            if (g.ld32(rec + 4u) == 0)
            {
                call(rdram, ctx, runtime, 0x206D58u, {rec + 8u, 0u});
                g.st32(obj + 0x84u, reg(ctx, 2));
            }
            rec = g.ld32(f.at(0));
            const uint32_t size = g.ld32(rec);
            g.st32(f.at(0), rec + size);
            setReg(ctx, 2, size);
            setReg(ctx, 3, rec + size);
            call(rdram, ctx, runtime, 0x1FC320u, {f.at(0), 1u});
            rec = g.ld32(f.at(0));
            setReg(ctx, 2, rec);
            setReg(ctx, 3, g.ld32(rec));
        } while (g.ld32(rec) != 0);
    }
    const uint32_t base = g.ld32(obj + 0x80u) + 0x10u;
    g.st32(obj, base);
    setReg(ctx, 2, base);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x188410u);
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
} // namespace fn_001d6718

// ===== 0x1D67E0 Toggle6F8848Timer (was 001d67e0_Toggle6F8848Timer.cpp) =====
// 0x1D67E0 Toggle6F8848Timer(on, key): only when key is 0xFFFF (else returns 0xFFFF and does nothing). If on:
// 0x6F8840 = 0x1FC9A8(0x6A1478), then 0x1FE1A8(0x6F8848, 0x6A1478, 0x1D6858, 0x90) (starts it with the handler at
// 0x1D6858); if not, 0x1FD730(0x6F8848, 2) (stops it).
#include "ps2x_decomp.h"
namespace fn_001d67e0 {
PS2X_DECOMP(0x1D67E0, Toggle6F8848Timer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x6A1478u});
        g.st32(0x6F8840u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8848u, 0x6A1478u, 0x1D6858u, 0x90u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6F8848u, 2u});
    }
    retVoid(ctx);
}
} // namespace fn_001d67e0

// ===== 0x1D6858 New1D68A8Plus44 (was 001d6858_New1D68A8Plus44.cpp) =====
// 0x1D6858 New1D68A8Plus44(arg): obj = 0x1D68A8(0x2023C0(0x90, 2), arg) (allocates 0x90 bytes and builds the
// object); returns obj + 0x44, or 0 when obj is 0 (whole register).
#include "ps2x_decomp.h"
namespace fn_001d6858 {
PS2X_DECOMP(0x1D6858, New1D68A8Plus44, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2023C0u, {0x90u, 2u});
    setReg64(ctx, 5, a);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1D68A8u);
    const uint64_t obj = reg64(ctx, 2);
    setReg64(ctx, 2, obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x44u));
    retVoid(ctx);
}
} // namespace fn_001d6858

// ===== 0x1D68A0 Return3_1D68A0 (was 001d68a0_Return3_1D68A0.cpp) =====
// 0x1D68A0 Return3_1D68A0(): returns 3 (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001d68a0 {
PS2X_DECOMP(0x1D68A0, Return3_1D68A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x3u);
}
} // namespace fn_001d68a0

// ===== 0x1D68A8 Ctor6A13C0 (was 001d68a8_Ctor6A13C0.cpp) =====
// 0x1D68A8 Ctor6A13C0(obj, ...): constructor: 0x1882E8(obj, ...) (the base class), 0x13C168(obj + 0x40); then the
// tables obj+0x7C = 0x6A13C0, obj+0x74 = 0x6A13E0, obj+0x30 = 0x6A1428, and obj+0x84 = 0. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001d68a8 {
PS2X_DECOMP(0x1D68A8, Ctor6A13C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    call(rdram, ctx, runtime, 0x1882E8u);
    call(rdram, ctx, runtime, 0x13C168u, {obj + 0x40u});
    g.st32(obj + 0x7Cu, 0x6A13C0u);
    g.st32(obj + 0x74u, 0x6A13E0u);
    g.st32(obj + 0x30u, 0x6A1428u);
    g.st32(obj + 0x84u, 0);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001d68a8

// ===== 0x1D6900 Dtor6A13C0 (was 001d6900_Dtor6A13C0.cpp) =====
// 0x1D6900 Dtor6A13C0(obj, flags): destructor: obj+0x7C = 0x6A13C0, obj+0x74 = 0x6A13E0, obj+0x30 = 0x6A1428 (its
// tables); 0x188438(obj, flags, 0x6A1428); if obj+0x84 is set, 0x202350(it) (frees it); 0x13C210(obj+0x40, 0); then
// 0x188358(obj, flags) (the base class).
#include "ps2x_decomp.h"
namespace fn_001d6900 {
PS2X_DECOMP(0x1D6900, Dtor6A13C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x6A13C0u);
    setReg(ctx, 3, 0x6A13E0u);
    setReg(ctx, 6, 0x6A1428u);
    g.st32(obj + 0x7Cu, 0x6A13C0u);
    g.st32(obj + 0x74u, 0x6A13E0u);
    g.st32(obj + 0x30u, 0x6A1428u);
    call(rdram, ctx, runtime, 0x188438u);
    const uint32_t buf = g.ld32(obj + 0x84u);
    setReg(ctx, 4, buf);
    if (buf != 0)
        call(rdram, ctx, runtime, 0x202350u);
    call(rdram, ctx, runtime, 0x13C210u, {obj + 0x40u, 0u});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x188358u);
    retVoid(ctx);
}
} // namespace fn_001d6900

// ===== 0x1D6980 Call13C2F0At40 (was 001d6980_Call13C2F0At40.cpp) =====
// 0x1D6980 Call13C2F0At40(obj, ...): 0x13C2F0(obj + 0x40, ...).
#include "ps2x_decomp.h"
namespace fn_001d6980 {
PS2X_DECOMP(0x1D6980, Call13C2F0At40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 4, arg(ctx, 0) + 0x40u);
    call(rdram, ctx, runtime, 0x13C2F0u);
    retVoid(ctx);
}
} // namespace fn_001d6980

// ===== 0x1D69A0 Call1D6A10 (was 001d69a0_Call1D6A10.cpp) =====
// 0x1D69A0 Call1D6A10(...): passes its arguments on to 0x1D6A10.
#include "ps2x_decomp.h"
namespace fn_001d69a0 {
PS2X_DECOMP(0x1D69A0, Call1D6A10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D6A10u);
    retVoid(ctx);
}
} // namespace fn_001d69a0

// ===== 0x1D69C0 SendPending6B46C8 (was 001d69c0_SendPending6B46C8.cpp) =====
// 0x1D69C0 SendPending6B46C8(): if the object at 0x6B46C8 is not the one at 0x701A70 and its first word is set,
// 0x1FF460(&{obj, &flag}, obj) with flag = 1 (both on the stack: 0x30-byte frame, the record at +0, flag at +0x10,
// return address at +0x20). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d69c0 {
PS2X_DECOMP(0x1D69C0, SendPending6B46C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    const uint32_t obj = g.ld32(0x6B46C8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 4, 1);
    setReg(ctx, 2, none);
    g.st64(f.at(0x20), reg64(ctx, 31));
    setReg(ctx, 3, f.at(0x10));
    g.st32(f.at(0x10), 1);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), f.at(0x10));
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    ret(ctx, 0);
}
} // namespace fn_001d69c0

// ===== 0x1D6A10 Call1D3308_1D69C0 (was 001d6a10_Call1D3308_1D69C0.cpp) =====
// 0x1D6A10 Call1D3308_1D69C0(obj): 0x1D3308(obj+0x84, 0x1D69C0).
#include "ps2x_decomp.h"
namespace fn_001d6a10 {
PS2X_DECOMP(0x1D6A10, Call1D3308_1D69C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1D3308u, {g.ld32(arg(ctx, 0) + 0x84u), 0x1D69C0u});
    retVoid(ctx);
}
} // namespace fn_001d6a10

// ===== 0x1D6A38 Call1D67E0On (was 001d6a38_Call1D67E0On.cpp) =====
// 0x1D6A38 Call1D67E0On(): 0x1D67E0(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d6a38 {
PS2X_DECOMP(0x1D6A38, Call1D67E0On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D67E0u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d6a38

// ===== 0x1D6A58 Call1D67E0Off (was 001d6a58_Call1D67E0Off.cpp) =====
// 0x1D6A58 Call1D67E0Off(): 0x1D67E0(0, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d6a58 {
PS2X_DECOMP(0x1D6A58, Call1D67E0Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D67E0u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d6a58

// ===== 0x1D6A78 SelectSet6F8878 (was 001d6a78_SelectSet6F8878.cpp) =====
// 0x1D6A78 SelectSet6F8878(): releases the handles in the words at 0x6F8860 and 0x6CBDE8 (when one is not the empty
// handle in the word at 0x701A70 and its first word is set: 0x1FF460(&{handle, 0}) on the stack; 0x30-byte frame,
// return address at +0x10, s0 at +0x20), copies the words at 0x6F8878, +8, +0x10 to 0x6F88B8, 0x6F88C0, 0x6F88C8, sets
// the word at 0x339CE0 to 1 and the word at 0x339CE8 to 0. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d6a78 {
PS2X_DECOMP(0x1D6A78, SelectSet6F8878, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 16, 0x700000u);
    // Releases one handle unless it is the empty handle or already released; v0 ends as `after` (delay slot).
    const auto release = [&](uint32_t handleAddr, uint32_t after)
    {
        const uint32_t empty = g.ld32(0x701A70u);
        const uint32_t handle = g.ld32(handleAddr);
        setReg(ctx, 3, empty);
        setReg(ctx, 4, handle);
        if (handle == empty)
            return;
        const uint32_t first = g.ld32(handle);
        setReg(ctx, 2, after);
        if (first == 0)
            return;
        g.st32(f.at(0), handle);
        g.st32(f.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    };
    setReg(ctx, 2, 0x700000u);
    release(0x6F8860u, 0x6D0000u);
    setReg(ctx, 2, 0x6D0000u);
    release(0x6CBDE8u, 0x700000u);
    g.st32(0x6F88B8u, g.ld32(0x6F8878u));
    g.st32(0x6F88C0u, g.ld32(0x6F8878u + 8));
    g.st32(0x6F88C8u, g.ld32(0x6F8878u + 0x10));
    g.st32(0x339CE0u, 1);
    g.st32(0x339CE8u, 0);
    std::memcpy(&ctx->r[16], s0, 16);
    setReg(ctx, 3, 0x340000u);
    ret(ctx, 1u);
}
} // namespace fn_001d6a78

// ===== 0x1D6B40 SelectSet6F8890 (was 001d6b40_SelectSet6F8890.cpp) =====
// 0x1D6B40 SelectSet6F8890(): releases the handles in the words at 0x6F8868 and 0x6CBDE0 (when one is not the empty
// handle in the word at 0x701A70 and its first word is set: 0x1FF460(&{handle, 0}) on the stack; 0x30-byte frame,
// return address at +0x10, s0 at +0x20), copies the words at 0x6F8890, +8, +0x10 to 0x6F88B8, 0x6F88C0, 0x6F88C8, sets
// the word at 0x339CE8 to 1 and the word at 0x339CE0 to 0. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d6b40 {
PS2X_DECOMP(0x1D6B40, SelectSet6F8890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 16, 0x700000u);
    // Releases one handle unless it is the empty handle or already released; v0 ends as `after` (delay slot).
    const auto release = [&](uint32_t handleAddr, uint32_t after)
    {
        const uint32_t empty = g.ld32(0x701A70u);
        const uint32_t handle = g.ld32(handleAddr);
        setReg(ctx, 3, empty);
        setReg(ctx, 4, handle);
        if (handle == empty)
            return;
        const uint32_t first = g.ld32(handle);
        setReg(ctx, 2, after);
        if (first == 0)
            return;
        g.st32(f.at(0), handle);
        g.st32(f.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    };
    setReg(ctx, 2, 0x700000u);
    release(0x6F8868u, 0x6D0000u);
    setReg(ctx, 2, 0x6D0000u);
    release(0x6CBDE0u, 0x700000u);
    g.st32(0x6F88B8u, g.ld32(0x6F8890u));
    g.st32(0x6F88C0u, g.ld32(0x6F8890u + 8));
    g.st32(0x6F88C8u, g.ld32(0x6F8890u + 0x10));
    g.st32(0x339CE8u, 1);
    g.st32(0x339CE0u, 0);
    std::memcpy(&ctx->r[16], s0, 16);
    setReg(ctx, 3, 0x340000u);
    ret(ctx, 1u);
}
} // namespace fn_001d6b40

// ===== 0x1D6C08 StepFrame_1D6C08 (was 001d6c08_StepFrame_1D6C08.cpp) =====
// 0x1D6C08 StepFrame(): runs one game frame's timing and updates. Nothing unless [0x339C80] is set. After flushing the
// scratch packet (0x22F4F8) it switches to the wanted set [0x339CEC] when it differs from [0x339CE8] (0: 0x1D6A78,
// 1: 0x1D6B40, 2: releases the handle [0x6F8870] and empties the three handles 0x6F88B8 / C0 / C8 to [0x701A70]).
// The timer base 0x6F8850 starts at the first frame (GetTimer0TicksSafe 0x327C60). With the timing block of
// Addr6F8948 0x1D8030, set 1 is chosen when ReturnTrue 0x203480 or StartStream_184CA0 on [0x338A30] fails; [0x339C70]
// is cleared, the entries released (0x1FF0E8), and the block's +0x10 takes [0x339CE0]. The ticks since the last frame
// (FloatDiSf 0x1F6B40, the unsigned way) times 6.78e-9 give dt in +0 and +4 (handle C0's +4 points at the block).
// None: done. Two or more: the frame rate goes into [0x339C84] and the 16-entry ring 0x339C88. Then +4 is clamped to
// 1/60..0.1, averaged over the ring 0x339CF0 when [0x339C6C] is set, and +8 is +4 times the speed [0x339CDC] (moving
// from [0x339CCC] to [0x339CD0] at the rate [0x339CD8]) times FadeFactor 0x185BE8 of the stream (1 without), +0x28
// the speed. The percentage [0x339C7C] (5..200, nudged off 1 and 4 mod 5) scales +4 / +8, and 1.2 more when
// [0x338838]. When [0x339C78] is set the step is split into up to +8 / 0.05 + 1 parts (+0x20, +0x24): each part
// releases handle B8, flushes the queue on the first (FlushQueue_149500, +0 * parts), updates the windows
// (0x1ADDB0, +4), releases handle C0, updates [0x338BC4] when [0x339CE0] (Update_1992D0, +8), releases handle C8
// and the entries and runs 0x1FF298 on 0x701A80. Returns what the last call returned (f0 the restored +8).
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
#include "upper_fpu.h"
namespace fn_001d6c08 {
PS2X_DECOMP(0x1D6C08, StepFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{16, 0xB0}, {17, 0xA0}, {18, 0x90}, {19, 0x80}, {20, 0x70},
                              {21, 0x60}, {22, 0x50}, {23, 0x40}, {30, 0x30}, {31, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xC0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xC0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kEmpty = 0x701A70u, kCur = 0x339CE8u, kWant = 0x339CECu, kStream = 0x338A30u;
    constexpr uint32_t kRelease = 0x1FF460u, kSet1 = 0x1D6B40u, kTimer = 0x327C60u, kReleaseAll = 0x1FF0E8u;
    constexpr uint32_t kBase = 0x6F8850u, kH8 = 0x6F88B8u, kH0 = 0x6F88C0u, kHC = 0x6F88C8u, kSpeed = 0x339CDCu;
    constexpr uint32_t kPercent = 0x339C7Cu;
    // releases the handle at h unless it is the empty one or holds nothing (a0 = h)
    const auto release = [&](uint32_t h) {
        setReg(ctx, 4, h);
        const uint32_t v = g.ld32(h);
        if (v != g.ld32(kEmpty) && g.ld32(v) != 0)
            callAt(kRelease); // NotifyAndRelease
    };

    if (g.ld32(0x339C80u) == 0)
        return finish(0x340000u);
    callAt(0x22F4F8u); // FlushScratchPacket22F4F8
    const uint32_t want = g.ld32(kWant);
    setReg(ctx, 4, want);
    if (g.ld32(kCur) != want)
    {
        if (want == 1u)
            callAt(kSet1); // SelectSet6F8890
        else if (want == 0u)
            callAt(0x1D6A78u); // SelectSet6F8878
        else if (want == 2u)
        {
            const uint32_t h = g.ld32(0x6F8870u);
            setReg(ctx, 4, h);
            if (h != g.ld32(kEmpty) && g.ld32(h) != 0)
            {
                g.st32(sp, h);
                g.st32(sp + 4u, 0u);
                setReg(ctx, 4, sp);
                callAt(kRelease);
            }
            const uint32_t empty = g.ld32(kEmpty);
            g.st32(kHC, empty);
            g.st32(kH8, empty);
            g.st32(kCur, 2u);
            g.st32(kH0, empty);
            g.st32(0x339CE0u, 0u);
            setReg(ctx, 6, 0x700000u);
            setReg(ctx, 7, 0x340000u);
            setReg(ctx, 4, 0x700000u);
            setReg(ctx, 5, 2u);
        }
    }
    if (g.ld32(0x6F8858u) == 0) // the first frame
    {
        callAt(kTimer);
        g.st32(kBase, static_cast<uint32_t>(reg64(ctx, 2)));
        g.st32(kBase + 4u, static_cast<uint32_t>(reg64(ctx, 2) >> 32));
        g.st32(0x6F8858u, 1u);
    }
    const uint32_t block = callAt(0x1D8030u); // Addr6F8948
    if (callAt(0x203480u) == 0 && g.ld32(kCur) != 1u) // ReturnTrue
        callAt(kSet1);
    const uint32_t stream = g.ld32(kStream);
    setReg(ctx, 4, stream);
    const uint32_t started = stream == 0 ? 1u : callAt(0x184CA0u); // StartStream_184CA0
    if (started == 0 && g.ld32(kCur) != 1u)
        callAt(kSet1);
    if (g.ld32(0x339C70u) != 0)
        g.st32(0x339C70u, 0u);
    callAt(kReleaseAll); // ReleaseAllEntries_702898
    g.st32(block + 0x10u, g.ld32(0x339CE0u));
    callAt(kTimer);
    const uint64_t now = reg64(ctx, 2);
    const uint64_t before = static_cast<uint64_t>(g.ld32(kBase)) | static_cast<uint64_t>(g.ld32(kBase + 4u)) << 32;
    g.st32(kBase, static_cast<uint32_t>(now));
    g.st32(kBase + 4u, static_cast<uint32_t>(now >> 32));
    const uint64_t ticks = now - before;
    // PS2RECOMP-QUIRK: add.s / mul.s / div.s (by zero) / c.lt.s / c.le.s / cvt.s.w / cvt.w.s with host float rules
    float t;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on the 64-bit tick count tests only its low 32 bits, as the recompiler emits it
    if (br64(ticks) >= 0)
    {
        setReg64(ctx, 4, ticks);
        callAt(0x1F6B40u); // FloatDiSf
        t = ctx->f[0];
    }
    else
    {
        setReg64(ctx, 4, (ticks >> 1) | (ticks & 1u));
        callAt(0x1F6B40u);
        t = add_s(ctx->f[0], ctx->f[0]);
    }
    const float dt = mul_s(t, std::bit_cast<float>(0x31E90453u));
    ctx->f[0] = dt;
    g.stf(block, dt);
    g.stf(block + 4u, dt);
    g.st32(kH0 + 4u, block);
    if (ticks >= 2u) // the frame rate
    {
        setReg(ctx, 5, 0x340000u);
        const uint32_t slot = g.ld32(0x339CC8u);
        setReg(ctx, 6, 0x340000u);
        setReg(ctx, 4, slot * 4u + 0x339C88u);
        g.st32(0x339C84u, static_cast<uint32_t>(cvtws(div_s(1.0f, g.ldf(block)))));
        g.st32(0x339CC8u, (slot + 1u) & 0xFu);
        g.stf(slot * 4u + 0x339C88u, div_s(1.0f, g.ldf(block)));
    }
    else if (ticks == 0)
        return finish(kH0);
    if (lt_s(g.ldf(block + 4u), std::bit_cast<float>(0x3C888889u)))
        g.stf(block + 4u, std::bit_cast<float>(0x3C888889u));
    if (lt_s(std::bit_cast<float>(0x3DCCCCCDu), g.ldf(block + 4u)))
        g.stf(block + 4u, std::bit_cast<float>(0x3DCCCCCDu));
    setReg(ctx, 7, 0x340000u);
    if (g.ld32(0x339C6Cu) != 0) // averaged over the last 16
    {
        setReg(ctx, 5, 0x340000u);
        const uint32_t slot = g.ld32(0x339D30u);
        setReg(ctx, 4, (slot + 1u) & 0xFu);
        g.stf(slot * 4u + 0x339CF0u, g.ldf(block + 4u));
        g.st32(0x339D30u, (slot + 1u) & 0xFu);
        float sum = 0.0f;
        for (uint32_t k = 0; k < 16u; ++k)
            sum = add_s(sum, g.ldf(0x339CF0u + 4u * k));
        setReg(ctx, 6, 0x339CF0u + 0x40u);
        g.stf(block + 4u, mul_s(sum, 0.0625f));
    }
    const float rate = g.ldf(0x339CD8u);
    if (lt_s(0.0f, rate)) // the speed moves on
    {
        setReg(ctx, 4, 0x340000u);
        const float at = add_s(g.ldf(0x339CD4u), mul_s(g.ldf(block + 4u), rate));
        g.stf(0x339CD4u, at);
        if (le_s(1.0f, at))
        {
            g.stf(0x339CD8u, 0.0f);
            g.stf(0x339CD4u, 1.0f);
        }
        const float from = g.ldf(0x339CCCu);
        g.stf(kSpeed, add_s(mul_s(sub_s(g.ldf(0x339CD0u), from), g.ldf(0x339CD4u)), from));
    }
    g.stf(block + 8u, mul_s(g.ldf(block + 4u), g.ldf(kSpeed)));
    const uint32_t stream2 = g.ld32(kStream);
    setReg(ctx, 4, stream2);
    float fade = 1.0f;
    if (stream2 != 0)
    {
        callAt(0x185BE8u); // FadeFactor
        fade = ctx->f[0];
    }
    setReg(ctx, 4, 5u);
    setReg(ctx, 5, 1u);
    g.stf(block + 8u, mul_s(g.ldf(block + 8u), fade));
    g.stf(block + 0x28u, g.ldf(kSpeed));
    // the percentage, kept off 1 and 4 mod 5 and within 5..200
    {
        const int32_t p = static_cast<int32_t>(g.ld32(kPercent));
        const int32_t rem = p % 5;
        ctx->lo = sext(static_cast<uint32_t>(p / 5));
        ctx->hi = sext(static_cast<uint32_t>(rem));
        if (rem == 1)
            g.st32(kPercent, static_cast<uint32_t>(p + 4));
        if (rem == 4)
            g.st32(kPercent, g.ld32(kPercent) - 4u);
        if (static_cast<int32_t>(g.ld32(kPercent)) < 5)
            g.st32(kPercent, 5u);
        if (!(static_cast<int32_t>(g.ld32(kPercent)) < 201))
            g.st32(kPercent, 200u);
    }
    const float pct = div_s(cvtsw(static_cast<int32_t>(g.ld32(kPercent))), 100.0f);
    float step = mul_s(g.ldf(block + 4u), pct), move = mul_s(g.ldf(block + 8u), pct);
    g.stf(block + 4u, step);
    g.stf(block + 8u, move);
    if (g.ld32(0x338838u) != 0)
    {
        g.stf(block + 4u, mul_s(step, std::bit_cast<float>(0x3F99999Au)));
        g.stf(block + 8u, mul_s(move, std::bit_cast<float>(0x3F99999Au)));
    }
    int32_t parts = 1;
    if (g.ld32(0x339C78u) != 0)
    {
        parts = cvtws(div_s(g.ldf(block + 8u), std::bit_cast<float>(0x3D4CCCCDu))) + 1;
        if (!(1 < parts))
            parts = 1;
    }
    const float n = cvtsw(parts);
    const float m = div_s(g.ldf(block + 8u), n), s = div_s(g.ldf(block + 4u), n), d = div_s(g.ldf(block), n);
    g.st32(block + 0x18u, 1u);
    g.st32(block + 0x1Cu, 0u);
    g.st32(block + 0x20u, static_cast<uint32_t>(parts));
    g.stf(block + 0x24u, n);
    g.stf(block + 8u, m);
    g.stf(block + 4u, s);
    g.stf(block, d);
    uint32_t v0 = 0;
    for (int32_t left = parts; left != 0;)
    {
        if (left == 1)
            g.st32(block + 0x1Cu, 1u);
        release(kH8);
        if (g.ld32(block + 0x18u) != 0)
        {
            ctx->f[12] = mul_s(g.ldf(block), n);
            callAt(0x149500u); // FlushQueue_149500
        }
        ctx->f[12] = g.ldf(block + 4u);
        callAt(0x1ADDB0u); // UpdateWindows_1ADDB0
        release(kH0);
        setReg(ctx, 4, g.ld32(0x338BC4u));
        if (g.ld32(0x339CE0u) != 0)
        {
            ctx->f[12] = g.ldf(block + 8u);
            callAt(0x1992D0u); // Update_1992D0
        }
        release(kHC);
        callAt(kReleaseAll);
        --left;
        setReg(ctx, 4, 0x701A80u);
        v0 = callAt(0x1FF298u);
        g.st32(block + 0x18u, 0u);
    }
    ctx->f[0] = mul_s(g.ldf(block + 8u), n);
    g.stf(block + 8u, ctx->f[0]);
    g.stf(block + 4u, mul_s(g.ldf(block + 4u), n));
    g.stf(block, mul_s(g.ldf(block), n));
    return finish(v0);
}
} // namespace fn_001d6c08

// ===== 0x1D72B8 LoadSounds_1D72B8 (was 001d72b8_LoadSounds_1D72B8.cpp) =====
// 0x1D72B8 LoadSounds_1D72B8(): registers the eleven sound slots 0x6F8860.. (8 bytes apart) with their names from
// 0x6A14E8.. through 0x1FE690(slot, name, bank); slots 4 and 7 use the bank 0x6A1558, the others none.
#include "ps2x_decomp.h"
namespace fn_001d72b8 {
PS2X_DECOMP(0x1D72B8, LoadSounds_1D72B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    static const uint32_t kNames[11] = {0x6A14E8u, 0x6A1500u, 0x6A1518u, 0x6A1530u, 0x6A1548u, 0x6A1568u,
                                        0x6A1580u, 0x6A1598u, 0x6A15A8u, 0x6A15C0u, 0x6A15D8u};
    const uint32_t kBank = 0x6A1558u;
    for (uint32_t k = 0; k < 11; ++k)
        call(rdram, ctx, runtime, 0x1FE690u, {0x6F8860u + k * 8u, kNames[k], (k == 4 || k == 7) ? kBank : 0u});
    retVoid(ctx);
}
} // namespace fn_001d72b8

// ===== 0x1D73E8 SetFlags_1D73E8 (was 001d73e8_SetFlags_1D73E8.cpp) =====
// 0x1D73E8 SetFlags_1D73E8(on, id): only for id 0xFFFF; turns the eleven global switches 0x6F8860..0x6F88B0 (8
// bytes apart) on with 0x1FEF98(switch), or off in the reverse order with 0x1FEFB0(switch, 2).
#include "ps2x_decomp.h"
namespace fn_001d73e8 {
PS2X_DECOMP(0x1D73E8, SetFlags_1D73E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t on = reg64(ctx, 4);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (on != 0)
    {
        for (uint32_t sw = 0x6F8860u; sw <= 0x6F88B0u; sw += 8u)
            call(rdram, ctx, runtime, 0x1FEF98u, {sw});
    }
    else
    {
        for (uint32_t sw = 0x6F88B0u; sw >= 0x6F8860u; sw -= 8u)
            call(rdram, ctx, runtime, 0x1FEFB0u, {sw, 2});
    }
    retVoid(ctx);
}
} // namespace fn_001d73e8

// ===== 0x1D7550 Global339CE0 (was 001d7550_Global339CE0.cpp) =====
// 0x1D7550 Global339CE0(): the word at 0x339CE0. (6 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"
namespace fn_001d7550 {
PS2X_DECOMP(0x1D7550, Global339CE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339CE0u));
}
} // namespace fn_001d7550

// ===== 0x1D7560 ResetScales339CCC (was 001d7560_ResetScales339CCC.cpp) =====
// 0x1D7560 ResetScales339CCC(): the floats at 0x339CDC, 0x339CD0 and 0x339CCC = 1.0 (v0 keeps the upper half of the
// address).
#include "ps2x_decomp.h"
namespace fn_001d7560 {
PS2X_DECOMP(0x1D7560, ResetScales339CCC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x339CDCu, 1.0f);
    g.stf(0x339CD0u, 1.0f);
    g.stf(0x339CCCu, 1.0f);
    ctx->f[0] = 1.0f;
    ret(ctx, 0x340000u);
}
} // namespace fn_001d7560

// ===== 0x1D7588 SetScale339CCC (was 001d7588_SetScale339CCC.cpp) =====
// 0x1D7588 SetScale339CCC(value f12, div f13): floats at 0x339CCC.. : [0x339CCC] = [0x339CDC], [0x339CD0] = value,
// [0x339CD8] = 1 / div (1.0 when div == 0), [0x339CD4] = 0. f0 is left as 1 / div, or the [0x339CDC] value when
// div == 0; v0 as 0x340000.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001d7588 {
PS2X_DECOMP(0x1D7588, SetScale339CCC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float x = g.ldf(0x339CDCu);
    const bool zero = FPU_C_EQ_S(ctx->f[13], 0.0f);
    g.stf(0x339CCCu, x);
    g.stf(0x339CD0u, ctx->f[12]);
    g.stf(0x339CD8u, 1.0f);
    float f0 = x;
    if (!zero)
    {
        f0 = FPU_DIV_S(1.0f, ctx->f[13]);
        g.stf(0x339CD8u, f0);
    }
    g.stf(0x339CD4u, 0.0f);
    ctx->f[0] = f0;
    ret(ctx, 0x340000u);
}
} // namespace fn_001d7588

// ===== 0x1D75D8 ClearIfZero_339CEC (was 001d75d8_ClearIfZero_339CEC.cpp) =====
// 0x1D75D8 ClearIfZero_339CEC(): when the word at 0x3385F4 is 0, the word at 0x339CEC = 0. v0 is left as
// 0x340000 (the address's upper half), as in the game.
#include "ps2x_decomp.h"
namespace fn_001d75d8 {
PS2X_DECOMP(0x1D75D8, ClearIfZero_339CEC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x3385F4u) == 0)
        g.st32(0x339CECu, 0);
    ret(ctx, 0x340000u);
}
} // namespace fn_001d75d8

// ===== 0x1D75F8 SetGlobal339CEC (was 001d75f8_SetGlobal339CEC.cpp) =====
// 0x1D75F8 SetGlobal339CEC(): the word at 0x339CEC = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_001d75f8 {
PS2X_DECOMP(0x1D75F8, SetGlobal339CEC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339CECu, 1);
    ret(ctx, 1);
}
} // namespace fn_001d75f8

// ===== 0x1D7608 Set_339C80 (was 001d7608_Set_339C80.cpp) =====
// 0x1D7608 Set_339C80(v): the word at 0x339C80 = v. v0 is left as 0x340000.
#include "ps2x_decomp.h"
namespace fn_001d7608 {
PS2X_DECOMP(0x1D7608, Set_339C80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339C80u, arg(ctx, 0));
    ret(ctx, 0x340000u);
}
} // namespace fn_001d7608

// ===== 0x1D7618 SetMode339CEC_2 (was 001d7618_SetMode339CEC_2.cpp) =====
// 0x1D7618 SetMode339CEC_2(): the word at 0x339CEC = 2 (returns 2).
#include "ps2x_decomp.h"
namespace fn_001d7618 {
PS2X_DECOMP(0x1D7618, SetMode339CEC_2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339CECu, 2);
    ret(ctx, 2);
}
} // namespace fn_001d7618

// ===== 0x1D7628 ClearMode339CECIfIdle (was 001d7628_ClearMode339CECIfIdle.cpp) =====
// 0x1D7628 ClearMode339CECIfIdle(): if the word at 0x3385F4 is 0, the word at 0x339CEC = 0. v0 is left as 0x340000
// (the upper half of the address, as the game's code leaves it).
#include "ps2x_decomp.h"
namespace fn_001d7628 {
PS2X_DECOMP(0x1D7628, ClearMode339CECIfIdle, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x3385F4u) == 0)
        g.st32(0x339CECu, 0);
    ret(ctx, 0x340000u);
}
} // namespace fn_001d7628

// ===== 0x1D7648 Register706And707 (was 001d7648_Register706And707.cpp) =====
// 0x1D7648 Register706And707(): 0x200148(0x706, 0x1D7618) and 0x200148(0x707, 0x1D7628) (two handlers).
#include "ps2x_decomp.h"
namespace fn_001d7648 {
PS2X_DECOMP(0x1D7648, Register706And707, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x200148u, {0x706u, 0x1D7618u});
    call(rdram, ctx, runtime, 0x200148u, {0x707u, 0x1D7628u});
    retVoid(ctx);
}
} // namespace fn_001d7648

// ===== 0x1D7688 GetWord_339CE8 (was 001d7688_GetWord_339CE8.cpp) =====
// 0x1D7688 GetWord_339CE8(): the word at 0x339CE8.
#include "ps2x_decomp.h"
namespace fn_001d7688 {
PS2X_DECOMP(0x1D7688, GetWord_339CE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339CE8u));
}
} // namespace fn_001d7688

// ===== 0x1D7698 Call1D73E8On (was 001d7698_Call1D73E8On.cpp) =====
// 0x1D7698 Call1D73E8On(): 0x1D73E8(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d7698 {
PS2X_DECOMP(0x1D7698, Call1D73E8On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D73E8u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d7698

// ===== 0x1D76B8 Call1D73E8Off (was 001d76b8_Call1D73E8Off.cpp) =====
// 0x1D76B8 Call1D73E8Off(): 0x1D73E8(0, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d76b8 {
PS2X_DECOMP(0x1D76B8, Call1D73E8Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D73E8u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d76b8

// ===== 0x1D76E0 CheckCheatCode_1D76E0 (was 001d76e0_CheckCheatCode_1D76E0.cpp) =====
// 0x1D76E0 CheckCheatCode_1D76E0(): when the pad (handle *0x6CBD10, read with 0x1FF460 into {handle, buttons}) holds
// nothing, 0x1D7550() allows it, option 9 is above 0, option 0x11 is under 1 and 0x180F90() is 0, the newly pressed
// buttons of the second pad handle (*0x6CBDA8; last state at 0x339D88) are matched against the code at 0x339D58
// (position 0x339D84; a wrong button starts over). When the code ends (a 0 entry) option 0x11 is set to 1
// (0x17E440), 0x18DBA8(*0x338B2C, 0x6A1710, 0x6A1710, 0, 0) plays, the handle *0x6B4490 is read and 0x17E668(0xD,
// 1) runs. Handles equal to *0x701A70 or holding 0 are not read. Any failed check resets the position.
// reads a pad handle into {handle, buttons} at buf (0x1FF460) unless it is the "none" handle or holds 0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001d76e0 {
PS2X_DECOMP(0x1D76E0, CheckCheatCode_1D76E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t none = 0x701A70u, step = 0x339D84u, last = 0x339D88u, code = 0x339D58u;
    Frame f(ctx, 0x60);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x50u), q[0]); g.st64(f.at(0x58u), q[1]); // s0
        g.st64(f.at(0x40u), q[2]); g.st64(f.at(0x48u), q[3]); // s1
        g.st64(f.at(0x30u), reg64(ctx, 31));
    }
    auto readPad = [&](uint32_t buf, uint32_t handle)
    {
        if (handle != g.ld32(none) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {buf});
    };
    auto reset = [&]()
    {
        g.st32(step, 0);
        ret(ctx, 0x340000u);
    };
    {
        const uint32_t pad = g.ld32(0x6CBD10u);
        setReg(ctx, 4, pad);
        g.st32(f.at(0), pad);
        g.st32(f.at(4u), 0);
        readPad(f.at(0), pad);
    }
    const bool held = g.ld32(f.at(4u)) != 0;
    if (call(rdram, ctx, runtime, 0x1D7550u, {}) == 0)
        return reset();
    call(rdram, ctx, runtime, 0x17E428u, {9});
    ctx->f[1] = 0.0f;
    if (!FPU_C_OLT_S(0.0f, ctx->f[0]))
        return reset();
    call(rdram, ctx, runtime, 0x17E428u, {0x11u});
    ctx->f[1] = 1.0f;
    if (!FPU_C_OLT_S(ctx->f[0], 1.0f))
        return reset();
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0 || held)
        return reset();
    {
        const uint32_t pad = g.ld32(0x6CBDA8u);
        g.st32(f.at(0x14u), 0);
        g.st32(f.at(0x10u), pad);
        readPad(f.at(0x10u), pad);
    }
    const uint32_t buttons = g.ld32(f.at(0x14u));
    const uint32_t before = g.ld32(last);
    g.st32(last, buttons);
    const uint32_t pressed = buttons & ~before;
    setReg(ctx, 3, 0x340000u);
    setReg(ctx, 4, pressed);
    if (pressed == 0)
    {
        ret(ctx, ~before);
        return;
    }
    const uint32_t at = g.ld32(step);
    setReg(ctx, 5, at);
    setReg(ctx, 6, 0x340000u);
    setReg(ctx, 7, code);
    setReg(ctx, 3, code + at * 4u);
    if (pressed != g.ld32(code + at * 4u))
    {
        g.st32(step, 0);
        ret(ctx, g.ld32(code + at * 4u));
        return;
    }
    g.st32(step, at + 1u);
    setReg(ctx, 3, code + (at + 1u) * 4u);
    if (g.ld32(code + (at + 1u) * 4u) != 0)
    {
        ret(ctx, g.ld32(code + (at + 1u) * 4u));
        return;
    }
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x17E440u, {0x11u});
    call(rdram, ctx, runtime, 0x18DBA8u, {g.ld32(0x338B2Cu), 0x6A1710u, 0x6A1710u, 0, 0});
    {
        const uint32_t pad = g.ld32(0x6B4490u);
        if (pad != g.ld32(none) && g.ld32(pad) != 0)
        {
            g.st32(f.at(0x20u), pad);
            g.st32(f.at(0x24u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0x20u)});
        }
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x17E668u, {0xDu, 1})), retVoid(ctx));
}
} // namespace fn_001d76e0
