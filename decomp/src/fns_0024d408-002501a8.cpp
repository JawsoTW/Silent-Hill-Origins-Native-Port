// Hand-written game functions 0x24D408 to 0x2501A8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x24D408 SetVector20C
//   0x24D440 StreamInitialize24D440
//   0x24D518 StreamRead24D518
//   0x24D6A8 StreamWrite24D6A8
//   0x24D880 StreamSkip24D880
//   0x24D9A8 StreamClose24D9A8
//   0x24DAB8 NewStreamObject24DAB8
//   0x24DB70 SetEntryById
//   0x24DBB0 SetEntryField18ById
//   0x24DBE8 SetEntryField1CById
//   0x24DC20 StreamReadPluginData24DC20
//   0x24DDB0 RwPluginRegistryInvokeRights
//   0x24DE20 RwPluginRegistryGetSize
//   0x24DE98 PluginsStreamWrite24DE98
//   0x24DFA0 SkipExtensionChunks
//   0x24E048 StreamModuleOpen
//   0x24E098 ResetAndFreeStream
//   0x24E0E8 CloseResourceArena24E0E8
//   0x24E228 ReturnFirst_24E228
//   0x24E230 ReturnFirst_24E230
//   0x24E238 ReturnFirst_24E238
//   0x24E248 GetEntryById
//   0x24E278 RegisterPlugin24E278
//   0x24E560 RwPluginRegistryInitObject
//   0x24E5F8 RwPluginRegistryDeInitObject
//   0x24E658 CallEachHandler
//   0x24E6D0 TransformPoints24E6D0
//   0x24E788 TransformPoint
//   0x24E820 TransformVectors3x3
//   0x24E8C0 TransformVector3x3
//   0x24E940 SetHandlers4
//   0x24E998 Vec3NormalizeInv
//   0x24EA20 Vec3Normalize
//   0x24EAA0 Vec3Length
//   0x24EAD0 V2dLength24EAD0
//   0x24EAF0 Vec2Normalize
//   0x24EBA8 ModuleHook8
//   0x24EBE8 ModuleHookC
//   0x24EC28 ModuleHook10
//   0x24EC68 CallCurrentHandler14
//   0x24ECA8 DecrementNestCount
//   0x24ECC8 EnterHandlerContext
//   0x24ED20 HeapSplit
//   0x24EDA8 HeapInit
//   0x24EE00 Return1_24EE00
//   0x24EE08 FreeHeapBlock
//   0x24EEC0 HeapAllocBlock24EEC0
//   0x24EFB0 OpenFreeListPlugin24EFB0
//   0x24F038 Release6B3F88
//   0x24F0B0 StrCaseCmp24F0B0
//   0x24F120 RwStrupr
//   0x24F168 RwStrlwr
//   0x24F1B0 RwStrchr
//   0x24F1E8 RwStrrchr
//   0x24F218 InstallStringFuncs
//   0x24F320 DoNothing_24F320
//   0x24F328 RwStringStreamGetSize
//   0x24F360 StringStreamWrite
//   0x24F3E8 StreamReadBytes24F3E8
//   0x24F4F8 StreamReadUnicodeString24F4F8
//   0x24F648 StringStreamFindAndRead24F648
//   0x24F758 IsAbsolutePath
//   0x24F7B0 ImageAlphaKind24F7B0
//   0x24F928 ResetGraphicsPaths24F928
//   0x24F9A0 ClearSlotTable
//   0x24FA40 AttachToMatchingEntries
//   0x24FAE8 OpenHAnimPlugin24FAE8
//   0x24FBC0 Release6B41A4
//   0x24FC00 HAnimPluginConstruct24FC00
//   0x24FC20 HAnimPluginDestruct24FC20
//   0x24FCB8 CopyHierarchyExtension24FCB8
//   0x24FDC0 HAnimPluginWrite24FDC0
//   0x24FF28 HAnimPluginRead24FF28
//   0x250138 PluginStreamSize41A0
//   0x2501A8 RegisterPlugin11E

// ===== 0x24D408 SetVector20C (was 0024d408_SetVector20C.cpp) =====
// 0x24D408 SetVector20C(obj, p): copies 20 bytes (any alignment) from p to obj+0xC; returns obj.
#include "ps2x_decomp.h"
namespace fn_0024d408 {
PS2X_DECOMP(0x24D408, SetVector20C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint64_t t2 = g.ldu64(p + 8);
    const uint32_t t3 = g.ldu32(p + 0x10);
    g.stu64(obj + 0xC, t1);
    g.stu64(obj + 0x14, t2);
    g.stu32(obj + 0x1C, t3);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0024d408

// ===== 0x24D440 StreamInitialize24D440 (was 0024d440_StreamInitialize24D440.cpp) =====
// 0x24D440 StreamInitialize(stream, access, type, data, extra) (RwStreamOpen's set-up): NULL stream returns NULL.
// Stores access at +0x20, type at +0 and data at +4, then opens by type: 1 = 0x24D1F0(stream, extra),
// 2 = 0x24D240(stream, data, extra), 3 = 0x24D348(stream, data, extra), 4 = 0x24D408(stream, extra). Any other
// type reports error {1, 0x24A120(0xE, data)} and returns NULL. Returns the open result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0024d440 {
PS2X_DECOMP(0x24D440, StreamInitialize24D440, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), access = arg(ctx, 1), data = arg(ctx, 3), extra = arg(ctx, 4);
    const uint64_t type = reg64(ctx, 6);
    setReg(ctx, 5, data);
    if (stream == 0)
        return ret(ctx, 0);
    g.st32(stream + 0x20u, access);
    g.st32(stream, static_cast<uint32_t>(type));
    g.st32(stream + 4u, data);
    if (type == 2)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x24D240u, {stream, data, extra})), retVoid(ctx));
    if (type == 3)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x24D348u, {stream, data, extra})), retVoid(ctx));
    if (type == 4)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x24D408u, {stream, extra})), retVoid(ctx));
    if (type == 1)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x24D1F0u, {stream, extra})), retVoid(ctx));
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x24A120u, {0xEu, data});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
} // namespace fn_0024d440

// ===== 0x24D518 StreamRead24D518 (was 0024d518_StreamRead24D518.cpp) =====
// 0x24D518 StreamRead24D518(stream, buffer, size) (RwStreamRead): reads up to size bytes by stream type (+0): a
// file (1 / 2) through fread (0x2732E8(buffer, 1, size, handle +0xC)), a short read reporting error 5 at end of file
// (0x273460) or 0x8000001A otherwise; memory (3) copies from its block (+0x14) at the position (+0xC), never past
// the size (+0x10; a short one reports error 5) and moves the position on; custom (4) calls its read (+0x10, with
// +0x1C). Gives the bytes read; another type reports error 0xE and gives 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024d518 {
PS2X_DECOMP(0x24D518, StreamRead24D518, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0);
    const uint64_t buffer = reg64(ctx, 5), size = reg64(ctx, 6); // the game keeps and passes the whole registers
    auto report = [&](uint32_t code)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    const uint32_t type = g.ld32(stream);
    if (type == 1 || type == 2)
    {
        const uint32_t handle = g.ld32(stream + 0xCu);
        setReg64(ctx, 4, buffer);
        setReg(ctx, 5, 1);
        setReg64(ctx, 6, size);
        setReg(ctx, 7, handle);
        call(rdram, ctx, runtime, 0x2732E8u, {});
        const uint64_t read = reg64(ctx, 2);
        if (read == size)
            return retVoid(ctx);
        report(call(rdram, ctx, runtime, 0x273460u, {handle}) != 0 ? 5u : 0x8000001Au);
        setReg64(ctx, 2, read);
        return retVoid(ctx);
    }
    if (type == 3)
    {
        const uint32_t position = g.ld32(stream + 0xCu);
        const uint64_t left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(stream + 0x10u) - position)));
        uint64_t count = size;
        if (left < size)
        {
            count = left;
            report(5);
        }
        setReg64(ctx, 4, buffer);
        setReg(ctx, 5, g.ld32(stream + 0x14u) + g.ld32(stream + 0xCu));
        setReg64(ctx, 6, count);
        call(rdram, ctx, runtime, 0x1D7F70u, {});
        g.st32(stream + 0xCu, g.ld32(stream + 0xCu) + static_cast<uint32_t>(count));
        setReg64(ctx, 2, count);
        return retVoid(ctx);
    }
    if (type == 4)
    {
        setReg(ctx, 4, g.ld32(stream + 0x1Cu));
        setReg64(ctx, 5, buffer);
        setReg64(ctx, 6, size);
        call(rdram, ctx, runtime, g.ld32(stream + 0x10u), {});
        return retVoid(ctx);
    }
    report(0xEu);
    return ret(ctx, 0);
}
} // namespace fn_0024d518

// ===== 0x24D6A8 StreamWrite24D6A8 (was 0024d6a8_StreamWrite24D6A8.cpp) =====
// 0x24D6A8 StreamWrite24D6A8(stream, buffer, size) (RenderWare RwStreamWrite): writes size bytes by stream type
// (+0): a file (1 / 2) through fwrite (0x273338(buffer, 1, size, handle +0xC)), a short write reporting error
// 0x8000001C; memory (3) appends at the position (+0xC) of its block (+0x14, made with malloc(0x200) when there is
// none, error 0x80000013 with 0x200), growing it with realloc (by the size when that is over 0x1FF, else by 0x200;
// error 0x80000013 with the growth) when the size (+0x10) left is too small; custom (4) calls its write (+0x14,
// with +0x1C), whose 0 gives 0. Any other type reports error 0xE. Returns the stream, or 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0024d6a8 {
PS2X_DECOMP(0x24D6A8, StreamWrite24D6A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), buffer = arg(ctx, 1), size = arg(ctx, 2);
    const uint32_t error = frame.at(0);
    auto fail = [&](uint32_t code, bool withArg, uint32_t a1) // {1, _rwerror(code, ...)} then RwErrorSet; gives 0
    {
        g.st32(error, 1);
        const uint32_t e = withArg ? call(rdram, ctx, runtime, 0x24A120u, {code, a1}) : call(rdram, ctx, runtime, 0x24A120u, {code});
        g.st32(error + 4u, e);
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };

    const uint32_t type = g.ld32(stream);
    if (type == 3)
    {
        const uint32_t memory = stream + 0xCu; // {position, size, block}
        uint32_t capacity;
        if (g.ld32(memory + 8u) == 0)
        {
            const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {0x200, 0x30404u});
            g.st32(memory + 8u, block);
            if (block == 0)
                return fail(0x80000013u, true, 0x200);
            g.st32(memory + 4u, 0x200);
        }
        capacity = g.ld32(memory + 4u);
        if (capacity - g.ld32(memory) < size)
        {
            const uint32_t grown = size > 0x1FFu ? size + capacity : capacity + 0x200u;
            const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {g.ld32(memory + 8u), grown, 0x1030404u});
            if (block == 0)
                return fail(0x80000013u, true, grown - g.ld32(memory + 4u));
            g.st32(memory + 8u, block);
            g.st32(memory + 4u, grown);
        }
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(memory + 8u) + g.ld32(memory), buffer, size});
        g.st32(memory, g.ld32(memory) + size);
        return ret(ctx, stream);
    }
    if (type == 1 || type == 2)
    {
        if (call(rdram, ctx, runtime, 0x273338u, {buffer, 1, size, g.ld32(stream + 0xCu)}) == size)
            return ret(ctx, stream);
        return fail(0x8000001Cu, false, 0);
    }
    if (type == 4)
    {
        const uint32_t write = g.ld32(stream + 0x14u);
        return ret(ctx, call(rdram, ctx, runtime, write, {g.ld32(stream + 0x1Cu), buffer, size}) != 0 ? stream : 0u);
    }
    return fail(0xE, false, 0);
}
} // namespace fn_0024d6a8

// ===== 0x24D880 StreamSkip24D880 (was 0024d880_StreamSkip24D880.cpp) =====
// 0x24D880 StreamSkip24D880(stream, offset) (RenderWare RwStreamSkip): offset 0 = nothing to do. By stream->type (+0):
// memory (3) moves the position (+0xC) on, past the size (+0x10) = clamps it there and reports error 5 (end of
// stream); file (1, 2) seeks the handle (+0xC) forward (0x273388 fseek(file, offset, SEEK_CUR)), and on failure
// reports error 5 only when 0x273460 (feof) says so; custom (4) calls its skip function (+0x18) with its data (+0x1C);
// any other type (0 too) reports error 0xE. Errors go through 0x24A120 / 0x24A068. Returns stream, or NULL.
#include "ps2x_decomp.h"
namespace fn_0024d880 {
PS2X_DECOMP(0x24D880, StreamSkip24D880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream64 = reg64(ctx, 4), offset64 = reg64(ctx, 5);
    const uint32_t stream = static_cast<uint32_t>(stream64), offset = static_cast<uint32_t>(offset64);
    const auto report = [&](uint32_t code) {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {code});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    if (offset64 == 0)
        return ret(ctx, stream);
    const uint32_t type = g.ld32(stream);
    setReg(ctx, 3, type);
    switch (type)
    {
    case 3:
    {
        const uint32_t size = g.ld32(stream + 0x10u), position = g.ld32(stream + 0xCu) + offset;
        if (size < position)
        {
            g.st32(stream + 0xCu, size);
            return report(5);
        }
        g.st32(stream + 0xCu, position);
        return ret(ctx, stream);
    }
    case 1: case 2:
    {
        const uint32_t file = g.ld32(stream + 0xCu);
        if (call(rdram, ctx, runtime, 0x273388u, {file, offset, 1u}) == 0)
            return ret(ctx, stream);
        if (call(rdram, ctx, runtime, 0x273460u, {file}) == 0)
            return ret(ctx, 0);
        return report(5);
    }
    case 4:
    {
        setReg64(ctx, 5, offset64);
        call(rdram, ctx, runtime, g.ld32(stream + 0x18u), {g.ld32(stream + 0x1Cu)});
        return ret(ctx, reg64(ctx, 2) == 0 ? 0u : stream);
    }
    case 0:
        setReg64(ctx, 5, offset64 << 32); // the game's delay slot: dsll32 a1 before the branch
        return report(0xE);
    default:
        return report(0xE);
    }
}
} // namespace fn_0024d880

