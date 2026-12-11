// 0x2552E0 NewObject2552E0() (RenderWare object create, registry 0x5C11E0): takes a 0x70-byte object from the free
// list at engine globals (0x730FC8) + *0x6B3FA8 (RwFreeListAlloc, hint 0x30014; NULL = return NULL), sets up its
// header {type 1, subtype 0, flags 5, private 1}, clears its parent (0x255FC0(object, 0)) and fields, puts the
// callbacks 0x254470 (+0x10) and 0x2544B8 (+0x48), two 1.0 scales (+0x54 / +0x58), mode 3 (+0x4C), flags 0x101
// (+0x62), an empty list at +0x64, then runs the registry's constructors (0x24E560(0x5C11E0, object)). Returns it.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2552E0, NewObject2552E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame
    const uint32_t list = g.ld32(g.ld32(0x6B3FA8u) + rw_engine::kGlobals);
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {list, 0x30014u});
    setReg(ctx, 3, 1);
    if (object == 0)
        return ret(ctx, 0);
    g.st8(object + 1u, 0);
    g.st8(object, 1);
    g.st32(object + 4u, 0);
    g.st32(object + 0x10u, 0x254470u);
    g.st32(object + 0x14u, 0);
    g.st8(object + 2u, 5);
    g.st8(object + 3u, 1);
    setReg(ctx, 2, 5);
    call(rdram, ctx, runtime, 0x255FC0u, {object, 0u});
    for (const uint32_t off : {0x18u, 0x28u, 0x1Cu, 0x20u, 0x24u, 0x38u, 0x2Cu, 0x30u, 0x34u})
        g.st32(object + off, 0);
    g.st32(object + 0x48u, 0x2544B8u);
    ctx->f[0] = fbits(0x3F800000u);
    g.st16(object + 0x50u, 0);
    g.st16(object + 0x52u, 0);
    for (const uint32_t off : {0x5Cu, 0x44u, 0x40u, 0x3Cu, 0x6Cu})
        g.st32(object + off, 0);
    g.stf(object + 0x58u, ctx->f[0]);
    g.st32(object + 0x4Cu, 3);
    g.st16(object + 0x62u, 0x101);
    g.st32(object + 0x68u, object + 0x64u);
    g.stf(object + 0x54u, ctx->f[0]);
    g.st32(object + 0x64u, object + 0x64u);
    setReg(ctx, 2, 0x101);
    setReg(ctx, 3, object + 0x64u);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C11E0u, object, 3u});
    return ret(ctx, object);
}
