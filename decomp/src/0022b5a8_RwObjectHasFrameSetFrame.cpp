// 0x22B5A8 _rwObjectHasFrameSetFrame(object, frame) (RenderWare): moves an object (atomic, light, camera) to another
// frame. If it had a frame (object->parent, +4), its link (+8: next, +0xC: prev) comes out of that frame's object
// list; then parent = frame and, when frame is not NULL, the link goes to the front of frame->objectList (+0x90) and
// 0x2264B8 RwFrameUpdateObjects(frame). v0 as the game leaves it (the old parent, or the link's prev pointer).
#include "ps2x_decomp.h"

namespace
{
    enum : uint32_t
    {
        kParent = 0x4,     // RwObject.parent: the frame
        kLinkNext = 0x8,   // RwObjectHasFrame.lFrame (RwLLLink)
        kLinkPrev = 0xC,
        kObjectList = 0x90 // RwFrame.objectList (RwLinkList: its link.next is the first object)
    };
}

PS2X_DECOMP(0x22B5A8, RwObjectHasFrameSetFrame, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), frame = arg(ctx, 1);
    const uint32_t link = object + kLinkNext;
    uint32_t v0 = g.ld32(object + kParent);
    if (v0 != 0) // rwLinkListRemoveLLLink: prev->next = next; next->prev = prev
    {
        g.st32(g.ld32(link + 4), g.ld32(link));
        const uint32_t next = g.ld32(link);
        v0 = g.ld32(link + 4);
        g.st32(next + 4, v0);
    }
    g.st32(object + kParent, frame);
    if (frame == 0)
        return ret(ctx, v0);
    // rwLinkListAddLLLink: at the front of the frame's object list
    const uint32_t list = frame + kObjectList;
    const uint32_t first = g.ld32(list);
    g.st32(link + 4, list);
    g.st32(link, first);
    g.st32(g.ld32(list) + 4, link);
    g.st32(list, link);
    call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ctx->pc = reg(ctx, 31);
}