// ===== 0x24D9A8 StreamClose24D9A8 (was 0024d9a8_StreamClose24D9A8.cpp) =====
// 0x24D9A8 StreamClose24D9A8(stream, data) (RwStreamClose): by type (+0): file (2) closes its handle (+0xC,
// 0x273290; true when that gives 0), memory (3) hands its buffer (+0x14) and size (+0xC) to data unless the stream
// was only read (+4 == 1) or data is NULL, custom (4) calls its close (+0xC, with +0x1C) when it has one. A stream
// the engine made (+0x20) goes back to its free list (module offset at 0x6B3F70). Any other type reports error 0xE
// and gives 0 (the stream is kept).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0024d9a8 {
PS2X_DECOMP(0x24D9A8, StreamClose24D9A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), data = arg(ctx, 1);
    const uint64_t stream64 = reg64(ctx, 4);
    uint32_t ok = 1;
    switch (g.ld32(stream))
    {
    case 1:
        break;
    case 2:
        ok = call(rdram, ctx, runtime, 0x273290u, {g.ld32(stream + 0xCu)}) == 0 ? 1u : 0u;
        break;
    case 3:
        if (g.ld32(stream + 4u) != 1 && data != 0)
        {
            g.st32(data, g.ld32(stream + 0x14u));
            g.st32(data + 4u, g.ld32(stream + 0xCu));
        }
        break;
    case 4:
    {
        const uint32_t close = g.ld32(stream + 0xCu);
        if (close != 0)
            call(rdram, ctx, runtime, close, {g.ld32(stream + 0x1Cu)});
        break;
    }
    default:
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0xEu}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    }
    if (g.ld32(stream + 0x20u) != 0)
    {
        const uint32_t module = g.ld32(0x6B3F70u) + rw_engine::kGlobals;
        setReg(ctx, 4, g.ld32(module));
        setReg64(ctx, 5, stream64); // the whole register, as the game passes it
        setReg(ctx, 6, module);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {});
    }
    return ret(ctx, ok);
}
} // namespace fn_0024d9a8

// ===== 0x24DAB8 NewStreamObject24DAB8 (was 0024dab8_NewStreamObject24DAB8.cpp) =====
// 0x24DAB8 NewStreamObject24DAB8(a, b, c): allocates an object from the free list in the engine-globals word at the
// offset in 0x6B3F70 (RwFreeList alloc hook, hint 0x30404) and opens it with 0x24D440(object, 1, a, b, c) (even
// when the allocation failed). Returns the object, or, when opening failed, gives it back to the free list and
// returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024dab8 {
PS2X_DECOMP(0x24DAB8, NewStreamObject24DAB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const uint32_t slot = g.ld32(0x6B3F70u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot);
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, fn);
    const uint64_t objv = (call(rdram, ctx, runtime, fn, {g.ld32(slot), 0x30404}), reg64(ctx, 2));
    const uint32_t obj = static_cast<uint32_t>(objv);
    call(rdram, ctx, runtime, 0x24D440u, {obj, 1, a, b, c});
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 2, objv);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t slot2 = g.ld32(0x6B3F70u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot2);
    const uint32_t freeFn = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 2, freeFn);
    call(rdram, ctx, runtime, freeFn, {g.ld32(slot2), obj});
    ret(ctx, 0);
}
} // namespace fn_0024dab8

