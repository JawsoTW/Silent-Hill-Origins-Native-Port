// Hand-written game functions 0x1F4D70 to 0x1F85C8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1F4D70 Call1F5340Kind3
//   0x1F4DA0 Call1F5340Kind5
//   0x1F4DD0 Call1F5340Kind7
//   0x1F4DF8 Call1F5340Kind7b
//   0x1F4E20 Call1F5340Kind8
//   0x1F4E48 Call1F53D0Kind7
//   0x1F4E70 Call1F53D0Kind8
//   0x1F4E98 Call1F4EE0ByName
//   0x1F4EE0 FindById10
//   0x1F4F58 FindOrAddByName
//   0x1F4FD0 FindInTreeOrCreate
//   0x1F5080 FindByName1F50E8
//   0x1F50E8 FindOrAddNode_1F50E8
//   0x1F5248 SetValueBuffer
//   0x1F5340 FindAndGet_1F54A0
//   0x1F53D0 FindInChainAndGet_1F54A0
//   0x1F54A0 GetValue7Or1D7F70
//   0x1F5520 SaveChunk
//   0x1F55D8 LoadChunkIfValid
//   0x1F5688 LoadIopModules_1F5688
//   0x1F58F0 LoadMoreIopModules_1F58F0
//   0x1F5BF0 RebootIop_1F5BF0
//   0x1F5D00 UpdateResource_5BEB18
//   0x1F5DD0 Main_1F5DD0
//   0x1F5F18 KeepSettingsCopy_1F5F18
//   0x1F6048 DestroySingleton_5BEB14
//   0x1F6088 Call205B10_5BEB14
//   0x1F60C0 LoadModuleFromCd
//   0x1F6168 OpenAndStart_700080
//   0x1F61E0 Start_1F61E0
//   0x1F63A0 ExitWithZero
//   0x1F63B0 RegisterTypes_1F63B0
//   0x1F6508 RegisterTypes_1F6508
//   0x1F6858 RunDestructorList
//   0x1F68B0 RunGlobalConstructors
//   0x1F6960 StartOnce_1F68B0
//   0x1F6980 Run1F6858Then1F63A0
//   0x1F69B0 FixunsSfDi
//   0x1F6AA8 SoftInt64ToDouble
//   0x1F6B40 FloatDiSf
//   0x1F6C20 JumpTo1F8430
//   0x1F6C28 UDivDi3_1F6C28
//   0x1F71F8 PackDouble
//   0x1F7328 UnpackDouble
//   0x1F73C8 FpAddParts_1F73C8
//   0x1F7608 SoftDoubleOp_1F7608
//   0x1F7660 SoftDoubleSub_1F7660
//   0x1F76C8 MulDouble_1F76C8
//   0x1F7970 DivideDouble_1F7970
//   0x1F7AD8 CompareParts_1F7AD8
//   0x1F7BF0 SoftDoubleOp_1F7BF0
//   0x1F7C40 SoftIntToDouble
//   0x1F7CF8 SoftDoubleToInt
//   0x1F7D90 SoftDoubleToUInt
//   0x1F7E30 Call1F71F8Packed
//   0x1F7E60 SoftDoubleRepack_1F7E60
//   0x1F7EB8 PackFloat_1F7EB8
//   0x1F7FC8 UnpackFloat
//   0x1F8088 SoftFloatToUInt
//   0x1F8120 Call1F7EB8Packed
//   0x1F8150 ExtendFloatToDouble
//   0x1F8190 OperatorDelete_1F8190
//   0x1F8208 OperatorNew_1F8208
//   0x1F8330 OperatorDeleteArray_1F8330
//   0x1F83A8 Call202160_1F83A8
//   0x1F8420 AbortThenNext_1F8420
//   0x1F8430 CallHandler_5BEC50
//   0x1F8458 PickIfSameName
//   0x1F8488 DoNothing_1F8488
//   0x1F8490 NewEhGlobals_1F8490
//   0x1F84E8 CallHandler_5BEC54
//   0x1F8510 HandlerResultPlus8
//   0x1F8538 InstallHandler_1F8560
//   0x1F8560 GetStatic_701A30
//   0x1F85C8 HandlerResultPlus4

// ===== 0x1F4D70 Call1F5340Kind3 (was 001f4d70_Call1F5340Kind3.cpp) =====
// 0x1F4D70 Call1F5340Kind3(a, b, c): 0x1F5340(a, b, 3, c, 0).
#include "ps2x_decomp.h"
namespace fn_001f4d70 {
PS2X_DECOMP(0x1F4D70, Call1F5340Kind3, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 3);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x1F5340u);
    retVoid(ctx);
}
} // namespace fn_001f4d70

// ===== 0x1F4DA0 Call1F5340Kind5 (was 001f4da0_Call1F5340Kind5.cpp) =====
// 0x1F4DA0 Call1F5340Kind5(a, b, c): 0x1F5340(a, b, 5, c, 0).
#include "ps2x_decomp.h"
namespace fn_001f4da0 {
PS2X_DECOMP(0x1F4DA0, Call1F5340Kind5, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 5);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x1F5340u);
    retVoid(ctx);
}
} // namespace fn_001f4da0

// ===== 0x1F4DD0 Call1F5340Kind7 (was 001f4dd0_Call1F5340Kind7.cpp) =====
// 0x1F4DD0 Call1F5340Kind7(a, b, c): 0x1F5340(a, b, 7, c, 0).
#include "ps2x_decomp.h"
namespace fn_001f4dd0 {
PS2X_DECOMP(0x1F4DD0, Call1F5340Kind7, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 7);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x1F5340u);
    retVoid(ctx);
}
} // namespace fn_001f4dd0

// ===== 0x1F4DF8 Call1F5340Kind7b (was 001f4df8_Call1F5340Kind7b.cpp) =====
// 0x1F4DF8 Call1F5340Kind7b(a, b, c): 0x1F5340(a, b, 7, c, 0) (the same as 0x1F4DD0).
#include "ps2x_decomp.h"
namespace fn_001f4df8 {
PS2X_DECOMP(0x1F4DF8, Call1F5340Kind7b, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 7);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x1F5340u);
    retVoid(ctx);
}
} // namespace fn_001f4df8

// ===== 0x1F4E20 Call1F5340Kind8 (was 001f4e20_Call1F5340Kind8.cpp) =====
// 0x1F4E20 Call1F5340Kind8(a, b, c, d): 0x1F5340(a, b, 8, c, d).
#include "ps2x_decomp.h"
namespace fn_001f4e20 {
PS2X_DECOMP(0x1F4E20, Call1F5340Kind8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 8, reg64(ctx, 7));
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 8);
    call(rdram, ctx, runtime, 0x1F5340u);
    retVoid(ctx);
}
} // namespace fn_001f4e20

// ===== 0x1F4E48 Call1F53D0Kind7 (was 001f4e48_Call1F53D0Kind7.cpp) =====
// 0x1F4E48 Call1F53D0Kind7(a, b, c): 0x1F53D0(a, b, 7, c, 0).
#include "ps2x_decomp.h"
namespace fn_001f4e48 {
PS2X_DECOMP(0x1F4E48, Call1F53D0Kind7, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 7);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x1F53D0u);
    retVoid(ctx);
}
} // namespace fn_001f4e48

// ===== 0x1F4E70 Call1F53D0Kind8 (was 001f4e70_Call1F53D0Kind8.cpp) =====
// 0x1F4E70 Call1F53D0Kind8(a, b, c, d): 0x1F53D0(a, b, 8, c, d).
#include "ps2x_decomp.h"
namespace fn_001f4e70 {
PS2X_DECOMP(0x1F4E70, Call1F53D0Kind8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 8, reg64(ctx, 7));
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 8);
    call(rdram, ctx, runtime, 0x1F53D0u);
    retVoid(ctx);
}
} // namespace fn_001f4e70

// ===== 0x1F4E98 Call1F4EE0ByName (was 001f4e98_Call1F4EE0ByName.cpp) =====
// 0x1F4E98 Call1F4EE0ByName(a, name, c): 0x1F4EE0(a, IdHash(name, -1), c).
#include "ps2x_decomp.h"
namespace fn_001f4e98 {
PS2X_DECOMP(0x1F4E98, Call1F4EE0ByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), c = reg64(ctx, 6);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 5, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x197100u);
    setReg64(ctx, 4, a);
    setReg64(ctx, 6, c);
    setReg64(ctx, 5, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F4EE0u);
    retVoid(ctx);
}
} // namespace fn_001f4e98

// ===== 0x1F4EE0 FindById10 (was 001f4ee0_FindById10.cpp) =====
// 0x1F4EE0 FindById10(node, id, deep): node if its +0x10 equals id (whole register); else, when deep is set, the
// first child (list at +4, {child, next}) that matches (checked with deep = 0); else 0.
#include "ps2x_decomp.h"
namespace fn_001f4ee0 {
PS2X_DECOMP(0x1F4EE0, FindById10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t id = reg64(ctx, 5);
    const uint64_t self = sext(g.ld32(arg(ctx, 0) + 0x10u)) == id ? reg64(ctx, 4) : 0u;
    setReg64(ctx, 2, self);
    if (reg64(ctx, 6) == 0 || self != 0)
        return retVoid(ctx);
    for (uint32_t n = g.ld32(arg(ctx, 0) + 4u); n != 0;)
    {
        setReg64(ctx, 5, id);
        call(rdram, ctx, runtime, 0x1F4EE0u, {g.ld32(n), static_cast<uint32_t>(id), 0u});
        setReg64(ctx, 5, id);
        const uint32_t next = g.ld32(n + 4u);
        if (reg64(ctx, 2) != 0)
            break;
        n = next;
    }
    retVoid(ctx);
}
} // namespace fn_001f4ee0

// ===== 0x1F4F58 FindOrAddByName (was 001f4f58_FindOrAddByName.cpp) =====
// 0x1F4F58 FindOrAddByName(obj, name, add): r = 0x1F4EE0(obj, IdHash(name, -1) (0x197100), 1); when r is 0 and add
// is set, 0x1F5080(obj, name, 0, 0, -1) (tail). Returns r / that result.
#include "ps2x_decomp.h"
namespace fn_001f4f58 {
PS2X_DECOMP(0x1F4F58, FindOrAddByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1), add = arg(ctx, 2);
    const uint32_t id = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
    const uint32_t found = call(rdram, ctx, runtime, 0x1F4EE0u, {obj, id, 1u});
    if (found != 0 || add == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1F5080u, {obj, name, 0u, 0u, 0xFFFFFFFFu});
    retVoid(ctx);
}
} // namespace fn_001f4f58

// ===== 0x1F4FD0 FindInTreeOrCreate (was 001f4fd0_FindInTreeOrCreate.cpp) =====
// 0x1F4FD0 FindInTreeOrCreate(node, key, create): node itself when its key (+0x10) is key; otherwise the first
// match 0x1F4EE0(child, key, 0) finds under one of its children (links {+0 child, +4 next} from node+4). When
// nothing matches and create is set, returns 0x1F50E8(node, key, 0, 0, -1) (adds it); else 0.
#include "ps2x_decomp.h"
namespace fn_001f4fd0 {
PS2X_DECOMP(0x1F4FD0, FindInTreeOrCreate, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), key = arg(ctx, 1), create = arg(ctx, 2);
    if (g.ld32(node + 0x10u) == key && node != 0) // (a 0 node "found" counts as not found)
    {
        ret(ctx, node);
        return;
    }
    for (uint32_t link = g.ld32(node + 0x4u); link != 0;)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x1F4EE0u, {g.ld32(link), key, 0u});
        link = g.ld32(link + 0x4u);
        if (found != 0)
        {
            retVoid(ctx); // v0 already holds it
            return;
        }
    }
    if (create == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1F50E8u, {node, key, 0u, 0u, 0xFFFFFFFFu});
    retVoid(ctx);
}
} // namespace fn_001f4fd0

// ===== 0x1F5080 FindByName1F50E8 (was 001f5080_FindByName1F50E8.cpp) =====
// 0x1F5080 FindByName1F50E8(obj, name, a, b, c): 0x1F50E8(obj, IdHash(name, -1) (0x197100), a, b, c).
#include "ps2x_decomp.h"
namespace fn_001f5080 {
PS2X_DECOMP(0x1F5080, FindByName1F50E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3), c = arg(ctx, 4);
    const uint32_t id = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
    call(rdram, ctx, runtime, 0x1F50E8u, {obj, id, a, b, c});
    retVoid(ctx);
}
} // namespace fn_001f5080

// ===== 0x1F50E8 FindOrAddNode_1F50E8 (was 001f50e8_FindOrAddNode_1F50E8.cpp) =====
// 0x1F50E8 FindOrAddNode(parent, id, type, value, size): the settings tree node with this id: the parent itself
// when the ids match, else the first child found by FindById10(child, id, 0). When there is none a new 0x28-byte
// node is made (0x2023C0(0x28, 2); vtables 0x6A2820 / 0x6A2808, id, type, parent, rest 0) and linked at the end of
// the parent's child list (0x202160(0xC) link {node, next, prev}; count raised). Either way its value is set
// (SetValueBuffer(node, value, size)). Returns the node.
#include "ps2x_decomp.h"
namespace fn_001f50e8 {
PS2X_DECOMP(0x1F50E8, FindOrAddNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t parent = arg(ctx, 0), id = arg(ctx, 1), type = arg(ctx, 2), value = arg(ctx, 3),
                   size = arg(ctx, 4);
    const Frame frame(ctx, 0x70);

    uint32_t node = g.ld32(parent + 0x10u) == id ? parent : 0u;
    if (node == 0)
    {
        for (uint32_t link = g.ld32(parent + 4u); link != 0 && node == 0; link = g.ld32(link + 4u))
            node = call(rdram, ctx, runtime, 0x1F4EE0u, {g.ld32(link), id, 0u}); // FindById10
    }
    if (node == 0)
    {
        node = call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u});
        g.st32(node + 0xCu, 0x6A2820u);
        g.st32(node + 0x24u, 0x6A2808u);
        g.st32(node + 0x14u, type);
        g.st32(node + 0x10u, id);
        g.st32(node + 0x0u, 0);
        g.st32(node + 0x4u, 0);
        g.st32(node + 0x8u, 0);
        g.st32(node + 0x18u, 0);
        g.st32(node + 0x1Cu, 0);
        g.st32(node + 0x20u, parent);
        setReg(ctx, 3, 0x6A2808u);
        call(rdram, ctx, runtime, 0x1F5248u, {node, value, size}); // SetValueBuffer
        const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
        const uint32_t last = g.ld32(parent + 8u);
        g.st32(link + 0u, node);
        g.st32(link + 8u, last);
        g.st32(link + 4u, 0);
        if (last != 0)
            g.st32(last + 4u, link);
        if (g.ld32(parent + 4u) == 0)
            g.st32(parent + 4u, link);
        g.st32(parent + 8u, link);
        g.st32(parent, g.ld32(parent) + 1u);
    }
    else
    {
        call(rdram, ctx, runtime, 0x1F5248u, {node, value, size}); // SetValueBuffer
    }
    ret(ctx, node);
}
} // namespace fn_001f50e8

