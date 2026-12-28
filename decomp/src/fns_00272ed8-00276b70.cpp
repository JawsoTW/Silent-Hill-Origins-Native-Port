// Hand-written game functions 0x272ED8 to 0x276B70 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x272ED8 FileOpen272ED8
//   0x273060 FindDeviceForPath273060
//   0x2731A0 OpenWithModeString
//   0x273290 CallJumpTable2CLocked
//   0x2732E8 StreamReadItems
//   0x273338 StreamWriteItems
//   0x273388 FileSeek273388
//   0x273460 JumpTableCall44
//   0x273488 CallHandler4C
//   0x2734D0 GetField10Int
//   0x2734F0 InitFileSystemState
//   0x273560 RegisterNamedEntry
//   0x273618 FindRegisteredByName
//   0x2736B0 SetGpWord707C_2736B0
//   0x2736B8 ResetAllRegisteredItems
//   0x273760 NotifyIfCountInRange
//   0x2737B8 FindNamedEntry
//   0x273870 FindNamedEntry
//   0x2738E0 FsDeviceOpenFile
//   0x273A80 GetTable7053C8
//   0x273A90 CdStreamOpen
//   0x273C90 CdStreamRead
//   0x274118 CdStreamSeek
//   0x2742F8 CdDeviceCreate
//   0x274798 GetRecord128
//   0x2747C0 SendRpcRequest4
//   0x274838 SetState2Return0
//   0x274848 UpdateRequestState
//   0x2748C8 CdStreamSendStop
//   0x274970 CallOpenAndStart
//   0x274990 GetField38_274990
//   0x274998 GetTable6B3818
//   0x2749A8 CloseRpcDevice
//   0x274A70 GetGlobal705580
//   0x274A80 FileReleaseSlot274A80
//   0x274B58 MapModeTo08
//   0x274BB0 DeviceInit
//   0x274D88 SkipPastColon
//   0x274DF8 JoinPath
//   0x274FD0 OpenAndStart
//   0x275020 ReachedLimit64
//   0x275050 CallStateHook
//   0x2750B0 SetNameCopy
//   0x275158 CompleteRequest
//   0x2751E0 RegisteredTypeStreamRead
//   0x275570 AnimInterpolatorSetCurrentAnim
//   0x275740 AnimInterpolatorSubTime
//   0x275930 AnimInterpolatorAddTime
//   0x275CC0 AttachEnginePlugin1B7
//   0x275CF8 RegisterTypeEntry
//   0x275F30 FindSlotById275F30
//   0x276040 CreateTypedObject
//   0x276200 FreeAndReturn1
//   0x276238 StreamWriteRwObject1B
//   0x276310 VcallPlus14
//   0x276338 CountStride
//   0x276380 CreateElementArray
//   0x276428 RwFreeWrapper276428
//   0x276450 SetFields18
//   0x276460 CopyImagePixels
//   0x276498 StepTowards
//   0x2764E0 BlendElementArrays
//   0x276590 CreateChildElementArray
//   0x276668 CreateFreeList706C
//   0x2766C0 ReleaseCurrent706C
//   0x276700 RegisterPlugin11D
//   0x276868 CountPluginOpen7838
//   0x276890 DecrementCountGp7838
//   0x2768A8 Release27D6B0At
//   0x2768F0 ClearWordAtOffset
//   0x276900 PluginRecordSize
//   0x276930 PluginStreamWrite276930
//   0x2769A8 CollisionStreamRead
//   0x276B30 ClearPluginSlot_276B30
//   0x276B70 WorldForAllSectorsOnLine

// ===== 0x272ED8 FileOpen272ED8 (was 00272ed8_FileOpen272ED8.cpp) =====
// 0x272ED8 FileOpen272ED8(path, mode, a, b) (PS2 file layer): finds the path's device (0x273060); none gives NULL.
// Under the global lock (gp-0x7080; 0x321360 / 0x321340) the first of the device's slots (count +4, slot getter
// +0x14) in state 1 is taken (state 5). No free slot: errno-style code 8 (0x273A80 gives the record, +0x10), the
// 0x7053DC callback runs when set, NULL. Else mode bit 0x10, a slot with +0x30 set, or a device with +0x10 set store
// a and b (+0x48, +0x4C) with +0x40 = 2 (the device case also adds mode bit 0x10), and the device's open (+0x28)
// (device, slot, path, mode) runs: anything but 1 frees the slot again (state 1) and gives NULL; else the slot gets
// +0x34 = 2 and is returned.
#include "ps2x_decomp.h"
namespace fn_00272ed8 {
PS2X_DECOMP(0x272ED8, FileOpen272ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    const uint32_t path = arg(ctx, 0), mode = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3), gp = reg(ctx, 28);
    g.st32(frame.at(0), path);
    const uint32_t device = call(rdram, ctx, runtime, 0x273060u, {path, mode, a, b});
    setReg(ctx, 4, g.ld32(gp - 0x7080u)); // the branch's delay slot
    if (device == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x7080u)});
    uint32_t slot = 0;
    for (uint32_t i = 0;; ++i)
    {
        if (!(static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(device + 4u))))
        {
            setReg(ctx, 4, device);
            break;
        }
        const uint32_t s = call(rdram, ctx, runtime, g.ld32(device + 0x14u), {device, i});
        setReg(ctx, 3, s);
        if (g.ld32(s + 0x38u) == 1u)
        {
            g.st32(s + 0x38u, 5);
            slot = s;
            break;
        }
    }
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(gp - 0x7080u)});
    if (slot == 0)
    {
        const uint32_t record = call(rdram, ctx, runtime, 0x273A80u, {});
        setReg(ctx, 4, 8);
        g.st32(record + 0x10u, 8);
        const uint32_t callback = g.ld32(0x7053DCu);
        setReg(ctx, 3, callback);
        if (callback != 0)
            call(rdram, ctx, runtime, callback, {});
        return ret(ctx, 0);
    }
    uint32_t openMode = mode;
    if ((mode & 0x10u) != 0 || g.ld32(slot + 0x30u) != 0)
    {
        g.st32(slot + 0x48u, a);
        g.st32(slot + 0x40u, 2);
        g.st32(slot + 0x4Cu, b);
    }
    if (g.ld32(device + 0x10u) != 0)
    {
        g.st32(slot + 0x48u, a);
        g.st32(slot + 0x40u, 2);
        openMode = mode | 0x10u;
        g.st32(slot + 0x4Cu, b);
    }
    setReg(ctx, 2, 2);
    const uint32_t opened = call(rdram, ctx, runtime, g.ld32(device + 0x28u), {device, slot, g.ld32(frame.at(0)), openMode});
    setReg(ctx, 3, 1);
    if (opened != 1u)
    {
        g.st32(slot + 0x38u, 1);
        return ret(ctx, 0);
    }
    g.st32(slot + 0x34u, 2);
    return ret(ctx, slot);
}
} // namespace fn_00272ed8

// ===== 0x273060 FindDeviceForPath273060 (was 00273060_FindDeviceForPath273060.cpp) =====
// 0x273060 FindDeviceForPath273060(path) (PS2 file layer): when devices are registered (0x7053D0), for every ':' in
// path (strlen hook, engine globals + 0xF4) the prefix up to and including it is copied to the stack (0x312FA8,
// then a 0 byte) and compared (strcmp hook +0xF0) with each device's name (+0xC) on the list at 0x7053C8 (next +0);
// the first match is returned. No match: the word at gp-0x707C when set; else the error hook at 0x7053DC (when set)
// gets 6, and NULL is returned.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00273060 {
PS2X_DECOMP(0x273060, FindDeviceForPath273060, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x110);
    const uint32_t path = arg(ctx, 0), gl = rw_engine::kGlobals, prefix = frame.at(0);
    if (g.ld32(0x7053D0u) != 0)
    {
        const uint32_t length = call(rdram, ctx, runtime, g.ld32(gl + 0xF4u), {});
        for (uint32_t i = 0; i < length; ++i)
        {
            if (static_cast<int8_t>(g.ld8(path + i)) != ':')
                continue;
            call(rdram, ctx, runtime, 0x312FA8u, {prefix, path, i + 1u});
            g.st8(prefix + i + 1u, 0);
            for (uint32_t device = g.ld32(0x7053C8u); device != 0; device = g.ld32(device))
            {
                if (call(rdram, ctx, runtime, g.ld32(gl + 0xF0u), {prefix, g.ld32(device + 0xCu)}) == 0)
                    return ret(ctx, device);
            }
        }
        const uint32_t fallback = g.ld32(reg(ctx, 28) - 0x707Cu);
        if (fallback != 0)
            return ret(ctx, fallback);
    }
    const uint32_t hook = g.ld32(0x7053DCu);
    if (hook != 0)
        call(rdram, ctx, runtime, hook, {6u});
    return ret(ctx, 0);
}
} // namespace fn_00273060

// ===== 0x2731A0 OpenWithModeString (was 002731a0_OpenWithModeString.cpp) =====
// 0x2731A0 OpenWithModeString(file, mode): turns an fopen-style mode string into flags for 0x272ED8(file, flags,
// 0, 0), whose result it returns. Each letter is looked for with 0x317470 (strchr-like): "+" = plus, "b" = binary;
// "r" gives 1 (0xB with +), "w" adds 6 and "a" adds 0xA (each with 1 more with +), and "b" adds 4 to the "a" case.
#include "ps2x_decomp.h"
namespace fn_002731a0 {
PS2X_DECOMP(0x2731A0, OpenWithModeString, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t file = arg(ctx, 0), mode = arg(ctx, 1);
    const uint32_t plus = call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B37E8u}) != 0 ? 1u : 0u;  // "+"
    const bool binary = call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B37F0u}) != 0;             // "b"
    uint32_t flags = 0;
    if (call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B37F8u}) != 0)                              // "r"
        flags = plus ? 0xBu : 1u;
    if (call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B3800u}) != 0)                              // "w"
        flags = (flags | 6u) | plus;
    if (call(rdram, ctx, runtime, 0x317470u, {mode, 0x6B3808u}) != 0)                              // "a"
    {
        flags = (flags | 0xAu) | plus;
        if (binary)
            flags |= 4u;
    }
    call(rdram, ctx, runtime, 0x272ED8u, {file, flags, 0, 0});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002731a0

// ===== 0x273290 CallJumpTable2CLocked (was 00273290_CallJumpTable2CLocked.cpp) =====
// 0x273290 CallJumpTable2CLocked(obj): with the lock at gp-0x7080 held (0x321360 take, 0x321340 release), sets
// obj->word_38 = 1 and calls the function at +0x2C of obj's jump table (obj+0x50) with obj. Returns 0.
#include "ps2x_decomp.h"
namespace fn_00273290 {
PS2X_DECOMP(0x273290, CallJumpTable2CLocked, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0x50u) + 0x28u;
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(reg(ctx, 28) - 0x7080u)});
    const uint32_t fn = g.ld32(entry + 4u);
    g.st32(obj + 0x38u, 1);
    setReg(ctx, 3, fn);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, fn, {obj});
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(reg(ctx, 28) - 0x7080u)});
    ret(ctx, 0);
}
} // namespace fn_00273290

// ===== 0x2732E8 StreamReadItems (was 002732e8_StreamReadItems.cpp) =====
// 0x2732E8 StreamReadItems(buffer, size, count, stream): fread / fwrite style: the stream's read function (slot 0x30 of its table at
// +0x50)(stream, buffer, size * count), and returns the bytes done / size (items).
#include "ps2x_decomp.h"
namespace fn_002732e8 {
PS2X_DECOMP(0x2732E8, StreamReadItems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t size = reg64(ctx, 5);
    const uint32_t buffer = arg(ctx, 0), stream = arg(ctx, 3);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(size)) * static_cast<int32_t>(reg(ctx, 6));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t table = g.ld32(stream + 0x50u);
    const uint32_t fn = g.ld32(table + 0x30u);
    setReg(ctx, 3, table);
    setReg(ctx, 2, fn);
    setReg64(ctx, 6, ctx->lo);
    setReg(ctx, 5, buffer);
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, fn);
    const uint32_t done = reg(ctx, 2), divisor = static_cast<uint32_t>(size);
    if (divisor != 0) // divu: LO = quotient, HI = remainder (-1 / the dividend for 0, as the recompiler gives)
    {
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(done / divisor)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(done % divisor)));
    }
    else
    {
        ctx->lo = 0xFFFFFFFFFFFFFFFFull;
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(done)));
    }
    if (size == 0)
        runtime->handleBreak(rdram, ctx); // break 7: divide by zero
    setReg64(ctx, 2, ctx->lo);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002732e8

// ===== 0x273338 StreamWriteItems (was 00273338_StreamWriteItems.cpp) =====
// 0x273338 StreamWriteItems(buffer, size, count, stream): fread / fwrite style: the stream's write function (slot 0x34 of its table at
// +0x50)(stream, buffer, size * count), and returns the bytes done / size (items).
#include "ps2x_decomp.h"
namespace fn_00273338 {
PS2X_DECOMP(0x273338, StreamWriteItems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t size = reg64(ctx, 5);
    const uint32_t buffer = arg(ctx, 0), stream = arg(ctx, 3);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(size)) * static_cast<int32_t>(reg(ctx, 6));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t table = g.ld32(stream + 0x50u);
    const uint32_t fn = g.ld32(table + 0x34u);
    setReg(ctx, 3, table);
    setReg(ctx, 2, fn);
    setReg64(ctx, 6, ctx->lo);
    setReg(ctx, 5, buffer);
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, fn);
    const uint32_t done = reg(ctx, 2), divisor = static_cast<uint32_t>(size);
    if (divisor != 0) // divu: LO = quotient, HI = remainder (-1 / the dividend for 0, as the recompiler gives)
    {
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(done / divisor)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(done % divisor)));
    }
    else
    {
        ctx->lo = 0xFFFFFFFFFFFFFFFFull;
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(done)));
    }
    if (size == 0)
        runtime->handleBreak(rdram, ctx); // break 7: divide by zero
    setReg64(ctx, 2, ctx->lo);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00273338

// ===== 0x273388 FileSeek273388 (was 00273388_FileSeek273388.cpp) =====
// 0x273388 FileSeek273388(file, offset, whence) (C library file seek on the PS2 I/O layer): when the file has a
// pending buffer (+0x30) it is marked for refill (+0x40 = 4, +0x38 = 3). Then the device's seek function (the device
// record at file+0x50, function at +0x28+0x10) gets (a result block in the stack frame, file, offset, mode): whence 0
// (SEEK_SET) = mode 1 with the block at sp+0x20, 1 (SEEK_CUR) = mode 2 at sp+0, 2 (SEEK_END) = mode 3 at sp+0x10.
// Returns 0, or -1 for any other whence.
#include "ps2x_decomp.h"
namespace fn_00273388 {
PS2X_DECOMP(0x273388, FileSeek273388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31)); // the game's save of ra (callees see the frame)
    const uint32_t file = arg(ctx, 0);
    const uint64_t offset = reg64(ctx, 5);
    const int32_t whence = static_cast<int32_t>(arg(ctx, 2));
    const uint32_t device = g.ld32(file + 0x50u) + 0x28u;
    setReg64(ctx, 7, offset);
    setReg(ctx, 5, device);
    if (g.ld32(file + 0x30u) != 0)
    {
        g.st32(file + 0x40u, 4);
        g.st32(file + 0x38u, 3);
        setReg(ctx, 3, 3);
    }
    uint32_t block, mode;
    switch (whence)
    {
    case 0: block = 0x20u; mode = 1; break;
    case 1: block = 0x00u; mode = 2; break;
    case 2: block = 0x10u; mode = 3; break;
    default:
        setReg(ctx, 2, whence < 2 ? 1 : 2);
        return ret(ctx, 0xFFFFFFFFu);
    }
    setReg64(ctx, 6, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(offset))));
    call(rdram, ctx, runtime, g.ld32(device + 0x10u), {frame.at(block), file, static_cast<uint32_t>(offset), mode});
    return ret(ctx, 0);
}
} // namespace fn_00273388

