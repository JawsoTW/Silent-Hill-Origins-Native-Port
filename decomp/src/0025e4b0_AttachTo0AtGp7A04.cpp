// 0x25E4B0 AttachTo0AtGp7A04(value, obj): if the camera has a frame (+4), 0x2264B8 RwFrameUpdateObjects(frame); then
// the word at obj + (the offset at gp-0x7A04) + 0x0 = value. Returns value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E4B0, AttachTo0AtGp7A04, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), obj = arg(ctx, 1);
    const uint32_t slot = obj + g.ld32(reg(ctx, 28) - 0x7A04u);
    if (const uint32_t owner = g.ld32(obj + 4); owner != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {owner});
    g.st32(slot + 0x0, value);
    ret(ctx, value);
}
