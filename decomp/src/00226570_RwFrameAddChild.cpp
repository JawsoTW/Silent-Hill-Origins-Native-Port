// 0x226570 RwFrameAddChild(parent, child) (RenderWare): takes child off its old parent first (0x226668
// RwFrameRemoveChild, when child->parent (+4) is set), puts it at the front of parent's children (child->next +0x9C =
// parent->child +0x98; parent->child = child), child->parent = parent, and gives child's tree parent's root
// (0x225EF0 _rwSetHierarchyRoot(child, parent->root +0xA0)). Returns parent (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x226570, RwFrameAddChild, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint64_t parent64 = reg64(ctx, 4);
    const uint32_t parent = static_cast<uint32_t>(parent64), child = arg(ctx, 1);
    if (g.ld32(child + 4) != 0)
        call(rdram, ctx, runtime, 0x226668u, {child});
    g.st32(child + 0x9C, g.ld32(parent + 0x98));
    g.st32(parent + 0x98, child);
    g.st32(child + 4, parent);
    call(rdram, ctx, runtime, 0x225EF0u, {child, g.ld32(parent + 0xA0)});
    setReg64(ctx, 2, parent64);
    retVoid(ctx);
}