// ===== 0x1F5248 SetValueBuffer (was 001f5248_SetValueBuffer.cpp) =====
// 0x1F5248 SetValueBuffer(value, text, size): sizes value's buffer (+0x18, capacity +0x1C) for its type (+0x14, a
// switch with jump table 0x6A2840): type 0 needs 0 bytes, 1-3 and 5 need 4, 4 and 6 need 8, 7 needs strlen(text) + 1
// (0x312AE0; without text the capacity becomes -1 and 0 is needed), 8 needs size, other types the capacity. A
// buffer too small is freed (0x2022E0) and a new one of that size made (0x202490(size, 2), none for 0), the capacity
// set to it; then text, if any, is copied in (0x1D7F70 = memcpy, capacity bytes). v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_001f5248 {
PS2X_DECOMP(0x1F5248, SetValueBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), text = arg(ctx, 1), size = arg(ctx, 2);
    uint32_t needed = g.ld32(value + 0x1Cu);
    switch (g.ld32(value + 0x14u))
    {
    case 0:
        needed = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 5:
        needed = 4;
        break;
    case 4:
    case 6:
        needed = 8;
        break;
    case 7:
        needed = 0;
        if (text != 0)
            needed = call(rdram, ctx, runtime, 0x312AE0u, {text}) + 1u;
        else
            g.st32(value + 0x1Cu, 0xFFFFFFFFu);
        break;
    case 8:
        needed = size;
        break;
    default:
        break;
    }
    if (static_cast<int32_t>(g.ld32(value + 0x1Cu)) < static_cast<int32_t>(needed))
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(value + 0x18u)});
        g.st32(value + 0x18u, 0);
        if (needed != 0)
            g.st32(value + 0x18u, call(rdram, ctx, runtime, 0x202490u, {needed, 2u}));
        g.st32(value + 0x1Cu, needed);
    }
    else
        setReg(ctx, 2, 0); // the game's compare result
    const uint32_t buffer = g.ld32(value + 0x18u);
    if (buffer != 0 && text != 0)
    {
        setReg(ctx, 4, buffer);
        setReg(ctx, 5, text);
        setReg(ctx, 6, g.ld32(value + 0x1Cu));
        call(rdram, ctx, runtime, 0x1D7F70u, {});
    }
    retVoid(ctx);
}
} // namespace fn_001f5248

// ===== 0x1F5340 FindAndGet_1F54A0 (was 001f5340_FindAndGet_1F54A0.cpp) =====
// 0x1F5340 FindAndGet_1F54A0(table, name, a2, a3, t0): item = 0x1F4EE0(table, IdHash(name, -1), 1); if found,
// 0x1F54A0(table, item, a2, a3, t0). Returns item.
#include "ps2x_decomp.h"
namespace fn_001f5340 {
PS2X_DECOMP(0x1F5340, FindAndGet_1F54A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8);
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
    setReg64(ctx, 4, a1);
    setReg(ctx, 5, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x197100u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, a0);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1F4EE0u);
    const uint64_t item = reg64(ctx, 2);
    setReg64(ctx, 4, a0);
    if (item != 0)
    {
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        setReg64(ctx, 5, item);
        call(rdram, ctx, runtime, 0x1F54A0u);
    }
    setReg64(ctx, 2, item);
    retVoid(ctx);
}
} // namespace fn_001f5340

// ===== 0x1F53D0 FindInChainAndGet_1F54A0 (was 001f53d0_FindInChainAndGet_1F54A0.cpp) =====
// 0x1F53D0 FindInChainAndGet_1F54A0(table, key, a2, a3, t0): item = table itself when its key (+0x10) is key (whole
// register), else the first 0x1F4EE0(table, key, 0) non-zero along the chain at table+4 (each link: {table, next});
// if found, 0x1F54A0(table, item, a2, a3, t0). Returns item. (0x80-byte frame: return address +0, s6..s0 at
// +0x10..+0x70.)
#include "ps2x_decomp.h"
namespace fn_001f53d0 {
PS2X_DECOMP(0x1F53D0, FindInChainAndGet_1F54A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t table = reg64(ctx, 4), key = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8);
    const uint32_t t = static_cast<uint32_t>(table);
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
    uint64_t item = (sext(g.ld32(t + 0x10u)) ^ key) == 0 ? table : 0;
    uint32_t link = g.ld32(t + 4u);
    if (item == 0)
    {
        while (link != 0)
        {
            setReg(ctx, 4, g.ld32(link));
            setReg64(ctx, 5, key);
            setReg(ctx, 6, 0);
            call(rdram, ctx, runtime, 0x1F4EE0u);
            item = reg64(ctx, 2);
            link = g.ld32(link + 4u);
            if (item != 0)
                break;
        }
    }
    setReg64(ctx, 4, table);
    if (item != 0)
    {
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        setReg64(ctx, 5, item);
        call(rdram, ctx, runtime, 0x1F54A0u);
    }
    setReg64(ctx, 2, item);
    retVoid(ctx);
}
} // namespace fn_001f53d0

// ===== 0x1F54A0 GetValue7Or1D7F70 (was 001f54a0_GetValue7Or1D7F70.cpp) =====
// 0x1F54A0 GetValue7Or1D7F70(?, item, ?, out, outB): if item is set: type (item+0x14) 7 -> *out = item+0x18, else
// 0x1D7F70(out, item+0x18, item+0x1C); then if outB is set and the type is 8, *outB = item+0x1C. Returns 8 or that.
#include "ps2x_decomp.h"
namespace fn_001f54a0 {
PS2X_DECOMP(0x1F54A0, GetValue7Or1D7F70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t item = reg64(ctx, 5);
    const uint64_t outB = reg64(ctx, 8);
    const uint64_t out = reg64(ctx, 7);
    const uint32_t p = static_cast<uint32_t>(item);
    if (item == 0)
        return retVoid(ctx);
    if (g.ld32(p + 0x14u) == 7u)
    {
        g.st32(static_cast<uint32_t>(out), g.ld32(p + 0x18u));
    }
    else
    {
        setReg64(ctx, 4, out);
        setReg(ctx, 5, g.ld32(p + 0x18u));
        setReg(ctx, 6, g.ld32(p + 0x1Cu));
        call(rdram, ctx, runtime, 0x1D7F70u);
    }
    setReg(ctx, 2, 8);
    if (outB != 0 && g.ld32(p + 0x14u) == 8u)
    {
        const uint32_t v = g.ld32(p + 0x1Cu);
        setReg(ctx, 2, v);
        g.st32(static_cast<uint32_t>(outB), v);
    }
    retVoid(ctx);
}
} // namespace fn_001f54a0

// ===== 0x1F5520 SaveChunk (was 001f5520_SaveChunk.cpp) =====
// 0x1F5520 SaveChunk(owner, header, space): the counterpart of LoadChunkIfValid. Clears the 16-byte header
// (0x3124F4 = memset), puts the magic (4 bytes copied unaligned from the string whose address is at 0x33EAFC),
// version 4 and kind 0 in it, lets 0x1F4510(owner, &data, &space, 0, 4) write the data after it (data =
// header + 0x10; it lowers space), then stores the written size (space - what is left) and its 0x1D3380
// checksum. Returns the chunk's whole size (written size + 0x10).
#include "ps2x_decomp.h"
namespace fn_001f5520 {
PS2X_DECOMP(0x1F5520, SaveChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), header = arg(ctx, 1), space = arg(ctx, 2);
    constexpr uint32_t kMagicPtr = 0x33EAFCu;
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t data = header + 0x10u, dataPtr = frame.at(0x0), spacePtr = frame.at(0x4);
    st32(rdram, spacePtr, space);
    st32(rdram, dataPtr, data);
    call(rdram, ctx, runtime, 0x3124F4u, {header, 0u, 0x10u});
    g.stu32(header, g.ldu32(g.ld32(kMagicPtr)));
    g.st16(header + 0x6u, 0);
    g.st16(header + 0x4u, 4);
    call(rdram, ctx, runtime, 0x1F4510u, {owner, dataPtr, spacePtr, 0u, 4u});
    const uint32_t written = space - ld32(rdram, spacePtr);
    const uint32_t checksum = call(rdram, ctx, runtime, 0x1D3380u, {data, written});
    g.st32(header + 0x8u, checksum);
    g.st32(header + 0xCu, written);
    ret(ctx, written + 0x10u);
}
} // namespace fn_001f5520

// ===== 0x1F55D8 LoadChunkIfValid (was 001f55d8_LoadChunkIfValid.cpp) =====
// 0x1F55D8 LoadChunkIfValid(owner, header): a chunk header {+0 magic (4 bytes, compared with the string whose
// address is at 0x33EAFC, via 0x312364 = strncmp), +4 u16 version (must be 4), +6 u16 kind, +8 checksum,
// +0xC size, +0x10 data}. When the magic, version and 0x1D3380(data, size) checksum all match, the data goes to
// 0x1F46D8(owner, &data, kind) and 1 is returned; otherwise 0.
#include "ps2x_decomp.h"
namespace fn_001f55d8 {
PS2X_DECOMP(0x1F55D8, LoadChunkIfValid, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t owner = arg(ctx, 0), header = arg(ctx, 1);
    constexpr uint32_t kMagicPtr = 0x33EAFCu;
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t data = header + 0x10u;
    g.st32(frame.at(0x0), data);
    if (call(rdram, ctx, runtime, 0x312364u, {header, g.ld32(kMagicPtr), 4u}) != 0 ||
        g.ld16(header + 0x4u) != 4u ||
        call(rdram, ctx, runtime, 0x1D3380u, {data, g.ld32(header + 0xCu)}) != g.ld32(header + 0x8u))
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1F46D8u, {owner, frame.at(0x0), g.ld16(header + 0x6u)});
    ret(ctx, 1);
}
} // namespace fn_001f55d8

// ===== 0x1F5688 LoadIopModules_1F5688 (was 001f5688_LoadIopModules_1F5688.cpp) =====
// 0x1F5688 LoadIopModules: loads the four IOP modules named at 0x6A2A48, 0x6A2A60, 0x6A2A70 and 0x6A2A80. For each
// the path is built on the stack (sprintf(buf, 0x6A2A38, 0x6A2A20, name), strcat(buf, 0x6A2A40)), upper-cased from
// its first ':' (or its end) on (strupr), and loaded (Call326968WithFrame(buf, 0, 0x6A2A58)). Then InitMcRpc is
// called until it answers 1.
#include "ps2x_decomp.h"
namespace fn_001f5688 {
PS2X_DECOMP(0x1F5688, LoadIopModules, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x4A0);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    for (int s = 0; s < 8; ++s)
        std::memcpy(mem(rdram, frame.at(0x490 - 0x10 * s)), &ctx->r[16 + s], 16); // s0..s7, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x410)), &ctx->r[30], 16); // fp
    st<uint64_t>(rdram, frame.at(0x400), reg64(ctx, 31));
    const uint32_t path = frame.at(0);

    for (const uint32_t name : {0x6A2A48u, 0x6A2A60u, 0x6A2A70u, 0x6A2A80u})
    {
        call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2A38u, 0x6A2A20u, name}); // sprintf
        call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2A40u}); // strcat
        uint32_t from = path;
        while (g.ld8(from) != 0 && g.ld8(from) != ':')
            ++from;
        setReg(ctx, 3, ':');
        call(rdram, ctx, runtime, 0x3175B0u, {from}); // strupr
        call(rdram, ctx, runtime, 0x326B90u, {path, 0u, 0x6A2A58u}); // Call326968WithFrame
    }
    while (call(rdram, ctx, runtime, 0x2F8048u, {}) != 1) // InitMcRpc
        ;
    retVoid(ctx);
}
} // namespace fn_001f5688

// ===== 0x1F58F0 LoadMoreIopModules_1F58F0 (was 001f58f0_LoadMoreIopModules_1F58F0.cpp) =====
// 0x1F58F0 LoadMoreIopModules: builds an argument string on the stack (sprintf(args, 0x6A2A90, 0); its length + 1
// kept), then loads the IOP modules named at 0x6A2A98, 0x6A2AA8 and 0x6A2AB8, binds the memory card RPC
// (BindRpc701, McCallRpc(1, 0x8000, 0)), loads 0x6A2AC8 with that argument string and 0x6A2AD8. For each module the
// path is built in a second buffer (sprintf(buf, 0x6A2A38, 0x6A2A20, name), strcat(buf, 0x6A2A40)), upper-cased from
// its first ':' (or its end) on (strupr), and loaded (Call326968WithFrame(buf, argLength, args), else (buf, 0,
// 0x6A2A58)).
#include "ps2x_decomp.h"
namespace fn_001f58f0 {
PS2X_DECOMP(0x1F58F0, LoadMoreIopModules, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x4D0);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    for (int s = 0; s < 8; ++s)
        std::memcpy(mem(rdram, frame.at(0x4C0 - 0x10 * s)), &ctx->r[16 + s], 16); // s0..s7, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x440)), &ctx->r[30], 16); // fp
    st<uint64_t>(rdram, frame.at(0x430), reg64(ctx, 31));
    const uint32_t args = frame.at(0), path = frame.at(0x20), argLength = frame.at(0x420);
    const auto load = [&](uint32_t name, bool withArgs) {
        call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2A38u, 0x6A2A20u, name}); // sprintf
        call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2A40u}); // strcat
        uint32_t from = path;
        while (g.ld8(from) != 0 && g.ld8(from) != ':')
            ++from;
        setReg(ctx, 3, ':');
        call(rdram, ctx, runtime, 0x3175B0u, {from}); // strupr
        if (withArgs)
            call(rdram, ctx, runtime, 0x326B90u, {path, g.ld32(argLength), args}); // Call326968WithFrame
        else
            call(rdram, ctx, runtime, 0x326B90u, {path, 0u, 0x6A2A58u});
    };

    call(rdram, ctx, runtime, 0x313F10u, {args, 0x6A2A90u, 0u}); // sprintf
    g.st32(argLength, call(rdram, ctx, runtime, 0x312AE0u, {args}) + 1u); // strlen
    load(0x6A2A98u, false);
    load(0x6A2AA8u, false);
    load(0x6A2AB8u, false);
    call(rdram, ctx, runtime, 0x2F87F0u, {}); // BindRpc701
    call(rdram, ctx, runtime, 0x2F88B0u, {1u, 0x8000u, 0u}); // McCallRpc
    load(0x6A2AC8u, true);
    load(0x6A2AD8u, false);
    retVoid(ctx);
}
} // namespace fn_001f58f0

// ===== 0x1F5BF0 RebootIop_1F5BF0 (was 001f5bf0_RebootIop_1F5BF0.cpp) =====
// 0x1F5BF0 RebootIop: resets the IOP link and loads the IOP image again. Shuts the RPC side down (0x324390(0),
// BindRpc80000003, 0x2965D8(0), SoundRpcSendValue(2)), builds the image's path on the stack (sprintf(buf, 0x6A2A38,
// 0x6A2A20, 0x6A2AE0), then 0x3125AC(buf, 0x6A2A40) = strcat), upper-cases it from its first ':' (or its end) on
// (strupr), then keeps calling LoadModuleNamed(buf) until it answers nonzero and ResetIfFlag40000 until it answers
// nonzero. Then the same shutdown again, Reset72D1E8, and the IOP modules are set up again (0x1F5688, 0x1F58F0).
#include "ps2x_decomp.h"
namespace fn_001f5bf0 {
PS2X_DECOMP(0x1F5BF0, RebootIop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x410);
    st<uint64_t>(rdram, frame.at(0x400), reg64(ctx, 31));
    const uint32_t path = frame.at(0);
    const auto shutDown = [&] {
        call(rdram, ctx, runtime, 0x324390u, {0u});
        call(rdram, ctx, runtime, 0x326628u, {}); // BindRpc80000003
        call(rdram, ctx, runtime, 0x2965D8u, {0u});
        call(rdram, ctx, runtime, 0x296DB0u, {2u}); // SoundRpcSendValue
    };

