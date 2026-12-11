// 0x1B13B0 QueueEvent_1B13B0(obj, key): keys 0-7 map to events 0x1F-0x26, 10 and 11 to 0x27 and 0x28 (others do
// nothing). It clears the key's word +0xB0 and queues a 12-byte event {id, 1.0, 0} (0x2023C0) on obj's ring buffer
// *(+0x18) {buffer, capacity, count, head}; a full ring frees the event again (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B13B0, QueueEvent_1B13B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    static const uint32_t kEvents[12] = {0x1Fu, 0x20u, 0x21u, 0x22u, 0x23u, 0x24u, 0x25u, 0x26u, 0x32u, 0x32u, 0x27u, 0x28u};
    const uint32_t id = key < 12u ? kEvents[key] : 0x32u;
    if (id == 0x32u)
    {
        ret(ctx, key << 2);
        return;
    }
    g.st32(obj + (key << 2) + 0xB0u, 0);
    const uint32_t e = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2});
    const uint32_t ring = g.ld32(obj + 0x18u);
    g.st32(e, id);
    g.stf(e + 4u, 1.0f);
    g.st32(e + 8u, 0);
    ctx->f[0] = 1.0f;
    if (ring == 0)
    {
        ret(ctx, e);
        return;
    }
    const uint32_t count = g.ld32(ring + 8u), cap = g.ld32(ring + 4u);
    setReg(ctx, 3, cap);
    if (count == cap)
    {
        setReg(ctx, 6, ring);
        setReg(ctx, 7, e);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, e);
        call(rdram, ctx, runtime, 0x2022E0u, {e});
        retVoid(ctx);
        return;
    }
    uint32_t at = g.ld32(ring + 0xCu) + count;
    if (static_cast<int32_t>(at) >= static_cast<int32_t>(cap))
        at -= cap;
    const uint32_t slot = (at << 2) + g.ld32(ring);
    g.st32(slot, e);
    setReg(ctx, 3, g.ld32(ring + 8u) + 1u);
    g.st32(ring + 8u, g.ld32(ring + 8u) + 1u);
    ret(ctx, slot);
}