// ===== 0x273460 JumpTableCall44 (was 00273460_JumpTableCall44.cpp) =====
// 0x273460 JumpTableCall44(obj, ...): calls the function at +0x44 of obj's jump table (the pointer at obj+0x50)
// with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_00273460 {
PS2X_DECOMP(0x273460, JumpTableCall44, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t table = g.ld32(arg(ctx, 0) + 0x50u);
    const uint32_t fn = g.ld32(table + 0x44u);
    setReg(ctx, 3, table);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00273460

// ===== 0x273488 CallHandler4C (was 00273488_CallHandler4C.cpp) =====
// 0x273488 CallHandler4C(key, ...): handler = 0x273060(key); if there is one, returns handler->fn_4C(handler, key)
// (the remaining arguments as 0x273060 left them), else 0.
#include "ps2x_decomp.h"
namespace fn_00273488 {
PS2X_DECOMP(0x273488, CallHandler4C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t key = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x273060u);
    const uint64_t handler = reg64(ctx, 2); // tested as the whole register
    setReg64(ctx, 4, handler);
    if (handler == 0)
        return ret(ctx, 0);
    const uint32_t fn = g.ld32(static_cast<uint32_t>(handler) + 0x4Cu);
    setReg(ctx, 2, fn);
    setReg64(ctx, 5, key);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00273488

// ===== 0x2734D0 GetField10Int (was 002734d0_GetField10Int.cpp) =====
// 0x2734D0 GetField10Int(object): the word at object + 0x10 as a sign-extended int (the game loads the doubleword
// and keeps its low half).
#include "ps2x_decomp.h"
namespace fn_002734d0 {
PS2X_DECOMP(0x2734D0, GetField10Int, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, static_cast<uint32_t>(g.ld64(arg(ctx, 0) + 0x10u)));
}
} // namespace fn_002734d0

// ===== 0x2734F0 InitFileSystemState (was 002734f0_InitFileSystemState.cpp) =====
// 0x2734F0 InitFileSystemState(x): resets the state block at 0x7053C8 (+4 = x, the rest 0) and gp - 0x707C, creates
// a semaphore from the parameters at 0x7053B0 (count 1, max 1; 0x321320 CreateSema), keeps its id at gp - 0x7080 and
// marks the block ready (+0xC = 1); returns 1.
#include "ps2x_decomp.h"
namespace fn_002734f0 {
PS2X_DECOMP(0x2734F0, InitFileSystemState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kState = 0x7053C8u, kSema = 0x7053B0u;
    g.st32(kState, 0);
    g.st32(reg(ctx, 28) - 0x707Cu, 0);
    g.st32(kState + 4u, arg(ctx, 0));
    g.st32(kState + 8u, 0);
    g.st32(kState + 0x14u, 0);
    g.st32(kSema + 8u, 1);
    g.st32(kSema + 4u, 1);
    setReg(ctx, 2, kSema);
    call(rdram, ctx, runtime, 0x321320u, {kSema});
    g.st32(reg(ctx, 28) - 0x7080u, reg(ctx, 2));
    g.st32(kState + 0xCu, 1);
    return ret(ctx, 1);
}
} // namespace fn_002734f0

// ===== 0x273560 RegisterNamedEntry (was 00273560_RegisterNamedEntry.cpp) =====
// 0x273560 RegisterNamedEntry(entry): adds the entry to the front of the list at 0x7053C8 (next +0; limit
// 0x7053CC, count 0x7053D0) unless the list is full (a positive limit already reached: the error handler at
// 0x7053DC, if set, is called with 5) or an entry of the same name (+0x50) is already on it (0x273618
// FindRegisteredByName); 0x275050(entry, 1) sets it up first. Returns 1 when added, else 0.
#include "ps2x_decomp.h"
namespace fn_00273560 {
PS2X_DECOMP(0x273560, RegisterNamedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kList = 0x7053C8u, kLimit = kList + 4u, kCount = kList + 8u, kErrorHandler = kList + 0x14u;
    const uint64_t entry = reg64(ctx, 4);
    const uint32_t e = static_cast<uint32_t>(entry);
    const int32_t limit = static_cast<int32_t>(g.ld32(kLimit));
    if (limit > 0 && limit < static_cast<int32_t>(g.ld32(kCount) + 1u)) // full
    {
        const uint32_t handler = g.ld32(kErrorHandler);
        setReg(ctx, 4, kList);
        if (handler != 0)
            call(rdram, ctx, runtime, handler, {5u});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x273618u, {e + 0x50u});
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, entry);
    call(rdram, ctx, runtime, 0x275050u, {e, 1u});
    g.st32(e, g.ld32(kList));
    g.st32(kList, e);
    g.st32(kCount, g.ld32(kCount) + 1u);
    return ret(ctx, 1);
}
} // namespace fn_00273560

// ===== 0x273618 FindRegisteredByName (was 00273618_FindRegisteredByName.cpp) =====
// 0x273618 FindRegisteredByName(name): looks through the list at 0x7053C8 (next at +0) for the entry whose name
// (+0x50) matches (stringFuncs rwstrcmp == 0) and returns it. If none does, calls the error handler at 0x7053DC
// (when set) with 6 and returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00273618 {
PS2X_DECOMP(0x273618, FindRegisteredByName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kList = 0x7053C8u, kErrorHandler = kList + 0x14u;
    constexpr uint32_t kStrcmp = rw_engine::kGlobals + 0xE8u; // stringFuncs.rwstrcmp
    const uint64_t name = reg64(ctx, 4);
    for (uint32_t entry = g.ld32(kList); entry != 0; entry = g.ld32(entry))
    {
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, g.ld32(kStrcmp), {entry + 0x50u});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, entry);
    }
    const uint32_t handler = g.ld32(kErrorHandler);
    setReg(ctx, 2, handler);
    if (handler != 0)
        call(rdram, ctx, runtime, handler, {6u});
    return ret(ctx, 0);
}
} // namespace fn_00273618

// ===== 0x2736B0 SetGpWord707C_2736B0 (was 002736b0_SetGpWord707C_2736B0.cpp) =====
// 0x2736B0 SetGpWord707C_2736B0(value): the word at gp - 0x707C = value.
#include "ps2x_decomp.h"
namespace fn_002736b0 {
PS2X_DECOMP(0x2736B0, SetGpWord707C_2736B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t value = arg(ctx, 0);
    g.st32(gp - 0x707C, value);
    retVoid(ctx);
}
} // namespace fn_002736b0

// ===== 0x2736B8 ResetAllRegisteredItems (was 002736b8_ResetAllRegisteredItems.cpp) =====
// 0x2736B8 ResetAllRegisteredItems(): for each entry on the list at 0x7053C8 (next +0) and each index below its
// count (+4, signed), gets the item from the entry's lookup (+0x14)(entry, index) and, if there is one whose state
// (+0x38) is not 1, calls its virtual slot 0x3C (jump table +0x50) with (item, 0). v0 is left as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_002736b8 {
PS2X_DECOMP(0x2736B8, ResetAllRegisteredItems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kList = 0x7053C8u;
    setReg(ctx, 2, 0x700000u);
    for (uint32_t entry = g.ld32(kList); entry != 0; entry = g.ld32(entry))
    {
        setReg(ctx, 2, g.ld32(entry + 4u));
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(entry + 4u)); ++i)
        {
            const uint32_t lookup = g.ld32(entry + 0x14u);
            setReg(ctx, 4, entry);
            setReg(ctx, 5, static_cast<uint32_t>(i));
            call(rdram, ctx, runtime, lookup);
            const uint64_t item = reg64(ctx, 2);
            setReg64(ctx, 4, item);
            if (item != 0 && g.ld32(static_cast<uint32_t>(item) + 0x38u) != 1)
            {
                const uint32_t jumpTable = g.ld32(static_cast<uint32_t>(item) + 0x50u);
                setReg(ctx, 3, jumpTable);
                setReg64(ctx, 5, 0);
                call(rdram, ctx, runtime, g.ld32(jumpTable + 0x3Cu));
            }
            setReg(ctx, 2, i + 1 < static_cast<int32_t>(g.ld32(entry + 4u)) ? 1u : 0u);
        }
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002736b8

// ===== 0x273760 NotifyIfCountInRange (was 00273760_NotifyIfCountInRange.cpp) =====
// 0x273760 NotifyIfCountInRange(): the record at 0x7053C8 holds a count (+4), a limit (+8) and a callback (+0x14).
// When 0 < count <= limit and the callback is set, calls callback(5) and returns 0; with no callback returns 0;
// otherwise returns 1.
#include "ps2x_decomp.h"
namespace fn_00273760 {
PS2X_DECOMP(0x273760, NotifyIfCountInRange, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t record = 0x7053C8u;
    setReg(ctx, 4, record);
    const int32_t count = static_cast<int32_t>(g.ld32(record + 4u));
    setReg(ctx, 3, static_cast<uint32_t>(count));
    if (count <= 0)
        return ret(ctx, 1);
    const int32_t limitPlusOne = static_cast<int32_t>(g.ld32(record + 8u) + 1u);
    if (!(count < limitPlusOne))
        return ret(ctx, 1);
    const uint32_t callback = g.ld32(record + 0x14u);
    if (callback == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, callback);
    call(rdram, ctx, runtime, callback, {5});
    ret(ctx, 0);
}
} // namespace fn_00273760

// ===== 0x2737B8 FindNamedEntry (was 002737b8_FindNamedEntry.cpp) =====
// 0x2737B8 FindNamedEntry(name): looks for an entry called name (string at entry +0x50, compared with
// RwEngineInstance's strcmp, 0x730FC8 + 0xE8) in the list 0x7053C8 (next at +0). Found: tells the callback
// (0x7053C8 + 0x14) event 7 and returns 1; not found: event 6 and returns 0. No callback: nothing is told.
#include "ps2x_decomp.h"
namespace fn_002737b8 {
PS2X_DECOMP(0x2737B8, FindNamedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kList = 0x7053C8u, kEngine = 0x730FC8u;
    const uint32_t name = arg(ctx, 0);
    for (uint32_t entry = g.ld32(kList); entry != 0; entry = g.ld32(entry))
    {
        if (call(rdram, ctx, runtime, g.ld32(kEngine + 0xE8u), {entry + 0x50u, name}) == 0)
        {
            const uint32_t callback = g.ld32(kList + 0x14u);
            if (callback != 0)
                call(rdram, ctx, runtime, callback, {7});
            return ret(ctx, 1);
        }
    }
    const uint32_t callback = g.ld32(kList + 0x14u);
    if (callback != 0)
        call(rdram, ctx, runtime, callback, {6});
    return ret(ctx, 0);
}
} // namespace fn_002737b8

// ===== 0x273870 FindNamedEntry (was 00273870_FindNamedEntry.cpp) =====
// 0x273870 FindNamedEntry(name): walks the list starting at the pointer at 0x7053C8 (next +0, name +0xC) and returns
// the first entry whose name compares equal (RenderWare's string compare, RwEngineInstance +0xF0, returning 0), or
// NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00273870 {
PS2X_DECOMP(0x273870, FindNamedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t name = reg64(ctx, 4);
    for (uint32_t entry = g.ld32(0x7053C8u); entry != 0; entry = g.ld32(entry))
    {
        const uint32_t compare = g.ld32(rw_engine::kGlobals + 0xF0u);
        setReg(ctx, 2, compare);
        setReg64(ctx, 4, name);
        setReg(ctx, 5, g.ld32(entry + 0xCu));
        call(rdram, ctx, runtime, compare);
        if (reg64(ctx, 2) == 0)
            return ret(ctx, entry);
    }
    ret(ctx, 0);
}
} // namespace fn_00273870

// ===== 0x2738E0 FsDeviceOpenFile (was 002738e0_FsDeviceOpenFile.cpp) =====
// 0x2738E0 FsDeviceOpenFile(device, name, flags, a3, t0): opens a file on a file-system device. With no device the
// error callback (0x7053DC, when set) gets 4 and 0 is returned. Otherwise, under the semaphore gp[-0x7080] (WaitSema
// 0x321360 / SignalSema 0x321340), takes the first of the device's device[4] file slots (device[0x14](device, i))
// whose state +0x38 is 1 (free), marking it 5. None free: the error 8 goes to 0x273A80()[0x10] and the callback,
// and 0 is returned. When flag 0x10 is set or the file has +0x30, and again (adding flag 0x10) when device[0x10] is
// set, the file gets +0x48 = a3, +0x40 = 2, +0x4C = t0. Then device[0x28](device, file, name, flags) opens it: 1
// marks the file +0x34 = 2 and returns it, anything else frees it again (+0x38 = 1) and returns 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002738e0 {
PS2X_DECOMP(0x2738E0, FsDeviceOpenFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0);
    const uint32_t device = arg(ctx, 0), name = arg(ctx, 1), a3 = arg(ctx, 3), t0 = arg(ctx, 4);
    uint32_t flags = arg(ctx, 2);
    constexpr uint32_t kErrorCallback = 0x7053DCu;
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x80, 17}, {0x70, 18}, {0x60, 19}, {0x30, 22}, {0x20, 23},
                                                             {0x10, 30}, {0x90, 16}, {0x50, 20}, {0x40, 21}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x0, 31, false);
        return ret(ctx, value);
    };
    setReg(ctx, 17, device);
    setReg(ctx, 18, 0);
    setReg(ctx, 19, flags);
    setReg(ctx, 22, a3);
    setReg(ctx, 23, t0);
    setReg(ctx, 30, name);

    if (device == 0)
    {
        if (const uint32_t callback = g.ld32(kErrorCallback); callback != 0)
            call(rdram, ctx, runtime, callback, {4});
        return finish(0);
    }
    const uint32_t sema = reg(ctx, 28) - 0x7080u;
    setReg(ctx, 16, 0);
    setReg(ctx, 20, 1);
    setReg(ctx, 21, 5);
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)});
    uint32_t file = 0;
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(device + 4u)); ++i)
    {
        setReg(ctx, 16, i);
        const uint32_t slot = call(rdram, ctx, runtime, g.ld32(device + 0x14u), {device, i});
        if (g.ld32(slot + 0x38u) == 1)
        {
            g.st32(slot + 0x38u, 5);
            file = slot;
            break;
        }
    }
    setReg(ctx, 18, file);
    setReg(ctx, 4, device);
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
    if (file == 0)
    {
        const uint32_t error = call(rdram, ctx, runtime, 0x273A80u, {});
        g.st32(error + 0x10u, 8);
        setReg(ctx, 4, 8);
        if (const uint32_t callback = g.ld32(kErrorCallback); callback != 0)
            call(rdram, ctx, runtime, callback, {8});
        return finish(0);
    }

    auto setStream = [&]() {
        g.st32(file + 0x48u, a3);
        g.st32(file + 0x40u, 2);
        g.st32(file + 0x4Cu, t0);
    };
    if ((flags & 0x10u) != 0 || g.ld32(file + 0x30u) != 0)
        setStream();
    if (g.ld32(device + 0x10u) != 0)
    {
        setStream();
        flags |= 0x10u;
        setReg(ctx, 19, flags);
    }
    if (call(rdram, ctx, runtime, g.ld32(device + 0x28u), {device, file, name, flags}) != 1)
    {
        g.st32(file + 0x38u, 1);
        setReg(ctx, 18, 0);
        return finish(0);
    }
    g.st32(file + 0x34u, 2);
    return finish(file);
}
} // namespace fn_002738e0

// ===== 0x273A80 GetTable7053C8 (was 00273a80_GetTable7053C8.cpp) =====
// 0x273A80 GetTable7053C8(): the address of the game table at 0x7053C8.
#include "ps2x_decomp.h"
namespace fn_00273a80 {
PS2X_DECOMP(0x273A80, GetTable7053C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0x7053C8u);
}
} // namespace fn_00273a80

// ===== 0x273A90 CdStreamOpen (was 00273a90_CdStreamOpen.cpp) =====
// 0x273A90 CdStreamOpen(device, file, name, mode): opens a disc file through the IOP stream module. The device's
// prefix (its +0x1C, called with the same arguments) and 0x274D88(name) are joined into a 0x100-byte path on the
// stack (0x274DF8(path, 0x100, prefix, rest, '\\'); failure gives 5). Mode bits 0xE give 4; bit 0x10 sets +0x30
// (buffered). Under the semaphore at gp-0x7074 (0x321360 / 0x321340) the module gets, at 0x705480, command 7 with
// the word at gp-0x7070, then (after RwEngineInstance strncpy +0xD0 of the path) command 3 (open; reply at
// 0x705600: id, size); a negative id gives 3. The file gets id (+0x64), position 0 (+0x10), size (+0, 64-bit);
// a buffered file also sends command 8 {id, 1, mode & 0x20}. Then +0x6C = +0x74, state +0x38 = 2, +0x3C = 1, and
// a buffered file is filled (0x275158). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00273a90 {
PS2X_DECOMP(0x273A90, CdStreamOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x190); // the game's stack frame: the path is at +0x10, the RPC's 9th argument at +0
    constexpr uint32_t kCommand = 0x705480u, kReply = 0x705600u, kClient = 0x705448u;
    const uint32_t device = arg(ctx, 0), file = arg(ctx, 1), name = arg(ctx, 2), mode = arg(ctx, 3);
    const uint32_t gp = reg(ctx, 28), path = stackFrame.at(0x10);
    const uint32_t prefix = call(rdram, ctx, runtime, g.ld32(device + 0x1Cu), {device, file, name, mode});
    const uint32_t rest = call(rdram, ctx, runtime, 0x274D88u, {name});
    if (call(rdram, ctx, runtime, 0x274DF8u, {path, 0x100u, prefix, rest, 0x5Cu}) == 0)
        return ret(ctx, 5);
    if ((mode & 0xEu) != 0)
        return ret(ctx, 4);
    g.st32(file + 0x30u, (mode & 0x10u) != 0 ? 1u : 0u);
    auto rpc = [&](uint32_t function, uint32_t sendBytes, uint32_t reply, uint32_t replyBytes) {
        g.st32(stackFrame.at(0), 0);
        call(rdram, ctx, runtime, 0x324BB8u, {kClient, function, 0, kCommand, sendBytes, reply, replyBytes, 0});
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(gp - 0x7074u)});
    };
    g.st32(kCommand, g.ld32(gp - 0x7070u));
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x7074u)});
    rpc(7, 4, 0, 0);
    call(rdram, ctx, runtime, g.ld32(0x731098u), {kCommand, path, 0x100u}); // RwEngineInstance +0xD0 strncpy
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x7074u)});
    rpc(3, 0x40u, kReply, 0x10u);
    const uint32_t id = g.ld32(kReply);
    if (static_cast<int32_t>(id) < 0)
        return ret(ctx, 3);
    g.st32(file + 0x64u, id);
    g.st64(file + 0x10u, 0);
    g.st64(file, static_cast<uint64_t>(g.ld32(kReply + 4u)));
    if (g.ld32(file + 0x30u) != 0)
    {
        g.st32(kCommand, id);
        g.st32(kCommand + 8u, mode & 0x20u);
        g.st32(kCommand + 4u, g.ld32(file + 0x30u));
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x7074u)});
        rpc(8, 0x40u, kReply, 0x10u);
    }
    g.st32(file + 0x6Cu, g.ld32(file + 0x74u));
    g.st32(file + 0x38u, 2);
    g.st32(file + 0x3Cu, 1);
    if (g.ld32(file + 0x30u) != 0)
    {
        setReg(ctx, 5, g.ld32(file + 0x30u)); // a1 is left from the game's load of +0x30
        call(rdram, ctx, runtime, 0x275158u, {file});
    }
    return ret(ctx, 1);
}
} // namespace fn_00273a90