    shutDown();
    call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2A38u, 0x6A2A20u, 0x6A2AE0u}); // sprintf
    call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2A40u}); // strcat
    uint32_t from = path;
    while (g.ld8(from) != 0 && g.ld8(from) != ':')
        ++from;
    setReg(ctx, 3, ':');
    call(rdram, ctx, runtime, 0x3175B0u, {from}); // strupr
    while (call(rdram, ctx, runtime, 0x326D80u, {path}) == 0) // LoadModuleNamed
        ;
    while (call(rdram, ctx, runtime, 0x326D30u, {}) == 0) // ResetIfFlag40000
        ;
    shutDown();
    call(rdram, ctx, runtime, 0x3257A0u, {}); // Reset72D1E8
    call(rdram, ctx, runtime, 0x1F5688u, {});
    call(rdram, ctx, runtime, 0x1F58F0u, {});
    retVoid(ctx);
}
} // namespace fn_001f5bf0

// ===== 0x1F5D00 UpdateResource_5BEB18 (was 001f5d00_UpdateResource_5BEB18.cpp) =====
// 0x1F5D00 UpdateResource_5BEB18(): a switch on 0x296CF8()'s result (jump table at 0x6A2B00, 33 cases): only 1 picks
// the resource name 0x6A2AF0. With a name and nothing open yet (word 0x5BEB18), it is opened with
// 0x1AD780(name, 0, 0, 0, 0, 0, 0, 0; stack word 0) into 0x5BEB18 and, when that worked, 0x1B07B8(word 0x339168)
// runs; without a name an open resource is closed (0x1AE140(it, 0)) and 0x5BEB18 cleared. Returns whether a name
// was picked.
#include "ps2x_decomp.h"
namespace fn_001f5d00 {
PS2X_DECOMP(0x1F5D00, UpdateResource_5BEB18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kOpen = 0x5BEB18u;
    Frame frame(ctx, 0x40);
    uint32_t name = 0;
    switch (call(rdram, ctx, runtime, 0x296CF8u, {}))
    {
    case 1:
        name = 0x6A2AF0u;
        break;
    default: // the other 32 table cases and anything above
        break;
    }
    if (name != 0)
    {
        if (g.ld32(kOpen) == 0)
        {
            g.st32(frame.at(0x0), 0); // the ninth argument, on the stack
            const uint32_t opened = call(rdram, ctx, runtime, 0x1AD780u, {name, 0u, 0u, 0u, 0u, 0u, 0u, 0u});
            g.st32(kOpen, opened);
            if (opened != 0)
                call(rdram, ctx, runtime, 0x1B07B8u, {g.ld32(0x339168u)});
        }
    }
    else if (g.ld32(kOpen) != 0)
    {
        call(rdram, ctx, runtime, 0x1AE140u, {g.ld32(kOpen), 0u});
        g.st32(kOpen, 0);
    }
    ret(ctx, name != 0 ? 1u : 0u);
}
} // namespace fn_001f5d00

// ===== 0x1F5DD0 Main_1F5DD0 (was 001f5dd0_Main_1F5DD0.cpp) =====
// 0x1F5DD0 Main_1F5DD0(argc, argv): the game's main(). Runs the static constructors (0x1F6960, __main), keeps argc / argv
// at 0x700040 / 0x700044 and sets the root path (0x205CE0): "cdrom0:\" (0x6A2B88), unless the game was started
// as "atfile...,<path>" (argv[0] starting with "atfile", 0x6A2B98; 0x317358 strncmp), when argv[0] is cut after its
// first ',' and used. Then 0x1F5BF0 and 0x1F3560(0), and the startup check 0x1D8A10(0, 0, 0x40000, {0x200, 0x1C0,
// 0x20, 0x203}, 0x10, 0); when that fails returns 0. Otherwise 0x2315C8(1), 0x2315D8(1), 0x1522A0() and then the
// main loop for ever: 0x1F5D00(), 0x1D7DD8().
// 0x50-byte frame: the 16-byte block at +0, ra +0x20, s1 +0x30, s0 +0x40 (128-bit saves).
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md) (JUMPOUT_NORET=0x1D7DD8 stops it in the main loop): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_001f5dd0 {
PS2X_DECOMP(0x1F5DD0, Main_1F5DD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lq = [&](int r, uint32_t a) {
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    sq(16, sp + 0x40u);
    sq(17, sp + 0x30u);
    g.st64(sp + 0x20u, reg64(ctx, 31));
    const uint32_t argc = arg(ctx, 0), argv = arg(ctx, 1);
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg64(ctx, 17, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x1F6960u); // __main: static constructors
    g.st32(0x700040u, argc);
    g.st32(0x700044u, argv);
    bool own = false;
    if (argc != 0)
    {
        if (call(rdram, ctx, runtime, 0x317358u, {g.ld32(argv), 0x6A2B98u, 6u}) == 0) // strncmp(argv[0], "atfile", 6)
        {
            uint32_t p = g.ld32(argv);
            if (static_cast<int8_t>(g.ld8(p)) != ',')
            {
                ++p;
                while (static_cast<int8_t>(g.ld8(p)) != ',')
                    ++p;
            }
            g.st8(p + 1u, 0u); // keep "atfile...," up to and including the first ','
            call(rdram, ctx, runtime, 0x205CE0u, {g.ld32(argv)});
            own = true;
        }
    }
    if (!own)
        call(rdram, ctx, runtime, 0x205CE0u, {0x6A2B88u}); // "cdrom0:\"
    call(rdram, ctx, runtime, 0x1F5BF0u);
    call(rdram, ctx, runtime, 0x1F3560u, {0u});
    g.st32(sp + 8u, 0x20u);
    g.st32(sp + 0xCu, 0x203u);
    g.st32(sp + 0u, 0x200u);
    g.st32(sp + 4u, 0x1C0u);
    setReg(ctx, 2, 0x200u);
    setReg(ctx, 3, 0x1C0u);
    const uint32_t ok = call(rdram, ctx, runtime, 0x1D8A10u, {0u, 0u, 0x40000u, sp, 0x10u, 0u});
    lq(16, sp + 0x40u);
    if (ok == 0)
    {
        lq(17, sp + 0x30u);
        setReg64(ctx, 31, g.ld64(sp + 0x20u));
        return ret(ctx, 0u);
    }
    call(rdram, ctx, runtime, 0x2315C8u, {1u});
    call(rdram, ctx, runtime, 0x2315D8u, {1u});
    call(rdram, ctx, runtime, 0x1522A0u);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x1F5D00u);
        call(rdram, ctx, runtime, 0x1D7DD8u);
    }
}
} // namespace fn_001f5dd0

// ===== 0x1F5F18 KeepSettingsCopy_1F5F18 (was 001f5f18_KeepSettingsCopy_1F5F18.cpp) =====
// 0x1F5F18 KeepSettingsCopy: once (while 0x5BEB14 is 0) and only when the settings block at 0x33EB10 has data (its
// size at +0x14 is not 0): a 3 MB block is taken first (0x202490(0x300000, 2)) so that the copies land below it,
// then a copy of the data (+0x38, size bytes) goes in a new block kept at 0x5BEB10 (0x202490(size, 2), memcpy) and
// a copy of the block's 0x3C-byte head in a new block kept at 0x5BEB14 (0x2023C0(0x3C, 2)); the 3 MB block is given
// back (OperatorDeleteArray). Returns the settings block (0x33EB10).
#include "ps2x_decomp.h"
namespace fn_001f5f18 {
PS2X_DECOMP(0x1F5F18, KeepSettingsCopy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kSettings = 0x33EB10u, kDataCopy = 0x5BEB10u, kHeadCopy = 0x5BEB14u;
    const Frame frame(ctx, 0x60);

    if (g.ld32(kHeadCopy) == 0 && g.ld32(kSettings + 0x14u) != 0)
    {
        const uint32_t spacer = call(rdram, ctx, runtime, 0x202490u, {0x300000u, 2u});
        const uint32_t data = call(rdram, ctx, runtime, 0x202490u, {g.ld32(kSettings + 0x14u), 2u});
        g.st32(kDataCopy, data);
        call(rdram, ctx, runtime, 0x1D7F70u, {data, kSettings + 0x38u, g.ld32(kSettings + 0x14u)}); // memcpy
        const uint32_t head = call(rdram, ctx, runtime, 0x2023C0u, {0x3Cu, 2u});
        g.st32(kHeadCopy, head);
        for (uint32_t off = 0; off < 0x38u; off += 8)
            g.stu64(head + off, g.ldu64(kSettings + off));
        g.st32(head + 0x38u, g.ld32(kSettings + 0x38u));
        if (spacer != 0)
            call(rdram, ctx, runtime, 0x202350u, {spacer}); // OperatorDeleteArray
    }
    ret(ctx, kSettings);
}
} // namespace fn_001f5f18

// ===== 0x1F6048 DestroySingleton_5BEB14 (was 001f6048_DestroySingleton_5BEB14.cpp) =====
// 0x1F6048 DestroySingleton_5BEB14(): when the object at 0x5BEB14 exists: 0x205BF8(obj+0x18), operator delete(obj)
// (0x2022E0), and the pointer is cleared.
#include "ps2x_decomp.h"
namespace fn_001f6048 {
PS2X_DECOMP(0x1F6048, DestroySingleton_5BEB14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = ld32(rdram, 0x5BEB14u);
    if (obj == 0)
    {
        setReg(ctx, 4, 0);
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x205BF8u, {obj + 0x18u});
    call(rdram, ctx, runtime, 0x2022E0u, {ld32(rdram, 0x5BEB14u)});
    st32(rdram, 0x5BEB14u, 0);
    retVoid(ctx);
}
} // namespace fn_001f6048

// ===== 0x1F6088 Call205B10_5BEB14 (was 001f6088_Call205B10_5BEB14.cpp) =====
// 0x1F6088 Call205B10_5BEB14(): for the object p at (word at 0x5BEB14), when there is one:
// 0x205B10(p + 0x18, word at 0x5BEB10, p+0x14, 1). v0 is left as 0x5C0000 otherwise.
#include "ps2x_decomp.h"
namespace fn_001f6088 {
PS2X_DECOMP(0x1F6088, Call205B10_5BEB14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x5BEB14u);
    setReg(ctx, 4, p);
    if (p == 0)
    {
        ret(ctx, 0x5C0000u);
        return;
    }
    const uint32_t c = g.ld32(p + 0x14u);
    call(rdram, ctx, runtime, 0x205B10u, {p + 0x18u, g.ld32(0x5BEB10u), c, 1u});
    retVoid(ctx);
}
} // namespace fn_001f6088

// ===== 0x1F60C0 LoadModuleFromCd (was 001f60c0_LoadModuleFromCd.cpp) =====
// 0x1F60C0 LoadModuleFromCd(name, argLength, args): builds "cdrom0:\Modules\<name>;1" in a 1 KB stack buffer
// (0x313F10 = sprintf with "%s%s", then 0x3125AC = strcat ";1"), passes the text from its first ':' (or its end)
// to 0x3175B0 (uppercase), and loads it with 0x326B90(path, argLength, args) (sceSifLoadModule), whose result
// is returned.
#include "ps2x_decomp.h"
namespace fn_001f60c0 {
PS2X_DECOMP(0x1F60C0, LoadModuleFromCd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t name = arg(ctx, 0), argLength = arg(ctx, 1), args = arg(ctx, 2);
    Frame frame(ctx, 0x430);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x420)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x410)), &ctx->r[17], 16); // s1
    st<uint64_t>(rdram, frame.at(0x400), reg64(ctx, 31));
    const uint32_t path = frame.at(0x0);
    call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2A38u /* "%s%s" */, 0x6A2A20u /* "cdrom0:\Modules\" */, name});
    call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2A40u /* ";1" */});
    uint32_t p = path;
    while (g.ld8(p) != 0 && g.ld8(p) != ':')
        ++p;
    setReg(ctx, 3, ':');
    call(rdram, ctx, runtime, 0x3175B0u, {p});
    call(rdram, ctx, runtime, 0x326B90u, {path, argLength, args});
    retVoid(ctx);
}
} // namespace fn_001f60c0

// ===== 0x1F6168 OpenAndStart_700080 (was 001f6168_OpenAndStart_700080.cpp) =====
// 0x1F6168 OpenAndStart_700080(): h = 0x2742F8(3, 2, 0x700080, 0x800, &out1, &out2, 0, 2) (two 0x10-byte stack
// slots); 0 when h is 0 or 0x273560(h) is 0; otherwise 0x2736B0(h) and 1.
#include "ps2x_decomp.h"
namespace fn_001f6168 {
PS2X_DECOMP(0x1F6168, OpenAndStart_700080, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    const uint32_t handle = call(rdram, ctx, runtime, 0x2742F8u,
                                 {3u, 2u, 0x700080u, 0x800u, frame.at(0), frame.at(0x10), 0u, 2u});
    if (handle == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x273560u, {handle}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x2736B0u, {handle});
    ret(ctx, 1);
}
} // namespace fn_001f6168

// ===== 0x1F61E0 Start_1F61E0 (was 001f61e0_Start_1F61E0.cpp) =====
// 0x1F61E0 Start_1F61E0(): the program entry point (crt0 _start). Clears every GPR (all 128 bits, sp and ra too),
// HI / LO (both pipelines), SA, the FPU registers, the FPU accumulator and FCR31; clears the BSS 0x6B3E80-0x735F0C
// 16 bytes at a time (the last store lands on the first address at or past the end); sets gp = 0x6BB070 and starts the
// main thread (syscall 0x3C SetupThread(gp, -1, 0x40000, 0x701880, 0x1F63A8); its result is the new sp); sets the
// heap (syscall 0x3D SetupHeap(0x735F0C, -1)); runs 0x327100 (the C library start-up) and 0x3215A0(0) (FlushCache);
// enables interrupts; calls main (0x1F5DD0) with argc / argv from 0x701880 / 0x701884 and leaves through 0x327310
// (exit) with what main returns.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_001f61e0 {
PS2X_DECOMP(0x1F61E0, Start_1F61E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (int r = 1; r < 32; ++r)
        std::memset(&ctx->r[r], 0, 16); // padduw rN, zero, zero
    ctx->hi = ctx->lo = 0;
    ctx->hi1 = ctx->lo1 = 0;
    ctx->sa = 0;
    for (int f = 0; f < 32; ++f)
        ctx->f[f] = 0.0f;
    ctx->f_acc = 0.0f; // adda.s f0, f1
    ctx->fcr31 = 0;    // ctc1 zero, FCR31
    // clear the BSS
    constexpr uint32_t kBssEnd = 0x735F0Cu;
    uint32_t p = 0x6B3E80u;
    bool more;
    do
    {
        g.st64(p, 0u);
        g.st64(p + 8u, 0u);
        more = p < kBssEnd;
        p += 0x10u;
    } while (more);
    setReg(ctx, 2, p);
    setReg(ctx, 3, kBssEnd);
    // the main thread
    setReg(ctx, 4, 0x6BB070u);
    setReg64(ctx, 5, 0xFFFFFFFFFFFFFFFFull);
    setReg(ctx, 6, 0x40000u);
    setReg(ctx, 7, 0x701880u);
    setReg(ctx, 8, 0x1F63A8u);
    setReg(ctx, 28, 0x6BB070u); // gp
    setReg(ctx, 3, 0x3Cu);
    ctx->pc = 0x1F6354u;
    runtime->handleSyscall(rdram, ctx, 0u); // SetupThread
    setReg64(ctx, 29, reg64(ctx, 2));        // its result is the stack
    setReg(ctx, 4, kBssEnd);
    setReg64(ctx, 5, 0xFFFFFFFFFFFFFFFFull);
    setReg(ctx, 3, 0x3Du);
    ctx->pc = 0x1F6370u;
    runtime->handleSyscall(rdram, ctx, 0u); // SetupHeap
    // port 9713: SetupHeap put the heap in the memory window (guest 0x02000000 up): the heap end sbrk grows from
    // (0x687544, newlib's, first set by the ELF to the BSS end) starts there. The game itself ignores the result.
    if (reg(ctx, 2) >= 0x02000000u && reg(ctx, 2) < 0x10000000u)
        g.st32(0x687544u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x327100u);
    call(rdram, ctx, runtime, 0x3215A0u, {0u}); // FlushCache(0)
    ctx->cop0_status |= 0x10000u;               // ei
    setReg(ctx, 2, 0x701880u);
    setReg(ctx, 4, g.ld32(0x701880u)); // argc
    setReg(ctx, 5, 0x701884u);         // argv
    call(rdram, ctx, runtime, 0x1F5DD0u); // main
    setReg(ctx, 31, 0x1F6398u);          // the jal's link stays in ra
    setReg64(ctx, 4, reg64(ctx, 2));
    ctx->pc = 0x327310u; // j exit(main's result)
}
} // namespace fn_001f61e0

