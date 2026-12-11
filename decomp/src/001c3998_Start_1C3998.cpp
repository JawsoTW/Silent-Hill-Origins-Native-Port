// 0x1C3998 Start_1C3998(obj): runs 0x1AEF80 with the same arguments; every item in the chain at +0x34 ({item, next}
// links) gets its virtual at slot +0x38/+0x3C (vtable at +0x258), and the item that is obj's +0x260 also slot
// +0xB0/+0xB4 with 1; then 0x1C3CD0(obj), 0x1AF310(obj) when +0x274 is set, the state (+0x44) gets +0x158 = obj
// and +0x154 = 0x1AF240(obj), which is also returned.
#include "ps2x_decomp.h"

static void callSlot(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime,
                     uint32_t object, uint32_t slot, std::initializer_list<uint32_t> more)
{
    using namespace ps2x_decomp;
    const uint32_t vtable = g.ld32(object + 0x258u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
    const uint32_t method = g.ld32(vtable + slot + 4u);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, object + static_cast<uint32_t>(adjust));
    int r = 5;
    for (uint32_t v : more)
        setReg(ctx, r++, v);
    call(rdram, ctx, runtime, method, {});
}

PS2X_DECOMP(0x1C3998, Start_1C3998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    for (uint32_t link = g.ld32(obj + 0x34u); link != 0; link = g.ld32(link + 4u))
    {
        const uint32_t item = g.ld32(link);
        if (item == 0)
            continue;
        callSlot(g, rdram, ctx, runtime, item, 0x38u, {});
        const uint32_t current = g.ld32(obj + 0x260u);
        setReg(ctx, 6, current);
        if (current == item)
            callSlot(g, rdram, ctx, runtime, current, 0xB0u, {1u});
    }
    call(rdram, ctx, runtime, 0x1C3CD0u, {obj});
    if (g.ld32(obj + 0x274u) != 0)
        call(rdram, ctx, runtime, 0x1AF310u, {obj});
    g.st32(g.ld32(obj + 0x44u) + 0x158u, obj);
    const uint32_t result = call(rdram, ctx, runtime, 0x1AF240u, {obj});
    const uint32_t state = g.ld32(obj + 0x44u);
    setReg(ctx, 3, state);
    g.st32(state + 0x154u, result);
    retVoid(ctx);
}