// ===== 0x273C90 CdStreamRead (was 00273c90_CdStreamRead.cpp) =====
// 0x273C90 CdStreamRead(file, dest, size): reads from a disc file opened on the buffered CD device (0x2742F8).
//   The file keeps its end +0 and position +0x10 (64-bit; the position is also kept at +0x20 first), direct mode
//   +0x30 (then +0x40 = 5), state +0x38, error +0x3C, the device +0x50 (its functions from +0x28: ready check +0x44,
//   done +0x3C), its semaphore +0x60, id +0x64, the buffer offset +0x6C, buffer +0x70 and its size +0x74.
//   The device's +0x44(file) must give 0, else 0. A read past the end is cut to it (to the end rounded up to a
//   sector when the read reaches past that), and gives what was left before the end; otherwise gives size.
//   Each disc read sends the command at 0x705480 {id, sectors, where} (state = 3) under the device semaphore
//   (gp-0x7074, 0x321360 WaitSema / 0x321340 SignalSema): the file's semaphore is drained first (0x321390 status into
//   the frame, one wait per count) and 0x324BB8 sceSifCallRpc(0x705448, 5, 0, command, 0x10, 0, 0, 0, 0) sends it.
//   Direct mode reads whole sectors straight into dest (it must be 16-aligned and the size a non-zero sector
//   multiple, else error 3 and 0), after 0x321B90 (the data cache over dest). Buffered mode copies what the buffer
//   holds (0x1D7F70 from the buffer's uncached address + offset), then reads whole sectors straight into dest while
//   at least one is left, dest is 16-aligned and the position on a sector start (then the device's +0x3C(file, 1)),
//   and refills the whole buffer for the rest (the offset then the position within its sector).
// a0-a3 are left as the game leaves them at the calls (fake callees in the kit hash them).
#include "ps2x_decomp.h"
namespace fn_00273c90 {
PS2X_DECOMP(0x273C90, CdStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x120); // the game's stack frame: semaphore status +0x10 / +0x30 / +0x50, the result +0x70
    constexpr uint32_t kClient = 0x705448u, kCommand = 0x705480u;
    const uint32_t file = arg(ctx, 0);
    uint32_t dest = arg(ctx, 1);
    uint64_t n = reg64(ctx, 6); // the size as the register holds it
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    const uint32_t functions = g.ld32(file + 0x50u) + 0x28u;
    const uint32_t sema = gp - 0x7074u;
    g.st64(file + 0x20u, g.ld64(file + 0x10u));
    if (g.ld32(file + 0x30u) != 0)
        g.st32(file + 0x40u, 5);
    if (call(rdram, ctx, runtime, g.ld32(functions + 0x1Cu), {file}) != 0)
        return ret(ctx, 0);

    // cut a read past the end
    {
        const uint64_t pos = g.ld64(file + 0x10u), end = g.ld64(file);
        setReg64(ctx, 5, pos);
        setReg64(ctx, 6, end);
        if (static_cast<int64_t>(end) < static_cast<int64_t>(n + pos))
        {
            const uint64_t rounded = (end + 0x7FFu) & ~uint64_t{0x7FFu};
            setReg64(ctx, 4, rounded);
            const uint64_t cut = static_cast<int64_t>(pos + static_cast<uint32_t>(n)) < static_cast<int64_t>(rounded)
                                     ? end - pos
                                     : rounded - pos;
            n = sext(static_cast<uint32_t>(cut));
            g.st32(at(0x70), static_cast<uint32_t>(end - pos));
        }
        else
            g.st32(at(0x70), static_cast<uint32_t>(n));
    }

    // one command under the device semaphore: drain the file's semaphore (its status at `status`), send, release
    auto send = [&](uint32_t status) {
        call(rdram, ctx, runtime, 0x321390u, {g.ld32(file + 0x60u), at(status)});
        int32_t count = static_cast<int32_t>(g.ld32(at(status)));
        for (;;)
        {
            g.st32(at(status), static_cast<uint32_t>(count - 1));
            if (count <= 0)
                break;
            call(rdram, ctx, runtime, 0x321360u, {g.ld32(file + 0x60u)});
            count = static_cast<int32_t>(g.ld32(at(status)));
        }
        g.st32(at(0), 0);
        call(rdram, ctx, runtime, 0x324BB8u, {kClient, 5, 0, kCommand, 0x10u, 0, 0, 0});
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
    };
    // the position's place in its sector (the game's signed remainder)
    auto inSector = [&]() {
        const uint64_t pos = g.ld64(file + 0x10u);
        const uint64_t base = static_cast<int64_t>(pos) >= 0 ? pos : pos + 0x7FFu;
        return static_cast<uint32_t>(pos - ((static_cast<int64_t>(base) >> 11) << 11));
    };

    if (g.ld32(file + 0x30u) != 0)
    {
        // direct: whole sectors into a 16-aligned dest
        if (n == 0 || (n & 0x7FFu) != 0 || (dest & 0xFu) != 0)
        {
            g.st32(file + 0x3Cu, 3);
            return ret(ctx, 0);
        }
        call(rdram, ctx, runtime, 0x321B90u, {dest, dest + static_cast<uint32_t>(n)});
        g.st64(file + 0x10u, g.ld64(file + 0x10u) + static_cast<uint32_t>(n));
        const uint32_t id = g.ld32(file + 0x64u);
        g.st32(kCommand + 8u, dest);
        g.st32(kCommand, id);
        g.st32(kCommand + 4u, static_cast<uint32_t>(n) >> 11);
        g.st32(file + 0x38u, 3);
        setReg(ctx, 8, id);
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema), 0x700000u, kCommand, static_cast<uint32_t>(n) >> 11});
        send(0x10u);
        return ret(ctx, g.ld32(at(0x70)));
    }

    // buffered
    while (n != 0)
    {
        // what the buffer holds
        if (static_cast<int32_t>(g.ld32(file + 0x6Cu)) < static_cast<int32_t>(g.ld32(file + 0x74u)))
        {
            const uint32_t buffer = g.ld32(file + 0x70u) | 0x30000000u;
            if (g.ld32(file + 0x6Cu) == 0)
            {
                setReg(ctx, 6, 0xFFFFFFFFu);
                g.st32(file + 0x6Cu, inSector());
            }
            const uint32_t offset = g.ld32(file + 0x6Cu);
            const uint64_t room = sext(g.ld32(file + 0x74u) - offset);
            uint64_t s0 = n < room ? n : room;
            call(rdram, ctx, runtime, 0x1D7F70u, {dest, buffer + offset, static_cast<uint32_t>(s0)});
            n = sext(static_cast<uint32_t>(n) - static_cast<uint32_t>(s0));
            const uint64_t pos = g.ld64(file + 0x10u), end = g.ld64(file);
            setReg64(ctx, 4, pos);
            if (static_cast<int64_t>(end) < static_cast<int64_t>(s0 + pos))
                s0 = sext(static_cast<uint32_t>(end - pos));
            g.st64(file + 0x10u, s0 + pos);
            dest += static_cast<uint32_t>(s0);
            g.st32(file + 0x6Cu, g.ld32(file + 0x6Cu) + static_cast<uint32_t>(s0));
        }
        else
            setReg(ctx, 4, 0x30000000u);

        // whole sectors straight into dest
        if (n >= 0x800u && (dest & 0xFu) == 0 && (g.ld64(file + 0x10u) & 0x7FFu) == 0)
        {
            const uint32_t sectors = static_cast<uint32_t>(n) >> 11, bytes = sectors << 11;
            call(rdram, ctx, runtime, 0x321B90u, {dest, dest + bytes});
            g.st64(file + 0x10u, sext(bytes) + g.ld64(file + 0x10u));
            g.st32(file + 0x38u, 3);
            g.st32(kCommand, g.ld32(file + 0x64u));
            g.st32(kCommand + 4u, sectors);
            g.st32(kCommand + 8u, dest);
            setReg(ctx, 7, 3);
            call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)});
            send(0x30u);
            call(rdram, ctx, runtime, g.ld32(functions + 0x14u), {file, 1});
            n = sext(static_cast<uint32_t>(n) - bytes);
            dest += bytes;
        }
        if (n == 0)
            break;

        // refill the buffer
        g.st32(kCommand, g.ld32(file + 0x64u));
        g.st32(file + 0x38u, 3);
        const uint32_t size = g.ld32(file + 0x74u), buffer = g.ld32(file + 0x70u);
        const int32_t rounded = static_cast<int32_t>(size) >= 0 ? static_cast<int32_t>(size)
                                                                : static_cast<int32_t>(size + 0x7FFu);
        g.st32(kCommand + 8u, buffer);
        g.st32(kCommand + 4u, static_cast<uint32_t>(rounded >> 11));
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema), size, buffer, 0xFFFFFFFFu});
        send(0x50u);
        call(rdram, ctx, runtime, g.ld32(functions + 0x14u), {file, 1});
        setReg(ctx, 5, 0xFFFFFFFFu);
        g.st32(file + 0x6Cu, inSector());
    }
    return ret(ctx, g.ld32(at(0x70)));
}
} // namespace fn_00273c90

// ===== 0x274118 CdStreamSeek (was 00274118_CdStreamSeek.cpp) =====
// 0x274118 CdStreamSeek(result, file, offset, whence): seeks a buffered disc file (64-bit size +0, position +0x10,
// buffer position +0x6C, buffer fill +0x74, file id +0x64) and returns its 16-byte position record (+0x10) through
// result. whence 1 = offset, 2 = position + offset, 3 = size - offset (clamped to 0..size); 0 or anything else
// gives -1 and copies the next 8 stack bytes as they are (the game's uninitialised local). A target inside the
// buffer only moves the buffer position (and calls 0x275158); else the buffer is dropped and a
// seek command to the IOP module {id, sector = target / 2048, 0} at 0x705480 (0x324BB8 on 0x705448, function 6) under the semaphore
// at gp-0x7074 (0x321360 / 0x321340), state +0x38 = 3, and when +0x30 is 0 the file's refill (vtable +0x50,
// entry +0x3C) runs with 1. Returns result.
// PS2RECOMP-QUIRK: the "below 0" clamp is the game's bltzl on the 64-bit target, which PS2Recomp tests as a 32-bit
// value (GPR_S32): a target whose low word has bit 31 set becomes 0 here, where the EE tests bit 63.
#include "ps2x_decomp.h"
namespace fn_00274118 {
PS2X_DECOMP(0x274118, CdStreamSeek, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: the target is at +0x10, the RPC's 9th argument at +0
    const uint32_t result = arg(ctx, 0), file = arg(ctx, 1), whence = arg(ctx, 3);
    const int64_t offset = static_cast<int64_t>(reg64(ctx, 6));
    const uint32_t target = stackFrame.at(0x10);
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
    saveRegister(0x50, 17, true);
    saveRegister(0x40, 18, true);
    saveRegister(0x30, 19, true);
    saveRegister(0x60, 16, true);
    saveRegister(0x20, 31, false);
    const uint32_t vtable = g.ld32(file + 0x50u) + 0x28u; // read after the saves, as the game does (the frame can be the file)
    auto copyOut = [&](uint32_t from) { // lq / sq: both addresses lose their low 4 bits, as on the EE
        const uint32_t to = result & ~15u;
        from &= ~15u;
        g.st64(to, g.ld64(from));
        g.st64(to + 8u, g.ld64(from + 8u));
        loadRegister(0x60, 16, true);
        loadRegister(0x50, 17, true);
        loadRegister(0x40, 18, true);
        loadRegister(0x30, 19, true);
        loadRegister(0x20, 31, false);
        return ret(ctx, result);
    };
    int64_t pos;
    switch (whence)
    {
    case 1: pos = offset; break;
    case 2: pos = offset + static_cast<int64_t>(g.ld64(file + 0x10u)); break;
    case 3: pos = static_cast<int64_t>(g.ld64(file)) - offset; break;
    default:
        g.st64(target, 0xFFFFFFFFFFFFFFFFull);
        return copyOut(target);
    }
    const int64_t size = static_cast<int64_t>(g.ld64(file));
    if (size < pos)
        pos = size;
    else if (static_cast<int32_t>(pos) < 0) // PS2RECOMP-QUIRK: see the header
        pos = 0;
    g.st64(target, static_cast<uint64_t>(pos));
    const int32_t fill = static_cast<int32_t>(g.ld32(file + 0x74u));
    const int32_t inBuffer = static_cast<int32_t>(g.ld32(file + 0x6Cu));
    if (inBuffer < fill)
    {
        const int64_t current = static_cast<int64_t>(g.ld64(file + 0x10u));
        const int64_t start = current - inBuffer, end = current + (fill - inBuffer);
        if (!(pos < start) && !(end < pos))
        {
            g.st64(file + 0x10u, static_cast<uint64_t>(pos));
            g.st32(file + 0x6Cu, static_cast<uint32_t>(pos - start));
            setReg64(ctx, 5, static_cast<uint64_t>(pos)); // what the game leaves in a1-a3
            setReg64(ctx, 6, static_cast<uint64_t>(end));
            setReg(ctx, 7, static_cast<uint32_t>(fill));
            call(rdram, ctx, runtime, 0x275158u, {file});
            return copyOut(file + 0x10u);
        }
    }
    constexpr uint32_t kCommand = 0x705480u;
    const int64_t rounded = pos > -1 ? pos : pos + 0x7FF;
    const uint32_t sector = static_cast<uint32_t>(static_cast<int64_t>(static_cast<uint64_t>(rounded) << 21) >> 32);
    const uint32_t id = g.ld32(file + 0x64u);
    g.st32(file + 0x6Cu, static_cast<uint32_t>(fill));
    g.st64(file + 0x10u, static_cast<uint64_t>(pos));
    const uint32_t sema = g.ld32(reg(ctx, 28) - 0x7074u);
    g.st32(kCommand, id);
    g.st32(kCommand + 4u, sector);
    g.st32(file + 0x38u, 3);
    g.st32(kCommand + 8u, 0);
    setReg(ctx, 5, 0x700000u);
    setReg(ctx, 6, id);
    setReg(ctx, 7, static_cast<uint32_t>(fill));
    call(rdram, ctx, runtime, 0x321360u, {sema});
    g.st32(stackFrame.at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {0x705448u, 6, 0, kCommand, 0x10u, 0, 0, 0});
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(reg(ctx, 28) - 0x7074u)});
    if (g.ld32(file + 0x30u) == 0)
        call(rdram, ctx, runtime, g.ld32(vtable + 0x14u), {file, 1});
    return copyOut(file + 0x10u);
}
} // namespace fn_00274118

// ===== 0x2742F8 CdDeviceCreate (was 002742f8_CdDeviceCreate.cpp) =====
// 0x2742F8 CdDeviceCreate(count, a1 open word, buffers, bufferSize, t0, t1 name, t2 flag, t3 word): makes the
// buffered disc device and binds the IOP module that serves it.
//   A name already known (0x273618) gives 0. The device is 0x5C bytes from RwEngineInstance +0x108 (hint 0x401BE)
//   with its functions +0x14 .. +0x4C (open 0x273A90, close 0x2747C0, read 0x273C90, seek 0x274118, stop 0x2748C8
//   and the rest) and `count` file records of 0x80 bytes from +0x114 (device +0x58): each gets the device +0x50,
//   0 at +0x68, its own slice of the buffers +0x70 and the slice size +0x74 (the game's unrolled store order kept).
//   0x274BB0 DeviceInit(device, count, name, t0) must give 1, else the records and the device are freed (+0x10C)
//   and 0 returned. Then a semaphore (0x321320, parameters in the frame +0x10: initial 1, then max 1) per record
//   (+0x60) and one more for the device (gp-0x7074); gp-0x7078 (the last DMA id) = 0. The SIF: 0x326E90, with the
//   flag 0x323F00(0x705400, 6), the handlers 0x274A80 (4) and 0x274B58 (5) through 0x323F18, 0x326EE0, then
//   0x3249D8 binds the client 0x705448 to server 0x525446 (a delay of 10000 between tries) until its server word
//   (+0x24) is set. The open command at 0x705480 {count, a1, 0x30, 0x10, flag, t3} (t3 also at gp-0x7070) goes
//   through 0x3215A0(0) and 0x324BB8 sceSifCallRpc(client, 1, 0, command, 0x18, 0x705580, 0x20, 0, 0); a reply
//   word of 0 frees the records and the device and gives 0. Returns the device.
// a0-a3 are left as the game leaves them at the calls (fake callees in the kit hash them).
#include "ps2x_decomp.h"
namespace fn_002742f8 {
PS2X_DECOMP(0x2742F8, CdDeviceCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xE0); // the game's stack frame: the semaphore parameters +0x10, a1 / t3 kept at +0x30 / +0x34
    constexpr uint32_t kEngine = 0x730FC8u, kClient = 0x705448u, kCommand = 0x705480u, kReply = 0x705580u;
    const uint32_t count = arg(ctx, 0), buffers = arg(ctx, 2), size = arg(ctx, 3);
    const uint32_t t0 = reg(ctx, 8), name = reg(ctx, 9), flag = reg(ctx, 10);
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    g.st32(at(0x30), arg(ctx, 1));
    g.st32(at(0x34), reg(ctx, 11));
    if (call(rdram, ctx, runtime, 0x273618u, {name}) != 0)
        return ret(ctx, 0);