// ===== 0x1F63A0 ExitWithZero (was 001f63a0_ExitWithZero.cpp) =====
// 0x1F63A0 ExitWithZero(): tail jump to exit (0x327310) with status 0, whatever the caller passed.
#include "ps2x_decomp.h"
namespace fn_001f63a0 {
PS2X_DECOMP(0x1F63A0, ExitWithZero, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x327310u, {0u});
    retVoid(ctx);
}
} // namespace fn_001f63a0

// ===== 0x1F63B0 RegisterTypes_1F63B0 (was 001f63b0_RegisterTypes_1F63B0.cpp) =====
// 0x1F63B0 RegisterTypes(): registers seven types with AddToGlobalList5C1424_265118, each from a 0x14-byte record on
// the stack {+0 name, +4 parent id, +8 id, +0xC kind, +0x10 0}: 0x1001 (0x5C9EA0) with its children 0x1002 / 0x1003,
// then 4 and 5 with their children 6 / 7. Returns what the last registration answers.
#include "ps2x_decomp.h"
namespace fn_001f63b0 {
PS2X_DECOMP(0x1F63B0, RegisterTypes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);

    struct Type { uint32_t name, parent, id, kind; };
    static const Type kTypes[7] = {
        {0x5C9EA0u, 0u, 0x1001u, 1u},     {0x5C9F28u, 0x1001u, 0x1002u, 2u}, {0x5C9F40u, 0x1001u, 0x1003u, 2u},
        {0x5D2C90u, 0u, 4u, 1u},           {0x5D2D18u, 0u, 5u, 1u},           {0x5D2DA0u, 4u, 6u, 2u},
        {0x5D2DB8u, 5u, 7u, 2u},
    };
    const uint32_t record = frame.at(0);
    uint32_t result = 0;
    for (int k = 0; k < 7; ++k)
    {
        g.st32(record, kTypes[k].name);
        g.st32(record + 4u, kTypes[k].parent);
        g.st32(record + 8u, kTypes[k].id);
        g.st32(record + 0xCu, kTypes[k].kind);
        g.st32(record + 0x10u, 0u);
        if (k == 0)
        {
            std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
            std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
            st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
        }
        result = call(rdram, ctx, runtime, 0x265118u, {record}); // AddToGlobalList5C1424_265118
    }
    ret(ctx, result);
}
} // namespace fn_001f63b0

// ===== 0x1F6508 RegisterTypes_1F6508 (was 001f6508_RegisterTypes_1F6508.cpp) =====
// 0x1F6508 RegisterTypes(): registers 18 type descriptors with 0x265118, one at a time through a record on the
// stack: {descriptor, parent id, id, kind, 0}. Kind 1 is a base type, kind 2 one derived from the parent id.
#include "ps2x_decomp.h"
namespace fn_001f6508 {
PS2X_DECOMP(0x1F6508, RegisterTypes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const int saves[4][2] = {{17, 0x50}, {19, 0x30}, {16, 0x60}, {18, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));

    struct TypeRecord { uint32_t descriptor, parent, id, kind; };
    static const TypeRecord types[] = {
        {0x5D2E40u, 0u, 0x1100Bu, 1u},       {0x5D2EC8u, 0u, 0x1100Cu, 1u},
        {0x5D2F50u, 0x1100Bu, 0x1100Du, 2u}, {0x5D2F68u, 0x1100Cu, 0x1100Eu, 2u},
        {0x5D2F80u, 0x1100Bu, 0x1100Fu, 2u}, {0x5D2F98u, 0x1100Cu, 0x11010u, 2u},
        {0x5C1478u, 0u, 0x1001Du, 1u},       {0x5C1500u, 0x1001Du, 0x1001Eu, 2u},
        {0x5C5B80u, 0u, 0x10019u, 1u},       {0x5C5C08u, 0x10019u, 0x1001Au, 2u},
        {0x5D2FD0u, 0u, 0x11001u, 1u},       {0x5D3058u, 0x11001u, 0x11002u, 2u},
        {0x5DC950u, 0u, 0x11011u, 1u},       {0x5DC9D8u, 0u, 0x11012u, 1u},
        {0x5DCA60u, 0x11011u, 0x11013u, 2u}, {0x5DCA78u, 0x11012u, 0x11014u, 2u},
        {0x5C9F40u, 0u, 3u, 2u},             {0x33E9A0u, 0u, 0x1101u, 1u},
    };
    const uint32_t record = frame.at(0);
    for (const TypeRecord &t : types)
    {
        g.st32(record, t.descriptor);
        g.st32(record + 4u, t.parent);
        g.st32(record + 8u, t.id);
        g.st32(record + 0xCu, t.kind);
        g.st32(record + 0x10u, 0u);
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x265118u, {});
    }
    retVoid(ctx);
}
} // namespace fn_001f6508

// ===== 0x1F6858 RunDestructorList (was 001f6858_RunDestructorList.cpp) =====
// 0x1F6858 RunDestructorList(): __do_global_dtors: while the pointer at 0x5BEB20 points to a non-zero entry, the
// pointer steps on by 4 and that entry is called. Returns the pointer as last read (+4 once anything ran).
#include "ps2x_decomp.h"
namespace fn_001f6858 {
PS2X_DECOMP(0x1F6858, RunDestructorList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 4, 0x5C0000u);
    uint32_t p = ld32(rdram, 0x5BEB20u);
    if (ld32(rdram, p) == 0)
    {
        setReg(ctx, 3, 0);
        ret(ctx, p);
        return;
    }
    uint32_t fn;
    do
    {
        p = ld32(rdram, 0x5BEB20u) + 4u;
        fn = ld32(rdram, p - 4u);
        st32(rdram, 0x5BEB20u, p);
        setReg(ctx, 2, p);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn);
        p = ld32(rdram, 0x5BEB20u);
        fn = ld32(rdram, p);
    } while (fn != 0);
    setReg(ctx, 3, fn);
    ret(ctx, p + 4u);
}
} // namespace fn_001f6858

// ===== 0x1F68B0 RunGlobalConstructors (was 001f68b0_RunGlobalConstructors.cpp) =====
// 0x1F68B0 RunGlobalConstructors(): gcc's __do_global_ctors: the list at 0x688C04 starts with its count, or -1 when
// the entries up to the first 0 are to be counted; the constructors are then called from the last to the first.
// v0 is 0x690000 when there are none.
#include "ps2x_decomp.h"
namespace fn_001f68b0 {
PS2X_DECOMP(0x1F68B0, RunGlobalConstructors, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCtorList = 0x688C04u;
    setReg(ctx, 7, 0x690000u); // the game keeps the list's base in a3
    int32_t count = static_cast<int32_t>(g.ld32(kCtorList));
    if (count == -1)
    {
        count = 0;
        if (g.ld32(kCtorList + 4u) != 0)
        {
            while (g.ld32(kCtorList + static_cast<uint32_t>(count + 1) * 4u) != 0)
                ++count;
            setReg(ctx, 4, kCtorList); // a0 = the list, a2 = the index of the closing 0 (seen by the first call)
            setReg(ctx, 6, static_cast<uint32_t>(count + 1));
        }
    }
    setReg(ctx, 5, static_cast<uint32_t>(count));
    setReg(ctx, 2, 0x690000u);
    for (int32_t i = count; i != 0; --i)
        call(rdram, ctx, runtime, g.ld32(kCtorList + static_cast<uint32_t>(i) * 4u), {});
    retVoid(ctx);
}
} // namespace fn_001f68b0

// ===== 0x1F6960 StartOnce_1F68B0 (was 001f6960_StartOnce_1F68B0.cpp) =====
// 0x1F6960 StartOnce_1F68B0(...): the first time (word at 0x701A00 is 0) sets that word to 1 and goes on to
// 0x1F68B0 (a tail call, arguments passed on); later calls just return 1.
#include "ps2x_decomp.h"
namespace fn_001f6960 {
PS2X_DECOMP(0x1F6960, StartOnce_1F68B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x701A00u) != 0)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(0x701A00u, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1F68B0u);
    retVoid(ctx);
}
} // namespace fn_001f6960

// ===== 0x1F6980 Run1F6858Then1F63A0 (was 001f6980_Run1F6858Then1F63A0.cpp) =====
// 0x1F6980 Run1F6858Then1F63A0(a, ...): 0x1F6858(a, ...), 0x3134B8(), then 0x1F63A0(a) (a tail call).
#include "ps2x_decomp.h"
namespace fn_001f6980 {
PS2X_DECOMP(0x1F6980, Run1F6858Then1F63A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1F6858u);
    call(rdram, ctx, runtime, 0x3134B8u);
    setReg64(ctx, 4, a);
    call(rdram, ctx, runtime, 0x1F63A0u);
    retVoid(ctx);
}
} // namespace fn_001f6980

// ===== 0x1F69B0 FixunsSfDi (was 001f69b0_FixunsSfDi.cpp) =====
// 0x1F69B0 FixunsSfDi(a): libgcc's __fixunssfdi (soft float): a float to an unsigned 64-bit integer through double
// (0x1F8150 __extendsfdf2): negative gives 0; the high word is (unsigned)(a * 2^-32), the double of that word << 32
// (0x1F6AA8 __floatdidf, halved and doubled when the top bit is set) is taken off a, and the rest is added (or, when
// negative, its negation taken off). Helpers: 0x1F7BF0 compare with 0, 0x1F76C8 __muldf3, 0x1F7D90 to unsigned int,
// 0x1F7608 __adddf3, 0x1F7660 __subdf3 (all values as 64-bit registers).
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_001f69b0 {
PS2X_DECOMP(0x1F69B0, FixunsSfDi, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    constexpr uint64_t k2PowMinus32 = 0x3DF0000000000000ull; // as a double
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1, bool setA1)
    {
        setReg64(ctx, 4, a0);
        if (setA1)
            setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    const uint64_t a = callWith(0x1F8150u, reg64(ctx, 4), 0, false);
    // (the compare results are sign-extended words: bltz / bgez on their low 32 bits, as PS2Recomp does, is the same)
    if (static_cast<int32_t>(callWith(0x1F7BF0u, a, 0, true)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t scaled = callWith(0x1F76C8u, a, k2PowMinus32, true);
    uint64_t v = callWith(0x1F7D90u, scaled, 0, false) << 32;
    uint64_t asDouble;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) the game's bltz on the 64-bit v; PS2Recomp tests only its low 32 bits (always 0 here), so the
    // halving path never runs. The real EE tests all 64 bits: for a >= 2^63 it halves, converts and doubles instead.
    if (br64(v) >= 0)
        asDouble = callWith(0x1F6AA8u, v, 0, false);
    else
    {
        const uint64_t half = callWith(0x1F6AA8u, (v >> 1) | (v & 1u), 0, false);
        asDouble = callWith(0x1F7608u, half, half, true);
    }
    const uint64_t rest = callWith(0x1F7660u, a, asDouble, true);
    if (static_cast<int32_t>(callWith(0x1F7BF0u, rest, 0, true)) >= 0)
        v += static_cast<uint32_t>(callWith(0x1F7D90u, rest, 0, false));
    else
    {
        const uint64_t negated = callWith(0x1F7660u, 0, rest, true);
        v -= static_cast<uint32_t>(callWith(0x1F7D90u, negated, 0, false));
    }
    setReg64(ctx, 2, v);
    retVoid(ctx);
}
} // namespace fn_001f69b0

// ===== 0x1F6AA8 SoftInt64ToDouble (was 001f6aa8_SoftInt64ToDouble.cpp) =====
// 0x1F6AA8 SoftInt64ToDouble(x): soft double of the 64-bit x: from32(hi) * 65536.0 * 65536.0 + from32(lo), with
// 2^32 added to from32(lo) when lo is negative as 32 bits (from32 = 0x1F7C40, mul = 0x1F76C8, add = 0x1F7608).
#include "ps2x_decomp.h"
namespace fn_001f6aa8 {
PS2X_DECOMP(0x1F6AA8, SoftInt64ToDouble, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4);
    const uint64_t k65536 = 0x40F0000000000000ull;
    setReg64(ctx, 4, static_cast<uint64_t>(static_cast<int64_t>(x) >> 32));
    call(rdram, ctx, runtime, 0x1F7C40u);
    setReg64(ctx, 5, k65536);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F76C8u);
    setReg64(ctx, 5, k65536);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F76C8u);
    const uint64_t hi = reg64(ctx, 2);
    const uint64_t lo = sext(static_cast<uint32_t>(x));
    setReg64(ctx, 4, lo);
    call(rdram, ctx, runtime, 0x1F7C40u);
    setReg64(ctx, 4, hi);
    if (static_cast<int64_t>(lo) < 0)
    {
        setReg64(ctx, 5, 0x41F0000000000000ull);
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7608u);
        setReg64(ctx, 4, hi);
    }
    setReg64(ctx, 5, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F7608u);
    retVoid(ctx);
}
} // namespace fn_001f6aa8

