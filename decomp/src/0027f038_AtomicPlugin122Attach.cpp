// 0x27F038 AtomicPlugin122Attach() (RenderWare plugin attach): registers a 12-byte atomic plugin, id 0x122
// (RpAtomicRegisterPlugin with constructor 0x27F1F0, destructor 0x27F210, copy 0x27F280), keeps its offset at
// gp-0x7804, and on success sets its stream always / rights callbacks (0x27F3A0, 0x27F3E0). Returns 1, or 0 when
// the register failed (negative offset).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F038, AtomicPlugin122Attach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t pluginId = 0x122;
    call(rdram, ctx, runtime, 0x255E78u, {0xC, pluginId, 0x27F1F0u, 0x27F210u, 0x27F280u});
    const int64_t offset = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(reg(ctx, 28) - 0x7804u, static_cast<uint32_t>(offset));
    if (offset < 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x255F40u, {pluginId, 0x27F3A0u});
    call(rdram, ctx, runtime, 0x255F68u, {pluginId, 0x27F3E0u});
    ret(ctx, 1);
}