    // the device and its functions
    const uint32_t device = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {0x5Cu, 0x401BEu});
    g.st32(device + 0x18u, 0x2749A8u);
    g.st32(device + 0x1Cu, 0x274998u);
    g.st32(device + 0x14u, 0x274798u);
    g.st32(device + 0x28u, 0x273A90u);
    g.st32(device + 0x2Cu, 0x2747C0u);
    g.st32(device + 0x30u, 0x273C90u);
    g.st32(device + 0x34u, 0x274838u);
    g.st32(device + 0x38u, 0x274118u);
    g.st32(device + 0x3Cu, 0x274848u);
    g.st32(device + 0x40u, 0x2748C8u);
    g.st32(device + 0x44u, 0x275020u);
    g.st32(device + 0x48u, 0x274990u);
    g.st32(device + 0x4Cu, 0x274970u);
    setReg(ctx, 7, 0x273A90u);
    const uint32_t files = call(rdram, ctx, runtime, g.ld32(kEngine + 0x114u), {count, 0x80u, 0x401BEu});
    g.st32(device + 0x58u, files);

    // the file records, in the game's store order: the first count & 3 one at a time, then four at a time
    if (static_cast<int32_t>(count) > 0)
    {
        uint32_t buffer = buffers, left = count, record = files;
        auto one = [&](bool sizeFirst) {
            if (sizeFirst)
                g.st32(record + 0x74u, size);
            g.st32(record + 0x70u, buffer);
            g.st32(record + 0x50u, device);
            buffer += size;
            if (!sizeFirst)
                g.st32(record + 0x74u, size);
            g.st32(record + 0x68u, 0);
            record += 0x80u;
            --left;
        };
        const uint32_t odd = count & 3u;
        for (uint32_t i = 0; i < odd; ++i)
            one(odd == 3u && i == 0);
        for (; left != 0; left -= 4u, record += 0x200u)
        {
            const uint32_t r[4] = {record, record + 0x80u, record + 0x100u, record + 0x180u};
            g.st32(r[0] + 0x74u, size);
            g.st32(r[0] + 0x68u, 0);
            g.st32(r[0] + 0x70u, buffer);
            g.st32(r[1] + 0x74u, size);
            buffer += size;
            g.st32(r[1] + 0x68u, 0);
            g.st32(r[1] + 0x70u, buffer);
            g.st32(r[2] + 0x74u, size);
            buffer += size;
            g.st32(r[2] + 0x70u, buffer);
            g.st32(r[2] + 0x68u, 0);
            buffer += size;
            g.st32(r[3] + 0x74u, size);
            g.st32(r[3] + 0x70u, buffer);
            g.st32(r[0] + 0x50u, device);
            buffer += size;
            g.st32(r[1] + 0x50u, device);
            g.st32(r[2] + 0x50u, device);
            g.st32(r[3] + 0x50u, device);
            g.st32(r[3] + 0x68u, 0);
        }
    }

    // free the records and the device; gives 0
    auto fail = [&]() {
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {g.ld32(device + 0x58u)});
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {device});
        return ret(ctx, 0);
    };
    if (call(rdram, ctx, runtime, 0x274BB0u, {device, count, name, t0}) != 1u)
        return fail();

    // the semaphores
    g.st32(at(0x14), 1);
    const uint32_t records = g.ld32(device + 0x58u);
    g.st32(at(0x18), 0);
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(count); ++i)
        g.st32(records + i * 0x80u + 0x60u, call(rdram, ctx, runtime, 0x321320u, {at(0x10)}));
    g.st32(at(0x18), 1);
    g.st32(gp - 0x7074u, call(rdram, ctx, runtime, 0x321320u, {at(0x10)}));
    g.st32(gp - 0x7078u, 0);

    // the SIF and the server
    call(rdram, ctx, runtime, 0x326E90u, {});
    setReg(ctx, 4, 0x700000u);
    if (flag != 0)
        call(rdram, ctx, runtime, 0x323F00u, {0x705400u, 6});
    call(rdram, ctx, runtime, 0x323F18u, {4, 0x274A80u, device});
    call(rdram, ctx, runtime, 0x323F18u, {5, 0x274B58u, device});
    call(rdram, ctx, runtime, 0x326EE0u, {});
    do
    {
        call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x525446u, 0});
        setReg(ctx, 3, 0xFFFFFFFFu); // the delay loop's counter
        setReg(ctx, 5, 0x520000u);
    } while (g.ld32(kClient + 0x24u) == 0);

    // the open command
    g.st32(kCommand, count);
    g.st32(kCommand + 0xCu, 0x10u);
    g.st32(kCommand + 4u, g.ld32(at(0x30)));
    g.st32(kCommand + 0x10u, flag);
    g.st32(kCommand + 8u, 0x30u);
    const uint32_t word = g.ld32(at(0x34));
    g.st32(gp - 0x7070u, word);
    g.st32(kCommand + 0x14u, word);
    call(rdram, ctx, runtime, 0x3215A0u, {0});
    g.st32(at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 1, 0, kCommand, 0x18u, kReply, 0x20u, 0});
    if (g.ld32(kReply) == 0)
        return fail();
    return ret(ctx, device);
}
} // namespace fn_002742f8

// ===== 0x274798 GetRecord128 (was 00274798_GetRecord128.cpp) =====
// 0x274798 GetRecord128(table, index): the index-th 128-byte record of the table (array at +0x58) when index is
// below the count (+4, unsigned), else 0.
#include "ps2x_decomp.h"
namespace fn_00274798 {
PS2X_DECOMP(0x274798, GetRecord128, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), index = arg(ctx, 1);
    if (index >= g.ld32(table + 4u))
        return ret(ctx, 0);
    const uint32_t records = g.ld32(table + 0x58u);
    setReg(ctx, 3, records);
    return ret(ctx, records + (index << 7));
}
} // namespace fn_00274798

// ===== 0x2747C0 SendRpcRequest4 (was 002747c0_SendRpcRequest4.cpp) =====
// 0x2747C0 SendRpcRequest4(request): under the semaphore at gp - 0x7074, puts the request's word +0x64 into the
// 16-byte send buffer 0x705480 and makes the blocking SIF RPC call 4 on the client 0x705448 (0x324BB8
// sceSifCallRpc(client, 4, 0, send, 16, 0, 0, 0, 0)); marks the request sent (+0x38 = 1, +0x68 = 0) first.
#include "ps2x_decomp.h"
namespace fn_002747c0 {
PS2X_DECOMP(0x2747C0, SendRpcRequest4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t request = arg(ctx, 0);
    const uint32_t sema = reg(ctx, 28) - 0x7074u;
    constexpr uint32_t kClient = 0x705448u, kSendBuffer = 0x705480u;

    const uint32_t value = g.ld32(request + 0x64u);
    g.st32(request + 0x68u, 0);
    g.st32(kSendBuffer, value);
    g.st32(request + 0x38u, 1);
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema), value, 1}); // WaitSema

    g.st32(stackFrame.at(0), 0); // 9th argument: end-function parameter
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 4, 0, kSendBuffer, 0x10, 0, 0, 0});
    setReg(ctx, 4, g.ld32(sema));
    call(rdram, ctx, runtime, 0x321340u); // SignalSema
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002747c0

// ===== 0x274838 SetState2Return0 (was 00274838_SetState2Return0.cpp) =====
// 0x274838 SetState2Return0(object): object->+0x3C = 2; returns 0.
#include "ps2x_decomp.h"
namespace fn_00274838 {
PS2X_DECOMP(0x274838, SetState2Return0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 3, 2);
    g.st32(arg(ctx, 0) + 0x3Cu, 2);
    return ret(ctx, 0);
}
} // namespace fn_00274838

// ===== 0x274848 UpdateRequestState (was 00274848_UpdateRequestState.cpp) =====
// 0x274848 UpdateRequestState(request, wait): returns the request's state (+0x38) after bringing it up to date. A
// request in state 3 returns 3 at once unless wait is set, then waits on its semaphore (+0x60) first. In phase 5
// (+0x40) the byte count +0x44 = position +0x10 - start +0x20 (64-bit, kept as int); then, unless +0x68 is set,
// 0x275158 updates the request.
#include "ps2x_decomp.h"
namespace fn_00274848 {
PS2X_DECOMP(0x274848, UpdateRequestState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t request = arg(ctx, 0);
    if (g.ld32(request + 0x38u) == 3u)
    {
        if (arg(ctx, 1) == 0)
            return ret(ctx, 3);
        setReg(ctx, 4, g.ld32(request + 0x60u));
        call(rdram, ctx, runtime, 0x321360u); // WaitSema
    }
    bool update = true;
    if (g.ld32(request + 0x40u) == 5u)
    {
        const uint64_t done = g.ld64(request + 0x10u) - g.ld64(request + 0x20u);
        g.st32(request + 0x44u, static_cast<uint32_t>(done));
        update = g.ld32(request + 0x68u) == 0;
    }
    if (update)
    {
        setReg(ctx, 4, request);
        call(rdram, ctx, runtime, 0x275158u);
    }
    return ret(ctx, g.ld32(request + 0x38u));
}
} // namespace fn_00274848

// ===== 0x2748C8 CdStreamSendStop (was 002748c8_CdStreamSendStop.cpp) =====
// 0x2748C8 CdStreamSendStop(file): for a buffered disc file that is reading ahead (+0x30 set and state +0x38 == 3),
// tells the IOP module to stop: first waits for the last command's DMA (its id at gp-0x7078, 0x3216C0
// sceSifDmaStat until it goes negative) and forgets it, then puts the file id byte (+0x64) | 0x100 in the command
// packet at 0x7055C0 (+0xC) and sends it (0x324118 sceSifSendCmd(4, packet, 0x10, 0, 0, 0)) until that gives a DMA
// id, which is kept at gp-0x7078. Returns 1, or 0 when the file was not reading ahead.
#include "ps2x_decomp.h"
namespace fn_002748c8 {
PS2X_DECOMP(0x2748C8, CdStreamSendStop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kPacket = 0x7055C0u;
    const uint32_t file = arg(ctx, 0);
    const uint32_t lastDma = reg(ctx, 28) - 0x7078u;
    if (g.ld32(file + 0x30u) == 0 || g.ld32(file + 0x38u) != 3u)
        return ret(ctx, 0);
    if (g.ld32(lastDma) != 0)
    {
        while (static_cast<int32_t>(call(rdram, ctx, runtime, 0x3216C0u, {g.ld32(lastDma)})) >= 0)
        {
        }
        g.st32(lastDma, 0);
    }
    g.st32(kPacket + 0xCu, g.ld8(file + 0x64u) | 0x100u);
    uint32_t dma;
    do
    {
        dma = call(rdram, ctx, runtime, 0x324118u, {4, kPacket, 0x10u, 0, 0, 0});
        g.st32(lastDma, dma);
    } while (dma == 0);
    return ret(ctx, 1);
}
} // namespace fn_002748c8

// ===== 0x274970 CallOpenAndStart (was 00274970_CallOpenAndStart.cpp) =====
// 0x274970 CallOpenAndStart(...): a wrapper of OpenAndStart: calls 0x274FD0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_00274970 {
PS2X_DECOMP(0x274970, CallOpenAndStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x274FD0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00274970

// ===== 0x274990 GetField38_274990 (was 00274990_GetField38_274990.cpp) =====
// 0x274990 GetField38(object): the word at object + 0x38 (only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00274990 {
PS2X_DECOMP(0x274990, GetField38_274990, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x38u));
}
} // namespace fn_00274990

// ===== 0x274998 GetTable6B3818 (was 00274998_GetTable6B3818.cpp) =====
// 0x274998 GetTable6B3818(): the address of the table at 0x6B3818 (.sdata).
#include "ps2x_decomp.h"
namespace fn_00274998 {
PS2X_DECOMP(0x274998, GetTable6B3818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0x6B3818u);
}
} // namespace fn_00274998

// ===== 0x2749A8 CloseRpcDevice (was 002749a8_CloseRpcDevice.cpp) =====
// 0x2749A8 CloseRpcDevice(device): sends SIF RPC call 13 (0x324BB8 sceSifCallRpc(0x705448, 13, 0, 0x705480, 0x40,
// 0x705600, 0x10, 0, 0)) under the semaphore at gp - 0x7074, deletes each of the device's request semaphores (count
// +4, the requests at +0x58, 0x80 bytes each, semaphore at +0x60) and that semaphore (0x321330 DeleteSema), then
// frees the request array (RwEngineInstance free, 0x730FC8 + 0x10C) and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_002749a8 {
PS2X_DECOMP(0x2749A8, CloseRpcDevice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t device = arg(ctx, 0);
    const uint32_t sema = reg(ctx, 28) - 0x7074u;
    uint32_t request = g.ld32(device + 0x58u);
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)}); // WaitSema
    g.st32(stackFrame.at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {0x705448u, 0xD, 0, 0x705480u, 0x40, 0x705600u, 0x10, 0});
    setReg(ctx, 4, g.ld32(sema));
    call(rdram, ctx, runtime, 0x321340u); // SignalSema
    request += 0x60u;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(device + 4u)); ++i, request += 0x80u)
    {
        setReg(ctx, 4, g.ld32(request));
        call(rdram, ctx, runtime, 0x321330u); // DeleteSema
    }
    setReg(ctx, 4, g.ld32(sema));
    call(rdram, ctx, runtime, 0x321330u);
    setReg(ctx, 4, g.ld32(device + 0x58u));
    call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002749a8

// ===== 0x274A70 GetGlobal705580 (was 00274a70_GetGlobal705580.cpp) =====
// 0x274A70 GetGlobal705580(): the word stored at 0x705580.
#include "ps2x_decomp.h"
namespace fn_00274a70 {
PS2X_DECOMP(0x274A70, GetGlobal705580, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg(ctx, 3, 0x700000u);
    return ret(ctx, ld32(rdram, 0x705580u));
}
} // namespace fn_00274a70

// ===== 0x274A80 FileReleaseSlot274A80 (was 00274a80_FileReleaseSlot274A80.cpp) =====
// 0x274A80 FileReleaseSlot274A80(handle, owner) (PS2 file layer): the slot = owner's table (+0x58) + handle's index
// byte (+0xC) * 0x80. Records the slot's byte count (+0x44 = the low word of the doubleword +0x10 minus +0x20), asks
// the slot semaphore's state (0x3213A0 ReferSemaStatus(slot+0x60, &status)), takes the global lock (0x321380
// WaitSema(gp-0x7080)) and marks the slot state 2 (+0x38). With a pending buffer (+0x30) it signals the slot semaphore
// (0x321350 SignalSema) once for each waiter the status reported (status word +0xC); else once when the count
// (status +0) was 0. Releases the lock, and runs 0x275158(slot) when the slot has a close callback (+0x68).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00274a80 {
PS2X_DECOMP(0x274A80, FileReleaseSlot274A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the callee is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28), status = frame.at(0);
    const uint32_t slot = g.ld32(arg(ctx, 1) + 0x58u) + (static_cast<uint32_t>(g.ld8(arg(ctx, 0) + 0xCu)) << 7);
    const uint64_t diff = g.ld64(slot + 0x10u) - g.ld64(slot + 0x20u);
    g.st32(slot + 0x44u, static_cast<uint32_t>(diff));
    setReg64(ctx, 3, g.ld64(slot + 0x20u));
    call(rdram, ctx, runtime, 0x3213A0u, {g.ld32(slot + 0x60u), status});
    call(rdram, ctx, runtime, 0x321380u, {g.ld32(gp - 0x7080u)});
    g.st32(slot + 0x38u, 2);
    setReg(ctx, 3, 2);
    setReg(ctx, 2, g.ld32(slot + 0x30u));
    if (g.ld32(slot + 0x30u) != 0)
    {
        for (bool first = true;; first = false)
        {
            const int32_t waiters = static_cast<int32_t>(g.ld32(status + 0xCu));
            g.st32(status + 0xCu, static_cast<uint32_t>(waiters - 1));
            // v0 / v1 as the game's loop leaves them (the semaphore calls keep them): the loop's first test has
            // them the other way round from its later ones
            setReg(ctx, first ? 3 : 2, static_cast<uint32_t>(waiters));
            setReg(ctx, first ? 2 : 3, static_cast<uint32_t>(waiters - 1));
            if (waiters <= 0)
                break;
            call(rdram, ctx, runtime, 0x321350u, {g.ld32(slot + 0x60u)});
        }
    }
    else
    {
        setReg(ctx, 2, g.ld32(status));
        if (g.ld32(status) == 0)
            call(rdram, ctx, runtime, 0x321350u, {g.ld32(slot + 0x60u)});
    }
    call(rdram, ctx, runtime, 0x321350u, {g.ld32(gp - 0x7080u)});
    if (g.ld32(slot + 0x68u) != 0)
        call(rdram, ctx, runtime, 0x275158u, {slot});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00274a80