// ===== 0x1F6B40 FloatDiSf (was 001f6b40_FloatDiSf.cpp) =====
// 0x1F6B40 FloatDiSf(u): libgcc's __floatdisf (soft float): a 64-bit integer to a float through double: out of the
// exact double range (|u| >= 2^53) a set low bit sticks as bit 11; then (double)(int)(u >> 32) * 65536.0 * 65536.0
// + (double)(unsigned)(u & 0xFFFFFFFF), rounded to a float. Helpers: 0x1F7C40 __floatsidf, 0x1F76C8 __muldf3,
// 0x1F7608 __adddf3, 0x1F7E60 __truncdfsf2 (all values as 64-bit registers).
#include "ps2x_decomp.h"
namespace fn_001f6b40 {
PS2X_DECOMP(0x1F6B40, FloatDiSf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    uint64_t u = reg64(ctx, 4);
    constexpr uint64_t k65536 = 0x40F0000000000000ull, k2Pow32 = 0x41F0000000000000ull; // as doubles
    const auto sext32 = [](uint64_t x) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x))); };
    const auto callWith = [&](uint32_t fn, uint64_t a0, const uint64_t *a1)
    {
        setReg64(ctx, 4, a0);
        if (a1)
            setReg64(ctx, 5, *a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    if (u + 0x1FFFFFFFFFFFFFull > 0x3FFFFFFFFFFFFEull && (u & 0x7FFu) != 0)
        u |= 0x800u;
    uint64_t high = callWith(0x1F7C40u, sext32(u >> 32), nullptr);
    high = callWith(0x1F76C8u, high, &k65536);
    high = callWith(0x1F76C8u, high, &k65536);
    const uint64_t lowWord = sext32(u);
    uint64_t low = callWith(0x1F7C40u, lowWord, nullptr);
    if (static_cast<int64_t>(lowWord) < 0)
        low = callWith(0x1F7608u, low, &k2Pow32);
    const uint64_t sum = callWith(0x1F7608u, high, &low);
    callWith(0x1F7E60u, sum, nullptr);
    retVoid(ctx);
}
} // namespace fn_001f6b40

// ===== 0x1F6C20 JumpTo1F8430 (was 001f6c20_JumpTo1F8430.cpp) =====
// 0x1F6C20 JumpTo1F8430(): tail jump to 0x1F8430 (calls the handler held at 0x5BEC50).
#include "ps2x_decomp.h"
namespace fn_001f6c20 {
PS2X_DECOMP(0x1F6C20, JumpTo1F8430, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F8430u);
    retVoid(ctx);
}
} // namespace fn_001f6c20

// ===== 0x1F6C28 UDivDi3_1F6C28 (was 001f6c28_UDivDi3_1F6C28.cpp) =====
// 0x1F6C28 UDivDi3(n, d): libgcc __udivdi3, n / d for unsigned 64-bit values, done with 32-bit pieces as
// __udivmoddi4 does when the CPU has no 64-by-32 divide: the divisor is normalized (count_leading_zeros through
// __clz_tab at 0x6A2BA0) and each 32-bit quotient digit comes from __udiv_qrnnd_c (two 16-bit steps of divu, mult
// and at most two corrections). A zero divisor divides 1 by 0 on purpose, as libgcc does, to raise the trap.
// lo / hi are left as the last divu / mult / multu leaves them.
#include "ps2x_decomp.h"
#include "decomp_d.h"
namespace fn_001f6c28 {
PS2X_DECOMP(0x1F6C28, UDivDi3, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t n = reg64(ctx, 4), d = reg64(ctx, 5);
    uint32_t n1 = static_cast<uint32_t>(n >> 32), n0 = static_cast<uint32_t>(n);
    uint32_t d1 = static_cast<uint32_t>(d >> 32), d0 = static_cast<uint32_t>(d);

    const auto mult = [&](uint32_t a, uint32_t b) { // mult: signed 32 x 32 into lo / hi
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto clz = [&](uint32_t x) { // count_leading_zeros
        const uint32_t a = x < 0x10000u ? (x < 0x100u ? 0u : 8u) : (x < 0x1000000u ? 16u : 24u);
        return 32u - (g.ld8(0x6A2BA0u + (x >> a)) + a);
    };
    // __udiv_qrnnd_c: (hi:lo) / dv for a normalized dv with hi < dv; the remainder goes to rem
    const auto udivQrnnd = [&](uint32_t hi, uint32_t lo, uint32_t dv, uint32_t &rem) {
        const uint32_t dvHi = dv >> 16, dvLo = dv & 0xFFFFu;
        uint32_t q1 = divuLo(ctx, hi, dvHi);
        if (dvHi == 0)
            divZeroBreak(rdram, ctx, runtime);
        uint32_t r1 = static_cast<uint32_t>(ctx->hi);
        uint32_t m = mult(q1, dvLo);
        r1 = r1 << 16 | lo >> 16;
        if (r1 < m)
        {
            --q1;
            r1 += dv;
            if (r1 >= dv && r1 < m) // no carry out of the add, still short
            {
                --q1;
                r1 += dv;
            }
        }
        r1 -= m;
        if (dvHi == 0)
            divZeroBreak(rdram, ctx, runtime);
        uint32_t q0 = divuLo(ctx, r1, dvHi);
        uint32_t r0 = static_cast<uint32_t>(ctx->hi);
        m = mult(q0, dvLo);
        r0 = r0 << 16 | (lo & 0xFFFFu);
        if (r0 < m)
        {
            --q0;
            r0 += dv;
            if (r0 >= dv && r0 < m)
            {
                --q0;
                r0 += dv;
            }
        }
        rem = r0 - m;
        return q1 << 16 | q0;
    };

    uint32_t q0, q1 = 0, rem;
    if (d1 == 0)
    {
        if (n1 < d0) // one quotient digit
        {
            const uint32_t bm = clz(d0);
            if (bm != 0)
            {
                d0 <<= bm;
                n1 = n1 << bm | n0 >> (32u - bm);
                n0 <<= bm;
            }
            q0 = udivQrnnd(n1, n0, d0, rem);
        }
        else
        {
            if (d0 == 0)
            {
                divZeroBreak(rdram, ctx, runtime);
                // PS2RECOMP-QUIRK: divu by 0 leaves lo all ones and the break does not stop, so d0 = 0xFFFFFFFF
                d0 = divuLo(ctx, 1u, d1); // 1 / 0, on purpose (d1 is 0 too)
            }
            const uint32_t bm = clz(d0);
            if (bm == 0)
            {
                n1 -= d0;
                q1 = 1;
            }
            else
            {
                const uint32_t b = 32u - bm;
                d0 <<= bm;
                const uint32_t n2 = n1 >> b;
                n1 = n1 << bm | n0 >> b;
                n0 <<= bm;
                q1 = udivQrnnd(n2, n1, d0, n1);
            }
            q0 = udivQrnnd(n1, n0, d0, rem);
        }
    }
    else if (n1 < d1)
        q0 = 0;
    else
    {
        const uint32_t bm = clz(d1);
        if (bm == 0)
            q0 = (d1 < n1 || !(n0 < d0)) ? 1u : 0u;
        else
        {
            const uint32_t b = 32u - bm;
            d1 = d1 << bm | d0 >> b;
            d0 <<= bm;
            const uint32_t n2 = n1 >> b;
            n1 = n1 << bm | n0 >> b;
            n0 <<= bm;
            q0 = udivQrnnd(n2, n1, d1, n1);
            const uint64_t m = static_cast<uint64_t>(q0) * d0; // umul_ppmm (multu)
            const uint32_t m1 = static_cast<uint32_t>(m >> 32), m0 = static_cast<uint32_t>(m);
            ctx->lo = sext(m0);
            ctx->hi = sext(m1);
            if (n1 < m1 || (m1 == n1 && n0 < m0))
                --q0;
        }
    }
    setReg64(ctx, 2, static_cast<uint64_t>(q1) << 32 | q0);
    retVoid(ctx);
}
} // namespace fn_001f6c28

// ===== 0x1F71F8 PackDouble (was 001f71f8_PackDouble.cpp) =====
// 0x1F71F8 PackDouble(n): libgcc's soft-float __pack_d: the double (in v0, 64-bit) for n = {class +0, sign +4,
// exponent +8, fraction +0x10}, rounding the fraction to nearest even. As in UnpackDouble's build, tiny numbers are
// shifted down without rounding.
#include "ps2x_decomp.h"
namespace fn_001f71f8 {
PS2X_DECOMP(0x1F71F8, PackDouble, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0);
    const uint32_t cls = g.ld32(n), sign = g.ld32(n + 4);
    uint64_t frac = g.ld64(n + 0x10);
    uint32_t exp = 0;
    if (cls < 2) // NaN: quiet
    {
        frac |= 1ull << 51;
        exp = 0x7FF;
    }
    else if (cls == 4) // infinity
    {
        exp = 0x7FF;
        frac = 0;
    }
    else if (cls == 2 || frac == 0)
        frac = 0;
    else
    {
        const int32_t e = static_cast<int32_t>(g.ld32(n + 8));
        if (e < -0x3FE) // too small for a normal number
        {
            const int32_t shift = -0x3FE - e;
            frac = shift < 0x39 ? (frac >> (shift & 63)) >> 8 : 0;
        }
        else if (e >= 0x400) // too big: infinity
        {
            exp = 0x7FF;
            frac = 0;
        }
        else
        {
            exp = static_cast<uint32_t>(e) + 0x3FFu;
            if ((frac & 0xFF) != 0x80)
                frac += 0x7F;
            else if (frac & 0x100)
                frac += 0x80;
            if (frac > 0x1FFFFFFFFFFFFFFFull) // carried into the next bit
            {
                frac >>= 1;
                ++exp;
            }
            frac >>= 8;
        }
    }
    const uint64_t d = (static_cast<uint64_t>(sign & 1u) << 63) | (static_cast<uint64_t>(exp & 0x7FFu) << 52) |
                       (frac & 0xFFFFFFFFFFFFFull);
    setReg64(ctx, 2, d);
    retVoid(ctx);
}
} // namespace fn_001f71f8

// ===== 0x1F7328 UnpackDouble (was 001f7328_UnpackDouble.cpp) =====
// 0x1F7328 UnpackDouble(d, out): libgcc's soft-float __unpack_d: splits the double at d into out = {class +0, sign +4,
// exponent +8, fraction +0x10 (64-bit)}. Class: 0/1 NaN (quiet = 1), 2 zero, 3 normal, 4 infinity. This build treats
// denormals as zero. Returns the class (1 for both NaN kinds).
#include "ps2x_decomp.h"
namespace fn_001f7328 {
PS2X_DECOMP(0x1F7328, UnpackDouble, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1);
    const uint64_t v = g.ld64(arg(ctx, 0));
    const uint64_t frac = v & 0xFFFFFFFFFFFFFull;
    const uint32_t exp = static_cast<uint32_t>(v >> 52) & 0x7FFu;
    g.st32(out + 4, static_cast<uint32_t>(v >> 63));
    if (exp == 0)
    {
        g.st32(out, 2);
        return ret(ctx, 2);
    }
    if (exp == 0x7FF)
    {
        if (frac == 0)
        {
            g.st32(out, 4);
            return ret(ctx, 4);
        }
        g.st32(out, (frac & (1ull << 51)) ? 1u : 0u);
        g.st64(out + 0x10, frac);
        return ret(ctx, 1);
    }
    g.st64(out + 0x10, (frac << 8) | (1ull << 60));
    g.st32(out + 8, exp - 0x3FFu);
    g.st32(out, 3);
    ret(ctx, 3);
}
} // namespace fn_001f7328

// ===== 0x1F73C8 FpAddParts_1F73C8 (was 001f73c8_FpAddParts_1F73C8.cpp) =====
// 0x1F73C8 FpAddParts(a, b, tmp): libgcc fp-bit _fpadd_parts for doubles, on unpacked numbers (class +0: 0/1 NaN,
// 2 zero, 3 normal, 4 infinity; sign +4; exponent +8; 64-bit fraction +0x10). NaNs and infinities come back as
// they are (opposite infinities give the NaN at 0x701A08), zeros give the other operand (two zeros: a's copy with
// the signs anded). Otherwise the smaller operand's fraction is shifted right (keeping a sticky bit; dropped past
// 64 places), the fractions added or subtracted by sign, and the result normalised into tmp, which is returned.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_001f73c8 {
PS2X_DECOMP(0x1F73C8, FpAddParts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), tmp = arg(ctx, 2);
    const uint32_t aClass = g.ld32(a), bClass = g.ld32(b);
    if (aClass < 2u) // a NaN
    {
        ret(ctx, a);
        return;
    }
    if (bClass < 2u)
    {
        ret(ctx, b);
        return;
    }
    if (aClass == 4u) // infinity
    {
        if (bClass == 4u && g.ld32(a + 4u) != g.ld32(b + 4u))
            ret(ctx, 0x701A08u); // __thenan_df: inf - inf
        else
            ret(ctx, a);
        return;
    }
    if (bClass == 4u)
    {
        ret(ctx, b);
        return;
    }
    if (bClass == 2u) // b is zero
    {
        if (aClass != 2u)
        {
            ret(ctx, a);
            return;
        }
        g.st64(tmp, g.ld64(a));
        g.st64(tmp + 8u, g.ld64(a + 8u));
        g.st64(tmp + 0x10u, g.ld64(a + 0x10u));
        g.st32(tmp + 4u, g.ld32(a + 4u) & g.ld32(b + 4u));
        ret(ctx, tmp);
        return;
    }
    if (aClass == 2u)
    {
        ret(ctx, b);
        return;
    }

    int32_t aExp = static_cast<int32_t>(g.ld32(a + 8u));
    int32_t bExp = static_cast<int32_t>(g.ld32(b + 8u));
    uint64_t aFrac = g.ld64(a + 0x10u), bFrac = g.ld64(b + 0x10u);
    const uint32_t aSign = g.ld32(a + 4u), bSign = g.ld32(b + 4u);
    int32_t diff = static_cast<int32_t>(static_cast<uint32_t>(aExp) - static_cast<uint32_t>(bExp));
    if (diff < 0)
        diff = static_cast<int32_t>(0u - static_cast<uint32_t>(diff));
    int32_t exp;
    if (diff < 64)
    {
        while (bExp < aExp)
        {
            bFrac = (bFrac >> 1) | (bFrac & 1u);
            ++bExp;
        }
        if (aExp < bExp)
        {
            for (uint32_t n = static_cast<uint32_t>(bExp - aExp); n != 0; --n)
                aFrac = (aFrac >> 1) | (aFrac & 1u);
            exp = bExp;
        }
        else
            exp = aExp;
    }
    else if (bExp < aExp)
    {
        bFrac = 0;
        exp = aExp;
    }
    else
    {
        exp = bExp;
        aFrac = 0;
    }

    uint64_t frac;
    if (aSign == bSign)
    {
        frac = aFrac + bFrac;
        g.st32(tmp + 4u, aSign);
        g.st32(tmp + 8u, static_cast<uint32_t>(exp));
        g.st64(tmp + 0x10u, frac);
    }
    else
    {
        const uint64_t d = aSign != 0 ? bFrac - aFrac : aFrac - bFrac;
        g.st32(tmp + 8u, static_cast<uint32_t>(exp));
        // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz tests only the low 32 bits of the 64-bit difference
        if (br64(d) < 0)
        {
            g.st64(tmp + 0x10u, 0u - d);
            g.st32(tmp + 4u, 1u);
        }
        else
        {
            g.st64(tmp + 0x10u, d);
            g.st32(tmp + 4u, 0u);
        }
        frac = g.ld64(tmp + 0x10u);
        // normalise: while 0 < fraction < IMPLICIT_1, shift left
        while (frac - 1u <= 0x0FFFFFFFFFFFFFFEull)
        {
            frac <<= 1;
            g.st64(tmp + 0x10u, frac);
            g.st32(tmp + 8u, g.ld32(tmp + 8u) - 1u);
        }
    }
    g.st32(tmp, 3u); // CLASS_NUMBER
    if (frac > 0x1FFFFFFFFFFFFFFFull) // past IMPLICIT_2
    {
        g.st64(tmp + 0x10u, (frac >> 1) | (frac & 1u));
        g.st32(tmp + 8u, g.ld32(tmp + 8u) + 1u);
    }
    ret(ctx, tmp);
}
} // namespace fn_001f73c8