// ===== 0x24DB70 SetEntryById (was 0024db70_SetEntryById.cpp) =====
// 0x24DB70 SetEntryById(owner, id, a, b, c): finds the entry with +8 = id in owner's list (+0x10, chained by +0x30),
// sets its +0xC/+0x10/+0x14 = a, b, c and returns its +0; -1 when not found.
#include "ps2x_decomp.h"
namespace fn_0024db70 {
PS2X_DECOMP(0x24DB70, SetEntryById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = arg(ctx, 1);
    for (uint32_t e = g.ld32(arg(ctx, 0) + 0x10); e != 0; e = g.ld32(e + 0x30))
    {
        if (g.ld32(e + 8) != id)
            continue;
        g.st32(e + 0xC, arg(ctx, 2));
        g.st32(e + 0x10, arg(ctx, 3));
        g.st32(e + 0x14, arg(ctx, 4));
        return ret(ctx, g.ld32(e));
    }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_0024db70

// ===== 0x24DBB0 SetEntryField18ById (was 0024dbb0_SetEntryField18ById.cpp) =====
// 0x24DBB0 SetEntryField18ById(owner, id, value): the entry with +8 = id in owner's list (+0x10, chained by +0x30)
// gets +0x18 = value; returns its +0, or -1.
#include "ps2x_decomp.h"
namespace fn_0024dbb0 {
PS2X_DECOMP(0x24DBB0, SetEntryField18ById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t e = g.ld32(arg(ctx, 0) + 0x10); e != 0; e = g.ld32(e + 0x30))
        if (sext(g.ld32(e + 8)) == reg64(ctx, 5))
        {
            g.st32(e + 0x18, arg(ctx, 2));
            return ret(ctx, g.ld32(e));
        }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_0024dbb0

// ===== 0x24DBE8 SetEntryField1CById (was 0024dbe8_SetEntryField1CById.cpp) =====
// 0x24DBE8 SetEntryField1CById(owner, id, value): the entry with +8 = id in owner's list (+0x10, chained by +0x30)
// gets +0x1C = value; returns its +0, or -1.
#include "ps2x_decomp.h"
namespace fn_0024dbe8 {
PS2X_DECOMP(0x24DBE8, SetEntryField1CById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t e = g.ld32(arg(ctx, 0) + 0x10); e != 0; e = g.ld32(e + 0x30))
        if (sext(g.ld32(e + 8)) == reg64(ctx, 5))
        {
            g.st32(e + 0x1C, arg(ctx, 2));
            return ret(ctx, g.ld32(e));
        }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_0024dbe8

// ===== 0x24DC20 StreamReadPluginData24DC20 (was 0024dc20_StreamReadPluginData24DC20.cpp) =====
// 0x24DC20 StreamReadPluginData24DC20(plugins, stream, object): reads an object's plugin extension chunk (type 3,
// versions 0x35000-0x37002, else error 0x80000004). Each sub-chunk goes to the registered plugin of that id
// (plugins+0x10, linked by +0x30: +0 offset, +4 size, +8 id, +0xC read callback(stream, length, object, offset,
// size)); a sub-chunk with no plugin or no read callback is skipped (0x24D880). Afterwards every plugin's
// +0x18 callback(object, offset, size) runs. Returns the plugin list, or NULL when anything fails.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024dc20 {
PS2X_DECOMP(0x24DC20, StreamReadPluginData24DC20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plugins = arg(ctx, 0), stream = arg(ctx, 1), object = arg(ctx, 2);
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t left = frame.at(0x10), version = frame.at(0x14), type = frame.at(0x18), length = frame.at(0x1C);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 3u, left, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        g.st32(frame.at(0), 1);
        const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {0x80000004u});
        g.st32(frame.at(4), code);
        call(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
        return ret(ctx, 0);
    }
    uint64_t a3 = sext(version), t0 = reg64(ctx, 8); // a3 / t0 as the game leaves them for the +0x18 callbacks
    if (g.ld32(left) != 0)
    {
        do
        {
            if (call(rdram, ctx, runtime, 0x249AA8u, {stream, type, length, 0u, 0u}) == 0)
                return ret(ctx, 0);
            a3 = 0;
            t0 = 0;
            uint32_t plugin = g.ld32(plugins + 0x10u);
            while (plugin != 0 && g.ld32(plugin + 8u) != g.ld32(type))
                plugin = g.ld32(plugin + 0x30u);
            const uint32_t read = plugin != 0 ? g.ld32(plugin + 0xCu) : 0u;
            if (read != 0)
            {
                a3 = sext(g.ld32(plugin));
                t0 = sext(g.ld32(plugin + 4u));
                if (call(rdram, ctx, runtime, read,
                         {stream, g.ld32(length), object, static_cast<uint32_t>(a3), static_cast<uint32_t>(t0)}) == 0)
                    return ret(ctx, 0);
            }
            else
            {
                setReg(ctx, 6, length);
                setReg(ctx, 7, 0);
                setReg(ctx, 8, 0);
                if (call(rdram, ctx, runtime, 0x24D880u, {stream, g.ld32(length)}) == 0)
                    return ret(ctx, 0);
            }
            g.st32(left, g.ld32(left) - 12u - g.ld32(length));
        } while (g.ld32(left) != 0);
    }
    for (uint32_t plugin = g.ld32(plugins + 0x10u); plugin != 0; plugin = g.ld32(plugin + 0x30u))
    {
        const uint32_t done = g.ld32(plugin + 0x18u);
        if (done == 0)
            continue;
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        if (call(rdram, ctx, runtime, done, {object, g.ld32(plugin), g.ld32(plugin + 4u)}) == 0)
            return ret(ctx, 0);
    }
    return ret(ctx, plugins);
}
} // namespace fn_0024dc20

// ===== 0x24DDB0 RwPluginRegistryInvokeRights (was 0024ddb0_RwPluginRegistryInvokeRights.cpp) =====
// 0x24DDB0 RwPluginRegistryInvokeRights(registry, pluginID, object, extra) (RenderWare): finds the plugin with that
// id on the registry's list (first +0x10, next +0x30, id +8; compared as whole registers) and calls its rights
// callback (+0x1C)(object, offset (+0), size (+4), extra). Returns registry when the callback returned nonzero;
// NULL when it returned 0 or there is no such plugin or callback.
#include "ps2x_decomp.h"
namespace fn_0024ddb0 {
PS2X_DECOMP(0x24DDB0, RwPluginRegistryInvokeRights, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t registry = reg64(ctx, 4), pluginId = reg64(ctx, 5), object = reg64(ctx, 6);
    setReg64(ctx, 3, pluginId);
    setReg64(ctx, 4, object);
    uint32_t plugin = g.ld32(static_cast<uint32_t>(registry) + 0x10u);
    while (plugin != 0 && sext(g.ld32(plugin + 8u)) != pluginId)
        plugin = g.ld32(plugin + 0x30u);
    if (plugin == 0)
        return ret(ctx, 0);
    const uint32_t rights = g.ld32(plugin + 0x1Cu);
    if (rights == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, rights);
    setReg(ctx, 6, g.ld32(plugin + 4u));
    setReg(ctx, 5, g.ld32(plugin));
    call(rdram, ctx, runtime, rights);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : registry);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ddb0

// ===== 0x24DE20 RwPluginRegistryGetSize (was 0024de20_RwPluginRegistryGetSize.cpp) =====
// 0x24DE20 RwPluginRegistryGetSize(registry, object) (RenderWare, the plugin stream size): adds up, for each plugin
// on the registry's list (first +0x10, next +0x30) that has a stream get-size callback (+0x14), 12 (a chunk
// header) + what callback(object, offset (+0), size (+4)) returns, when that is above 0. Returns the total.
#include "ps2x_decomp.h"
namespace fn_0024de20 {
PS2X_DECOMP(0x24DE20, RwPluginRegistryGetSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 5);
    uint32_t total = 0;
    for (uint32_t plugin = g.ld32(arg(ctx, 0) + 0x10u); plugin != 0; plugin = g.ld32(plugin + 0x30u))
    {
        const uint32_t getSize = g.ld32(plugin + 0x14u);
        setReg(ctx, 2, getSize);
        setReg64(ctx, 4, object);
        if (getSize == 0)
            continue;
        setReg(ctx, 5, g.ld32(plugin));
        setReg(ctx, 6, g.ld32(plugin + 4u));
        call(rdram, ctx, runtime, getSize);
        const int64_t size = static_cast<int64_t>(reg64(ctx, 2));
        setReg(ctx, 2, total + 0xCu);
        if (size > 0)
            total = total + 0xCu + static_cast<uint32_t>(size);
    }
    ret(ctx, total);
}
} // namespace fn_0024de20

// ===== 0x24DE98 PluginsStreamWrite24DE98 (was 0024de98_PluginsStreamWrite24DE98.cpp) =====
// 0x24DE98 PluginsStreamWrite24DE98(registry, stream, object) (RenderWare plugin registry): writes the extension
// chunk header (0x249BD0(stream, 3, 0x24DE20(registry, object), 0x37002, 0x65)), then for each plugin (+0x10, next
// +0x30) with a size (+0x14) and a write (+0x10) callback: size = getSize(object, offset +0, size +4); a positive
// size gets its own chunk header (plugin id +8) and the plugin's write(stream, size, object, offset, size). Returns
// the registry, or NULL when a header or a write fails.
#include "ps2x_decomp.h"
namespace fn_0024de98 {
PS2X_DECOMP(0x24DE98, PluginsStreamWrite24DE98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t registry = arg(ctx, 0), stream = arg(ctx, 1), object = arg(ctx, 2);
    const uint32_t size = call(rdram, ctx, runtime, 0x24DE20u, {registry, object});
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 3, size, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    for (uint32_t p = g.ld32(registry + 0x10u); p != 0; p = g.ld32(p + 0x30u))
    {
        const uint32_t getSize = g.ld32(p + 0x14u);
        if (getSize == 0)
            continue;
        setReg(ctx, 4, object);
        if (g.ld32(p + 0x10u) == 0)
            continue;
        const uint32_t bytes = call(rdram, ctx, runtime, getSize, {object, g.ld32(p), g.ld32(p + 4u)});
        setReg(ctx, 7, 0x30000u); // the branch's delay slot
        if (static_cast<int32_t>(bytes) <= 0)
            continue;
        const uint32_t okHeader = call(rdram, ctx, runtime, 0x249BD0u, {stream, g.ld32(p + 8u), bytes, 0x37002u, 0x65u});
        setReg(ctx, 5, bytes); // the branch's delay slot
        if (okHeader == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, g.ld32(p + 0x10u), {stream, bytes, object, g.ld32(p), g.ld32(p + 4u)}) == 0)
            return ret(ctx, 0);
    }
    return ret(ctx, registry);
}
} // namespace fn_0024de98

// ===== 0x24DFA0 SkipExtensionChunks (was 0024dfa0_SkipExtensionChunks.cpp) =====
// 0x24DFA0 SkipExtensionChunks(object, stream) (RenderWare, _rwPluginRegistrySkipDataChunks): finds the extension
// chunk (0x249C28 RwStreamFindChunk(stream, 3, &size, NULL)), then skips the plugin chunks inside it one by one
// (0x249AA8 reads each header's length, 0x24D880 RwStreamSkip skips its data) until the 12-byte headers and data
// add up to the extension's size. Returns object, or NULL if anything fails.
#include "ps2x_decomp.h"
namespace fn_0024dfa0 {
PS2X_DECOMP(0x24DFA0, SkipExtensionChunks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t sizeLeft = stackFrame.at(0), length = stackFrame.at(4);
    setReg64(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x249C28u, {static_cast<uint32_t>(stream), 3u, sizeLeft, 0u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    while (g.ld32(sizeLeft) != 0)
    {
        setReg64(ctx, 4, stream);
        call(rdram, ctx, runtime, 0x249AA8u, {static_cast<uint32_t>(stream), 0u, length, 0u, 0u});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        setReg64(ctx, 4, stream);
        call(rdram, ctx, runtime, 0x24D880u, {static_cast<uint32_t>(stream), g.ld32(length)});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        g.st32(sizeLeft, g.ld32(sizeLeft) - 0xCu - g.ld32(length));
    }
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024dfa0

// ===== 0x24E048 StreamModuleOpen (was 0024e048_StreamModuleOpen.cpp) =====
// 0x24E048 StreamModuleOpen() (RenderWare, stream module start-up): creates the free list of streams (0x24C338:
// entries of 0x3C bytes, per-block count gp-0x7A90, alignment 4, pre-allocated block gp-0x7A8C, 0x704220, flags
// 0x40000) and keeps it at gp-0x70F8. Returns 1 (also clearing gp-0x7A94), or 0 if it could not be made.
#include "ps2x_decomp.h"
namespace fn_0024e048 {
PS2X_DECOMP(0x24E048, StreamModuleOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t gp = reg(ctx, 28);
    call(rdram, ctx, runtime, 0x24C338u, {0x3Cu, g.ld32(gp - 0x7A90u), 4u, g.ld32(gp - 0x7A8Cu), 0x704220u, 0x40000u});
    const uint32_t freeList = reg(ctx, 2);
    g.st32(gp - 0x70F8u, freeList);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    g.st32(gp - 0x7A94u, 0);
    return ret(ctx, 1);
}
} // namespace fn_0024e048

// ===== 0x24E098 ResetAndFreeStream (was 0024e098_ResetAndFreeStream.cpp) =====
// 0x24E098 ResetAndFreeStream(stream, freeList) (RenderWare): if the stream's position block (+0x38) is in use
// (+0x10), resets it (+0 = +4, +0x10 = +0x14 = 0); then gives the stream back with memoryFuncs
// freeListFree(freeList, stream) and returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024e098 {
PS2X_DECOMP(0x24E098, ResetAndFreeStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream = reg64(ctx, 4), freeList = reg64(ctx, 5);
    const uint32_t s = static_cast<uint32_t>(stream);
    setReg64(ctx, 6, stream);
    const uint32_t block = g.ld32(s + 0x38u);
    if (g.ld32(block + 0x10u) != 0)
    {
        g.st32(block, g.ld32(block + 4u));
        g.st32(g.ld32(s + 0x38u) + 0x10u, 0);
        g.st32(g.ld32(s + 0x38u) + 0x14u, 0);
    }
    setReg(ctx, 3, 0x730000u);
    setReg64(ctx, 4, freeList);
    setReg64(ctx, 5, stream);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e098

// ===== 0x24E0E8 CloseResourceArena24E0E8 (was 0024e0e8_CloseResourceArena24E0E8.cpp) =====
// 0x24E0E8 CloseResourceArena24E0E8(): when the module is open (0x6B3F78): runs 0x24C840 over its list (callback
// 0x24E098) and, unless the engine still uses its built-in free-list allocator (+0x118 == 0x24C458), gives back
// every block of every pool in the table at gp-0x7A98 (gp-0x7A94 entries; entry +0x10 first block, blocks linked
// by +0x30, the first one's owner +0x38 gets reset) and RwFrees the table. Then destroys the free list at
// gp-0x70F8 (0x24C418) and marks the module closed. Always 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024e0e8 {
PS2X_DECOMP(0x24E0E8, CloseResourceArena24E0E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t gp = reg(ctx, 28), engine = rw_engine::kGlobals;
    const uint32_t list = g.ld32(0x6B3F78u);
    if (list == 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, 0x24C840u, {list, 0x24E098u, list});
    if (g.ld32(engine + 0x118u) != 0x24C458u)
    {
        uint32_t index = 0;
        setReg(ctx, 5, 0);
        if (g.ld32(gp - 0x7A94u) != 0)
        {
            do
            {
                const uint32_t pool = g.ld32(g.ld32(gp - 0x7A98u) + 4u * index);
                uint32_t block = g.ld32(pool + 0x10u), owner = 0;
                if (block != 0)
                {
                    owner = g.ld32(block + 0x38u);
                    do
                    {
                        const uint32_t next = g.ld32(block + 0x30u);
                        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {0u, block});
                        block = next;
                    } while (block != 0);
                }
                if (owner != 0 && g.ld32(owner + 0x10u) != 0)
                {
                    g.st32(owner + 0x14u, 0);
                    g.st32(owner, g.ld32(owner + 4u));
                    g.st32(owner + 0x10u, 0);
                }
                ++index;
                setReg(ctx, 5, index);
            } while (index < g.ld32(gp - 0x7A94u));
        }
        const uint32_t table = g.ld32(gp - 0x7A98u);
        if (table != 0)
        {
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {table});
            g.st32(gp - 0x7A98u, 0);
        }
    }
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(gp - 0x70F8u)});
    g.st32(0x6B3F78u, 0);
    return ret(ctx, 1);
}
} // namespace fn_0024e0e8

// ===== 0x24E228 ReturnFirst_24E228 (was 0024e228_ReturnFirst_24E228.cpp) =====
// 0x24E228 ReturnFirst_24E228(x): returns x unchanged (all 64 bits); a plugin callback with nothing to do.
#include "ps2x_decomp.h"
namespace fn_0024e228 {
PS2X_DECOMP(0x24E228, ReturnFirst_24E228, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e228

// ===== 0x24E230 ReturnFirst_24E230 (was 0024e230_ReturnFirst_24E230.cpp) =====
// 0x24E230 ReturnFirst_24E230(x): returns x unchanged (all 64 bits); a plugin callback with nothing to do.
#include "ps2x_decomp.h"
namespace fn_0024e230 {
PS2X_DECOMP(0x24E230, ReturnFirst_24E230, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e230

// ===== 0x24E238 ReturnFirst_24E238 (was 0024e238_ReturnFirst_24E238.cpp) =====
// 0x24E238 ReturnFirst_24E238(x): returns x unchanged (all 64 bits); a plugin callback with nothing to do.
#include "ps2x_decomp.h"
namespace fn_0024e238 {
PS2X_DECOMP(0x24E238, ReturnFirst_24E238, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e238

// ===== 0x24E248 GetEntryById (was 0024e248_GetEntryById.cpp) =====
// 0x24E248 GetEntryById(owner, id): +0 of the entry with +8 = id in owner's list (+0x10, chained by +0x30), or -1
// (see SetEntryById).
#include "ps2x_decomp.h"
namespace fn_0024e248 {
PS2X_DECOMP(0x24E248, GetEntryById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t e = g.ld32(arg(ctx, 0) + 0x10); e != 0; e = g.ld32(e + 0x30))
        if (sext(g.ld32(e + 8)) == reg64(ctx, 5))
            return ret(ctx, g.ld32(e));
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_0024e248

// ===== 0x24E278 RegisterPlugin24E278 (was 0024e278_RegisterPlugin24E278.cpp) =====
// 0x24E278 RegisterPlugin24E278(registry, size, pluginId, constructor, destructor, copy) (RenderWare's
// _rwPluginRegistryAddPlugin): returns -1 without the plugin heap (0x6B3F78) and reports error 0x80000017 (0x24A120 /
// 0x24A068) when the engine is already started (0x225780). Unless the engine's memory hooks are the default one
// (0x730FC8 +0x118 == 0x24C458), a registry not yet in the global list (gp - 0x7A98, count gp - 0x7A94) is added:
// the list is reallocated one longer (0x730FC8 +0x108, hint 0x40000, no NULL check), copied and the old one freed
// (+0x10C). A plugin id already in the registry's chain (+0x10, entries linked at +0x30) reports 0x80000017 and returns
// that plugin's offset. Otherwise the size rounded up to 4 is added to the registry's size (+0); one past the
// registry's limit (+8, when set) returns -1. The entry (0x3C bytes from the plugin heap, 0x730FC8 +0x118) gets the
// old size as its offset, the size, the id, the three callbacks (defaults 0x24E228 / 0x24E230 / 0x24E238) and the
// registry, and is linked at the chain's tail (+0x14, back link +0x34). The plugin's offset is returned.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024e278 {
PS2X_DECOMP(0x24E278, RegisterPlugin24E278, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    static const uint32_t kAt[8] = {0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        std::memcpy(&ctx->r[30], &rdram[frame.at(0x20)], 16);
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0), gp = reg(ctx, 28);
    const uint32_t registry = reg(ctx, 4), size = reg(ctx, 5), pluginId = reg(ctx, 6);
    const uint32_t constructor = reg(ctx, 7), destructor = reg(ctx, 8), copy = reg(ctx, 9);
    const uint32_t engine = 0x730FC8u, heap = 0x6B3F78u;
    const uint32_t listAt = gp - 0x7A98u, countAt = gp - 0x7A94u;
    auto reportError = [&]()
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000017u}));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
    };

    if (g.ld32(heap) == 0)
        return finish(0xFFFFFFFFu);
    if (call(rdram, ctx, runtime, 0x225780u) != 0) // the engine is started: too late
    {
        reportError();
        return finish(0xFFFFFFFFu);
    }

    if (g.ld32(engine + 0x118u) != 0x24C458u)
    {
        const uint32_t count = g.ld32(countAt);
        uint32_t found = 0; // the registry's index in the global list (count when it is not there)
        if (count != 0 && g.ld32(g.ld32(listAt)) != registry)
        {
            uint32_t at = g.ld32(listAt);
            setReg(ctx, 6, count); // a2 keeps the count
            for (;;)
            {
                ++found;
                at += 4u;
                if (found >= count || g.ld32(at) == registry)
                    break;
            }
        }
        if (count == found) // not there: the list grows by one
        {
            setReg(ctx, 5, 0x40000u);
            const uint32_t list = call(rdram, ctx, runtime, g.ld32(engine + 0x108u), {(count + 1u) << 2});
            uint32_t i = 0;
            if (g.ld32(listAt) != 0)
            {
                uint32_t to = list;
                for (; i < g.ld32(countAt); ++i, to += 4u)
                    g.st32(to, g.ld32((i << 2) + g.ld32(listAt)));
                setReg(ctx, 5, to);
                setReg(ctx, 4, g.ld32(listAt));
                call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu));
                g.st32(listAt, 0);
            }
            g.st32((i << 2) + list, registry);
            g.st32(listAt, list);
            g.st32(countAt, g.ld32(countAt) + 1u);
        }
    }

    for (uint32_t p = g.ld32(registry + 0x10u); p != 0; p = g.ld32(p + 0x30u))
        if (g.ld32(p + 8u) == pluginId) // already registered: its offset
        {
            reportError();
            return finish(g.ld32(p));
        }

    const uint32_t newSize = g.ld32(registry) + ((size + 3u) & ~3u);
    const uint32_t limit = g.ld32(registry + 8u);
    if (limit != 0 && static_cast<int32_t>(limit) < static_cast<int32_t>(newSize))
        return finish(0xFFFFFFFFu);
    setReg(ctx, 5, 0x40000u);
    const uint32_t plugin = call(rdram, ctx, runtime, g.ld32(engine + 0x118u), {g.ld32(heap)});
    if (plugin == 0)
        return finish(0xFFFFFFFFu);
    g.st32(plugin + 0u, g.ld32(registry));
    g.st32(registry, newSize);
    g.st32(plugin + 4u, size);
    g.st32(plugin + 8u, pluginId);
    for (uint32_t o = 0xC; o <= 0x1C; o += 4)
        g.st32(plugin + o, 0);
    g.st32(plugin + 0x20u, constructor != 0 ? constructor : 0x24E228u);
    g.st32(plugin + 0x24u, destructor != 0 ? destructor : 0x24E230u);
    g.st32(plugin + 0x28u, copy != 0 ? copy : 0x24E238u);
    g.st32(plugin + 0x2Cu, 0);
    g.st32(plugin + 0x30u, 0);
    g.st32(plugin + 0x34u, 0);
    g.st32(plugin + 0x38u, registry);
    const uint32_t first = g.ld32(registry + 0x10u);
    if (first == 0)
    {
        g.st32(registry + 0x14u, plugin);
        g.st32(registry + 0x10u, plugin);
    }
    else
    {
        g.st32(g.ld32(registry + 0x14u) + 0x30u, plugin);
        g.st32(plugin + 0x34u, g.ld32(registry + 0x14u));
        g.st32(registry + 0x14u, plugin);
    }
    finish(g.ld32(plugin));
}
} // namespace fn_0024e278

// ===== 0x24E560 RwPluginRegistryInitObject (was 0024e560_RwPluginRegistryInitObject.cpp) =====
// 0x24E560 RwPluginRegistryInitObject(registry, object) (RenderWare): runs each plugin's constructor (+0x20) as
// constructor(object, offset +0, size +4), plugins from the registry's first (+0x10) along next (+0x30). If one
// fails (NULL), runs the destructors (+0x24, same arguments) of the plugins before it, walking back along prev
// (+0x34), and returns NULL. Returns registry when all of them work.
#include "ps2x_decomp.h"
namespace fn_0024e560 {
PS2X_DECOMP(0x24E560, RwPluginRegistryInitObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t registry = reg64(ctx, 4), object = reg64(ctx, 5);
    for (uint32_t plugin = g.ld32(static_cast<uint32_t>(registry) + 0x10u); plugin != 0;
         plugin = g.ld32(plugin + 0x30u))
    {
        const uint32_t constructor = g.ld32(plugin + 0x20u);
        setReg64(ctx, 4, object);
        setReg(ctx, 5, g.ld32(plugin));
        setReg(ctx, 6, g.ld32(plugin + 4u));
        call(rdram, ctx, runtime, constructor);
        if (reg64(ctx, 2) != 0)
            continue;
        for (uint32_t undo = g.ld32(plugin + 0x34u); undo != 0; undo = g.ld32(undo + 0x34u))
        {
            const uint32_t destructor = g.ld32(undo + 0x24u);
            setReg64(ctx, 4, object);
            setReg(ctx, 5, g.ld32(undo));
            setReg(ctx, 6, g.ld32(undo + 4u));
            call(rdram, ctx, runtime, destructor);
        }
        return ret(ctx, 0);
    }
    setReg64(ctx, 2, registry);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e560

// ===== 0x24E5F8 RwPluginRegistryDeInitObject (was 0024e5f8_RwPluginRegistryDeInitObject.cpp) =====
// 0x24E5F8 RwPluginRegistryDeInitObject(registry, object) (RenderWare): calls each registered plugin's destructor
// (+0x24) with (object, offset (+0), size (+4)), walking the registry's entries (first +0x14, next +0x34). Returns
// registry.
#include "ps2x_decomp.h"
namespace fn_0024e5f8 {
PS2X_DECOMP(0x24E5F8, RwPluginRegistryDeInitObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t registry = reg64(ctx, 4), object = reg64(ctx, 5);
    for (uint32_t plugin = g.ld32(static_cast<uint32_t>(registry) + 0x14u); plugin != 0;
         plugin = g.ld32(plugin + 0x34u))
    {
        const uint32_t destructor = g.ld32(plugin + 0x24u);
        setReg(ctx, 2, destructor);
        setReg64(ctx, 4, object);
        setReg(ctx, 5, g.ld32(plugin));
        setReg(ctx, 6, g.ld32(plugin + 4u));
        call(rdram, ctx, runtime, destructor);
    }
    setReg64(ctx, 2, registry);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e5f8

// ===== 0x24E658 CallEachHandler (was 0024e658_CallEachHandler.cpp) =====
// 0x24E658 CallEachHandler(owner, a, b): walks the handler list at owner +0x10 (next at +0x30) and calls each
// handler's function (+0x28) with (a, b, handler +0, handler +4). Returns owner.
#include "ps2x_decomp.h"
namespace fn_0024e658 {
PS2X_DECOMP(0x24E658, CallEachHandler, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint64_t owner = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6);
    for (uint32_t h = g.ld32(static_cast<uint32_t>(owner) + 0x10); h != 0; h = g.ld32(h + 0x30))
    {
        const uint32_t fn = g.ld32(h + 0x28);
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        setReg(ctx, 6, g.ld32(h));
        setReg(ctx, 7, g.ld32(h + 4));
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn);
    }
    setReg64(ctx, 2, owner);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e658

// ===== 0x24E6D0 TransformPoints24E6D0 (was 0024e6d0_TransformPoints24E6D0.cpp) =====
// 0x24E6D0 TransformPoints24E6D0(out, in, count, matrix): count points (3 floats each) by the matrix's 3x3 part
// (rows +0, +0x10, +0x20) plus its position (+0x30), as 0x24E788 TransformPoint does for one. Returns out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024e6d0 {
PS2X_DECOMP(0x24E6D0, TransformPoints24E6D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t out = reg(ctx, 4), in = reg(ctx, 5);
    const uint32_t m = reg(ctx, 7);
    setReg64(ctx, 2, reg64(ctx, 4));
    for (int32_t left = static_cast<int32_t>(reg(ctx, 6)) - 1; left >= 0; --left)
    {
        // the game's load / store order (out may overlap in or the matrix)
        const float x = g.ldf(in);
        float f1 = mul_s(x, g.ldf(m)), f2 = mul_s(x, g.ldf(m + 4u)), f3 = mul_s(x, g.ldf(m + 8u));
        const float m10 = g.ldf(m + 0x10u), m14 = g.ldf(m + 0x14u);
        const float y = g.ldf(in + 4u);
        const float m18 = g.ldf(m + 0x18u), m20 = g.ldf(m + 0x20u);
        const float f6 = mul_s(y, m10), f0 = mul_s(y, m18);
        const float f9 = g.ldf(m + 0x30u);
        const float f8 = mul_s(y, m14);
        const float m24 = g.ldf(m + 0x24u);
        const float z = g.ldf(in + 8u);
        f1 = add_s(f1, f6);
        const float m28 = g.ldf(m + 0x28u);
        f3 = add_s(f3, f0);
        const float f7 = mul_s(z, m20);
        in += 0xCu;
        f2 = add_s(f2, f8);
        const float f5 = mul_s(z, m24);
        f1 = add_s(f1, f7);
        const float f4 = mul_s(z, m28);
        f2 = add_s(f2, f5);
        f1 = add_s(f1, f9);
        f3 = add_s(f3, f4);
        g.stf(out, f1);
        f2 = add_s(f2, g.ldf(m + 0x34u));
        g.stf(out + 4u, f2);
        const float m38 = g.ldf(m + 0x38u);
        f3 = add_s(f3, m38);
        g.stf(out + 8u, f3);
        out += 0xCu;
        ctx->f[0] = m38;
        ctx->f[1] = f1;
        ctx->f[2] = f2;
        ctx->f[3] = f3;
        ctx->f[4] = f4;
        ctx->f[5] = f5;
        ctx->f[6] = f6;
        ctx->f[7] = f7;
        ctx->f[8] = f8;
        ctx->f[9] = f9;
        ctx->f[10] = z;
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e6d0

// ===== 0x24E788 TransformPoint (was 0024e788_TransformPoint.cpp) =====
// 0x24E788 TransformPoint(out, v, matrix): out = v * the matrix's 3x3 part (rows +0, +0x10, +0x20) + its position
// (+0x30): out.x = ((v.x * m[0] + v.y * m[0x10]) + v.z * m[0x20]) + m[0x30], likewise for y / z. Returns out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024e788 {
PS2X_DECOMP(0x24E788, TransformPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1), m = arg(ctx, 2);
    const float x = g.ldf(v);
    float f1 = mul_s(x, g.ldf(m)), f2 = mul_s(x, g.ldf(m + 4)), f3 = mul_s(x, g.ldf(m + 8));
    const float y = g.ldf(v + 4);
    const float f6 = mul_s(y, g.ldf(m + 0x10)), f4 = mul_s(y, g.ldf(m + 0x18)), f8 = mul_s(y, g.ldf(m + 0x14));
    const float f9 = g.ldf(m + 0x30);
    const float z = g.ldf(v + 8);
    f1 = add_s(f1, f6);
    f3 = add_s(f3, f4);
    const float f7 = mul_s(z, g.ldf(m + 0x20));
    const float f0 = mul_s(z, g.ldf(m + 0x28));
    f2 = add_s(f2, f8);
    f1 = add_s(f1, f7);
    const float f5 = mul_s(z, g.ldf(m + 0x24));
    f3 = add_s(f3, f0);
    f1 = add_s(f1, f9);
    f2 = add_s(f2, f5);
    g.stf(out, f1);
    f2 = add_s(f2, g.ldf(m + 0x34));
    g.stf(out + 4, f2);
    const float last = g.ldf(m + 0x38);
    f3 = add_s(f3, last);
    ctx->f[0] = last;
    ctx->f[1] = f1;
    ctx->f[2] = f2;
    ctx->f[3] = f3;
    ctx->f[4] = f4;
    ctx->f[5] = f5;
    ctx->f[6] = f6;
    ctx->f[7] = f7;
    ctx->f[8] = f8;
    ctx->f[9] = f9;
    ctx->f[10] = z;
    g.stf(out + 8, f3);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e788

// ===== 0x24E820 TransformVectors3x3 (was 0024e820_TransformVectors3x3.cpp) =====
// 0x24E820 TransformVectors3x3(out, in, count, matrix): the 0x24E8C0 rotation for count packed 12-byte vectors:
// out[i] = in[i] rotated by the matrix's three rows (+0, +0x10, +0x20). Returns out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024e820 {
PS2X_DECOMP(0x24E820, TransformVectors3x3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t out = arg(ctx, 0), in = arg(ctx, 1);
    const uint32_t m = arg(ctx, 3);
    int32_t left = static_cast<int32_t>(arg(ctx, 2) - 1);
    setReg64(ctx, 2, reg64(ctx, 4));
    while (left >= 0)
    {
        --left;
        const float x = g.ldf(in);
        const float ax = mul_s(x, g.ldf(m)), ay = mul_s(x, g.ldf(m + 4)), az = mul_s(x, g.ldf(m + 8));
        const float y = g.ldf(in + 4);
        const float by = mul_s(y, g.ldf(m + 0x10)), bz = mul_s(y, g.ldf(m + 0x18)), bx = mul_s(y, g.ldf(m + 0x14));
        const float z = g.ldf(in + 8);
        const float sx = add_s(ax, by), sz = add_s(az, bz);
        in += 0xC;
        const float cx = mul_s(z, g.ldf(m + 0x20));
        const float sy = add_s(ay, bx);
        const float rx = add_s(cx, sx);
        g.stf(out, rx);
        const float ry = add_s(mul_s(z, g.ldf(m + 0x24)), sy);
        g.stf(out + 4, ry);
        const float rz = add_s(mul_s(z, g.ldf(m + 0x28)), sz);
        g.stf(out + 8, rz);
        out += 0xC;
        ctx->f[0] = ry;
        ctx->f[1] = rz;
        ctx->f[2] = by;
        ctx->f[3] = bx;
        ctx->f[4] = sx;
        ctx->f[5] = sy;
        ctx->f[6] = sz;
        ctx->f[7] = z;
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e820

// ===== 0x24E8C0 TransformVector3x3 (was 0024e8c0_TransformVector3x3.cpp) =====
// 0x24E8C0 TransformVector3x3(out, v, matrix): out = v rotated by the matrix's three rows (+0, +0x10, +0x20):
// out.x = v.z * m[0x20] + (v.x * m[0] + v.y * m[0x10]), and likewise for y / z. Returns out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024e8c0 {
PS2X_DECOMP(0x24E8C0, TransformVector3x3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1), m = arg(ctx, 2);
    const float x = g.ldf(v), y = g.ldf(v + 4);
    const float ax = mul_s(x, g.ldf(m)), ay = mul_s(x, g.ldf(m + 4)), az = mul_s(x, g.ldf(m + 8));
    const float by = mul_s(y, g.ldf(m + 0x10)), bz = mul_s(y, g.ldf(m + 0x18)), bx = mul_s(y, g.ldf(m + 0x14));
    const float z = g.ldf(v + 8);
    const float sx = add_s(ax, by), sz = add_s(az, bz);
    const float cx = mul_s(z, g.ldf(m + 0x20));
    const float sy = add_s(ay, bx);
    const float rx = add_s(cx, sx);
    g.stf(out, rx);
    const float ry = add_s(mul_s(z, g.ldf(m + 0x24)), sy);
    g.stf(out + 4, ry);
    const float rz = add_s(mul_s(z, g.ldf(m + 0x28)), sz);
    ctx->f[0] = ry;
    ctx->f[1] = rz;
    ctx->f[2] = by;
    ctx->f[3] = bx;
    ctx->f[4] = sx;
    ctx->f[5] = sy;
    ctx->f[6] = sz;
    ctx->f[7] = z;
    g.stf(out + 8, rz);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024e8c0

// ===== 0x24E940 SetHandlers4 (was 0024e940_SetHandlers4.cpp) =====
// 0x24E940 SetHandlers4(a, b, c, d): stores four function pointers at +8..+0x14 of the record at 0x730FC8 + the offset
// at gp-0x70F0; each 0 means its default (0x24E788, 0x24E6D0, 0x24E8C0, 0x24E820). Returns 1.
#include "ps2x_decomp.h"
namespace fn_0024e940 {
PS2X_DECOMP(0x24E940, SetHandlers4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rec = 0x730FC8u + g.ld32(reg(ctx, 28) - 0x70F0u);
    static const uint32_t kDefault[4] = {0x24E788u, 0x24E6D0u, 0x24E8C0u, 0x24E820u};
    for (int i = 0; i < 4; ++i)
        g.st32(rec + 8 + i * 4, arg(ctx, i) != 0 ? arg(ctx, i) : kDefault[i]);
    ret(ctx, 1);
}
} // namespace fn_0024e940

// ===== 0x24E998 Vec3NormalizeInv (was 0024e998_Vec3NormalizeInv.cpp) =====
// 0x24E998 Vec3NormalizeInv(out, v): the same as 0x24EA20 Vec3Normalize, but returns 1 / |v| in f0 (|v| itself when it
// is not above 0). (Its sqrt.s names its operand in the ft field, as the EE reads it: the PC's recompiler has done so
// since sho patch 0127; upstream PS2Recomp takes sqrt($f0) there.)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0024e998 {
PS2X_DECOMP(0x24E998, Vec3NormalizeInv, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float x = g.ldf(v), y = g.ldf(v + 4), z = g.ldf(v + 8);
    const float len = sqrt_s(add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
    const float k = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
    g.stf(out, mul_s(g.ldf(v), k));
    g.stf(out + 4, mul_s(g.ldf(v + 4), k));
    g.stf(out + 8, mul_s(g.ldf(v + 8), k));
    ctx->f[0] = k;
    retVoid(ctx);
}
} // namespace fn_0024e998

// ===== 0x24EA20 Vec3Normalize (was 0024ea20_Vec3Normalize.cpp) =====
// 0x24EA20 Vec3Normalize(out, v): out = v / |v| (or v * |v| when |v| is not above 0, as the original); returns |v|
// in f0. 120 call sites.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0024ea20 {
PS2X_DECOMP(0x24EA20, Vec3Normalize, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float x = g.ldf(v), y = g.ldf(v + 4), z = g.ldf(v + 8);
    const float len = sqrt_s(add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
    const float k = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
    g.stf(out, mul_s(g.ldf(v), k));
    g.stf(out + 4, mul_s(g.ldf(v + 4), k));
    g.stf(out + 8, mul_s(g.ldf(v + 8), k));
    ctx->f[0] = len;
    retVoid(ctx);
}
} // namespace fn_0024ea20

// ===== 0x24EAA0 Vec3Length (was 0024eaa0_Vec3Length.cpp) =====
// 0x24EAA0 Vec3Length(v): sqrt(x*x + y*y + z*z) of the three floats at v, in f0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0024eaa0 {
PS2X_DECOMP(0x24EAA0, Vec3Length, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const float xx = mul_s(g.ldf(v), g.ldf(v));
    const float yy = mul_s(g.ldf(v + 4), g.ldf(v + 4));
    const float zz = mul_s(g.ldf(v + 8), g.ldf(v + 8));
    ctx->f[2] = yy;
    ctx->f[1] = zz;
    ctx->f[0] = sqrt_s(add_s(add_s(xx, yy), zz));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024eaa0

// ===== 0x24EAD0 V2dLength24EAD0 (was 0024ead0_V2dLength24EAD0.cpp) =====
// 0x24EAD0 V2dLength24EAD0(v) (RenderWare RwV2dLength): sqrt(x * x + y * y) of the 2D vector at v (floats +0 / +4).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024ead0 {
PS2X_DECOMP(0x24EAD0, V2dLength24EAD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    using namespace ps2x_decomp_fpu;
    const uint32_t v = arg(ctx, 0);
    const float x = g.ldf(v), y = g.ldf(v + 4u);
    const float yy = mul_s(y, y);
    ctx->f[1] = yy;
    ctx->f[0] = sqrt_s(add_s(mul_s(x, x), yy));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ead0

// ===== 0x24EAF0 Vec2Normalize (was 0024eaf0_Vec2Normalize.cpp) =====
// 0x24EAF0 Vec2Normalize(out, v): length = sqrt(x^2 + y^2); out = v / length (v * 1 / length; v * length when the
// length is not above 0). A length <= 0 reports error {1, 0x24A120(0x19)} with 0x24A068. Returns the length (f0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024eaf0 {
PS2X_DECOMP(0x24EAF0, Vec2Normalize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float yy = mul_s(g.ldf(v + 4), g.ldf(v + 4));
    const float sum = add_s(mul_s(g.ldf(v), g.ldf(v)), yy);
    const float length = sqrt_s(sum);
    float scale = length;
    if (lt_s(0.0f, length))
        scale = div_s(1.0f, length);
    g.stf(out, mul_s(g.ldf(v), scale));
    const float y = mul_s(g.ldf(v + 4), scale);
    g.stf(out + 4, y);
    ctx->f[1] = y;
    ctx->f[2] = scale;
    if (le_s(length, 0.0f))
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x19}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    }
    ctx->f[0] = length;
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024eaf0

// ===== 0x24EBA8 ModuleHook8 (was 0024eba8_ModuleHook8.cpp) =====
// 0x24EBA8 ModuleHook8(obj, ...): calls the hook at +0x8 of a module's globals (offset into RwEngineInstance at
// 0x6B3F80) with the same arguments, then returns obj (the whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024eba8 {
PS2X_DECOMP(0x24EBA8, ModuleHook8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t moduleGlobals = g.ld32(0x6B3F80u) + rw_engine::kGlobals;
    const uint32_t hook = g.ld32(moduleGlobals + 0x8u);
    setReg(ctx, 3, moduleGlobals);
    setReg(ctx, 2, hook);
    call(rdram, ctx, runtime, hook);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024eba8

// ===== 0x24EBE8 ModuleHookC (was 0024ebe8_ModuleHookC.cpp) =====
// 0x24EBE8 ModuleHookC(obj, ...): calls the hook at +0xC of a module's globals (offset into RwEngineInstance at
// 0x6B3F80) with the same arguments, then returns obj (the whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024ebe8 {
PS2X_DECOMP(0x24EBE8, ModuleHookC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t moduleGlobals = g.ld32(0x6B3F80u) + rw_engine::kGlobals;
    const uint32_t hook = g.ld32(moduleGlobals + 0xCu);
    setReg(ctx, 3, moduleGlobals);
    setReg(ctx, 2, hook);
    call(rdram, ctx, runtime, hook);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ebe8

// ===== 0x24EC28 ModuleHook10 (was 0024ec28_ModuleHook10.cpp) =====
// 0x24EC28 ModuleHook10(obj, ...): calls the hook at +0x10 of a module's globals (offset into RwEngineInstance at
// 0x6B3F80) with the same arguments, then returns obj (the whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024ec28 {
PS2X_DECOMP(0x24EC28, ModuleHook10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t moduleGlobals = g.ld32(0x6B3F80u) + rw_engine::kGlobals;
    const uint32_t hook = g.ld32(moduleGlobals + 0x10u);
    setReg(ctx, 3, moduleGlobals);
    setReg(ctx, 2, hook);
    call(rdram, ctx, runtime, hook);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ec28

// ===== 0x24EC68 CallCurrentHandler14 (was 0024ec68_CallCurrentHandler14.cpp) =====
// 0x24EC68 CallCurrentHandler14(x): calls the function in slot +0x14 of the handler block (RwEngineInstance + the
// offset in 0x6B3F80) with x, and returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024ec68 {
PS2X_DECOMP(0x24EC68, CallCurrentHandler14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    const uint32_t block = g.ld32(0x6B3F80u) + rw_engine::kGlobals;
    setReg(ctx, 3, block);
    call(rdram, ctx, runtime, g.ld32(block + 0x14u));
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ec68

// ===== 0x24ECA8 DecrementNestCount (was 0024eca8_DecrementNestCount.cpp) =====
// 0x24ECA8 DecrementNestCount(x): counts one level down in 0x6B3F84 and returns x.
#include "ps2x_decomp.h"
namespace fn_0024eca8 {
PS2X_DECOMP(0x24ECA8, DecrementNestCount, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(0x6B3F84u) - 1u;
    setReg(ctx, 3, count);
    g.st32(0x6B3F84u, count);
    setReg(ctx, 1, 0x6B0000u);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024eca8

// ===== 0x24ECC8 EnterHandlerContext (was 0024ecc8_EnterHandlerContext.cpp) =====
// 0x24ECC8 EnterHandlerContext(x, offset): sets the handler block offset (0x6B3F80) to offset, resets the four
// handlers to their defaults (0x24E940 SetHandlers4 with all NULL), counts one level up in 0x6B3F84 and returns x.
#include "ps2x_decomp.h"
namespace fn_0024ecc8 {
PS2X_DECOMP(0x24ECC8, EnterHandlerContext, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    g.st32(0x6B3F80u, arg(ctx, 1));
    call(rdram, ctx, runtime, 0x24E940u, {0u, 0u, 0u, 0u});
    const uint32_t count = g.ld32(0x6B3F84u) + 1u;
    setReg(ctx, 3, count);
    g.st32(0x6B3F84u, count);
    setReg(ctx, 1, 0x6B0000u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ecc8

// ===== 0x24ED20 HeapSplit (was 0024ed20_HeapSplit.cpp) =====
// 0x24ED20 HeapSplit(block, size): cuts a new block nb at block + size + 0x20 off the end of block (heap blocks of
// 0x24EDA8 HeapInit: {owner +0, next +4, prev +8, size +0xC, flags +0x10}). If block's next is a free block (+0x10
// bit 0 clear), nb takes it over: nb->next = its next and nb's size = block's size - size + its size; otherwise
// nb->next = block's next and its size = block's size - size - 0x20. Then block->next = nb, nb->flags = 0,
// nb->prev = block, nb's next->prev = nb, block's size = size, nb->owner = block->owner. Returns the owner.
#include "ps2x_decomp.h"
namespace fn_0024ed20 {
PS2X_DECOMP(0x24ED20, HeapSplit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t nb = block + size + 0x20;
    const uint32_t next = g.ld32(block + 4);
    uint32_t nbSize;
    if (next != 0 && (~g.ld32(next + 0x10) & 1u) != 0)
    {
        g.st32(nb + 4, g.ld32(next + 4));
        const uint32_t n2 = g.ld32(block + 4);
        const uint32_t mine = g.ld32(block + 0xC);
        nbSize = mine - size + g.ld32(n2 + 0xC);
    }
    else
    {
        g.st32(nb + 4, next);
        nbSize = g.ld32(block + 0xC) - size - 0x20;
    }
    g.st32(nb + 0xC, nbSize);
    g.st32(block + 4, nb);
    g.st32(nb + 0x10, 0);
    const uint32_t nbNext = g.ld32(nb + 4);
    g.st32(nb + 8, block);
    if (nbNext != 0)
        g.st32(nbNext + 8, nb);
    const uint32_t owner = g.ld32(block);
    g.st32(block + 0xC, size);
    g.st32(nb, owner);
    ret(ctx, owner);
}
} // namespace fn_0024ed20

// ===== 0x24EDA8 HeapInit (was 0024eda8_HeapInit.cpp) =====
// 0x24EDA8 HeapInit(heap, size): makes the area [heap, heap + size) one free block: the first block starts at
// heap + 0x27 rounded down to 32, its size is the end (rounded down to 32) minus that minus 0x20; under 32 bytes
// it gives up with 0. Block = {heap +0, 0 +4, 0 +8, size +0xC, 0 +0x10}; heap->+0 and +4 = the block. Returns 1.
#include "ps2x_decomp.h"
namespace fn_0024eda8 {
PS2X_DECOMP(0x24EDA8, HeapInit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0);
    const uint32_t block = (heap + 0x27) & ~0x1Fu;
    const uint32_t size = ((heap + arg(ctx, 1)) & ~0x1Fu) - block - 0x20;
    if (static_cast<int32_t>(size) < 0x20)
        return ret(ctx, 0);
    g.st32(block + 0xC, size);
    g.st32(block, heap);
    g.st32(block + 4, 0);
    g.st32(block + 8, 0);
    g.st32(block + 0x10, 0);
    g.st32(heap + 4, block);
    g.st32(heap, block);
    ret(ctx, 1);
}
} // namespace fn_0024eda8

// ===== 0x24EE00 Return1_24EE00 (was 0024ee00_Return1_24EE00.cpp) =====
// 0x24EE00 Return1_24EE00(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_0024ee00 {
PS2X_DECOMP(0x24EE00, Return1_24EE00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_0024ee00

// ===== 0x24EE08 FreeHeapBlock (was 0024ee08_FreeHeapBlock.cpp) =====
// 0x24EE08 FreeHeapBlock(data): frees the heap block whose data is at data (header 0x20 bytes before: heap +0,
// next +4, prev +8, size +0xC, used flag bit 0 of +0x10). Marks it free, makes it the heap's first free block
// (heap +4) when there is none or it comes before, then merges it with a free previous block and then with a free
// next block (each merge adds the other's size plus the 0x20 header). v0 is left as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_0024ee08 {
PS2X_DECOMP(0x24EE08, FreeHeapBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t block = arg(ctx, 0) - 0x20;
    g.st32(block + 0x10, 0);
    const uint32_t prev = g.ld32(block + 8);
    const uint32_t heap = g.ld32(block);
    const uint32_t next = g.ld32(block + 4);
    uint32_t v0 = g.ld32(heap + 4);
    if (v0 == 0)
        g.st32(heap + 4, block);
    else
    {
        v0 = block < v0 ? 1 : 0;
        if (v0 != 0)
            g.st32(heap + 4, block);
    }
    if (prev != 0)
    {
        v0 = ~g.ld32(prev + 0x10) & 1;
        if (v0 != 0)
        {
            g.st32(prev + 4, next);
            if (next != 0)
                g.st32(next + 8, prev);
            v0 = g.ld32(prev + 0xC) + 0x20 + g.ld32(block + 0xC);
            g.st32(prev + 0xC, v0);
            block = prev;
        }
    }
    if (next != 0)
    {
        v0 = ~g.ld32(next + 0x10) & 1;
        if (v0 != 0)
        {
            g.st32(block + 4, g.ld32(next + 4));
            v0 = g.ld32(next + 4);
            if (v0 != 0)
                g.st32(v0 + 8, block);
            v0 = g.ld32(block + 0xC) + 0x20 + g.ld32(next + 0xC);
            g.st32(block + 0xC, v0);
        }
    }
    ret(ctx, v0);
}
} // namespace fn_0024ee08

// ===== 0x24EEC0 HeapAllocBlock24EEC0 (was 0024eec0_HeapAllocBlock24EEC0.cpp) =====
// 0x24EEC0 HeapAllocBlock(heap, size): rounds size up to 32 bytes and takes the first free block (flag bit 0 at
// +0x10 clear, size at +0xC) of heap's list (from heap+4, linked by +4) that is big enough; NULL when none is.
// A block more than 0x40 bytes bigger is split (0x24ED20(block, size)). When the block was heap's first free one,
// heap+4 moves on past the used blocks. Marks the block used and returns its data (block + 0x20).
#include "ps2x_decomp.h"
namespace fn_0024eec0 {
PS2X_DECOMP(0x24EEC0, HeapAllocBlock24EEC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t heap = arg(ctx, 0);
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t need = sx(reg(ctx, 5) + 0x1Fu) & ~uint64_t{0x1F}; // compared as 64-bit values, as the game does
    uint32_t found = 0;
    for (uint32_t block = g.ld32(heap + 4u); block != 0 && found == 0;) {
        if ((g.ld32(block + 0x10u) & 1u) == 0 && !(sx(g.ld32(block + 0xCu)) < need))
            found = block;
        block = g.ld32(block + 4u);
    }
    if (found == 0)
        return ret(ctx, 0);
    const uint32_t blockSize = g.ld32(found + 0xCu);
    if (sx(static_cast<uint32_t>(need) + 0x40u) < sx(blockSize)) {
        setReg(ctx, 3, blockSize);
        call(rdram, ctx, runtime, 0x24ED20u, {found, static_cast<uint32_t>(need)});
    }
    if (found == g.ld32(heap + 4u)) {
        uint32_t next;
        do {
            next = g.ld32(g.ld32(heap + 4u) + 4u);
            g.st32(heap + 4u, next);
        } while (next != 0 && (g.ld32(next + 0x10u) & 1u));
    }
    g.st32(found + 0x10u, 1);
    setReg(ctx, 3, 1);
    return ret(ctx, found + 0x20u);
}
} // namespace fn_0024eec0

// ===== 0x24EFB0 OpenFreeListPlugin24EFB0 (was 0024efb0_OpenFreeListPlugin24EFB0.cpp) =====
// 0x24EFB0 OpenFreeListPlugin24EFB0(instance, offset): an engine plugin's open callback. Keeps its offset in the engine instance at
// 0x6B3F88, creates its free list (0x24C338 RwFreeListCreateAndPreallocateSpace: entries of 0x21 bytes, the count per
// block at gp - 0x7A88, alignment 4, gp - 0x7A84 blocks preallocated in the space at 0x704248, flags 0x40412) and stores it
// at the engine instance (0x730FC8) + that offset. With a list it counts the open (+1 at 0x6B3F8C) and returns
// instance; else 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024efb0 {
PS2X_DECOMP(0x24EFB0, OpenFreeListPlugin24EFB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint64_t instance = reg64(ctx, 4);
    g.st32(0x6B3F88u, reg(ctx, 5));
    setReg64(ctx, 16, instance); // s0 (the callee saves it)
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x21u, g.ld32(gp - 0x7A88u), 4u, g.ld32(gp - 0x7A84u), 0x704248u, 0x40412u});
    g.st32(0x730FC8u + g.ld32(0x6B3F88u), list);
    uint64_t result = 0;
    if (list != 0)
    {
        g.st32(0x6B3F8Cu, g.ld32(0x6B3F8Cu) + 1u);
        result = instance;
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024efb0

// ===== 0x24F038 Release6B3F88 (was 0024f038_Release6B3F88.cpp) =====
// 0x24F038 Release6B3F88(x): unlinks the entry in the engine slot 0x730FC8 + (the offset at 0x6B3F88) when there is one (0x24C418),
// then counts down 0x6B3F8C; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024f038 {
PS2X_DECOMP(0x24F038, Release6B3F88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t slot = g.ld32(0x6B3F88u) + rw_engine::kGlobals;
    const uint32_t entry = g.ld32(slot);
    setReg(ctx, 3, slot);
    setReg(ctx, 2, rw_engine::kGlobals);
    if (entry != 0)
        call(rdram, ctx, runtime, 0x24C418u, {entry});
    const uint32_t count = g.ld32(0x6B3F8Cu) - 1u;
    g.st32(0x6B3F8Cu, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
} // namespace fn_0024f038

// ===== 0x24F0B0 StrCaseCmp24F0B0 (was 0024f0b0_StrCaseCmp24F0B0.cpp) =====
// 0x24F0B0 StrCaseCmp24F0B0(a, b): compares two strings ignoring ASCII case (A-Z folded to a-z, bytes signed).
// Returns the difference of the first two folded bytes that differ, else 0; a NULL string gives 0 too.
#include "ps2x_decomp.h"
namespace fn_0024f0b0 {
PS2X_DECOMP(0x24F0B0, StrCaseCmp24F0B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = reg(ctx, 4), b = reg(ctx, 5);
    auto fold = [](int64_t c) // sign-extended byte; A-Z (the unsigned compare skips negative bytes) to lower case
    {
        return static_cast<uint64_t>(c - 0x41) < 0x1Au ? static_cast<int64_t>(static_cast<int8_t>(c + 0x20)) : c;
    };
    int64_t result = 0;
    if (reg64(ctx, 4) != 0 && reg64(ctx, 5) != 0)
        for (;;)
        {
            const int64_t ca = fold(static_cast<int8_t>(g.ld8(a))), cb = fold(static_cast<int8_t>(g.ld8(b)));
            ++a;
            if (ca != cb)
            {
                result = static_cast<int32_t>(static_cast<uint32_t>(ca) - static_cast<uint32_t>(cb));
                break;
            }
            ++b;
            if (ca == 0)
                break;
        }
    setReg64(ctx, 2, static_cast<uint64_t>(result));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024f0b0

// ===== 0x24F120 RwStrupr (was 0024f120_RwStrupr.cpp) =====
// 0x24F120 RwStrupr(s): turns the 0x20-case letters of s into lower case in place (s may be NULL); returns s.
#include "ps2x_decomp.h"
namespace fn_0024f120 {
PS2X_DECOMP(0x24F120, RwStrupr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
        return ret(ctx, s);
    int32_t ch = static_cast<int8_t>(g.ld8(s));
    setReg64(ctx, 3, reg64(ctx, 4));
    if (ch == 0)
        return ret(ctx, s);
    uint32_t p = s;
    for (;;)
    {
        setReg(ctx, 5, static_cast<uint32_t>(ch));
        if (static_cast<uint32_t>(ch - 0x61) < 26u)
            g.st8(p, static_cast<uint8_t>(ch - 0x20));
        p++;
        ch = static_cast<int8_t>(g.ld8(p));
        if (ch == 0)
            break;
    }
    setReg(ctx, 3, p);
    return ret(ctx, s);
}
} // namespace fn_0024f120

// ===== 0x24F168 RwStrlwr (was 0024f168_RwStrlwr.cpp) =====
// 0x24F168 RwStrlwr(s): turns the 0x20-case letters of s into upper case in place (s may be NULL); returns s.
#include "ps2x_decomp.h"
namespace fn_0024f168 {
PS2X_DECOMP(0x24F168, RwStrlwr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
        return ret(ctx, s);
    int32_t ch = static_cast<int8_t>(g.ld8(s));
    setReg64(ctx, 3, reg64(ctx, 4));
    if (ch == 0)
        return ret(ctx, s);
    uint32_t p = s;
    for (;;)
    {
        setReg(ctx, 5, static_cast<uint32_t>(ch));
        if (static_cast<uint32_t>(ch - 0x41) < 26u)
            g.st8(p, static_cast<uint8_t>(ch + 0x20));
        p++;
        ch = static_cast<int8_t>(g.ld8(p));
        if (ch == 0)
            break;
    }
    setReg(ctx, 3, p);
    return ret(ctx, s);
}
} // namespace fn_0024f168

// ===== 0x24F1B0 RwStrchr (was 0024f1b0_RwStrchr.cpp) =====
// 0x24F1B0 RwStrchr(s, c): the first c in s (the end 0 counts when c is 0), or NULL.
#include "ps2x_decomp.h"
namespace fn_0024f1b0 {
PS2X_DECOMP(0x24F1B0, RwStrchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t c = static_cast<int8_t>(reg(ctx, 5));
    setReg(ctx, 5, static_cast<uint32_t>(c));
    uint32_t s = arg(ctx, 0);
    for (;;)
    {
        const int32_t ch = static_cast<int8_t>(g.ld8(s));
        setReg(ctx, 3, static_cast<uint32_t>(ch));
        if (ch == c)
        {
            setReg(ctx, 4, s);
            return ret(ctx, s);
        }
        s++;
        if (ch == 0)
            break;
    }
    setReg(ctx, 4, s);
    return ret(ctx, 0);
}
} // namespace fn_0024f1b0

// ===== 0x24F1E8 RwStrrchr (was 0024f1e8_RwStrrchr.cpp) =====
// 0x24F1E8 RwStrrchr(text, c) (RenderWare stringFuncs rwstrrchr): the last place in text holding the character c
// (as a signed byte; c 0 finds the terminator), or NULL.
#include "ps2x_decomp.h"
namespace fn_0024f1e8 {
PS2X_DECOMP(0x24F1E8, RwStrrchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int8_t c = static_cast<int8_t>(static_cast<uint8_t>(arg(ctx, 1)));
    uint64_t at = reg64(ctx, 4), found = 0;
    int8_t ch;
    do
    {
        ch = static_cast<int8_t>(g.ld8(static_cast<uint32_t>(at)));
        if (ch == c)
            found = at;
        at = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(at) + 1u)));
    } while (ch != 0);
    setReg64(ctx, 4, at);
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(c)));
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(ch)));
    setReg64(ctx, 6, found);
    setReg64(ctx, 2, found);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024f1e8

// ===== 0x24F218 InstallStringFuncs (was 0024f218_InstallStringFuncs.cpp) =====
// 0x24F218 InstallStringFuncs(): fills the function pointer table in the current record (0x730FC8 + 0xC4..0x107)
// with the string routines (newlib's strlen 0x312AE0, strcpy 0x3129C8, strncpy 0x312FA8, strncat 0x312C28, strcmp
// 0x31287C, strncmp 0x312DE0 and others, plus 0x24F0B0..0x24F168 of this file), in the original's order. Returns 1.
// (The original also saves and restores s0-s3 around it; they end as they were.)
#include "ps2x_decomp.h"
namespace fn_0024f218 {
PS2X_DECOMP(0x24F218, InstallStringFuncs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static const uint32_t kTable[][2] = {
        {0xF4, 0x312AE0}, {0xF8, 0x24F120}, {0xFC, 0x24F168}, {0x100, 0x3174E8}, {0x104, 0x313F98},
        {0xC4, 0x313F10}, {0xC8, 0x314DA0}, {0xCC, 0x3129C8}, {0xD0, 0x312FA8}, {0xD4, 0x3125AC},
        {0xD8, 0x312C28}, {0xDC, 0x24F1E8}, {0xE0, 0x24F1B0}, {0xE4, 0x317470}, {0xE8, 0x31287C},
        {0xEC, 0x312DE0}, {0xF0, 0x24F0B0}};
    for (const auto &e : kTable)
        g.st32(0x730FC8u + e[0], e[1]);
    ret(ctx, 1);
}
} // namespace fn_0024f218

// ===== 0x24F320 DoNothing_24F320 (was 0024f320_DoNothing_24F320.cpp) =====
// 0x24F320 DoNothing_24F320(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0024f320 {
PS2X_DECOMP(0x24F320, DoNothing_24F320, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0024f320

// ===== 0x24F328 RwStringStreamGetSize (was 0024f328_RwStringStreamGetSize.cpp) =====
// 0x24F328 _rwStringStreamGetSize(string) (RenderWare): the bytes a string takes in a stream: its length (with
// RwEngineInstance stringFuncs.rwstrlen; NULL counts as the empty string at gp-0x7A80) plus the terminator, rounded
// up to 4: (length + 4) & ~3.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024f328 {
PS2X_DECOMP(0x24F328, RwStringStreamGetSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t empty = reg(ctx, 28) - 0x7A80u;
    if (reg64(ctx, 4) == 0)
        setReg(ctx, 4, empty);
    setReg(ctx, 5, empty);
    const uint32_t strlenFn = g.ld32(rw_engine::kStrlen);
    setReg(ctx, 2, strlenFn);
    const uint32_t length = call(rdram, ctx, runtime, strlenFn);
    ret(ctx, (length + 4) & ~3u);
}
} // namespace fn_0024f328

// ===== 0x24F360 StringStreamWrite (was 0024f360_StringStreamWrite.cpp) =====
// 0x24F360 StringStreamWrite(string, stream) (RenderWare, _rwStringStreamWrite): NULL means the empty string at
// gp-0x7A80. Works out its stored size (0x24F328), writes a string chunk header (0x249BD0: type 2, that size,
// version 0x37002, build 0x65) and then the string itself (0x24D6A8 RwStreamWrite(stream, string, size)). Returns
// the string, or NULL if either write fails.
#include "ps2x_decomp.h"
namespace fn_0024f360 {
PS2X_DECOMP(0x24F360, StringStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream = reg64(ctx, 5);
    const uint64_t string = reg64(ctx, 4) != 0 ? reg64(ctx, 4) : static_cast<uint64_t>(static_cast<int64_t>(
                                                     static_cast<int32_t>(reg(ctx, 28) - 0x7A80u)));
    setReg64(ctx, 4, string);
    call(rdram, ctx, runtime, 0x24F328u);
    const uint64_t size = reg64(ctx, 2);
    setReg64(ctx, 4, stream);
    setReg64(ctx, 6, size);
    setReg(ctx, 5, 2);
    setReg(ctx, 7, 0x37002u);
    setReg(ctx, 8, 0x65u);
    call(rdram, ctx, runtime, 0x249BD0u);
    setReg64(ctx, 5, string);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, stream);
    setReg64(ctx, 6, size);
    call(rdram, ctx, runtime, 0x24D6A8u);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : string);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024f360

// ===== 0x24F3E8 StreamReadBytes24F3E8 (was 0024f3e8_StreamReadBytes24F3E8.cpp) =====
// 0x24F3E8 StreamReadBytes24F3E8(buffer, stream, size) (RenderWare stream read): a NULL buffer is allocated first
// (RwMalloc, hint 0x30002; failure reports error 0x80000013 with the size and gives NULL). The bytes are read in
// pieces of up to 64 through a stack buffer (0x24D518) and copied over; a short read gives NULL. Returns the buffer.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0024f3e8 {
PS2X_DECOMP(0x24F3E8, StreamReadBytes24F3E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    // the game's own frame holds what its prologue saved (the callees are handed pointers into it)
    for (int i = 0; i < 6; ++i) // s5 at +0x60 up to s0 at +0xB0, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x60u + 0x10u * i)), &ctx->r[21 - i], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    uint32_t buffer = arg(ctx, 0);
    const uint32_t stream = arg(ctx, 1), piece = frame.at(0);
    uint32_t left = arg(ctx, 2);
    if (buffer == 0)
    {
        buffer = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {left, 0x30002u});
        if (buffer == 0)
        {
            const uint32_t error = frame.at(0x40);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, left}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    uint32_t out = buffer;
    while (left != 0)
    {
        const uint32_t n = left < 0x41u ? left : 0x40u;
        const uint32_t got = call(rdram, ctx, runtime, 0x24D518u, {stream, piece, n});
        left -= n;
        if (got != n)
            return ret(ctx, 0);
        for (uint32_t i = 0; i < n; ++i)
        {
            const uint8_t b = g.ld8(piece + i);
            setReg(ctx, 3, b);
            g.st8(out + i, b);
        }
        setReg(ctx, 5, n);
        setReg(ctx, 4, out + n - 1u);
        setReg(ctx, 6, out + n);
        out += n;
    }
    return ret(ctx, buffer);
}
} // namespace fn_0024f3e8

// ===== 0x24F4F8 StreamReadUnicodeString24F4F8 (was 0024f4f8_StreamReadUnicodeString24F4F8.cpp) =====
// 0x24F4F8 StreamReadUnicodeString24F4F8(dest, stream, size): reads size bytes of a 16-bit string from the stream,
// 128 bytes at a time through a stack buffer (0x24D518), keeping the low byte of each character in dest. NULL dest:
// mallocs size bytes (hint 0x30002) first, out of memory reporting error 0x80000013 with the size. A short read
// gives NULL (and RwFrees a dest it made). Otherwise dest.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0024f4f8 {
PS2X_DECOMP(0x24F4F8, StreamReadUnicodeString24F4F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x120);
    // the game's own frame holds what its prologue saved (the reader gets a pointer into it)
    const int kSaved[][2] = {{17, 0x100}, {19, 0xE0}, {20, 0xD0}, {21, 0xC0}, {16, 0x110}, {18, 0xF0}, {22, 0xB0}, {23, 0xA0}};
    for (const auto& save : kSaved)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(save[1]))), &ctx->r[save[0]], 16);
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    uint32_t dest = arg(ctx, 0);
    const uint32_t stream = arg(ctx, 1);
    uint32_t left = arg(ctx, 2);
    const bool made = dest == 0;
    if (made)
    {
        dest = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {left, 0x30002u});
        if (dest == 0)
        {
            const uint32_t error = frame.at(0x80);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, left}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    const uint32_t buffer = frame.at(0);
    for (uint32_t out = dest; left != 0;)
    {
        const uint32_t chunk = left < 0x81u ? left : 0x80u;
        const uint32_t got = call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, chunk});
        const uint32_t chars = got >> 1;
        if (got != chunk)
        {
            setReg(ctx, 7, chars);
            if (made)
                call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {dest});
            return ret(ctx, 0);
        }
        left -= got;
        for (uint32_t i = 0; i < chars; ++i)
            g.st8(out + i, g.ld8(buffer + 2u * i));
        out += chars;
    }
    return ret(ctx, dest);
}
} // namespace fn_0024f4f8

// ===== 0x24F648 StringStreamFindAndRead24F648 (was 0024f648_StringStreamFindAndRead24F648.cpp) =====
// 0x24F648 StringStreamFindAndRead24F648(string, stream) (RenderWare _rwStringStreamFindAndRead): reads chunk
// headers (0x249AA8 RwStreamReadChunkHeader(stream, &type, &length, &version, NULL); 0 = return NULL). A version
// outside 0x35000..0x37002 reports error 0x80000004 (0x24A120 / 0x24A068) and returns NULL. A string chunk (type 2)
// is read with 0x24F3E8(string, stream, length), a unicode one (0x13) with 0x24F4F8; other chunks are skipped
// (0x24D880 RwStreamSkip(stream, length); 0 = return NULL) and the search goes on.
#include "ps2x_decomp.h"
namespace fn_0024f648 {
PS2X_DECOMP(0x24F648, StringStreamFindAndRead24F648, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint64_t string = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t type = stackFrame.at(0x10), length = stackFrame.at(0x14), version = stackFrame.at(0x18);
    for (;;)
    {
        setReg(ctx, 8, 0);
        setReg64(ctx, 4, stream);
        if (call(rdram, ctx, runtime, 0x249AA8u, {static_cast<uint32_t>(stream), type, length, version}) == 0)
            return ret(ctx, 0);
        const uint32_t v = g.ld32(version);
        setReg(ctx, 3, g.ld32(type));
        if (v - 0x35000u >= 0x2003u)
        {
            const uint32_t error = stackFrame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            call(rdram, ctx, runtime, 0x24A120u, {0x80000004u});
            g.st32(error + 4u, reg(ctx, 2));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        const uint32_t t = g.ld32(type);
        if (t == 2 || t == 0x13)
        {
            setReg(ctx, 2, t == 2 ? 2 : 0x13);
            setReg64(ctx, 4, string);
            setReg64(ctx, 5, stream);
            setReg(ctx, 6, g.ld32(length));
            call(rdram, ctx, runtime, t == 2 ? 0x24F3E8u : 0x24F4F8u, {});
            ctx->pc = reg(ctx, 31);
            return;
        }
        setReg(ctx, 2, 0x13);
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, g.ld32(length));
        if (call(rdram, ctx, runtime, 0x24D880u, {}) == 0)
            return ret(ctx, 0);
    }
}
} // namespace fn_0024f648

// ===== 0x24F758 IsAbsolutePath (was 0024f758_IsAbsolutePath.cpp) =====
// 0x24F758 IsAbsolutePath(path): 1 when path starts with '\' or with a letter and ':' (the ctype table at
// 0x6B11D0, letter bits 3); 0 otherwise or for NULL.
#include "ps2x_decomp.h"
namespace fn_0024f758 {
PS2X_DECOMP(0x24F758, IsAbsolutePath, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    setReg(ctx, 5, 0);
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    const int32_t first = static_cast<int8_t>(g.ld8(path));
    setReg(ctx, 3, static_cast<uint32_t>(first));
    if (first == 0x5C)
    {
        setReg(ctx, 5, 1);
        return ret(ctx, 1);
    }
    const uint32_t kind = g.ld8(0x6B11D1u + static_cast<uint32_t>(first)) & 3u;
    setReg(ctx, 3, kind);
    if (kind == 0)
        return ret(ctx, 0);
    const int32_t second = static_cast<int8_t>(g.ld8(path + 1u));
    setReg(ctx, 3, static_cast<uint32_t>(second));
    if (second != 0x3A)
        return ret(ctx, 0);
    setReg(ctx, 5, 1);
    return ret(ctx, 1);
}
} // namespace fn_0024f758

// ===== 0x24F7B0 ImageAlphaKind24F7B0 (was 0024f7b0_ImageAlphaKind24F7B0.cpp) =====
// 0x24F7B0 ImageAlphaKind24F7B0(image): how an image uses alpha, from every pixel (the palette entry's alpha for 4-
// and 8-bit images, the pixel's own for 32-bit ones): 3 at the first in-between alpha (0x10..0xEF for paletted,
// 0x10..0xFE for 32-bit), else 2 when some are nearly clear (below 0x10), else 1. Other depths give 1.
#include "ps2x_decomp.h"
namespace fn_0024f7b0 {
PS2X_DECOMP(0x24F7B0, ImageAlphaKind24F7B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t image = arg(ctx, 0), depth = g.ld32(image + 0xCu);
    const int32_t width = static_cast<int32_t>(g.ld32(image + 4u)), height = static_cast<int32_t>(g.ld32(image + 8u));
    const uint32_t stride = g.ld32(image + 0x10u);
    bool clear = false;
    if (depth == 4 || depth == 8)
    {
        const uint32_t palette = g.ld32(image + 0x18u);
        uint32_t row = g.ld32(image + 0x14u);
        for (int32_t y = 0; y < height; ++y, row += stride)
            for (int32_t x = 0; x < width; ++x)
            {
                const uint32_t alpha = g.ld8((static_cast<uint32_t>(g.ld8(row + static_cast<uint32_t>(x))) << 2) + palette + 3u);
                if (alpha >= 0xF0u)
                    continue;
                if (alpha >= 0x10u)
                    return ret(ctx, 3);
                clear = true;
            }
    }
    else if (depth == 32)
    {
        uint32_t row = g.ld32(image + 0x14u);
        for (int32_t y = 0; y < height; ++y, row += stride)
            for (int32_t x = 0; x < width; ++x)
            {
                const uint32_t alpha = g.ld8(row + 4u * static_cast<uint32_t>(x) + 3u);
                if (alpha == 0xFFu)
                    continue;
                if (alpha >= 0x10u)
                    return ret(ctx, 3);
                clear = true;
            }
    }
    return ret(ctx, clear ? 2u : 1u);
}
} // namespace fn_0024f7b0

// ===== 0x24F928 ResetGraphicsPaths24F928 (was 0024f928_ResetGraphicsPaths24F928.cpp) =====
// 0x24F928 ResetGraphicsPaths24F928(): resets VIF1, VIF0 (their FBRST registers) and the GIF (GIF_CTRL), then
// VU1 and VU0 (VU0's FBRST control register, bits 9 and 1), then 0x2945F0 (the libgraph path reset) and
// 0x297358(1) (the DMA reset).
#include "ps2x_decomp.h"
namespace fn_0024f928 {
PS2X_DECOMP(0x24F928, ResetGraphicsPaths24F928, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    g.st32(0x10003C10u, 1); // VIF1_FBRST: reset
    g.st32(0x10003810u, 1); // VIF0_FBRST: reset
    g.st32(0x10003000u, 1); // GIF_CTRL: reset
    // PS2RECOMP-QUIRK: the VU reset bits (0x200 VU1, 2 VU0) do nothing in the recompiled runtime; a ctc2 to FBRST
    // keeps only bits 0xC0C, so the register just loses its other bits.
    ctx->vu0_fbrst = (ctx->vu0_fbrst | 0x200u) & 0xC0Cu;
    ctx->vu0_fbrst = (ctx->vu0_fbrst | 2u) & 0xC0Cu;
    call(rdram, ctx, runtime, 0x2945F0u, {});
    call(rdram, ctx, runtime, 0x297358u, {1u});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024f928

// ===== 0x24F9A0 ClearSlotTable (was 0024f9a0_ClearSlotTable.cpp) =====
// 0x24F9A0 ClearSlotTable(table): marks table+4's +0x10 with 1, then clears each of its count (halfword +2) slots of
// 0x1C bytes from +0x14: a slot in use (+0x14) whose data (+4) is set and not borrowed (flags halfword +0 bit 2) is
// released with 0x249518(gp-0x7AE4 value, data) first; a used slot then has +0, +4, +0xC, +0x10 and +0x14 zeroed.
// Finally the table's halfword +0 is zeroed. The loop is a do-while, as in the game: a count of 0 counts down from
// 0 and runs it 2^32 times.
#include "ps2x_decomp.h"
namespace fn_0024f9a0 {
PS2X_DECOMP(0x24F9A0, ClearSlotTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t table = arg(ctx, 0);
    g.st32(g.ld32(table + 4u) + 0x10u, 1);
    uint32_t left = g.ld16(table + 2u);
    uint32_t slot = table + 0x14u;
    do
    {
        setReg(ctx, 2, g.ld32(slot + 0x14u)); // v0 left as the game leaves it: the last test made, or the call's
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t data = g.ld32(slot + 4u);
            setReg(ctx, 5, data);
            if (data != 0)
                setReg(ctx, 2, g.ld16(slot) & 2u);
            if (data != 0 && reg64(ctx, 2) == 0)
                call(rdram, ctx, runtime, 0x249518u, {g.ld32(reg(ctx, 28) - 0x7AE4u), data});
            g.st32(slot + 0u, 0);
            g.st32(slot + 4u, 0);
            g.st32(slot + 0xCu, 0);
            g.st32(slot + 0x10u, 0);
            g.st32(slot + 0x14u, 0);
        }
        --left;
        slot += 0x1Cu;
    } while (left != 0);
    g.st16(table, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024f9a0

// ===== 0x24FA40 AttachToMatchingEntries (was 0024fa40_AttachToMatchingEntries.cpp) =====
// 0x24FA40 AttachToMatchingEntries(obj, table): table = {.., count +4, .., entries +0x10 (16 bytes each)}. For
// each entry, calls 0x2506C8(obj) and, when the result equals the entry's first word, stores obj at entry +0xC. Then
// calls 0x2264B8(obj) and 0x2266F0(obj, 0x24FA40 (this function), table). Returns obj.
#include "ps2x_decomp.h"
namespace fn_0024fa40 {
PS2X_DECOMP(0x24FA40, AttachToMatchingEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), table = arg(ctx, 1);
    if (static_cast<int32_t>(g.ld32(table + 4)) > 0)
    {
        int32_t i = 0;
        do
        {
            const uint32_t id = call(rdram, ctx, runtime, 0x2506C8u, {o});
            const uint32_t entry = (static_cast<uint32_t>(i) << 4) + g.ld32(table + 0x10);
            const uint32_t key = g.ld32(entry);
            setReg(ctx, 4, entry);
            setReg(ctx, 5, key);
            if (id == key)
                g.st32(entry + 0xC, o);
            ++i;
        } while (i < static_cast<int32_t>(g.ld32(table + 4)));
    }
    call(rdram, ctx, runtime, 0x2264B8u, {o});
    call(rdram, ctx, runtime, 0x2266F0u, {o, 0x24FA40u, table});
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024fa40

// ===== 0x24FAE8 OpenHAnimPlugin24FAE8 (was 0024fae8_OpenHAnimPlugin24FAE8.cpp) =====
// 0x24FAE8 OpenHAnimPlugin24FAE8(instance, offset): the HAnim plugin's open callback. Creates the hierarchy free
// list (0x24C338 RwFreeListCreateAndPreallocateSpace: 0x24-byte entries, the count per block at gp - 0x7A78,
// alignment 4, gp - 0x7A74 blocks preallocated in the space at 0x704270, flags 0x4011E) at 0x6B41A4 and registers
// the standard keyframe type (0x275CF8 with {id 1, key size 0x24 twice, the eight callbacks 0x251120 0x251868
// 0x251230 0x2521A8 0x252038 0x251E88 0x251F68 0x252028, 0, 0}). Returns instance, or 0 without a list.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024fae8 {
PS2X_DECOMP(0x24FAE8, OpenHAnimPlugin24FAE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    std::memcpy(&rdram[frame.at(0x50)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    uint64_t instance = reg64(ctx, 4);
    setReg64(ctx, 16, instance); // s0 (callees save it)
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x24u, g.ld32(gp - 0x7A78u), 4u, g.ld32(gp - 0x7A74u), 0x704270u, 0x4011Eu});
    if (list == 0)
        instance = 0;
    setReg64(ctx, 16, instance);
    static const uint32_t kCallbacks[8] = {0x251120u, 0x251868u, 0x251230u, 0x2521A8u,
                                           0x252038u, 0x251E88u, 0x251F68u, 0x252028u};
    const uint32_t info = frame.at(0);
    g.st32(info, 1);           // type id
    g.st32(info + 8u, 0x24);   // key frame size
    for (uint32_t i = 0; i < 8; ++i)
        g.st32(info + 0xCu + 4u * i, kCallbacks[i]);
    g.st32(info + 4u, 0x24);
    g.st32(info + 0x2Cu, 0);
    g.st32(info + 0x30u, 0);
    g.st32(0x6B41A4u, list);
    setReg64(ctx, 5, kCallbacks[0]);
    setReg64(ctx, 6, kCallbacks[1]);
    setReg64(ctx, 7, kCallbacks[2]);
    call(rdram, ctx, runtime, 0x275CF8u, {info});
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x50)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x40)));
    setReg64(ctx, 2, instance);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024fae8

// ===== 0x24FBC0 Release6B41A4 (was 0024fbc0_Release6B41A4.cpp) =====
// 0x24FBC0 Release6B41A4(x): if the word at 0x6B41A4 is set, frees it (0x24C418) and clears it. Returns x.
#include "ps2x_decomp.h"
namespace fn_0024fbc0 {
PS2X_DECOMP(0x24FBC0, Release6B41A4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t obj = g.ld32(0x6B41A4u);
    if (obj != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {obj});
        g.st32(0x6B41A4u, 0);
    }
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024fbc0

// ===== 0x24FC00 HAnimPluginConstruct24FC00 (was 0024fc00_HAnimPluginConstruct24FC00.cpp) =====
// 0x24FC00 HAnimPluginConstruct24FC00(object): the HAnim plugin's constructor. Its extension in the object (at the
// plugin offset in 0x6B41A0) gets id -1 and no hierarchy (0). Returns object (all 64 bits).
#include "ps2x_decomp.h"
namespace fn_0024fc00 {
PS2X_DECOMP(0x24FC00, HAnimPluginConstruct24FC00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t ext = static_cast<uint32_t>(object) + g.ld32(0x6B41A0u);
    g.st32(ext, 0xFFFFFFFFu);
    g.st32(ext + 4u, 0);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024fc00

// ===== 0x24FC20 HAnimPluginDestruct24FC20 (was 0024fc20_HAnimPluginDestruct24FC20.cpp) =====
// 0x24FC20 HAnimPluginDestruct24FC20(frame): the HAnim plugin's frame destructor (its data at frame +
// *(0x6B41A0): +0 id, +4 hierarchy). With a hierarchy, every node's frame pointer (16-byte nodes at +0x10,
// count at +4, +0xC each) is cleared, and the hierarchy is destroyed (0x2503D0 HAnimHierarchyDestroy) if this frame
// owns it (+0x14). The hierarchy pointer is cleared and the id set to -1. Returns frame.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024fc20 {
PS2X_DECOMP(0x24FC20, HAnimPluginDestruct24FC20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stack(ctx, 0x30);
    std::memcpy(&rdram[stack.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[stack.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, stack.at(0), reg64(ctx, 31));
    const uint64_t frame = reg64(ctx, 4);
    const uint32_t data = reg(ctx, 4) + g.ld32(0x6B41A0u);
    if (const uint32_t hierarchy = g.ld32(data + 4u); hierarchy != 0)
    {
        uint32_t i = 0;
        if (static_cast<int32_t>(g.ld32(hierarchy + 4u)) > 0)
            do
                g.st32(g.ld32(hierarchy + 0x10u) + (i << 4) + 0xCu, 0);
            while (static_cast<int32_t>(++i) < static_cast<int32_t>(g.ld32(hierarchy + 4u)));
        if (sext(g.ld32(hierarchy + 0x14u)) == frame) // its owner (all 64 bits of the argument count)
        {
            setReg64(ctx, 16, frame); // s0 / s1 (the callee saves them)
            setReg64(ctx, 17, sext(data));
            setReg64(ctx, 4, sext(hierarchy));
            setReg64(ctx, 5, sext(i));
            call(rdram, ctx, runtime, 0x2503D0u, {});
        }
        g.st32(data + 4u, 0);
    }
    g.st32(data, 0xFFFFFFFFu);
    std::memcpy(&ctx->r[16], &rdram[stack.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[stack.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, stack.at(0)));
    setReg64(ctx, 2, frame);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024fc20

// ===== 0x24FCB8 CopyHierarchyExtension24FCB8 (was 0024fcb8_CopyHierarchyExtension24FCB8.cpp) =====
// 0x24FCB8 CopyHierarchyExtension(dst, src): copies src's extension (plugin offset *0x6B41A0) first word to dst.
// When src's extension has a hierarchy (+4) that isn't marked shared (flags bit 0), dst gets a new one:
// 0x250250(hierarchy->count (+4), 0, 0, flags, hierarchy->+0x20->+0x20), whose 16-byte node entries (+0x10)
// take the source's first three words with the fourth cleared; the copy points back at dst (+0x14). Returns dst.
#include "ps2x_decomp.h"
namespace fn_0024fcb8 {
PS2X_DECOMP(0x24FCB8, CopyHierarchyExtension24FCB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x6B41A0u);
    const uint32_t from = arg(ctx, 1) + offset, to = dst + offset;
    g.st32(to, g.ld32(from));
    const uint32_t hierarchy = g.ld32(from + 4u);
    if (hierarchy == 0)
        return ret(ctx, dst);
    const uint32_t flags = g.ld32(hierarchy);
    if (flags & 1u)
        return ret(ctx, dst);
    const uint32_t copy = call(rdram, ctx, runtime, 0x250250u,
                               {g.ld32(hierarchy + 4u), 0, 0, flags, g.ld32(g.ld32(hierarchy + 0x20u) + 0x20u)});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(copy + 4u)); ++i) {
        const uint32_t at = static_cast<uint32_t>(i) << 4;
        g.st32(at + g.ld32(copy + 0x10u) + 0xCu, 0);
        g.st32(at + g.ld32(copy + 0x10u) + 8u, g.ld32(at + g.ld32(hierarchy + 0x10u) + 8u));
        g.st32(at + g.ld32(copy + 0x10u) + 4u, g.ld32(at + g.ld32(hierarchy + 0x10u) + 4u));
        const uint32_t word = g.ld32(at + g.ld32(hierarchy + 0x10u));
        g.st32(at + g.ld32(copy + 0x10u), word);
    }
    g.st32(to + 4u, copy);
    g.st32(copy + 0x14u, dst);
    return ret(ctx, dst);
}
} // namespace fn_0024fcb8

// ===== 0x24FDC0 HAnimPluginWrite24FDC0 (was 0024fdc0_HAnimPluginWrite24FDC0.cpp) =====
// 0x24FDC0 HAnimPluginWrite24FDC0(stream, length, object, offset, size): the HAnim plugin's stream write callback.
// Writes (0x249E08 RwStreamWriteInt32, 4 bytes each) the version 0x100, the extension's id (object + the plugin
// offset at gp - 0x6ED0) and, when the extension has a hierarchy (+4) that is not a sub-hierarchy (flags bit 0):
// its node count (+4), flags (+0), the key size (*(+0x20) + 0x20) and then id / index / flags of each node (0x10
// bytes each, from +0x10). Without such a hierarchy it writes a node count of 0. Returns stream, or 0 if a write fails.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024fdc0 {
PS2X_DECOMP(0x24FDC0, HAnimPluginWrite24FDC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    std::memcpy(&rdram[frame.at(0x50)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x40)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[18], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint64_t stream = reg64(ctx, 4);
    setReg64(ctx, 16, reg64(ctx, 6)); // s0 = object
    setReg64(ctx, 19, stream);
    // one 4-byte write of the word at addr; true when it worked
    auto writeInt32 = [&](uint32_t addr) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, addr);
        setReg(ctx, 6, 4);
        return call(rdram, ctx, runtime, 0x249E08u, {}) != 0;
    };

    uint64_t result = 0;
    g.st32(sp + 0x0u, 0x100u); // version
    if (writeInt32(sp))
    {
        const uint32_t ext = reg(ctx, 16) + g.ld32(gp - 0x6ED0u);
        setReg(ctx, 16, ext);
        if (writeInt32(ext))
        {
            const uint32_t hier = g.ld32(ext + 0x4u);
            setReg(ctx, 17, hier);
            if (hier == 0 || (g.ld32(hier) & 1u) != 0)
            {
                g.st32(sp + 0x4u, 0); // no nodes
                const bool ok = writeInt32(sp + 0x4u);
                setReg64(ctx, 3, reg64(ctx, 2));
                if (ok)
                    result = stream;
            }
            else if (writeInt32(hier + 0x4u) && writeInt32(hier) && writeInt32(g.ld32(hier + 0x20u) + 0x20u))
            {
                setReg(ctx, 18, 0);
                uint32_t node = g.ld32(hier + 0x10u);
                setReg(ctx, 16, node);
                bool ok = true;
                for (int32_t i = 0; ok && i < static_cast<int32_t>(g.ld32(hier + 0x4u));)
                {
                    ok = writeInt32(node) && writeInt32(node + 0x4u);
                    if (ok)
                    {
                        ok = writeInt32(node + 0x8u);
                        setReg(ctx, 18, ++i);
                        if (ok)
                        {
                            node += 0x10u;
                            setReg(ctx, 16, node);
                        }
                    }
                }
                if (ok)
                    result = stream;
            }
        }
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x50)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x40)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[19], &rdram[frame.at(0x20)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024fdc0

// ===== 0x24FF28 HAnimPluginRead24FF28 (was 0024ff28_HAnimPluginRead24FF28.cpp) =====
// 0x24FF28 HAnimPluginRead24FF28(stream, length, object, offset, size): the HAnim plugin's stream read callback
// (the reverse of 0x24FDC0). Reads (0x249EF8 RwStreamReadInt32, 4 bytes each) the version, which must be 0x100,
// the extension's id (object + the plugin offset at 0x6B41A0) and the node count. With nodes it also reads the
// flags and the key size and builds a hierarchy (0x24 bytes from the free list at 0x6B41A4 through memoryFuncs
// freeListAlloc, hint 0x3011E, cleared with 0x3124F4 memset even when the alloc failed):
//   +0x20 0x276380 CreateElementArray(nodes, key size), +0x14 object, +0x00 flags, +0x18 itself, +0x04 nodes,
//   +0x08 / +0x0C the 16-aligned matrix array and its malloc block (nodes * 64 + 15; both 0 with flags bit 1),
//   +0x10 the node info (nodes * 16, malloc), each read as id / index / flags with +0xC cleared.
// The hierarchy goes to the extension's +4 (also when the alloc failed); not on a node read failure.
// Returns stream, or 0 if a read fails or the version is wrong.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0024ff28 {
PS2X_DECOMP(0x24FF28, HAnimPluginRead24FF28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    const uint32_t sp = frame.at(0);
    static const uint32_t kSave[6] = {0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    constexpr uint32_t kHint = 0x3011Eu;
    const uint64_t stream = reg64(ctx, 4), object = reg64(ctx, 6);
    const uint32_t ext = static_cast<uint32_t>(object) + g.ld32(0x6B41A0u);
    setReg64(ctx, 16, object);
    setReg64(ctx, 19, stream);
    setReg(ctx, 20, ext);
    auto readInt32 = [&](uint32_t addr) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, addr);
        setReg(ctx, 6, 4);
        return call(rdram, ctx, runtime, 0x249EF8u, {}) != 0;
    };
    auto finish = [&](uint64_t result) {
        for (int i = 0; i < 6; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };

    const bool gotVersion = readInt32(sp);
    setReg(ctx, 3, g.ld32(sp + 0x0u));
    if (!gotVersion || g.ld32(sp + 0x0u) != 0x100u)
        return finish(0);
    if (!readInt32(ext) || !readInt32(sp + 0x4u))
        return finish(0);
    setReg64(ctx, 4, stream);
    if (static_cast<int32_t>(g.ld32(sp + 0x4u)) <= 0)
        return finish(stream);
    if (!readInt32(sp + 0x8u) || !readInt32(sp + 0xCu))
        return finish(0);

    // the hierarchy
    const uint32_t nodes = g.ld32(sp + 0x4u), flags = g.ld32(sp + 0x8u);
    setReg(ctx, 21, 0x730000u);
    setReg(ctx, 18, rw_engine::kGlobals);
    setReg(ctx, 4, g.ld32(0x6B41A4u));
    setReg(ctx, 5, kHint);
    const uint32_t freeListAlloc = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, freeListAlloc);
    call(rdram, ctx, runtime, freeListAlloc, {});
    const uint64_t hier64 = reg64(ctx, 2);
    const uint32_t hier = static_cast<uint32_t>(hier64);
    setReg64(ctx, 17, hier64);
    setReg64(ctx, 4, hier64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x24);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(hier, 0, 0x24), NULL or not
    if (hier64 == 0)
    {
        setReg(ctx, 4, nodes);
        g.st32(ext + 0x4u, hier);
        return finish(stream);
    }
    setReg(ctx, 4, nodes);
    setReg(ctx, 5, g.ld32(sp + 0xCu));
    g.st32(hier + 0x20u, call(rdram, ctx, runtime, 0x276380u, {}));
    g.st32(hier + 0x14u, static_cast<uint32_t>(object));
    g.st32(hier + 0x00u, flags);
    g.st32(hier + 0x18u, hier);
    g.st32(hier + 0x04u, nodes);
    const uint32_t mallocFn = g.ld32(rw_engine::kMalloc);
    if ((flags & 2u) != 0)
    {
        g.st32(hier + 0x8u, 0);
        g.st32(hier + 0xCu, 0);
    }
    else
    {
        // the matrix array, 16-aligned inside its malloc block
        setReg(ctx, 4, (nodes << 6) | 0xFu);
        setReg(ctx, 5, kHint);
        setReg(ctx, 2, mallocFn);
        const uint32_t block = call(rdram, ctx, runtime, mallocFn, {});
        g.st32(hier + 0xCu, block);
        g.st32(hier + 0x8u, (block + 0xFu) & ~0xFu);
    }
    setReg(ctx, 4, g.ld32(sp + 0x4u) << 4);
    setReg(ctx, 5, kHint);
    setReg(ctx, 3, rw_engine::kGlobals);
    const uint32_t malloc2 = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 2, malloc2);
    call(rdram, ctx, runtime, malloc2, {});
    const uint64_t info64 = reg64(ctx, 2);
    uint32_t info = static_cast<uint32_t>(info64);
    setReg64(ctx, 16, info64);
    setReg(ctx, 18, 0);
    g.st32(hier + 0x10u, info);
    setReg(ctx, 3, g.ld32(hier + 0x4u));
    // the node info: id, index, flags
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(hier + 0x4u));)
    {
        if (!readInt32(info) || !readInt32(info + 0x4u))
            return finish(0);
        const bool ok = readInt32(info + 0x8u);
        setReg(ctx, 18, ++i);
        if (!ok)
            return finish(0);
        g.st32(info + 0xCu, 0);
        info += 0x10u;
        setReg(ctx, 16, info);
    }
    g.st32(ext + 0x4u, hier);
    finish(stream);
}
} // namespace fn_0024ff28

// ===== 0x250138 PluginStreamSize41A0 (was 00250138_PluginStreamSize41A0.cpp) =====
// 0x250138 PluginStreamSize41A0(obj): the stream size of obj's plugin data (obj + the offset at 0x6B41A0, {id, list}):
// 0 when id is -1 and there is no list; 0xC with no list or with flag bit 0 of the list set; else 0x14 + 12 * the
// list's count (+4).
#include "ps2x_decomp.h"
namespace fn_00250138 {
PS2X_DECOMP(0x250138, PluginStreamSize41A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t data = arg(ctx, 0) + g.ld32(0x6B41A0u);
    const uint32_t id = g.ld32(data);
    setReg(ctx, 5, 0xFFFFFFFFu);
    setReg(ctx, 4, data);
    setReg(ctx, 3, id);
    bool any = id != 0xFFFFFFFFu;
    if (!any)
    {
        const uint32_t w4 = g.ld32(data + 4u);
        setReg(ctx, 2, w4);
        any = w4 != 0;
    }
    setReg(ctx, 6, any ? 1u : 0u);
    if (!any)
        return ret(ctx, 0);
    const uint32_t list = g.ld32(data + 4u);
    setReg(ctx, 3, list);
    setReg(ctx, 4, 0xCu);
    if (list == 0)
        return ret(ctx, 0xCu);
    const uint32_t bit = g.ld32(list) & 1u;
    setReg(ctx, 2, bit);
    if (bit != 0)
        return ret(ctx, 0xCu);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(list + 4u))) * 12; // mult: LO / HI
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    setReg(ctx, 3, 0xCu);
    const uint32_t size = static_cast<uint32_t>(product) + 0x14u;
    setReg(ctx, 4, size);
    return ret(ctx, size);
}
} // namespace fn_00250138

// ===== 0x2501A8 RegisterPlugin11E (was 002501a8_RegisterPlugin11E.cpp) =====
// 0x2501A8 RegisterPlugin11E(): registers plugin 0x11E: 0x225798(0, 0x11E, 0x24FAE8, 0x24FBC0), then
// 0x226890(8, 0x11E, 0x24FC00, 0x24FC20, 0x24FCB8) whose result (the plugin offset) goes to 0x6B41A0, then
// 0x222E58(0x11E, 0x24FF28, 0x24FDC0, 0x250138). Returns 1 when all worked (offset not negative), else 0.
#include "ps2x_decomp.h"
namespace fn_002501a8 {
PS2X_DECOMP(0x2501A8, RegisterPlugin11E, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x225798u, {0, 0x11E, 0x24FAE8u, 0x24FBC0u});
    setReg(ctx, 6, 0x250000);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return ret(ctx, 0);
    const uint32_t offset = call(rdram, ctx, runtime, 0x226890u, {8, 0x11E, 0x24FC00u, 0x24FC20u, 0x24FCB8u});
    g.st32(0x6B41A0u, offset);
    call(rdram, ctx, runtime, 0x222E58u, {0x11E, 0x24FF28u, 0x24FDC0u, 0x250138u});
    setReg(ctx, 3, 0);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return ret(ctx, 0);
    const uint32_t ok = static_cast<int32_t>(g.ld32(0x6B41A0u)) < 0 ? 0 : 1;
    setReg(ctx, 3, ok);
    ret(ctx, ok);
}
} // namespace fn_002501a8