// ===== 0x274B58 MapModeTo08 (was 00274b58_MapModeTo08.cpp) =====
// 0x274B58 MapModeTo08(src, dst): dst+8 = 2 / 4 / 5 / 6 for src's mode (+0xC) 0 / 1 / 2 / 3; other modes leave it.
#include "ps2x_decomp.h"
namespace fn_00274b58 {
PS2X_DECOMP(0x274B58, MapModeTo08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mode = g.ld32(arg(ctx, 0) + 0xCu);
    const uint32_t dst = arg(ctx, 1);
    setReg(ctx, 3, mode);
    static const uint32_t kMapped[4] = {2, 4, 5, 6};
    if (mode < 4u)
    {
        g.st32(dst + 8u, kMapped[mode]);
        return ret(ctx, kMapped[mode]);
    }
    return ret(ctx, 6);
}
} // namespace fn_00274b58

// ===== 0x274BB0 DeviceInit (was 00274bb0_DeviceInit.cpp) =====
// 0x274BB0 DeviceInit(device, count, name, argument): 2 when 0x273760(device) fails, 6 when 0x2737B8(name) says the
// name is taken. Else copies the name to +0x50 (RwEngineInstance strcpy +0xCC), sets count (+4), clears +0x10, and
// for each of the count files (the device's +0x14 gives file i) sets the file's +0x38 = 1 and +0x30 = the device's
// +0x10. Clears +0xC, then 0x2750B0(device, argument); when that gives 1: +0x24 = 0, state +8 = 2, +0x20 = 0.
// Returns what 0x2750B0 gave.
#include "ps2x_decomp.h"
namespace fn_00274bb0 {
PS2X_DECOMP(0x274BB0, DeviceInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t device = arg(ctx, 0), name = arg(ctx, 2), argument = arg(ctx, 3);
    const int32_t count = static_cast<int32_t>(arg(ctx, 1));
    if (call(rdram, ctx, runtime, 0x273760u, {device}) == 0)
        return ret(ctx, 2);
    if (call(rdram, ctx, runtime, 0x2737B8u, {name}) != 0)
        return ret(ctx, 6);
    call(rdram, ctx, runtime, g.ld32(0x731094u), {device + 0x50u, name});
    g.st32(device + 4u, static_cast<uint32_t>(count));
    g.st32(device + 0x10u, 0);
    // the game unrolls this by four, which sets the order of its loads and stores (a file can sit on the device):
    // a lone call (the count % 4 first ones) reads +0x10, then stores +0x38 and +0x30; in a group of four the
    // 2nd-4th calls jump through a2 (the function, read before the previous file's +0x30 / +0x38 stores)
    auto open = [&](int32_t i, uint32_t fn) {
        return call(rdram, ctx, runtime, fn, {device, static_cast<uint32_t>(i)});
    };
    auto finish = [&](uint32_t file) {
        const uint32_t owner = g.ld32(device + 0x10u);
        g.st32(file + 0x38u, 1);
        g.st32(file + 0x30u, owner);
    };
    int32_t i = 0;
    if (count > 0)
    {
        for (const int32_t extra = count & 3; i < extra; ++i)
            finish(open(i, g.ld32(device + 0x14u)));
        while (i < count)
        {
            uint32_t file = open(i, g.ld32(device + 0x14u));
            for (int32_t k = 1; k < 4; ++k)
            {
                const uint32_t owner = g.ld32(device + 0x10u), fn = g.ld32(device + 0x14u);
                g.st32(file + 0x30u, owner);
                g.st32(file + 0x38u, 1);
                setReg(ctx, 6, fn);
                file = open(i + k, fn);
            }
            finish(file);
            i += 4;
        }
    }
    g.st32(device + 0xCu, 0);
    const uint32_t result = call(rdram, ctx, runtime, 0x2750B0u, {device, argument});
    if (result == 1)
    {
        g.st32(device + 0x24u, 0);
        g.st32(device + 8u, 2);
        g.st32(device + 0x20u, 0);
    }
    return ret(ctx, result);
}
} // namespace fn_00274bb0

// ===== 0x274D88 SkipPastColon (was 00274d88_SkipPastColon.cpp) =====
// 0x274D88 SkipPastColon(text): finds the first ':' in text (checking i < rwstrlen(text) before each character, the
// length asked again every time) and returns the address after it; with no ':' returns text itself (the whole
// register).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00274d88 {
PS2X_DECOMP(0x274D88, SkipPastColon, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t text = reg64(ctx, 4);
    const uint32_t t = static_cast<uint32_t>(text);
    int32_t i = 0;
    for (;;)
    {
        const uint32_t strlenFn = g.ld32(rw_engine::kStrlen);
        setReg(ctx, 3, rw_engine::kGlobals);
        setReg(ctx, 2, strlenFn);
        setReg64(ctx, 4, text);
        const int32_t length = static_cast<int32_t>(call(rdram, ctx, runtime, strlenFn));
        if (!(i < length))
        {
            setReg64(ctx, 2, text);
            return retVoid(ctx);
        }
        const int8_t c = static_cast<int8_t>(g.ld8(t + static_cast<uint32_t>(i)));
        setReg(ctx, 4, 0x3A);
        if (c == ':')
            break;
        ++i;
    }
    ret(ctx, t + static_cast<uint32_t>(i) + 1u);
}
} // namespace fn_00274d88

// ===== 0x274DF8 JoinPath (was 00274df8_JoinPath.cpp) =====
// 0x274DF8 JoinPath(path, size, prefix, rest, separator): when both fit (strlen 0x312AE0 of each, their sum below
// size), copies prefix (RwEngineInstance strcpy +0xCC) and then rest with its 0, turning every '/' and '\\' of rest
// into separator (a signed char). Returns path, or 0 when they do not fit.
#include "ps2x_decomp.h"
namespace fn_00274df8 {
PS2X_DECOMP(0x274DF8, JoinPath, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint32_t path = arg(ctx, 0), size = arg(ctx, 1), prefix = arg(ctx, 2), rest = arg(ctx, 3);
    const uint8_t separator = static_cast<uint8_t>(arg(ctx, 4));
    const int32_t prefixLength = static_cast<int32_t>(call(rdram, ctx, runtime, 0x312AE0u, {prefix}));
    const int32_t restLength = static_cast<int32_t>(call(rdram, ctx, runtime, 0x312AE0u, {rest}));
    if (static_cast<int32_t>(size - 1u) < prefixLength + restLength)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, g.ld32(0x731094u), {path, prefix}); // RwEngineInstance +0xCC strcpy
    if (restLength < 0)
        return ret(ctx, path);
    const uint32_t to = path + static_cast<uint32_t>(prefixLength);
    for (uint32_t i = 0; i <= static_cast<uint32_t>(restLength); ++i)
    {
        const uint8_t c = g.ld8(rest + i);
        g.st8(to + i, (c == '/' || c == '\\') ? separator : c);
    }
    return ret(ctx, path);
}
} // namespace fn_00274df8

// ===== 0x274FD0 OpenAndStart (was 00274fd0_OpenAndStart.cpp) =====
// 0x274FD0 OpenAndStart(obj, name): handle = 0x2738E0(obj, name, 1, 0, 0); if that gave none returns 0, otherwise
// calls obj's start function (+0x2C) with the handle (other registers as 0x2738E0 left them) and returns 1.
#include "ps2x_decomp.h"
namespace fn_00274fd0 {
PS2X_DECOMP(0x274FD0, OpenAndStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 6, 1);
    setReg64(ctx, 7, 0);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2738E0u);
    const uint64_t handle = reg64(ctx, 2);
    setReg64(ctx, 4, handle);
    if (handle == 0)
        return ret(ctx, 0);
    const uint32_t start = g.ld32(obj + 0x2Cu);
    setReg(ctx, 2, start);
    call(rdram, ctx, runtime, start);
    ret(ctx, 1);
}
} // namespace fn_00274fd0

// ===== 0x275020 ReachedLimit64 (was 00275020_ReachedLimit64.cpp) =====
// 0x275020 ReachedLimit64(p): with p+0x10 (64-bit) of -1 returns 1; otherwise returns 1 if it is not below the
// 64-bit value at p+0 (signed), else 0.
#include "ps2x_decomp.h"
namespace fn_00275020 {
PS2X_DECOMP(0x275020, ReachedLimit64, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const int64_t value = static_cast<int64_t>(g.ld64(p + 0x10u));
    setReg64(ctx, 3, static_cast<uint64_t>(value));
    if (value == -1)
        return ret(ctx, 1);
    return ret(ctx, value < static_cast<int64_t>(g.ld64(p)) ? 0u : 1u);
}
} // namespace fn_00275020

// ===== 0x275050 CallStateHook (was 00275050_CallStateHook.cpp) =====
// 0x275050 CallStateHook(obj, which): which 1 calls obj's hook at +0x20, which 2 its hook at +0x24, each with
// obj + 0x50 and only when set (returning 0 when not set, else what the hook returns); any other which returns 2.
#include "ps2x_decomp.h"
namespace fn_00275050 {
PS2X_DECOMP(0x275050, CallStateHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint64_t which = reg64(ctx, 5);
    uint32_t hookOffset;
    if (which == 1)
        hookOffset = 0x20u;
    else if (which == 2)
        hookOffset = 0x24u;
    else
        return ret(ctx, 2);
    const uint32_t hook = g.ld32(obj + hookOffset);
    if (hook == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, hook);
    call(rdram, ctx, runtime, hook, {obj + 0x50u});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00275050

// ===== 0x2750B0 SetNameCopy (was 002750b0_SetNameCopy.cpp) =====
// 0x2750B0 SetNameCopy(object, name): 7 when 0x273870(name) says no (non-zero); else replaces the object's name
// (+0x0C, freed first) with a fresh copy (RwEngineInstance strlen +0xF4, malloc +0x108 with hint 0x401BE, strcpy +0xCC)
// and returns 1.
#include "ps2x_decomp.h"
namespace fn_002750b0 {
PS2X_DECOMP(0x2750B0, SetNameCopy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t object = arg(ctx, 0), name = arg(ctx, 1);
    if (call(rdram, ctx, runtime, 0x273870u, {name}) != 0)
        return ret(ctx, 7);
    const uint32_t old = g.ld32(object + 0x0Cu);
    if (old != 0)
    {
        setReg(ctx, 4, old);
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu));
    }
    setReg(ctx, 4, name);
    const uint32_t length = call(rdram, ctx, runtime, g.ld32(kEngine + 0xF4u));
    const uint32_t copy = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {length + 1u, 0x401BE});
    g.st32(object + 0x0Cu, copy);
    call(rdram, ctx, runtime, g.ld32(kEngine + 0xCCu), {copy, name});
    return ret(ctx, 1);
}
} // namespace fn_002750b0

// ===== 0x275158 CompleteRequest (was 00275158_CompleteRequest.cpp) =====
// 0x275158 CompleteRequest(request): finishes a pending request. NULL returns at once (v0 left as it was); one
// that is not active (+0x30 == 0) returns 1. If its state (+0x40) is already 1 (done) returns 1. Otherwise marks it
// done (state 1) and, when it has a completion callback (+0x48), calls callback(request, value, +0x38, old state,
// +0x4C) and returns what that returns, where value is the word at +0x10 for state 4 and the word at +0x44
// otherwise; with no callback returns 1.
#include "ps2x_decomp.h"
namespace fn_00275158 {
PS2X_DECOMP(0x275158, CompleteRequest, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t request = reg64(ctx, 4);
    const uint32_t r = static_cast<uint32_t>(request);
    setReg64(ctx, 9, request);
    if (request == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (g.ld32(r + 0x30u) == 0)
        return ret(ctx, 1);
    const uint32_t state = g.ld32(r + 0x40u);
    setReg(ctx, 7, state);
    if (state == 1)
    {
        g.st32(r + 0x40u, 1);
        return ret(ctx, 1);
    }
    if (g.ld32(r + 0x48u) == 0)
    {
        g.st32(r + 0x40u, 1);
        return ret(ctx, 1);
    }
    const uint32_t value = state == 4 ? g.ld32(r + 0x10u) : g.ld32(r + 0x44u);
    const uint32_t callback = g.ld32(r + 0x48u);
    setReg64(ctx, 2, 1);
    setReg(ctx, 3, callback);
    g.st32(r + 0x40u, 1);
    call(rdram, ctx, runtime, callback, {r, value, g.ld32(r + 0x38u), state, g.ld32(r + 0x4Cu)});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00275158

// ===== 0x2751E0 RegisteredTypeStreamRead (was 002751e0_RegisteredTypeStreamRead.cpp) =====
// 0x2751E0 RegisteredTypeStreamRead(stream): reads an object of a registered type. Reads the version (u32, must
// be 0x100) and the type id (0x249EF8); the id is looked up in the type table at 0x705668 (gp[-0x784C] entries of
// 0x30 bytes, id at +0): not found reports error 0x1B7 (0x24A120(2), 0x24A068) and returns 0. Then reads the
// element count, a u32 and a real (0x249EA8), looks the type up again, and allocates (RwEngineInstance malloc
// 0x7310D0, hint 0x3001B) count * type[8] + type[0x2C] + 0x18 bytes: {type +0, count +4, the u32 +8, the real
// +0xC, elements +0x10 (= +0x18), extra +0x14 (after the elements when type[0x2C] > 0, else 0)} (the result is
// not checked before these stores). The type's reader type[0x20](stream, object) is then called (first lookup's
// entry) and the object returned; any failed read returns 0.
// (The game unrolls the lookups by four; their a0-a2 / t0-t2 are left as in the game.)
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002751e0 {
PS2X_DECOMP(0x2751E0, RegisteredTypeStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // errors +0 / +0x10, version +0x20, id +0x24, count +0x28, u32 +0x2C, real +0x30
    const uint32_t stream = arg(ctx, 0);
    constexpr uint32_t kTypes = 0x705668u, kMalloc = 0x7310D0u;
    // the game's prologue saves (sq / sd / swc1 into its frame) and epilogue loads: callees can see them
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x70, 18}, {0x90, 16}, {0x80, 17}, {0x60, 19}, {0x50, 20}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x40, 31, false);
    g.st32(stackFrame.at(0xA0), std::bit_cast<uint32_t>(ctx->f[20]));
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x40, 31, false);
        ctx->f[20] = std::bit_cast<float>(g.ld32(stackFrame.at(0xA0)));
        return ret(ctx, value);
    };
    auto readU32 = [&](uint32_t to) { return call(rdram, ctx, runtime, 0x249EF8u, {stream, to, 4}) != 0; };
    // the type with this id, or 0 (after reporting error 0x1B7 through the error at `error`), with the search's
    // registers left as the game's unrolled loop leaves them
    auto findType = [&](uint32_t id, uint32_t error) -> uint32_t {
        const int32_t n = static_cast<int32_t>(g.ld32(reg(ctx, 28) - 0x784Cu));
        setReg(ctx, 6, 0);
        setReg(ctx, 7, id);
        setReg(ctx, 4, static_cast<uint32_t>(n));
        int32_t found = -1;
        if (n > 0)
        {
            const uint32_t r = static_cast<uint32_t>(n) & 3u;
            setReg(ctx, 9, static_cast<uint32_t>(n));
            setReg(ctx, 10, 0x700000u);
            for (int32_t k = 0; k < n; ++k)
                if (g.ld32(kTypes + static_cast<uint32_t>(k) * 0x30u) == id)
                {
                    found = k;
                    break;
                }
            if (found >= 0)
            {
                const uint32_t k = static_cast<uint32_t>(found);
                const uint32_t start = k < r ? k : r + (k - r) / 4u * 4u; // the unrolled block it was found in
                setReg(ctx, 4, kTypes + k * 0x30u);
                setReg(ctx, 5, kTypes + start * 0x30u);
                setReg(ctx, 6, start);
                setReg(ctx, 8, kTypes + (k < r ? k : r) * 0x30u);
                return kTypes + k * 0x30u;
            }
            setReg(ctx, 4, kTypes + static_cast<uint32_t>(n - 1) * 0x30u);
            setReg(ctx, 5, kTypes + static_cast<uint32_t>(n) * 0x30u);
            setReg(ctx, 6, static_cast<uint32_t>(n));
            setReg(ctx, 8, kTypes + r * 0x30u);
        }
        g.st32(error, 0x1B7);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {2}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return 0;
    };
    setReg(ctx, 18, stream);

    const uint32_t versionAt = stackFrame.at(0x20), idAt = stackFrame.at(0x24), countAt = stackFrame.at(0x28);
    const uint32_t wordAt = stackFrame.at(0x2C), realAt = stackFrame.at(0x30);
    if (!readU32(versionAt) || g.ld32(versionAt) != 0x100u || !readU32(idAt))
        return finish(0);
    const uint32_t reader = findType(g.ld32(idAt), stackFrame.at(0));
    setReg(ctx, 19, reader);
    if (reader == 0 || !readU32(countAt) || !readU32(wordAt) ||
        call(rdram, ctx, runtime, 0x249EA8u, {stream, realAt, 4}) == 0)
        return finish(0);