// ===== 0x1F7608 SoftDoubleOp_1F7608 (was 001f7608_SoftDoubleOp_1F7608.cpp) =====
// 0x1F7608 SoftDoubleOp_1F7608(a, b): soft-float double op: unpacks a and b (kept on the stack) with 0x1F7328 into
// records ra, rb, then 0x1F73C8(&ra, &rb, &rc) and returns 0x1F71F8(its result) (packs it). 0x90-byte frame: a at
// +0x60, b +0x68, s0 +0x70, return address +0x80.
#include "ps2x_decomp.h"
namespace fn_001f7608 {
PS2X_DECOMP(0x1F7608, SoftDoubleOp_1F7608, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x90);
    g.st64(f.at(0x60), reg64(ctx, 4));
    g.st64(f.at(0x68), reg64(ctx, 5));
    g.st64(f.at(0x70), reg64(ctx, 16));
    g.st64(f.at(0x80), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x60), f.at(0)});
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x68), f.at(0x20)});
    call(rdram, ctx, runtime, 0x1F73C8u, {f.at(0), f.at(0x20), f.at(0x40)});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F71F8u);
    retVoid(ctx);
}
} // namespace fn_001f7608

// ===== 0x1F7660 SoftDoubleSub_1F7660 (was 001f7660_SoftDoubleSub_1F7660.cpp) =====
// 0x1F7660 SoftDoubleSub_1F7660(a, b): as 0x1F7608, but flips the sign word (+4) of b's record before 0x1F73C8
// (a - b as a + -b).
#include "ps2x_decomp.h"
namespace fn_001f7660 {
PS2X_DECOMP(0x1F7660, SoftDoubleSub_1F7660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x90);
    g.st64(f.at(0x60), reg64(ctx, 4));
    g.st64(f.at(0x68), reg64(ctx, 5));
    g.st64(f.at(0x70), reg64(ctx, 16));
    g.st64(f.at(0x80), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x60), f.at(0)});
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x68), f.at(0x20)});
    const uint32_t sign = g.ld32(f.at(0x24)) ^ 1u;
    setReg(ctx, 2, sign);
    g.st32(f.at(0x24), sign);
    call(rdram, ctx, runtime, 0x1F73C8u, {f.at(0), f.at(0x20), f.at(0x40)});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F71F8u);
    retVoid(ctx);
}
} // namespace fn_001f7660

// ===== 0x1F76C8 MulDouble_1F76C8 (was 001f76c8_MulDouble_1F76C8.cpp) =====
// 0x1F76C8 MulDouble(a, b): libgcc fp-bit __muldf3, software double multiply. Both doubles are unpacked
// (0x1F7328) into {class, sign, exponent, fraction}; a NaN, infinity or zero operand decides the result (infinity
// times zero gives the NaN at 0x701A08), with the sign the XOR of both. Otherwise the 64 x 64-bit fractions are
// multiplied as four 32 x 32 products (__muldi3 0x1F9390) into a 128-bit high:low, normalised so the high word
// has its implicit bit at bit 60 (shifting right copies the high's low bit into the low word only when set, as
// libgcc does), rounded to even on the guard bits, and packed (0x1F71F8).
#include "ps2x_decomp.h"
namespace fn_001f76c8 {
PS2X_DECOMP(0x1F76C8, MulDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    g.st64(frame.at(0x60), reg64(ctx, 4));
    g.st64(frame.at(0x68), reg64(ctx, 5));
    const int saves[8][2] = {{23, 0xE0}, {16, 0x70}, {22, 0xD0}, {21, 0xC0}, {20, 0xB0}, {19, 0xA0}, {18, 0x90}, {17, 0x80}};
    for (const auto &sv : saves)
        st<uint64_t>(rdram, frame.at(static_cast<uint32_t>(sv[1])), reg64(ctx, sv[0]));
    st<uint64_t>(rdram, frame.at(0xF0), reg64(ctx, 31));

    const uint32_t a = frame.at(0), b = frame.at(0x20), tmp = frame.at(0x40);
    setReg(ctx, 4, frame.at(0x60));
    setReg(ctx, 5, a);
    call(rdram, ctx, runtime, 0x1F7328u, {}); // unpack a
    setReg(ctx, 4, frame.at(0x68));
    setReg(ctx, 5, b);
    call(rdram, ctx, runtime, 0x1F7328u, {}); // unpack b

    const auto pack = [&](uint32_t fp) {
        setReg(ctx, 4, fp);
        call(rdram, ctx, runtime, 0x1F71F8u, {});
        retVoid(ctx);
    };
    // the result takes the operand's struct with sign = a.sign != b.sign
    const auto signedResult = [&](uint32_t fp) {
        g.st32(fp + 4u, (g.ld32(a + 4u) ^ g.ld32(b + 4u)) != 0 ? 1u : 0u);
        pack(fp);
    };
    enum { kQNaN = 0, kSNaN = 1, kZero = 2, kNumber = 3, kInfinity = 4 };
    const uint32_t classA = g.ld32(a), classB = g.ld32(b);
    if (classA < 2u)
        return signedResult(a);
    if (classB < 2u)
        return signedResult(b);
    if (classA == kInfinity)
    {
        if (classB == kZero)
            return pack(0x701A08u); // inf * 0: NaN
        return signedResult(a);
    }
    if (classB == kInfinity)
    {
        if (classA == kZero)
            return pack(0x701A08u);
        return signedResult(b);
    }
    if (classA == kZero)
        return signedResult(a);
    if (classB == kZero)
        return signedResult(b);

    const uint64_t fracA = g.ld64(a + 0x10u), fracB = g.ld64(b + 0x10u);
    const uint64_t aLo = fracA & 0xFFFFFFFFu, aHi = fracA >> 32, bLo = fracB & 0xFFFFFFFFu, bHi = fracB >> 32;
    const auto mul = [&](uint64_t x, uint64_t y) {
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, y);
        call(rdram, ctx, runtime, 0x1F9390u, {}); // __muldi3
        return reg64(ctx, 2);
    };
    const uint64_t ppLL = mul(bLo, aLo);
    const uint64_t psHL = mul(bHi, aLo);
    const uint64_t psLH = mul(bLo, aHi);
    const uint64_t ppHH = mul(bHi, aHi);

    const uint64_t mid = psHL + psLH;
    uint64_t low = ppLL + (mid << 32);
    uint64_t high = ((static_cast<uint64_t>(mid < psHL) << 32) | (low < ppLL ? 1u : 0u)) + ((mid >> 32) + ppHH);
    const uint32_t expB = g.ld32(b + 8u);
    int32_t exp = static_cast<int32_t>(g.ld32(a + 8u) + expB + 4u);
    const uint32_t signB = g.ld32(b + 4u);
    g.st32(tmp + 4u, (g.ld32(a + 4u) ^ signB) != 0 ? 1u : 0u);
    g.st32(tmp + 8u, static_cast<uint32_t>(exp));
    setReg(ctx, 7, expB); // a3, a2 as the game leaves them unless a loop below runs
    setReg(ctx, 6, signB);

    const uint64_t implicit2Max = ~0ull >> 3, implicit1Max = ~0ull >> 4;
    if (high > implicit2Max)
    {
        setReg64(ctx, 6, 0x8000000000000000ull);
        do
        {
            ++exp;
            if (high & 1u)
                low = (low >> 1) | 0x8000000000000000ull;
            high >>= 1;
        } while (high > implicit2Max);
        g.st32(tmp + 8u, static_cast<uint32_t>(exp));
    }
    if (high <= implicit1Max)
    {
        exp = static_cast<int32_t>(g.ld32(tmp + 8u));
        setReg64(ctx, 8, 0x8000000000000000ull);
        setReg(ctx, 7, 1u);
        setReg64(ctx, 6, implicit1Max);
        do
        {
            high <<= 1;
            --exp;
            if (low & 0x8000000000000000ull)
                high |= 1u;
            low <<= 1;
        } while (high <= implicit1Max);
        g.st32(tmp + 8u, static_cast<uint32_t>(exp));
    }
    setReg(ctx, 5, static_cast<uint32_t>(exp));

    // round to even on the 8 guard bits
    if ((high & 0xFFu) == 0x80u)
    {
        if (high & 0x100u)
            high += 0x80u;
        else if (low != 0)
            high += 0x80u;
    }
    g.st64(tmp + 0x10u, high);
    g.st32(tmp, kNumber);
    pack(tmp);
}
} // namespace fn_001f76c8

// ===== 0x1F7970 DivideDouble_1F7970 (was 001f7970_DivideDouble_1F7970.cpp) =====
// 0x1F7970 DivideDouble(a, b): libgcc soft-float __divdf3 (fp-bit _fpdiv_parts). Both doubles (64-bit a0 / a1) are
// unpacked (UnpackDouble_1F7328) into {+0 class, +4 sign, +8 exponent, +0x10 fraction} on the stack. A NaN (class
// 0 / 1) is returned as is (a first); infinity or zero over the same class is the NaN at 0x701A08, else itself
// with the signs xored; x / infinity is zero, x / zero infinity. Otherwise the fractions are divided bit by bit
// (from bit 60) and rounded to even on the low byte. Returns PackDouble_1F71F8's double.
#include "ps2x_decomp.h"
namespace fn_001f7970 {
PS2X_DECOMP(0x1F7970, DivideDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 4));
    st<uint64_t>(rdram, frame.at(0x48), reg64(ctx, 5));
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    const uint32_t a = frame.at(0), b = frame.at(0x20);

    call(rdram, ctx, runtime, 0x1F7328u, {frame.at(0x40), a}); // UnpackDouble
    call(rdram, ctx, runtime, 0x1F7328u, {frame.at(0x48), b});
    const auto pack = [&](uint32_t p) {
        setReg(ctx, 5, a);
        call(rdram, ctx, runtime, 0x1F71F8u, {p}); // PackDouble (its double stays in v0)
        retVoid(ctx);
    };

    const uint32_t classA = g.ld32(a);
    if (classA < 2u)
        return pack(a);
    const uint32_t classB = g.ld32(b);
    setReg(ctx, 6, classB);
    if (classB < 2u)
        return pack(b);
    g.st32(a + 4u, g.ld32(a + 4u) ^ g.ld32(b + 4u));
    if (classA == 4u || classA == 2u) // infinity or zero
        return pack(classA != classB ? a : 0x701A08u);
    if (classB == 4u)
    {
        g.st64(a + 0x10u, 0u);
        g.st32(a + 8u, 0u);
        return pack(a);
    }
    if (classB == 2u)
    {
        g.st32(a, 4u);
        return pack(a);
    }

    g.st32(a + 8u, g.ld32(a + 8u) - g.ld32(b + 8u));
    uint64_t numerator = g.ld64(a + 0x10u);
    const uint64_t denominator = g.ld64(b + 0x10u);
    bool below = numerator < denominator;
    if (below)
    {
        g.st32(a + 8u, g.ld32(a + 8u) - 1u);
        numerator <<= 1;
        below = numerator < denominator;
    }
    uint64_t quotient = 0;
    for (uint64_t bit = 1ull << 60; bit != 0; numerator <<= 1)
    {
        below = numerator < denominator;
        if (!below)
        {
            quotient |= bit;
            numerator -= denominator;
        }
        bit >>= 1;
    }
    if ((quotient & 0xFFu) == 0x80u)
    {
        if ((quotient & 0x100u) != 0)
            quotient += 0x80u;
        else if (numerator != 0)
            quotient += 0x80u;
    }
    g.st64(a + 0x10u, quotient);
    setReg(ctx, 6, below ? 1u : 0u);
    pack(a);
}
} // namespace fn_001f7970

// ===== 0x1F7AD8 CompareParts_1F7AD8 (was 001f7ad8_CompareParts_1F7AD8.cpp) =====
// 0x1F7AD8 CompareParts(a, b): libgcc's software-float __fpcmp_parts: compares two unpacked numbers {+0 class,
// +4 sign, +8 exponent, +0x10 fraction (64 bits)}. Either NaN (class 0/1): 1. Infinities (4) and zeros (2) by sign;
// two numbers by sign, then exponent (signed), then fraction (unsigned): -1, 0 or 1 (flipped for negatives).
#include "ps2x_decomp.h"
namespace fn_001f7ad8 {
PS2X_DECOMP(0x1F7AD8, CompareParts, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const auto bySign = [&](uint32_t sign, int32_t ifPositive) { return sign == 0 ? ifPositive : -ifPositive; };

    const uint32_t ka = g.ld32(a);
    if (ka < 2)
        return ret(ctx, 1);
    const uint32_t kb = g.ld32(b);
    if (kb < 2)
        return ret(ctx, 1);
    int32_t result;
    if (ka == 4)
        result = kb != 4 ? bySign(g.ld32(a + 4u), 1)
                         : static_cast<int32_t>(g.ld32(b + 4u) - g.ld32(a + 4u));
    else if (kb == 4)
        result = bySign(g.ld32(b + 4u), -1);
    else if (ka == 2)
        result = kb == 2 ? 0 : bySign(g.ld32(b + 4u), -1);
    else if (kb == 2)
        result = bySign(g.ld32(a + 4u), 1);
    else
    {
        const uint32_t sign = g.ld32(a + 4u);
        if (sign != g.ld32(b + 4u))
            result = bySign(sign, 1);
        else
        {
            const int32_t ea = static_cast<int32_t>(g.ld32(a + 8u)), eb = static_cast<int32_t>(g.ld32(b + 8u));
            if (eb < ea)
                result = bySign(sign, 1);
            else if (ea < eb)
                result = bySign(sign, -1);
            else
            {
                const uint64_t fa = g.ld64(a + 0x10u), fb = g.ld64(b + 0x10u);
                result = fb < fa ? bySign(sign, 1) : fa < fb ? bySign(sign, -1) : 0;
            }
        }
    }
    ret(ctx, static_cast<uint32_t>(result));
}
} // namespace fn_001f7ad8

// ===== 0x1F7BF0 SoftDoubleOp_1F7BF0 (was 001f7bf0_SoftDoubleOp_1F7BF0.cpp) =====
// 0x1F7BF0 SoftDoubleOp_1F7BF0(a, b): unpacks a and b (64-bit, kept on the stack) with 0x1F7328 into two records,
// then returns 0x1F7AD8(&ra, &rb). (0x70-byte frame: a at +0x40, b +0x48, s0 +0x50, return address +0x60.)
#include "ps2x_decomp.h"
namespace fn_001f7bf0 {
PS2X_DECOMP(0x1F7BF0, SoftDoubleOp_1F7BF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x70);
    g.st64(f.at(0x40), reg64(ctx, 4));
    g.st64(f.at(0x48), reg64(ctx, 5));
    g.st64(f.at(0x50), reg64(ctx, 16));
    g.st64(f.at(0x60), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x40), f.at(0)});
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x48), f.at(0x20)});
    call(rdram, ctx, runtime, 0x1F7AD8u, {f.at(0), f.at(0x20)});
    retVoid(ctx);
}
} // namespace fn_001f7bf0

