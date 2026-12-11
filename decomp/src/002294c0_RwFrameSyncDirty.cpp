// 0x2294C0 _rwFrameSyncDirty() (RenderWare): brings every frame hierarchy on the dirty list (RwEngineInstance's
// dirtyFrameList at 0x731084; each frame's link is at +8) up to date with 0x2293C8, then empties the list. Returns
// TRUE (1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2294C0, RwFrameSyncDirty, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t dirtyList = 0x731084u;
    for (uint32_t link = g.ld32(dirtyList); link != dirtyList; link = g.ld32(link))
        call(rdram, ctx, runtime, 0x2293C8u, {link - 8});
    g.st32(dirtyList, dirtyList); // rwLinkListInitialize
    g.st32(dirtyList + 4, dirtyList);
    ret(ctx, 1);
}