    setReg(ctx, 11, stackFrame.at(0x10));
    const uint32_t count = g.ld32(countAt), word = g.ld32(wordAt);
    setReg(ctx, 17, count);
    setReg(ctx, 20, word);
    const float real = std::bit_cast<float>(g.ld32(realAt));
    ctx->f[20] = real;
    const uint32_t type = findType(g.ld32(idAt), stackFrame.at(0x10));
    setReg(ctx, 16, type);
    if (type == 0)
        return finish(0);

    setReg(ctx, 6, 0x730000u);
    const uint32_t object =
        call(rdram, ctx, runtime, g.ld32(kMalloc), {count * g.ld32(type + 8u) + g.ld32(type + 0x2Cu) + 0x18u, 0x3001Bu});
    g.st32(object + 8u, word);
    g.st32(object + 4u, count);
    g.st32(object + 0xCu, std::bit_cast<uint32_t>(real));
    g.st32(object, type);
    g.st32(object + 0x10u, object + 0x18u);
    if (static_cast<int32_t>(g.ld32(type + 0x2Cu)) > 0)
    {
        const uint32_t elements = count * g.ld32(type + 8u);
        setReg(ctx, 4, elements);
        g.st32(object + 0x14u, elements + object + 0x18u);
    }
    else
        g.st32(object + 0x14u, 0);
    setReg(ctx, 16, object);
    if (object == 0)
        return finish(0);
    call(rdram, ctx, runtime, g.ld32(reader + 0x20u), {stream, object});
    return finish(object);
}
} // namespace fn_002751e0

// ===== 0x275570 AnimInterpolatorSetCurrentAnim (was 00275570_AnimInterpolatorSetCurrentAnim.cpp) =====
// 0x275570 AnimInterpolatorSetCurrentAnim(interpolator, animation): makes the animation current: interpolator[0] =
// animation, the time (+4) = 0, and the animation's scheme (animation[0]: {type +0, keyframe size +4, interpolated
// keyframe size +8, apply / blend / interpolate / add callbacks +0xC / +0x10 / +0x14 / +0x18}) copied into the
// interpolator (node stride +0x24, keyframe size +0x28, callbacks +0x3C..+0x48). Each of the +0x2C nodes (+0x4C on,
// +0x24 apart) is first interpolated with f12 = 0 between keyframe i and keyframe i + count (interpolate(node, k[i],
// k[i + count], 0, animation[0x14])), then pointed at that pair {+0 = k[i], +4 = k[i + count]}; the next keyframe
// (+8) becomes k[2 * count]. The keyframes are animation[0x10], keyframe size apart. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00275570 {
PS2X_DECOMP(0x275570, AnimInterpolatorSetCurrentAnim, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t interp = arg(ctx, 0), animation = arg(ctx, 1);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x30, 16}, {0x20, 17}, {0x10, 18}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    setReg(ctx, 17, interp);
    setReg(ctx, 18, animation);
    setReg(ctx, 16, 0);

    g.st32(interp, animation);
    const uint32_t scheme = g.ld32(animation);
    g.st32(interp + 0x24u, g.ld32(scheme + 4u));
    g.st32(interp + 0x28u, g.ld32(scheme + 8u));
    g.st32(interp + 0x3Cu, g.ld32(scheme + 0xCu));
    g.st32(interp + 0x40u, g.ld32(scheme + 0x10u));
    g.st32(interp + 0x44u, g.ld32(scheme + 0x14u));
    g.st32(interp + 0x48u, g.ld32(scheme + 0x18u));
    g.st32(interp + 4u, 0);

    // interpolate each node at time 0
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(interp + 0x2Cu)); ++i)
    {
        const uint32_t count = g.ld32(interp + 0x2Cu), size = g.ld32(interp + 0x28u);
        const uint32_t keyframes = g.ld32(animation + 0x10u);
        const uint32_t node = interp + 0x4Cu + static_cast<uint32_t>(i) * g.ld32(interp + 0x24u);
        setReg(ctx, 8, count); // t0
        setReg(ctx, 16, static_cast<uint32_t>(i + 1));
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, g.ld32(interp + 0x44u),
             {node, keyframes + static_cast<uint32_t>(i) * size, keyframes + (static_cast<uint32_t>(i) + count) * size,
              g.ld32(animation + 0x14u)});
    }

    // point each node at its keyframe pair
    const uint32_t count = g.ld32(interp + 0x2Cu), size = g.ld32(interp + 0x28u);
    uint32_t a = g.ld32(animation + 0x10u), b = a + count * size;
    if (static_cast<int32_t>(count) > 0)
    {
        const uint32_t stride = g.ld32(interp + 0x24u);
        uint32_t node = interp + 0x4Cu;
        for (uint32_t i = 0; i < count; ++i, node += stride, a += size, b += size)
        {
            g.st32(node, a);
            g.st32(node + 4u, b);
        }
    }
    g.st32(interp + 8u, g.ld32(animation + 0x10u) + ((g.ld32(interp + 0x2Cu) * g.ld32(interp + 0x28u)) << 1));
    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x0, 31, false);
    return ret(ctx, 1);
}
} // namespace fn_00275570

// ===== 0x275740 AnimInterpolatorSubTime (was 00275740_AnimInterpolatorSubTime.cpp) =====
// 0x275740 AnimInterpolatorSubTime(interpolator, delta f12): steps the animation back by delta. The callback is
// due when the callback time (+0x14) lay below the current time (+4) and the new time is at or below it. The time
// drops by delta; below 0 it wraps by the animation's duration (animation +0xC, added until it is not below 0),
// the keyframes are reset (0x275570(interpolator, animation)) and played forward to the new time (0x275930(interpolator, time)), the
// callback is also due when the time ends below the callback time, and the loop callback runs. Otherwise each of
// the +0x2C nodes (+0x4C on, +0x24 apart: {frame a +0, frame b +4}) walks frame b back along its previous links
// (+0) while the time lies below its time (+4), sets {a = b's previous, b}, and is interpolated
// (+0x44(node, a, b, time f12, animation[0x14])); then +8 = 0. A due callback +0xC(interpolator, +0x10) or loop
// callback +0x18(interpolator, +0x1C) returning 0 is cleared. Returns 1.
// PS2RECOMP-QUIRK: the times use sub.s / add.s / c.lt.s / c.le.s (f0-f2, f12, f20 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00275740 {
PS2X_DECOMP(0x275740, AnimInterpolatorSubTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80);
    const uint32_t interp = arg(ctx, 0);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sq / sd / swc1 into its frame) and epilogue loads: callees can see them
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x50, 17}, {0x10, 21}, {0x60, 16}, {0x40, 18},
                                                             {0x30, 19}, {0x20, 20}};
    saveRegister(0x50, 17, true);
    saveRegister(0x10, 21, true);
    stf(stackFrame.at(0x70), ctx->f[20]);
    for (const auto &r : kSaved)
        if (r.offset != 0x50 && r.offset != 0x10)
            saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f20 = ctx->f[20];
    setReg(ctx, 17, interp);
    setReg(ctx, 21, 0);

    f0 = ldf(interp + 4u);
    f1 = ldf(interp + 0x14u);
    f20 = ctx->f[12];
    bool due = false;
    if (lt_s(f1, f0))
    {
        f0 = sub_s(f0, f20);
        due = le_s(f0, f1);
    }
    setReg(ctx, 20, due ? 1u : 0u);
    f2 = 0.0f;
    f0 = sub_s(ldf(interp + 4u), f20);
    const uint32_t animation = g.ld32(interp);
    stf(interp + 4u, f0);
    bool looped = false;
    if (lt_s(f0, f2))
    {
        f1 = ldf(animation + 0xCu);
        do
            f0 = add_s(f0, f1);
        while (lt_s(f0, f2));
        stf(interp + 4u, f0);
        f20 = ldf(interp + 4u);
        call(rdram, ctx, runtime, 0x275570u, {interp, animation}); // a1 still holds the animation
        ctx->f[12] = f20;
        call(rdram, ctx, runtime, 0x275930u, {interp});
        f1 = ldf(interp + 4u);
        f0 = ldf(interp + 0x14u);
        if (lt_s(f1, f0))
            due = true;
        setReg(ctx, 20, due ? 1u : 0u);
        looped = true;
        setReg(ctx, 21, 1);
    }
    else
    {
        uint32_t node = interp + 0x4Cu;
        const uint32_t nodes = g.ld32(interp + 0x2Cu);
        setReg(ctx, 16, node);
        for (uint32_t i = 0; i < nodes; ++i)
        {
            setReg(ctx, 18, nodes - 1u - i);
            setReg(ctx, 19, nodes - 2u - i);
            uint32_t b = g.ld32(node);
            f1 = ldf(interp + 4u);
            f0 = ldf(b + 4u);
            if (lt_s(f1, f0))
            {
                uint32_t a;
                for (;;)
                {
                    a = g.ld32(b);
                    f0 = ldf(a + 4u);
                    if (!lt_s(f1, f0))
                        break;
                    b = a;
                }
                g.st32(node, a);
                g.st32(node + 4u, b);
            }
            setReg(ctx, 7, g.ld32(g.ld32(interp) + 0x14u));
            ctx->f[12] = ldf(interp + 4u);
            call(rdram, ctx, runtime, g.ld32(interp + 0x44u), {node, g.ld32(node), g.ld32(node + 4u)});
            node += g.ld32(interp + 0x24u);
            setReg(ctx, 16, node);
        }
        setReg(ctx, 18, 0xFFFFFFFFu); // the count ends at -1
        g.st32(interp + 8u, 0);
    }

    if (due)
        if (const uint32_t callback = g.ld32(interp + 0xCu); callback != 0)
            if (call(rdram, ctx, runtime, callback, {interp, g.ld32(interp + 0x10u)}) == 0)
                g.st32(interp + 0xCu, 0);
    if (looped)
        if (const uint32_t callback = g.ld32(interp + 0x18u); callback != 0)
            if (call(rdram, ctx, runtime, callback, {interp, g.ld32(interp + 0x1Cu)}) == 0)
                g.st32(interp + 0x18u, 0);

    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x0, 31, false);
    f20 = ldf(stackFrame.at(0x70));
    return ret(ctx, 1);
}
} // namespace fn_00275740

// ===== 0x275930 AnimInterpolatorAddTime (was 00275930_AnimInterpolatorAddTime.cpp) =====
// 0x275930 AnimInterpolatorAddTime(interpolator, delta f12): plays the animation forward by delta (nothing when
// delta is not above 0). The callback is due when the callback time (+0x14) lay above the current time (+4) and the
// new time reaches it. Past the animation's duration (animation +0xC) the time wraps (duration taken off until it is
// not above it; the callback is also due when a wrapped time reaches the callback time), the loop callback is due and
// the keyframes are reset (0x275570(interpolator, animation)), which also happens when there is no next keyframe
// (+8). Then, while the next keyframe lies before the keyframes' end (animation[0x10] + animation[4] * keyframe size
// +0x28) and the time has reached its previous keyframe's time (next[0] -> +4), the node whose frame b (+4) is that
// previous keyframe (searched round robin over the +0x2C nodes, +0x4C on, +0x24 apart) moves on to {a = previous, b
// = the next keyframe}, and the next keyframe steps on by the keyframe size. Every node is interpolated
// (+0x44(node, a, b, time f12, animation[0x14])), then a due callback +0xC(interpolator, +0x10) and loop callback
// +0x18(interpolator, +0x1C) run; one returning 0 is cleared. Returns 1.
// PS2RECOMP-QUIRK: the times use add.s / sub.s / c.lt.s / c.le.s (f0-f3, f12, f20 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00275930 {
PS2X_DECOMP(0x275930, AnimInterpolatorAddTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90);
    const uint32_t interp = arg(ctx, 0);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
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
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f20 = ctx->f[20];
    const float delta = ctx->f[12];
    f0 = 0.0f;
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x60, 17}, {0x70, 16}, {0x50, 18}, {0x40, 19},
                                                             {0x30, 20}, {0x20, 21}, {0x10, 22}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    stf(stackFrame.at(0x80), f20);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x0, 31, false);
        f20 = ldf(stackFrame.at(0x80));
        return ret(ctx, 1);
    };
    if (!lt_s(f0, delta))
        return finish();
    setReg(ctx, 17, interp);

    const uint32_t timeAt = interp + 4u;
    f0 = ldf(timeAt);
    f2 = ldf(interp + 0x14u);
    const uint32_t animation = g.ld32(interp);
    f3 = f0;
    const uint32_t count = g.ld32(interp + 0x2Cu);
    f1 = ldf(animation + 0xCu); // the duration
    bool due = false, looped = false;
    if (lt_s(f0, f2))
    {
        f0 = add_s(f3, delta);
        due = le_s(f2, f0);
    }
    f0 = add_s(f3, delta);
    stf(timeAt, f0);
    auto reset = [&]() { // 0x275570 keeps the time
        setReg(ctx, 16, animation);
        f20 = ldf(timeAt);
        call(rdram, ctx, runtime, 0x275570u, {interp, animation});
        stf(timeAt, f20);
    };
    if (lt_s(f1, f0))
    {
        f2 = ldf(interp + 0x14u);
        do
        {
            f0 = sub_s(ldf(timeAt), f1);
            due |= le_s(f2, f0);
            stf(timeAt, f0);
            looped = true;
        } while (lt_s(f1, f0));
        reset();
    }
    if (g.ld32(interp + 8u) == 0)
        reset();

    // step the nodes on through the keyframes the time has reached
    const uint32_t end = g.ld32(animation + 0x10u) + g.ld32(animation + 4u) * g.ld32(interp + 0x28u);
    uint32_t next = g.ld32(interp + 8u);
    setReg(ctx, 6, next);
    uint32_t search = 0;
    if (next < end)
    {
        uint32_t previous = g.ld32(next);
        setReg(ctx, 6, previous);
        f1 = ldf(timeAt);
        f0 = ldf(previous + 4u);
        if (!lt_s(f1, f0))
        {
            const uint32_t stride = g.ld32(interp + 0x24u);
            setReg(ctx, 7, stride);
            for (;;)
            {
                uint32_t node;
                do
                {
                    node = interp + 0x4Cu + search * stride;
                    if (static_cast<int32_t>(++search) >= static_cast<int32_t>(count))
                        search = 0;
                } while (g.ld32(node + 4u) != previous);
                const uint32_t b = g.ld32(interp + 8u);
                g.st32(node, previous);
                next = b + g.ld32(interp + 0x28u);
                setReg(ctx, 6, next);
                g.st32(node + 4u, b);
                g.st32(interp + 8u, next);
                if (!(next < end))
                    break;
                previous = g.ld32(next);
                setReg(ctx, 6, previous);
                f1 = ldf(timeAt);
                f0 = ldf(previous + 4u);
                if (lt_s(f1, f0))
                    break;
            }
        }
    }

    // interpolate every node (the game's loop is unrolled by 4: one call in each 4 takes the callback in t0)
    if (static_cast<int32_t>(count) > 0)
    {
        uint32_t node = interp + 0x4Cu;
        const uint32_t lead = count & 3u;
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t interpolate = g.ld32(interp + 0x44u);
            if (i >= lead && ((i - lead) & 3u) == 0)
                setReg(ctx, 8, interpolate);
            ctx->f[12] = ldf(timeAt);
            call(rdram, ctx, runtime, interpolate,
                 {node, g.ld32(node), g.ld32(node + 4u), g.ld32(g.ld32(interp) + 0x14u)});
            node += g.ld32(interp + 0x24u);
        }
    }
    if (due && g.ld32(interp + 0xCu) != 0)
        if (call(rdram, ctx, runtime, g.ld32(interp + 0xCu), {interp, g.ld32(interp + 0x10u)}) == 0)
            g.st32(interp + 0xCu, 0);
    if (looped && g.ld32(interp + 0x18u) != 0)
        if (call(rdram, ctx, runtime, g.ld32(interp + 0x18u), {interp, g.ld32(interp + 0x1Cu)}) == 0)
            g.st32(interp + 0x18u, 0);
    return finish();
}
} // namespace fn_00275930

// ===== 0x275CC0 AttachEnginePlugin1B7 (was 00275cc0_AttachEnginePlugin1B7.cpp) =====
// 0x275CC0 AttachEnginePlugin1B7(): registers engine plugin 0x1B7 with no data of its own and the open / close
// callbacks 0x276668 / 0x2766C0: 0x225798 RwEngineRegisterPlugin(0, 0x1B7, 0x276668, 0x2766C0). Returns whether
// the offset it got is above 0 (signed, whole register).
#include "ps2x_decomp.h"
namespace fn_00275cc0 {
PS2X_DECOMP(0x275CC0, AttachEnginePlugin1B7, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x225798u, {0, 0x1B7, 0x276668u, 0x2766C0u});
    ret(ctx, static_cast<int64_t>(reg64(ctx, 2)) > 0 ? 1 : 0);
}
} // namespace fn_00275cc0