// ===== 0x1F7C40 SoftIntToDouble (was 001f7c40_SoftIntToDouble.cpp) =====
// 0x1F7C40 SoftIntToDouble(x): soft double of the int x, packed with 0x1F71F8 from a stack record {class, sign,
// exp, ?, mantissa (64-bit at +0x10)}: x == 0 (whole register) -> class 2 (zero); else class 3, exp 60, mantissa
// |x| (the whole register when positive) shifted left until above 0x0FFFFFFFFFFFFFFF (exp down by one each time);
// x = 0x80000000 gives -2^31 (0xC1E0000000000000) directly. (0x30-byte frame, return address +0x20.)
#include "ps2x_decomp.h"
namespace fn_001f7c40 {
PS2X_DECOMP(0x1F7C40, SoftIntToDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t sign = static_cast<uint32_t>(x) >> 31;
    g.st32(f.at(0), 3);
    g.st32(f.at(4), sign);
    if (x == 0)
    {
        g.st32(f.at(0), 2);
    }
    else
    {
        g.st32(f.at(8), 0x3C);
        if (sign != 0)
        {
            if (x == 0xFFFFFFFF80000000ull)
            {
                setReg64(ctx, 2, 0xC1E0000000000000ull);
                return retVoid(ctx);
            }
            g.st64(f.at(0x10), sext(0u - static_cast<uint32_t>(x)));
        }
        else
        {
            g.st64(f.at(0x10), x);
        }
        uint64_t m = g.ld64(f.at(0x10));
        uint32_t e = g.ld32(f.at(8));
        if (!(0x0FFFFFFFFFFFFFFFull < m))
        {
            do
            {
                m <<= 1;
                --e;
            } while (!(0x0FFFFFFFFFFFFFFFull < m));
            g.st32(f.at(8), e);
            g.st64(f.at(0x10), m);
            setReg64(ctx, 6, 0x0FFFFFFFFFFFFFFFull);
        }
        setReg64(ctx, 5, m);
    }
    setReg(ctx, 4, f.at(0));
    call(rdram, ctx, runtime, 0x1F71F8u);
    retVoid(ctx);
}
} // namespace fn_001f7c40

// ===== 0x1F7CF8 SoftDoubleToInt (was 001f7cf8_SoftDoubleToInt.cpp) =====
// 0x1F7CF8 SoftDoubleToInt(x): unpacks the soft double x (kept on the stack) with 0x1F7328 into {class, sign, exp,
// ?, mantissa (64-bit at +0x10)}: classes 0-2 -> 0; class 4 (infinity) or exp >= 31 -> 0x7FFFFFFF / 0x80000000 by
// sign; exp < 0 -> 0; else mantissa >> (60 - exp), negated when the sign is set. (0x40-byte frame: x at +0x20,
// return address +0x30.)
#include "ps2x_decomp.h"
namespace fn_001f7cf8 {
PS2X_DECOMP(0x1F7CF8, SoftDoubleToInt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    g.st64(f.at(0x20), reg64(ctx, 4));
    g.st64(f.at(0x30), reg64(ctx, 31));
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 4, f.at(0x20));
    call(rdram, ctx, runtime, 0x1F7328u);
    const uint32_t cls = g.ld32(f.at(0));
    if (cls == 2 || cls < 2)
        return ret(ctx, 0);
    const int32_t e = static_cast<int32_t>(g.ld32(f.at(8)));
    if (cls != 4)
    {
        if (e < 0)
            return ret(ctx, 0);
        if (e < 0x1F)
        {
            const uint64_t m = g.ld64(f.at(0x10));
            const uint32_t sh = (0x3Cu - static_cast<uint32_t>(e)) & 63u;
            const uint32_t v = static_cast<uint32_t>(m >> sh);
            const uint32_t sign = g.ld32(f.at(4));
            return ret(ctx, sign != 0 ? 0u - v : v);
        }
    }
    const uint32_t sign = g.ld32(f.at(4));
    ret(ctx, sign != 0 ? 0x80000000u : 0x7FFFFFFFu);
}
} // namespace fn_001f7cf8

// ===== 0x1F7D90 SoftDoubleToUInt (was 001f7d90_SoftDoubleToUInt.cpp) =====
// 0x1F7D90 SoftDoubleToUInt(x): unpacks the soft double x (kept on the stack) with 0x1F7328: classes 0-2 or a
// negative sign -> 0; class 4 (infinity) or exp >= 32 -> 0xFFFFFFFF (as a 64-bit -1); exp < 0 -> 0; else the low
// 32 bits of mantissa >> (60 - exp), sign-extended. (0x40-byte frame: x at +0x20, return address +0x30.)
#include "ps2x_decomp.h"
namespace fn_001f7d90 {
PS2X_DECOMP(0x1F7D90, SoftDoubleToUInt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    g.st64(f.at(0x20), reg64(ctx, 4));
    g.st64(f.at(0x30), reg64(ctx, 31));
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 4, f.at(0x20));
    call(rdram, ctx, runtime, 0x1F7328u);
    const uint32_t cls = g.ld32(f.at(0));
    if (cls == 2 || cls < 2)
        return ret(ctx, 0);
    if (g.ld32(f.at(4)) != 0)
        return ret(ctx, 0);
    const int32_t e = static_cast<int32_t>(g.ld32(f.at(8)));
    if (cls == 4)
        return ret(ctx, 0xFFFFFFFFu);
    if (e < 0)
        return ret(ctx, 0);
    if (!(e < 0x20))
        return ret(ctx, 0xFFFFFFFFu);
    const uint64_t m = g.ld64(f.at(0x10));
    uint64_t v;
    if (e < 0x3D)
        v = m >> ((0x3Cu - static_cast<uint32_t>(e)) & 63u);
    else
        v = m << ((static_cast<uint32_t>(e) - 0x3Cu) & 63u);
    ret(ctx, static_cast<uint32_t>(v));
}
} // namespace fn_001f7d90

// ===== 0x1F7E30 Call1F71F8Packed (was 001f7e30_Call1F71F8Packed.cpp) =====
// 0x1F7E30 Call1F71F8Packed(a, b, c, d): 0x1F71F8(&{a, b, c, d (64-bit at +0x10)}) with the record on the stack
// (0x30-byte frame, the return address saved at +0x20 as the game does).
#include "ps2x_decomp.h"
namespace fn_001f7e30 {
PS2X_DECOMP(0x1F7E30, Call1F71F8Packed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    g.st32(f.at(0), arg(ctx, 0));
    g.st64(f.at(0x20), reg64(ctx, 31));
    g.st32(f.at(4), arg(ctx, 1));
    g.st32(f.at(8), arg(ctx, 2));
    g.st64(f.at(0x10), reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x1F71F8u, {f.at(0)});
    retVoid(ctx);
}
} // namespace fn_001f7e30

// ===== 0x1F7E60 SoftDoubleRepack_1F7E60 (was 001f7e60_SoftDoubleRepack_1F7E60.cpp) =====
// 0x1F7E60 SoftDoubleRepack_1F7E60(a): unpacks a (64-bit, kept on the stack) with 0x1F7328 into {w0, w1, w2, ?,
// m (64-bit at +0x10)}, then returns 0x1F8120(w0, w1, w2, (m << 2) >> 32 (arithmetic), with bit 0 set when the low
// 30 bits of m are not all 0). (0x40-byte frame: a at +0x20, return address +0x30.)
#include "ps2x_decomp.h"
namespace fn_001f7e60 {
PS2X_DECOMP(0x1F7E60, SoftDoubleRepack_1F7E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    g.st64(f.at(0x20), reg64(ctx, 4));
    g.st64(f.at(0x30), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x20), f.at(0)});
    const uint64_t m = g.ld64(f.at(0x10));
    const uint64_t hi = static_cast<uint64_t>(static_cast<int64_t>(m << 2) >> 32);
    const uint32_t w0 = g.ld32(f.at(0)), w1 = g.ld32(f.at(4)), w2 = g.ld32(f.at(8));
    setReg(ctx, 4, w0);
    setReg(ctx, 5, w1);
    setReg(ctx, 6, w2);
    setReg64(ctx, 7, (m & 0x3FFFFFFFull) != 0 ? (hi | 1u) : hi);
    setReg64(ctx, 8, hi); // t0 (the 5th argument register) still holds it, as in the game
    call(rdram, ctx, runtime, 0x1F8120u);
    retVoid(ctx);
}
} // namespace fn_001f7e60

// ===== 0x1F7EB8 PackFloat_1F7EB8 (was 001f7eb8_PackFloat_1F7EB8.cpp) =====
// 0x1F7EB8 PackFloat(unpacked): libgcc's software-float pack_f: builds a float from {+0 class, +4 sign, +8 exponent,
// +0xC fraction (7 guard bits)}. Classes 0/1 (NaN): all-ones exponent, the quiet bit set in the fraction. 2: zero.
// 4: infinity. A number with fraction 0 is zero; below exponent -126 it is denormal (fraction shifted down, nothing
// once 26 or more); from 128 on it is infinity; otherwise biased by 127 and rounded to nearest even (a carry out of
// the top bit raises the exponent). Returns the float in f0 (v0 left 0x7FFFFFFF).
#include "ps2x_decomp.h"
namespace fn_001f7eb8 {
PS2X_DECOMP(0x1F7EB8, PackFloat, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t unpacked = arg(ctx, 0);
    const uint32_t kind = g.ld32(unpacked), sign = g.ld32(unpacked + 4u);
    uint32_t fraction = g.ld32(unpacked + 0xCu);
    uint32_t exponent = 0;

    if (kind < 2)
    {
        exponent = 0xFF;
        fraction |= 0x100000u;
    }
    else if (kind == 4)
    {
        exponent = 0xFF;
        fraction = 0;
    }
    else if (kind == 2 || fraction == 0)
    {
        fraction = 0;
    }
    else
    {
        const int32_t exp = static_cast<int32_t>(g.ld32(unpacked + 8u));
        if (exp < -126)
        {
            const int32_t shift = -126 - exp;
            fraction = shift < 26 ? fraction >> (shift & 31) : 0u;
            fraction >>= 7;
        }
        else if (exp >= 128)
        {
            exponent = 0xFF;
            fraction = 0;
        }
        else
        {
            exponent = static_cast<uint32_t>(exp + 0x7F);
            if ((fraction & 0x7Fu) != 0x40u)
                fraction += 0x3F;
            else if (fraction & 0x80u)
                fraction += 0x40;
            if (static_cast<int32_t>(fraction) >= 0)
                fraction >>= 7;
            else
            {
                fraction >>= 1;
                ++exponent;
                fraction >>= 7;
            }
        }
    }
    const uint32_t bits = (fraction & 0x7FFFFFu) | (exponent & 0xFFu) << 23 | sign << 31;
    std::memcpy(&ctx->f[0], &bits, 4);
    setReg(ctx, 2, 0x7FFFFFFFu);
    retVoid(ctx);
}
} // namespace fn_001f7eb8

// ===== 0x1F7FC8 UnpackFloat (was 001f7fc8_UnpackFloat.cpp) =====
// 0x1F7FC8 UnpackFloat(&f, out): gcc soft-float fp-bit unpack_f (no denormals): out {+0 class, +4 sign, +8
// exponent, +0xC fraction}. Exponent 0: zero (class 2). 0xFF: infinity (4) when the fraction is 0, else a NaN
// whose class is 1 when fraction bit 20 is set, else 0 (fraction kept). Otherwise normal (3): exponent - 127,
// fraction << 7 with the hidden bit at 0x40000000. Returns the class (for NaNs: the bit test).
#include "ps2x_decomp.h"
namespace fn_001f7fc8 {
PS2X_DECOMP(0x1F7FC8, UnpackFloat, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t bits = g.ld32(arg(ctx, 0)), out = arg(ctx, 1);
    const uint32_t fraction = bits & 0x7FFFFFu, sign = bits >> 31, exponent = (bits >> 23) & 0xFFu;
    setReg(ctx, 4, sign);
    setReg(ctx, 6, exponent);
    setReg(ctx, 3, fraction);
    g.st32(out + 4u, sign);
    if (exponent == 0)
    {
        g.st32(out, 2); // zero
        ret(ctx, 2);
        return;
    }
    if (exponent == 0xFFu)
    {
        if (fraction == 0)
        {
            g.st32(out, 4); // infinity
            ret(ctx, 4);
            return;
        }
        const uint32_t quiet = fraction & 0x100000u;
        g.st32(out, quiet != 0 ? 1u : 0u); // quiet / signalling NaN
        g.st32(out + 0xCu, fraction);
        ret(ctx, quiet != 0 ? 1u : 0u);
        return;
    }
    const uint32_t mantissa = (fraction << 7) | 0x40000000u;
    setReg(ctx, 3, mantissa);
    setReg(ctx, 4, exponent - 127u);
    g.st32(out + 0xCu, mantissa);
    g.st32(out + 8u, exponent - 127u);
    g.st32(out, 3); // normal
    ret(ctx, 3);
}
} // namespace fn_001f7fc8

// ===== 0x1F8088 SoftFloatToUInt (was 001f8088_SoftFloatToUInt.cpp) =====
// 0x1F8088 SoftFloatToUInt(f12): unpacks the float (kept on the stack) with 0x1F7FC8 into {class, sign, exp,
// fraction}: classes 0-2 or a negative sign -> 0; class 4 (infinity) or exp >= 32 -> 0xFFFFFFFF; exp < 0 -> 0;
// exp 31 -> fraction << 1; else fraction >> (30 - exp). (0x30-byte frame: f12 at +0x10, return address +0x20.)
#include "ps2x_decomp.h"
namespace fn_001f8088 {
PS2X_DECOMP(0x1F8088, SoftFloatToUInt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20), reg64(ctx, 31));
    g.stf(f.at(0x10), ctx->f[12]);
    setReg(ctx, 4, f.at(0x10));
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x1F7FC8u);
    const uint32_t cls = g.ld32(f.at(0));
    if (cls == 2 || cls < 2)
        return ret(ctx, 0);
    if (g.ld32(f.at(4)) != 0)
        return ret(ctx, 0);
    const int32_t e = static_cast<int32_t>(g.ld32(f.at(8)));
    if (cls == 4)
        return ret(ctx, 0xFFFFFFFFu);
    if (e < 0)
        return ret(ctx, 0);
    if (!(e < 0x20))
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t frac = g.ld32(f.at(0xC));
    if (!(e < 0x1F))
        return ret(ctx, frac << ((static_cast<uint32_t>(e) - 0x1Eu) & 31u));
    ret(ctx, frac >> ((0x1Eu - static_cast<uint32_t>(e)) & 31u));
}
} // namespace fn_001f8088

// ===== 0x1F8120 Call1F7EB8Packed (was 001f8120_Call1F7EB8Packed.cpp) =====
// 0x1F8120 Call1F7EB8Packed(a, b, c, d): 0x1F7EB8(&{a, b, c, d}) with the record on the stack (0x20-byte frame,
// the return address saved at +0x10).
#include "ps2x_decomp.h"
namespace fn_001f8120 {
PS2X_DECOMP(0x1F8120, Call1F7EB8Packed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st32(f.at(0), arg(ctx, 0));
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(4), arg(ctx, 1));
    g.st32(f.at(8), arg(ctx, 2));
    g.st32(f.at(0xC), arg(ctx, 3));
    call(rdram, ctx, runtime, 0x1F7EB8u, {f.at(0)});
    retVoid(ctx);
}
} // namespace fn_001f8120