// ===== 0x275CF8 RegisterTypeEntry (was 00275cf8_RegisterTypeEntry.cpp) =====
// 0x275CF8 RegisterTypeEntry(entry): adds a 0x30-byte type entry (its id at +0) to the table at 0x705668 (at most
// 16, count at gp-0x784C) and returns 1. A full table sets error {0x1B7, 0x24A120(1, count)}, an id already in the
// table sets {0x1B7, 0x24A120(0, count)} (both through 0x24A068) and returns 0.
// The game's search is unrolled by four; the values it leaves in a2 / a3 (seen by 0x24A120) are kept.
#include "ps2x_decomp.h"
namespace fn_00275cf8 {
PS2X_DECOMP(0x275CF8, RegisterTypeEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the error records: +0 (duplicate id), +0x10 (table full)
    constexpr uint32_t kTable = 0x705668u, kEntrySize = 0x30u, kErrorCode = 0x1B7u;
    const uint32_t entry = arg(ctx, 0);
    const uint32_t countAt = reg(ctx, 28) - 0x784Cu;
    const int32_t count = static_cast<int32_t>(g.ld32(countAt));

    auto setError = [&](uint32_t at, uint32_t code) {
        const uint32_t record = stackFrame.at(at);
        g.st32(record, kErrorCode);
        setReg(ctx, 4, code);
        setReg(ctx, 5, static_cast<uint32_t>(count));
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return ret(ctx, 0);
    };
    if (count >= 16)
        return setError(0x10, 1);

    // the search, with the game's a2 (entry pointer, or the id in the groups of four) and a3 (index)
    uint32_t a2 = kTable, a3 = 0;
    auto duplicate = [&](uint32_t at) { return g.ld32(at) == g.ld32(entry); };
    auto found = [&] {
        setReg(ctx, 6, a2);
        setReg(ctx, 7, a3);
        return setError(0x00, 0);
    };
    if (count > 0)
    {
        const int32_t rest = count & 3;
        // the first count % 4 entries: "a" steps move a2 on, the last ("b") step moves a3 on
        for (int32_t i = 0; i < rest; ++i)
        {
            if (i > 0)
                ++a3;
            const uint32_t at = a2;
            if (i < rest - 1)
            {
                a2 += kEntrySize;
                if (duplicate(at))
                    return found();
            }
            else
            {
                ++a3;
                if (duplicate(at))
                    return found();
            }
        }
        if (rest != 0)
            a2 += kEntrySize;
        // then four at a time
        for (uint32_t group = a2; static_cast<int32_t>(a3) < count; group += 4u * kEntrySize)
        {
            a2 = g.ld32(entry);
            for (uint32_t k = 0; k < 4; ++k)
            {
                if (k == 3)
                    a3 += 4;
                if (g.ld32(group + k * kEntrySize) == a2)
                    return found();
            }
        }
    }
    const uint32_t to = kTable + static_cast<uint32_t>(count) * kEntrySize;
    for (uint32_t o = 0; o < kEntrySize; ++o)
        g.st8(to + o, g.ld8(entry + o));
    g.st32(countAt, static_cast<uint32_t>(count + 1));
    return ret(ctx, 1);
}
} // namespace fn_00275cf8

// ===== 0x275F30 FindSlotById275F30 (was 00275f30_FindSlotById275F30.cpp) =====
// 0x275F30 FindSlotById275F30(id): searches the gp-0x784C records of 0x30 bytes at 0x705668 (the game's loop is
// unrolled four times) for one whose first word is id and returns its address. None: reports error 2 with 0x1B7
// (0x24A120 / 0x24A068) and returns NULL.
#include "ps2x_decomp.h"
namespace fn_00275f30 {
PS2X_DECOMP(0x275F30, FindSlotById275F30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t id = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(reg(ctx, 28) - 0x784Cu));
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t record = 0x705668u + static_cast<uint32_t>(i) * 0x30u;
        if (g.ld32(record) == id)
            return ret(ctx, record);
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 0x1B7);
    setReg(ctx, 2, 0x1B7);
    call(rdram, ctx, runtime, 0x24A120u, {2u});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
} // namespace fn_00275f30

// ===== 0x276040 CreateTypedObject (was 00276040_CreateTypedObject.cpp) =====
// 0x276040 CreateTypedObject(id, count, data, value (f12)): finds the type entry with this id in the table at
// 0x705668 (0x30 bytes each, count at gp-0x784C; see 0x275CF8) and allocates an object for it from the RenderWare
// allocator (*0x7310D0, flags 0x3001B) of count * entry[+8] + entry[+0x2C] + 0x18 bytes: +0 entry, +4 count, +8 data,
// +0xC value, +0x10 = the object + 0x18 (the records), +0x14 = after the records when entry[+0x2C] > 0, else 0.
// Returns the object (the allocation is not checked), or 0 with error {0x1B7, 0x24A120(2)} (0x24A068) for an
// unknown id. The game's search is unrolled by four; the values it leaves in a1-a3 are kept for the callees.
#include "ps2x_decomp.h"
namespace fn_00276040 {
PS2X_DECOMP(0x276040, CreateTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the error record is built at +0
    constexpr uint32_t kTable = 0x705668u, kEntrySize = 0x30u;
    const uint32_t id = arg(ctx, 0), count = arg(ctx, 1), data = arg(ctx, 2);
    const float value = ctx->f[12];
    const float savedF20 = ctx->f[20];
    ctx->f[20] = value; // the game keeps the value in f20 across its calls
    const int32_t types = static_cast<int32_t>(g.ld32(reg(ctx, 28) - 0x784Cu));

    // the search: the index the game has in a3 when it finds the entry (in the groups of four, the group's first)
    uint32_t entry = 0, a3 = 0;
    const int32_t rest = types & 3;
    for (int32_t i = 0; i < types; ++i)
    {
        if (g.ld32(kTable + static_cast<uint32_t>(i) * kEntrySize) == id)
        {
            entry = kTable + static_cast<uint32_t>(i) * kEntrySize;
            a3 = i < rest ? static_cast<uint32_t>(i) : static_cast<uint32_t>(i - ((i - rest) & 3));
            break;
        }
    }
    if (entry == 0)
    {
        if (types > 0) // what the search leaves: the last entry, the one after it, the count
        {
            setReg(ctx, 5, kTable + static_cast<uint32_t>(types - 1) * kEntrySize);
            setReg(ctx, 6, kTable + static_cast<uint32_t>(types) * kEntrySize);
            setReg(ctx, 7, static_cast<uint32_t>(types));
        }
        else
            setReg(ctx, 7, 0);
        const uint32_t record = stackFrame.at(0);
        g.st32(record, 0x1B7u);
        setReg(ctx, 4, 2);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        ctx->f[20] = savedF20;
        return ret(ctx, 0);
    }

    const uint32_t recordsSize = count * g.ld32(entry + 8u);
    setReg(ctx, 4, recordsSize + g.ld32(entry + 0x2Cu) + 0x18u);
    setReg(ctx, 5, 0x3001Bu);
    setReg(ctx, 6, 0x730000u);
    setReg(ctx, 7, a3);
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(0x7310D0u));
    const uint32_t records = object + 0x18u;
    g.st32(object + 8u, data);
    g.st32(object + 4u, count);
    g.stf(object + 0xCu, value);
    const int32_t extra = static_cast<int32_t>(g.ld32(entry + 0x2Cu));
    g.st32(object + 0x0u, entry);
    g.st32(object + 0x10u, records);
    if (extra > 0)
        g.st32(object + 0x14u, count * g.ld32(entry + 8u) + records);
    else
        g.st32(object + 0x14u, 0);
    ctx->f[20] = savedF20;
    return ret(ctx, object);
}
} // namespace fn_00276040

// ===== 0x276200 FreeAndReturn1 (was 00276200_FreeAndReturn1.cpp) =====
// 0x276200 FreeAndReturn1(block): frees the block (memoryFuncs rwfree) and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00276200 {
PS2X_DECOMP(0x276200, FreeAndReturn1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 3, 0x730000u);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    return ret(ctx, 1);
}
} // namespace fn_00276200

// ===== 0x276238 StreamWriteRwObject1B (was 00276238_StreamWriteRwObject1B.cpp) =====
// 0x276238 StreamWriteRwObject1B(object, stream): writes the object as chunk 0x1B (version 0x37002, size from
// 0x276310) with a struct of four words: 0x100, the first word of its class (object +0 points to it), +4, +8 (raw,
// 0x249E08) and +0xC (0x249D70), then lets the class write the rest (class +0x24, called with object and stream);
// returns 1, or 0 when a write fails.
#include "ps2x_decomp.h"
namespace fn_00276238 {
PS2X_DECOMP(0x276238, StreamWriteRwObject1B, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the 0x100 word is at its +0
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
    g.st32(header, 0x100);
    const uint32_t size = call(rdram, ctx, runtime, 0x276310u);
    call(rdram, ctx, runtime, 0x249BD0u, {stream, 0x1Bu, size, 0x37002u, 0x65u});
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, header, 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(object), 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249E08u, {stream, object + 4u, 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249E08u, {stream, object + 8u, 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249D70u, {stream, object + 0xCu, 4}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, g.ld32(g.ld32(object) + 0x24u), {object, stream});
    return ret(ctx, 1);
}
} // namespace fn_00276238

// ===== 0x276310 VcallPlus14 (was 00276310_VcallPlus14.cpp) =====
// 0x276310 VcallPlus14(obj, ...): calls the virtual function at +0x28 of obj's vtable (first word) with the same
// arguments and returns its result + 0x14.
#include "ps2x_decomp.h"
namespace fn_00276310 {
PS2X_DECOMP(0x276310, VcallPlus14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t vtable = g.ld32(arg(ctx, 0));
    const uint32_t fn = g.ld32(vtable + 0x28u);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    ret(ctx, call(rdram, ctx, runtime, fn) + 0x14u);
}
} // namespace fn_00276310

// ===== 0x276338 CountStride (was 00276338_CountStride.cpp) =====
// 0x276338 CountStride(list): with head = list+0x10's word and stride = the word +8 of what list+0 points to: how many
// steps of stride from head until the word there is head again (0 when *head is head).
#include "ps2x_decomp.h"
namespace fn_00276338 {
PS2X_DECOMP(0x276338, CountStride, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint32_t head = g.ld32(list + 0x10), stride = g.ld32(g.ld32(list) + 8);
    if (g.ld32(head) == head)
        return ret(ctx, 0);
    uint32_t n = 0, at = head;
    do
    {
        at += stride;
        ++n;
    } while (g.ld32(at) != head);
    ret(ctx, n);
}
} // namespace fn_00276338

// ===== 0x276380 CreateElementArray (was 00276380_CreateElementArray.cpp) =====
// 0x276380 CreateElementArray(count, size): allocates a 0x4C-byte header plus count elements of size bytes
// (RwEngineInstance malloc 0x7310D0, hint 0x3001B) and sets the header up: count +0x2C, size +0x20 / +0x24,
// -1.0 at +0x14, -1 at +0x28, +0x38 = itself, the rest 0. No null check (as in the game). Returns the block.
#include "ps2x_decomp.h"
namespace fn_00276380 {
PS2X_DECOMP(0x276380, CreateElementArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t count = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count * size + 0x4Cu, 0x3001B});
    setReg(ctx, 3, block);
    g.st32(block + 0x2Cu, count);
    g.st32(block + 0x20u, size);
    g.st32(block + 0x24u, size);
    g.st32(block + 0x14u, 0xBF800000u); // -1.0f
    g.st32(block + 0x28u, 0xFFFFFFFFu);
    for (uint32_t o : {0x00u, 0x08u, 0x04u, 0x0Cu, 0x10u, 0x18u, 0x1Cu, 0x30u, 0x34u})
        g.st32(block + o, 0);
    g.st32(block + 0x38u, block);
    for (uint32_t o : {0x3Cu, 0x44u, 0x40u, 0x48u})
        g.st32(block + o, 0);
    ctx->f[0] = -1.0f;
    setReg(ctx, 4, 0xFFFFFFFFu);
    return ret(ctx, block);
}
} // namespace fn_00276380

// ===== 0x276428 RwFreeWrapper276428 (was 00276428_RwFreeWrapper276428.cpp) =====
// 0x276428 RwFreeWrapper276428(p): frees p with RenderWare's free function (RwEngineInstance memoryFuncs.rwfree) and
// returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00276428 {
PS2X_DECOMP(0x276428, RwFreeWrapper276428, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00276428

// ===== 0x276450 SetFields18 (was 00276450_SetFields18.cpp) =====
// 0x276450 SetFields18(obj, a, b): +0x1C = b, +0x18 = a.
#include "ps2x_decomp.h"
namespace fn_00276450 {
PS2X_DECOMP(0x276450, SetFields18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1C, arg(ctx, 2));
    g.st32(obj + 0x18, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_00276450

// ===== 0x276460 CopyImagePixels (was 00276460_CopyImagePixels.cpp) =====
// 0x276460 CopyImagePixels(dst, src): 0x1D7F70(dst + 0x4C, src + 0x4C, dst->+0x24 * dst->+0x2C) (copies the pixel
// data, width * height bytes). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00276460 {
PS2X_DECOMP(0x276460, CopyImagePixels, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t size = g.ld32(dst + 0x24) * g.ld32(dst + 0x2C);
    call(rdram, ctx, runtime, 0x1D7F70u, {dst + 0x4C, src + 0x4C, size});
    ret(ctx, 1);
}
} // namespace fn_00276460

// ===== 0x276498 StepTowards (was 00276498_StepTowards.cpp) =====
// 0x276498 StepTowards(obj, target in f12): d = target - obj->value (+4, a float); if d < 0, 0x275740(obj, -d),
// otherwise 0x275930(obj, d). Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00276498 {
PS2X_DECOMP(0x276498, StepTowards, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const float value = g.ldf(arg(ctx, 0) + 4u);
    const float d = sub_s(ctx->f[12], value);
    ctx->f[0] = value;
    ctx->f[1] = 0.0f;
    if (lt_s(d, 0.0f))
    {
        ctx->f[12] = neg_s(d);
        call(rdram, ctx, runtime, 0x275740u);
    }
    else
    {
        ctx->f[12] = d;
        call(rdram, ctx, runtime, 0x275930u);
    }
    ret(ctx, 1);
}
} // namespace fn_00276498

// ===== 0x2764E0 BlendElementArrays (was 002764e0_BlendElementArrays.cpp) =====
// 0x2764E0 BlendElementArrays(dst, a, b, t): for each of dst's elements (count +0x2C; element i at array + 0x4C +
// i * the array's element size +0x24) calls dst's blend function (+0x40) with the three elements and t (f12);
// returns 1.
#include "ps2x_decomp.h"
namespace fn_002764e0 {
PS2X_DECOMP(0x2764E0, BlendElementArrays, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float t = ctx->f[12];
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(dst + 0x2Cu)); ++i)
    {
        const uint32_t n = static_cast<uint32_t>(i);
        const uint32_t blend = g.ld32(dst + 0x40u);
        setReg(ctx, 11, blend);
        ctx->f[12] = t;
        call(rdram, ctx, runtime, blend,
             {dst + n * g.ld32(dst + 0x24u) + 0x4Cu, a + n * g.ld32(a + 0x24u) + 0x4Cu,
              b + n * g.ld32(b + 0x24u) + 0x4Cu});
    }
    return ret(ctx, 1);
}
} // namespace fn_002764e0

// ===== 0x276590 CreateChildElementArray (was 00276590_CreateChildElementArray.cpp) =====
// 0x276590 CreateChildElementArray(parent, owner, count, size): like CreateElementArray (0x276380) for an array
// that belongs to parent: size -1 takes the parent's (+0x20); the header gets parent +0x38, owner +0x34 and 1 at
// +0x30. Returns the block (no null check).
#include "ps2x_decomp.h"
namespace fn_00276590 {
PS2X_DECOMP(0x276590, CreateChildElementArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t parent = arg(ctx, 0), owner = arg(ctx, 1), count = arg(ctx, 2);
    uint32_t size = arg(ctx, 3);
    if (reg64(ctx, 7) == sext(0xFFFFFFFFu))
        size = g.ld32(parent + 0x20u);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count * size + 0x4Cu, 0x3001B});
    setReg(ctx, 3, block);
    g.st32(block + 0x2Cu, count);
    g.st32(block + 0x28u, 0xFFFFFFFFu);
    g.st32(block + 0x20u, size);
    g.st32(block + 0x38u, parent);
    g.st32(block + 0x34u, owner);
    g.st32(block + 0x24u, size);
    g.st32(block + 0x14u, 0xBF800000u); // -1.0f
    g.st32(block + 0x30u, 1);
    for (uint32_t o : {0x00u, 0x08u, 0x04u, 0x0Cu, 0x10u, 0x18u, 0x1Cu, 0x3Cu, 0x44u, 0x40u, 0x48u})
        g.st32(block + o, 0);
    ctx->f[0] = -1.0f;
    setReg(ctx, 4, 1);
    return ret(ctx, block);
}
} // namespace fn_00276590

// ===== 0x276668 CreateFreeList706C (was 00276668_CreateFreeList706C.cpp) =====
// 0x276668 CreateFreeList706C(x) (reached through a pointer; its funcs2 entry 0x276660 starts with a dead epilogue):
// makes the free list at gp - 0x706C: RwFreeListCreateAndPreallocateSpace (0x24C338) of 0x18-byte entries, the
// entry count at gp - 0x7848 and the preallocation at gp - 0x7844, alignment 4, list 0x705640, hint 0x4001B.
// Returns x, or 0 when no list was made.
#include "ps2x_decomp.h"
namespace fn_00276668 {
PS2X_DECOMP(0x276668, CreateFreeList706C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0), gp = reg(ctx, 28);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x18u, g.ld32(gp - 0x7848u), 4u, g.ld32(gp - 0x7844u), 0x705640u, 0x4001Bu});
    g.st32(gp - 0x706Cu, list);
    return ret(ctx, list != 0 ? x : 0u);
}
} // namespace fn_00276668