// ===== 0x1F8150 ExtendFloatToDouble (was 001f8150_ExtendFloatToDouble.cpp) =====
// 0x1F8150 ExtendFloatToDouble(f): __extendsfdf2 (gcc soft-float fp-bit): unpacks f (0x1F7FC8) into {class, sign,
// exponent, fraction} on the stack, then builds the double with 0x1F7E30(class, sign, exponent, fraction << 30)
// (the fraction as a 64-bit register).
#include "ps2x_decomp.h"
namespace fn_001f8150 {
PS2X_DECOMP(0x1F8150, ExtendFloatToDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t packed = frame.at(0x10), parts = frame.at(0);
    stf(rdram, packed, farg(ctx, 0));
    call(rdram, ctx, runtime, 0x1F7FC8u, {packed, parts});
    const uint32_t fraction = ld32(rdram, parts + 0xCu);
    setReg64(ctx, 7, static_cast<uint64_t>(fraction) << 30);
    call(rdram, ctx, runtime, 0x1F7E30u, {ld32(rdram, parts), ld32(rdram, parts + 4u), ld32(rdram, parts + 8u)});
    retVoid(ctx);
}
} // namespace fn_001f8150

// ===== 0x1F8190 OperatorDelete_1F8190 (was 001f8190_OperatorDelete_1F8190.cpp) =====
// 0x1F8190 OperatorDelete_1F8190(p): C++ operator delete: when p is not 0, frees it (0x315218 free(p)). The code after the return
// path (0x1F8FC8, 0x1F9498, 0x1F9710, 0x1F9618, 0x1F93F0) is the exception landing pad, reached only by unwinding.
// 0x20-byte frame: s0 +0 (saved and restored untouched), ra +0x10.
#include "ps2x_decomp.h"
namespace fn_001f8190 {
PS2X_DECOMP(0x1F8190, OperatorDelete_1F8190, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    g.st64(sp + 0x0u, reg64(ctx, 16));
    if (reg64(ctx, 4) != 0)
        call(rdram, ctx, runtime, 0x315218u); // free(p)
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    setReg64(ctx, 16, g.ld64(sp + 0x0u));
    retVoid(ctx);
}
} // namespace fn_001f8190

// ===== 0x1F8208 OperatorNew_1F8208 (was 001f8208_OperatorNew_1F8208.cpp) =====
// 0x1F8208 OperatorNew_1F8208(size): C++ operator new. size 0 becomes 1; p = 0x3151C8 (Malloc)(size). While that
// fails: when the new handler (the word at 0x5BF5DC) is set, calls it and tries again; when it isn't, throws
// std::bad_alloc: 0x1F94D0 allocates the 4-byte exception, its vtable word = 0x6A2E18, a virtual call (vtable +4)
// gives the type, 0x1F9588(obj, type, 0x1FAB50) pushes the exception and 0x1F8FC8 (Throw_1F8FC8) throws it, which
// never comes back. The code after the throw (calling what 0x1F8FC8 gives as the handler) is mirrored as the game
// would run it, and like the game the
// retry loop then reads the handler at s0 - 0xA24 and mallocs s1, both changed by the throw path.
// Returns p. 0x60-byte frame: s0 +0x20, s1 +0x30, s2 +0x40, ra +0x50; the throw path writes +0.
#include "ps2x_decomp.h"
namespace fn_001f8208 {
PS2X_DECOMP(0x1F8208, OperatorNew_1F8208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x30u, reg64(ctx, 17));
    g.st64(sp + 0x50u, reg64(ctx, 31));
    g.st64(sp + 0x40u, reg64(ctx, 18));
    g.st64(sp + 0x20u, reg64(ctx, 16));
    uint64_t size = reg64(ctx, 4) != 0 ? reg64(ctx, 4) : 1u;
    setReg64(ctx, 17, size);
    setReg64(ctx, 4, size);
    call(rdram, ctx, runtime, 0x3151C8u);
    uint64_t p = reg64(ctx, 2);
    if (p == 0)
        setReg(ctx, 16, 0x5C0000u);
    while (p == 0)
    {
        uint32_t handler = g.ld32(reg(ctx, 16) - 0xA24u); // the new handler (0x5BF5DC on the first pass)
        setReg(ctx, 2, handler);
        setReg(ctx, 18, 0x6A0000u);
        if (handler == 0)
        {
            // throw std::bad_alloc()
            setReg(ctx, 17, 0x6A2E18u); // its vtable
            setReg(ctx, 4, 4u);
            g.st32(sp, 0x6A2E18u);
            const uint32_t obj = call(rdram, ctx, runtime, 0x1F94D0u); // __cxa_allocate_exception(4)
            setReg64(ctx, 16, reg64(ctx, 2));
            g.st32(obj, 0x6A2E18u);
            g.st32(sp, 0x6A2CF8u);
            setReg(ctx, 2, 0x6A2CF8u);
            const uint32_t vtable = g.ld32(obj);
            setReg(ctx, 3, vtable);
            const uint32_t type = call(rdram, ctx, runtime, g.ld32(vtable + 4u));
            setReg(ctx, 6, 0x1FAB50u);
            setReg64(ctx, 4, reg64(ctx, 16));
            setReg64(ctx, 5, reg64(ctx, 2));
            (void)type;
            call(rdram, ctx, runtime, 0x1F9588u); // push the exception (obj, type, 0x1FAB50)
            handler = call(rdram, ctx, runtime, 0x1F8FC8u); // throw: never comes back
        }
        call(rdram, ctx, runtime, handler);
        setReg64(ctx, 4, reg64(ctx, 17));
        call(rdram, ctx, runtime, 0x3151C8u);
        p = reg64(ctx, 2);
    }
    setReg64(ctx, 31, g.ld64(sp + 0x50u));
    setReg64(ctx, 18, g.ld64(sp + 0x40u));
    setReg64(ctx, 17, g.ld64(sp + 0x30u));
    setReg64(ctx, 16, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
} // namespace fn_001f8208

// ===== 0x1F8330 OperatorDeleteArray_1F8330 (was 001f8330_OperatorDeleteArray_1F8330.cpp) =====
// 0x1F8330 OperatorDeleteArray_1F8330(p): C++ operator delete[]: when p is not 0, frees it (0x315218 free(p)). The code after the return
// path (0x1F8FC8, 0x1F9498, 0x1F9710, 0x1F9618, 0x1F93F0) is the exception landing pad, reached only by unwinding.
// 0x20-byte frame: s0 +0 (saved and restored untouched), ra +0x10.
#include "ps2x_decomp.h"
namespace fn_001f8330 {
PS2X_DECOMP(0x1F8330, OperatorDeleteArray_1F8330, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    g.st64(sp + 0x0u, reg64(ctx, 16));
    if (reg64(ctx, 4) != 0)
        call(rdram, ctx, runtime, 0x315218u); // free(p)
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    setReg64(ctx, 16, g.ld64(sp + 0x0u));
    retVoid(ctx);
}
} // namespace fn_001f8330

// ===== 0x1F83A8 Call202160_1F83A8 (was 001f83a8_Call202160_1F83A8.cpp) =====
// 0x1F83A8 Call202160_1F83A8(...): calls 0x202160 with the arguments as they are and returns what it returns. The
// code after the return path (0x1F8FC8, 0x1F9498, 0x1FAB00, 0x1F9710, 0x1F9618, 0x1F93F0) is the exception landing
// pad, reached only by unwinding. 0x30-byte frame: s0 +0x10 (saved and restored untouched), ra +0x20.
#include "ps2x_decomp.h"
namespace fn_001f83a8 {
PS2X_DECOMP(0x1F83A8, Call202160_1F83A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x20u, reg64(ctx, 31));
    g.st64(sp + 0x10u, reg64(ctx, 16));
    call(rdram, ctx, runtime, 0x202160u);
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    setReg64(ctx, 16, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
} // namespace fn_001f83a8

// ===== 0x1F8420 AbortThenNext_1F8420 (was 001f8420_AbortThenNext_1F8420.cpp) =====
// 0x1F8420 AbortThenNext_1F8420(): calls 0x314EA8 (abort), which never comes back.
// 0x10 bytes are taken off sp and ra is saved at +0, then never given back: the code after the call is the start
// of the next function (0x1F8430), which the game runs with ra = 0x1F8430 (the call's link) and this frame still in place.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f8420 {
PS2X_DECOMP(0x1F8420, AbortThenNext_1F8420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x10u; // no Frame: the frame is never popped
    setReg(ctx, 29, sp);

    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x314EA8u); // abort()
    setReg(ctx, 31, 0x1F8430u); // falls into the next function
    ctx->pc = 0x1F8430u;
}
} // namespace fn_001f8420

// ===== 0x1F8430 CallHandler_5BEC50 (was 001f8430_CallHandler_5BEC50.cpp) =====
// 0x1F8430 CallHandler_5BEC50(): calls the function pointer at 0x5BEC50 (arguments passed through) and returns
// what it returns.
#include "ps2x_decomp.h"
namespace fn_001f8430 {
PS2X_DECOMP(0x1F8430, CallHandler_5BEC50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t handler = ld32(rdram, 0x5BEC50u);
    setReg(ctx, 2, 0x5C0000u);
    setReg(ctx, 3, handler);
    call(rdram, ctx, runtime, handler);
    retVoid(ctx);
}
} // namespace fn_001f8430

// ===== 0x1F8458 PickIfSameName (was 001f8458_PickIfSameName.cpp) =====
// 0x1F8458 PickIfSameName(a, b, value): value when strcmp(a, b) (0x31287C) is 0, else 0.
#include "ps2x_decomp.h"
namespace fn_001f8458 {
PS2X_DECOMP(0x1F8458, PickIfSameName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 2);
    const uint32_t diff = call(rdram, ctx, runtime, 0x31287Cu);
    ret(ctx, diff == 0 ? value : 0u);
}
} // namespace fn_001f8458

// ===== 0x1F8488 DoNothing_1F8488 (was 001f8488_DoNothing_1F8488.cpp) =====
// 0x1F8488 DoNothing_1F8488(): returns straight away.
#include "ps2x_decomp.h"
namespace fn_001f8488 {
PS2X_DECOMP(0x1F8488, DoNothing_1F8488, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
} // namespace fn_001f8488

// ===== 0x1F8490 NewEhGlobals_1F8490 (was 001f8490_NewEhGlobals_1F8490.cpp) =====
// 0x1F8490 NewEhGlobals_1F8490(): p = 0x3151C8 (Malloc)(0x18); when that fails, calls 0x1F8430 (the
// out-of-memory path); then clears the 0x18 bytes (0x3124F4 memset(p, 0, 0x18)), sets p+4 = p + 0x10 and
// returns p. 0x20-byte frame: s0 +0, ra +0x10.
#include "ps2x_decomp.h"
namespace fn_001f8490 {
PS2X_DECOMP(0x1F8490, NewEhGlobals_1F8490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x0u, reg64(ctx, 16));
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t p = call(rdram, ctx, runtime, 0x3151C8u, {0x18u});
    setReg64(ctx, 16, reg64(ctx, 2));
    setReg64(ctx, 4, reg64(ctx, 16));
    if (p == 0)
    {
        call(rdram, ctx, runtime, 0x1F8430u);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {p, 0u, 0x18u});
    setReg(ctx, 3, p + 0x10u);
    setReg64(ctx, 2, reg64(ctx, 16));
    g.st32(p + 4u, p + 0x10u);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    setReg64(ctx, 16, g.ld64(sp + 0x0u));
    retVoid(ctx);
}
} // namespace fn_001f8490

// ===== 0x1F84E8 CallHandler_5BEC54 (was 001f84e8_CallHandler_5BEC54.cpp) =====
// 0x1F84E8 CallHandler_5BEC54(): calls the function pointer at 0x5BEC54 (arguments passed through) and returns
// what it returns.
#include "ps2x_decomp.h"
namespace fn_001f84e8 {
PS2X_DECOMP(0x1F84E8, CallHandler_5BEC54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t handler = ld32(rdram, 0x5BEC54u);
    setReg(ctx, 3, 0x5C0000u);
    setReg(ctx, 2, handler);
    call(rdram, ctx, runtime, handler);
    retVoid(ctx);
}
} // namespace fn_001f84e8

// ===== 0x1F8510 HandlerResultPlus8 (was 001f8510_HandlerResultPlus8.cpp) =====
// 0x1F8510 HandlerResultPlus8(): (the function pointer at 0x5BEC54)() + 8.
#include "ps2x_decomp.h"
namespace fn_001f8510 {
PS2X_DECOMP(0x1F8510, HandlerResultPlus8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t handler = ld32(rdram, 0x5BEC54u);
    setReg(ctx, 3, 0x5C0000u);
    setReg(ctx, 2, handler);
    const uint32_t result = call(rdram, ctx, runtime, handler);
    ret(ctx, result + 8u);
}
} // namespace fn_001f8510

// ===== 0x1F8538 InstallHandler_1F8560 (was 001f8538_InstallHandler_1F8560.cpp) =====
// 0x1F8538 InstallHandler_1F8560(): the handler at 0x5BEC54 becomes 0x1F8560, which is then called straight away
// (its result is returned).
#include "ps2x_decomp.h"
namespace fn_001f8538 {
PS2X_DECOMP(0x1F8538, InstallHandler_1F8560, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t handler = 0x1F8560u;
    st32(rdram, 0x5BEC54u, handler);
    setReg(ctx, 2, handler);
    setReg(ctx, 3, 0x5C0000u);
    call(rdram, ctx, runtime, handler);
    retVoid(ctx);
}
} // namespace fn_001f8538

// ===== 0x1F8560 GetStatic_701A30 (was 001f8560_GetStatic_701A30.cpp) =====
// 0x1F8560 GetStatic_701A30(): the first call (guard word 0x701A40 still 0) sets the guard to 1, clears the 0x10
// bytes at 0x701A30 (memset, 0x3124F4) and sets its +4 to 0x701A48. Returns 0x701A30.
#include "ps2x_decomp.h"
namespace fn_001f8560 {
PS2X_DECOMP(0x1F8560, GetStatic_701A30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = 0x701A30u;
    setReg(ctx, 3, 0x700000u);
    if (ld32(rdram, 0x701A40u) != 0)
    {
        ret(ctx, obj);
        return;
    }
    st32(rdram, 0x701A40u, 1);
    call(rdram, ctx, runtime, 0x3124F4u, {obj, 0u, 0x10u});
    st32(rdram, obj + 4u, 0x701A48u);
    setReg(ctx, 3, 0x701A48u);
    ret(ctx, obj);
}
} // namespace fn_001f8560

// ===== 0x1F85C8 HandlerResultPlus4 (was 001f85c8_HandlerResultPlus4.cpp) =====
// 0x1F85C8 HandlerResultPlus4(): (the function pointer at 0x5BEC54)() + 4.
#include "ps2x_decomp.h"
namespace fn_001f85c8 {
PS2X_DECOMP(0x1F85C8, HandlerResultPlus4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t handler = ld32(rdram, 0x5BEC54u);
    setReg(ctx, 3, 0x5C0000u);
    setReg(ctx, 2, handler);
    const uint32_t result = call(rdram, ctx, runtime, handler);
    ret(ctx, result + 4u);
}
} // namespace fn_001f85c8