// ===== 0x2766C0 ReleaseCurrent706C (was 002766c0_ReleaseCurrent706C.cpp) =====
// 0x2766C0 ReleaseCurrent706C(x): clears the word at gp - 0x784C; if there is an object at gp - 0x706C, unlinks it
// (0x24C418) and clears that too; returns x.
#include "ps2x_decomp.h"
namespace fn_002766c0 {
PS2X_DECOMP(0x2766C0, ReleaseCurrent706C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t current = g.ld32(gp - 0x706Cu);
    setReg(ctx, 2, current);
    g.st32(gp - 0x784Cu, 0);
    if (current != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {current});
        g.st32(gp - 0x706Cu, 0);
    }
    return ret(ctx, x);
}
} // namespace fn_002766c0

// ===== 0x276700 RegisterPlugin11D (was 00276700_RegisterPlugin11D.cpp) =====
// 0x276700: registers plugin 0x11D (its offsets go to gp-0x7834 / -0x7830 / -0x7828 / -0x782C): 0x225798(4, 0x11D,
// 0x276868, 0x276890) (must be > 0), 0x255E78(4, 0x11D, 0x276B30, 0, 0) (> 0), 0x25B7A8(4, 0x11D, 0x2768F0,
// 0x2768A8, 0) (>= 0), 0x25B7F0(0x11D, 0x2769A8, 0x276930, 0x276900) (>= 0), 0x256C90(4, 0x11D, 0x2768F0, 0x2768A8,
// 0) (>= 0), then gives 1 when 0x256CD8(0x11D, 0x2769A8, 0x276930, 0x276900) is >= 0. Any failure gives 0.
#include "ps2x_decomp.h"
namespace fn_00276700 {
PS2X_DECOMP(0x276700, RegisterPlugin11D, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kId = 0x11Du;
    const uint32_t gp = reg(ctx, 28);
    int32_t v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x225798u, {4, kId, 0x276868u, 0x276890u}));
    g.st32(gp - 0x7834u, static_cast<uint32_t>(v));
    if (v <= 0)
        return ret(ctx, 0);
    v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x255E78u, {4, kId, 0x276B30u, 0, 0}));
    g.st32(gp - 0x7830u, static_cast<uint32_t>(v));
    if (v <= 0)
        return ret(ctx, 0);
    v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x25B7A8u, {4, kId, 0x2768F0u, 0x2768A8u, 0}));
    g.st32(gp - 0x7828u, static_cast<uint32_t>(v));
    if (v < 0)
        return ret(ctx, 0);
    if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x25B7F0u, {kId, 0x2769A8u, 0x276930u, 0x276900u})) < 0)
        return ret(ctx, 0);
    v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x256C90u, {4, kId, 0x2768F0u, 0x2768A8u, 0}));
    g.st32(gp - 0x782Cu, static_cast<uint32_t>(v));
    if (v < 0)
        return ret(ctx, 0);
    v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x256CD8u, {kId, 0x2769A8u, 0x276930u, 0x276900u}));
    return ret(ctx, v >= 0 ? 1u : 0u);
}
} // namespace fn_00276700

// ===== 0x276868 CountPluginOpen7838 (was 00276868_CountPluginOpen7838.cpp) =====
// 0x276868 CountPluginOpen7838(object) (reached through a pointer; its funcs2 entry 0x276828 starts with dead
// epilogues): counts one more at gp - 0x7838 and clears the word at RwEngineInstance (0x730FC8) + the offset at
// gp - 0x7834. Returns object.
#include "ps2x_decomp.h"
namespace fn_00276868 {
PS2X_DECOMP(0x276868, CountPluginOpen7838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t count = g.ld32(gp - 0x7838u), offset = g.ld32(gp - 0x7834u);
    g.st32(gp - 0x7838u, count + 1u);
    g.st32(offset + 0x730FC8u, 0);
    return ret(ctx, arg(ctx, 0));
}
} // namespace fn_00276868

// ===== 0x276890 DecrementCountGp7838 (was 00276890_DecrementCountGp7838.cpp) =====
// 0x276890 DecrementCountGp7838(object): counts the global at gp - 0x7838 down by one; returns object.
#include "ps2x_decomp.h"
namespace fn_00276890 {
PS2X_DECOMP(0x276890, DecrementCountGp7838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t counter = reg(ctx, 28) - 0x7838u;
    const uint32_t count = g.ld32(counter) - 1u;
    setReg64(ctx, 2, reg64(ctx, 4));
    setReg(ctx, 3, count);
    g.st32(counter, count);
    return retVoid(ctx);
}
} // namespace fn_00276890

// ===== 0x2768A8 Release27D6B0At (was 002768a8_Release27D6B0At.cpp) =====
// 0x2768A8 Release27D6B0At(obj, offset): when the word at obj + offset is set, 0x27D6B0(it) and clears it; returns obj.
#include "ps2x_decomp.h"
namespace fn_002768a8 {
PS2X_DECOMP(0x2768A8, Release27D6B0At, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t at = obj + arg(ctx, 1);
    const uint32_t value = g.ld32(at);
    setReg(ctx, 4, value);
    setReg(ctx, 2, obj);
    if (value != 0)
    {
        call(rdram, ctx, runtime, 0x27D6B0u);
        g.st32(at, 0);
    }
    return ret(ctx, obj);
}
} // namespace fn_002768a8

// ===== 0x2768F0 ClearWordAtOffset (was 002768f0_ClearWordAtOffset.cpp) =====
// 0x2768F0 ClearWordAtOffset(object, offset): zeroes the word at object + offset; returns object.
#include "ps2x_decomp.h"
namespace fn_002768f0 {
PS2X_DECOMP(0x2768F0, ClearWordAtOffset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = reg(ctx, 2) + arg(ctx, 1);
    setReg(ctx, 5, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
} // namespace fn_002768f0

// ===== 0x276900 PluginRecordSize (was 00276900_PluginRecordSize.cpp) =====
// 0x276900 PluginRecordSize(object, offset): the size the plugin data's record (word at object+offset) needs when
// written: 0x10 + 0x27D6D8 RecordSize(record), or 0 with no record.
#include "ps2x_decomp.h"
namespace fn_00276900 {
PS2X_DECOMP(0x276900, PluginRecordSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t record = g.ld32(arg(ctx, 0) + arg(ctx, 1));
    setReg(ctx, 4, record);
    if (record == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x27D6D8u);
    return ret(ctx, reg(ctx, 2) + 0x10u);
}
} // namespace fn_00276900

// ===== 0x276930 PluginStreamWrite276930 (was 00276930_PluginStreamWrite276930.cpp) =====
// 0x276930 PluginStreamWrite276930(stream, length, object, offset, size): RenderWare plugin "write" callback. When the
// plugin's pointer (object + offset) is set, writes the 4-byte value 0x225788 gives (0x249E08 RwStreamWrite) and then
// the plugin data (0x27CE68(data, stream)); returns stream, or 0 when a write fails. Nothing to write: returns stream.
#include "ps2x_decomp.h"
namespace fn_00276930 {
PS2X_DECOMP(0x276930, PluginStreamWrite276930, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t slot = arg(ctx, 2) + arg(ctx, 3);
    if (g.ld32(slot) == 0)
        return ret(ctx, stream);
    g.st32(stackFrame.at(0), call(rdram, ctx, runtime, 0x225788u));
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, stackFrame.at(0), 4}) == 0)
        return ret(ctx, 0);
    const uint32_t written = call(rdram, ctx, runtime, 0x27CE68u, {g.ld32(slot), stream});
    setReg(ctx, 3, written);
    return ret(ctx, written != 0 ? stream : 0u);
}
} // namespace fn_00276930

// ===== 0x2769A8 CollisionStreamRead (was 002769a8_CollisionStreamRead.cpp) =====
// 0x2769A8 CollisionStreamRead(stream, -, object, offset): reads the collision plugin of an object into the slot at
// object + offset. Reads the size (0x249EF8, 4 bytes); a size above 0x36000 means the old format: find chunk 0x2C
// (0x249C28) and read it with 0x27D008. Otherwise reads the count (4 bytes) and builds the tree with
// 0x27D2B8(stream, count, size - 1, &box, &failed) over a box {max, min}: for an atomic (+0 byte == 8) its bounding
// sphere ({centre +4, radius +0x10} at +0x5C) grown by the radius, else the 24 bytes at +0x60. Returns the stream
// when the slot was filled or the build reports `failed`, else 0 (also when a read fails).
// PS2RECOMP-QUIRK: the box is computed with float adds / subtracts (f0 / f1 left as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002769a8 {
PS2X_DECOMP(0x2769A8, CollisionStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the box at +0 (max +0, min +0xC), size +0x20, count +0x24, failed +0x28
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 2);
    const uint32_t slot = object + arg(ctx, 3);
    const uint32_t box = stackFrame.at(0), sizeAt = stackFrame.at(0x20), countAt = stackFrame.at(0x24);
    const uint32_t failedAt = stackFrame.at(0x28);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };

    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, sizeAt, 4}) == 0)
        return ret(ctx, 0);
    if (g.ld32(sizeAt) > 0x36000u)
    {
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x2C, 0, 0}) == 0)
            return ret(ctx, 0);
        g.st32(slot, call(rdram, ctx, runtime, 0x27D008u, {stream}));
        return ret(ctx, g.ld32(slot) != 0 ? stream : 0u);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, countAt, 4}) == 0)
        return ret(ctx, 0);

    if (g.ld8(object) == 8)
    {
        const uint32_t sphere = g.ld32(object + 0x5Cu); // centre at +4, radius at +0x10
        stf(box + 0xCu, sub_s(ldf(sphere + 4u), ldf(sphere + 0x10u)));
        stf(box + 0x10u, sub_s(ldf(sphere + 8u), ldf(sphere + 0x10u)));
        stf(box + 0x14u, sub_s(ldf(sphere + 0xCu), ldf(sphere + 0x10u)));
        stf(box + 0x0u, add_s(ldf(sphere + 4u), ldf(sphere + 0x10u)));
        stf(box + 0x4u, add_s(ldf(sphere + 8u), ldf(sphere + 0x10u)));
        ctx->f[1] = ldf(sphere + 0x10u);
        ctx->f[0] = add_s(ldf(sphere + 0xCu), ctx->f[1]);
        stf(box + 0x8u, ctx->f[0]);
    }
    else
    {
        for (uint32_t b = 0; b < 0x18u; ++b)
            g.st8(box + b, g.ld8(object + 0x60u + b));
    }
    g.st32(failedAt, 0);
    setReg(ctx, 8, failedAt);
    g.st32(slot, call(rdram, ctx, runtime, 0x27D2B8u, {stream, g.ld32(countAt), g.ld32(sizeAt) - 1u, box}));
    if (g.ld32(failedAt) != 0)
        return ret(ctx, stream);
    return ret(ctx, g.ld32(slot) != 0 ? stream : 0u);
}
} // namespace fn_002769a8

// ===== 0x276B30 ClearPluginSlot_276B30 (was 00276b30_ClearPluginSlot_276B30.cpp) =====
// 0x276B30 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at gp - 0x7830) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"
namespace fn_00276b30 {
PS2X_DECOMP(0x276B30, ClearPluginSlot_276B30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7830u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
} // namespace fn_00276b30

// ===== 0x276B70 WorldForAllSectorsOnLine (was 00276b70_WorldForAllSectorsOnLine.cpp) =====
// 0x276B70 WorldForAllSectorsOnLine(world, line, callback, data): calls callback(line, sector, data) for every world
// sector the line {start +0, end +0xC} passes through. On the stack: the start (+0), the line's direction end - start
// (+0xC), its reciprocal per axis (+0x18, 0 for a 0 component), and a tolerance per axis (+0x24: the larger of
// |start| and |end| times the constant at gp-0x7FF0). A stack of entries {node +0, from +4, to +8 (the line
// parameters of the piece still to test)} from +0x30 (top pointer kept in memory at +0x33C) starts with world[0x1C]
// over 0..1. A plane node {axis offset +0 (negative for a leaf sector), left +8, right +0xC, right value +0x10, left
// value +0x14} sends the piece left when it lies wholly below left value - tolerance, right when wholly above right
// value + tolerance, else splits it: the near side goes on top with its end cut where the line leaves the near side's
// band, the far side keeps the entry with its start cut the same way. A callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: sub.s / div.s / abs.s / max.s / mul.s / add.s / c.lt.s / c.eq.s as in the game (f0-f7).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00276b70 {
PS2X_DECOMP(0x276B70, WorldForAllSectorsOnLine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x390);
    const uint32_t world = arg(ctx, 0), line = arg(ctx, 1), callback = arg(ctx, 2), data = arg(ctx, 3);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x380, 16}, {0x370, 17}, {0x360, 18}, {0x350, 19}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x340, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x340, 31, false);
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    setReg(ctx, 16, line);
    setReg(ctx, 17, callback);
    setReg(ctx, 18, data);

    const uint32_t start = stackFrame.at(0), direction = stackFrame.at(0xC), inverse = stackFrame.at(0x18);
    const uint32_t tolerance = stackFrame.at(0x24);
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(start + b, g.ld8(line + b));
    f4 = sub_s(ldf(line + 0xCu), ldf(line));
    f1 = sub_s(ldf(line + 0x10u), ldf(line + 4u));
    stf(direction, f4);
    f0 = sub_s(ldf(line + 0x14u), ldf(line + 8u));
    stf(direction + 4u, f1);
    stf(direction + 8u, f0);
    f0 = 0.0f;
    if (!eq_s(f4, f0))
        f0 = div_s(1.0f, f4);
    f1 = ldf(direction + 4u);
    f2 = 0.0f;
    stf(inverse, f0);
    f0 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f1 = ldf(direction + 8u);
    stf(inverse + 4u, f0);
    f6 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f0 = abs_s(ldf(line + 0xCu));
    f3 = abs_s(ldf(line));
    f5 = abs_s(ldf(line + 0x10u));
    f2 = abs_s(ldf(line + 4u));
    f4 = abs_s(ldf(line + 0x14u));
    f1 = abs_s(ldf(line + 8u));
    stf(inverse + 8u, f6);
    f3 = max_s(f3, f0);
    f2 = max_s(f2, f5);
    f1 = max_s(f1, f4);
    f0 = ldf(reg(ctx, 28) - 0x7FF0u);
    f1 = mul_s(f1, f0);
    f3 = mul_s(f3, f0);
    f2 = mul_s(f2, f0);
    stf(tolerance + 8u, f1);
    stf(tolerance, f3);
    stf(tolerance + 4u, f2);

    const uint32_t bottom = stackFrame.at(0x30), topAt = stackFrame.at(0x33C);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    f0 = 1.0f;
    stf(bottom + 8u, f0);
    g.st32(bottom + 4u, 0);
    setReg(ctx, 19, bottom);
    g.st32(topAt, bottom + 0xCu);
    while (bottom < g.ld32(topAt))
    {
        g.st32(topAt, g.ld32(topAt) - 0xCu); // pop
        if (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
            f7 = 0.0f;
            do
            {
                const uint32_t entry = g.ld32(topAt), node = g.ld32(entry), axis = g.ld32(node);
                const uint32_t onAxis = stackFrame.at(0) + axis; // start / direction / inverse / tolerance + axis
                f0 = ldf(onAxis + 0xCu);
                f2 = mul_s(ldf(entry + 8u), f0);
                f5 = ldf(onAxis);
                f4 = mul_s(ldf(entry + 4u), f0);
                f3 = ldf(onAxis + 0x24u);
                const bool forward = lt_s(f7, f0);
                f1 = sub_s(ldf(node + 0x14u), f3); // left value - tolerance
                f0 = ldf(node + 0x10u);
                f2 = add_s(f5, f2);                 // the piece's end on this axis
                f3 = add_s(f0, f3);                 // right value + tolerance
                f5 = add_s(f5, f4);                 // the piece's start
                const uint32_t left = g.ld32(node + 8u), right = g.ld32(node + 0xCu);
                const uint32_t pushed = entry + 0xCu;
                if (forward)
                {
                    if (lt_s(f2, f1))
                        g.st32(entry, left);
                    else if (lt_s(f3, f5))
                        g.st32(entry, right);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        const bool cut = lt_s(f3, f2);
                        f6 = ldf(onAxis + 0x18u);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, left);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f3, f2)));
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, right);
                        if (lt_s(f5, f1))
                        {
                            f0 = mul_s(f6, sub_s(f1, f5));
                            f1 = add_s(ldf(entry + 4u), f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
                else
                {
                    if (lt_s(f3, f2))
                        g.st32(entry, right);
                    else if (lt_s(f5, f1))
                        g.st32(entry, left);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        const bool cut = lt_s(f2, f1);
                        f6 = ldf(onAxis + 0x18u);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, right);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f1, f2)));
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, left);
                        if (lt_s(f3, f5))
                        {
                            f0 = mul_s(f6, sub_s(f3, f5));
                            f1 = add_s(ldf(entry + 4u), f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
            } while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0);
        }
        if (call(rdram, ctx, runtime, callback, {line, g.ld32(g.ld32(topAt)), data}) == 0)
            return finish();
    }
    return finish();
}
} // namespace fn_00276b70
