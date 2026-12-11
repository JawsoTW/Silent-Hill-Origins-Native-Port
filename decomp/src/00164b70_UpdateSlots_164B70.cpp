// 0x164B70 UpdateSlots_164B70(obj, dt in f12): when ReturnTrue (0x203480) says so, updates each of the obj->+0x6490
// live slots (0x60 slots of 0x6C bytes from +0x3C0C; live: +0 set, +0x30 clear) with UpdateSlot_164728
// (0x164728)(obj, slot, Addr6F8948 (0x1D8030)->+0xC->+4, dt), noting those that end with +0x2C set; then for each
// noted slot calls its callback +0x4C (when set) with (slot, slot->+0x5C) and FinishSlot_164248 (0x164248)(obj,
// slot).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x164B70, UpdateSlots_164B70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x220);
    const uint32_t done = frame.at(0x10); // up to 0x60 slot pointers
    if (call(rdram, ctx, runtime, 0x203480u) == 0)
        return retVoid(ctx);
    uint32_t live = g.ld32(obj + 0x6490);
    const uint32_t holder = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t world = g.ld32(g.ld32(holder + 0xC) + 4);
    uint32_t v0 = holder, count = 0;
    if (live != 0)
    {
        uint32_t slot = obj + 0x3C0C;
        for (int32_t index = 0;;)
        {
            if (g.ld32(slot) != 0 && g.ld32(slot + 0x30) == 0)
            {
                ctx->f[12] = dt;
                call(rdram, ctx, runtime, 0x164728u, {obj, slot, world});
                if (g.ld32(slot + 0x2C) != 0)
                {
                    g.st32(done + count * 4, slot);
                    ++count;
                }
                --live;
            }
            ++index;
            slot += 0x6C;
            v0 = index < 0x60 ? 1u : 0u;
            if (v0 == 0 || live == 0)
                break;
        }
    }
    if (count == 0)
        return ret(ctx, v0);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t slot = g.ld32(done + i * 4);
        if (const uint32_t callback = g.ld32(slot + 0x4C); callback != 0)
            call(rdram, ctx, runtime, callback, {slot, g.ld32(slot + 0x5C)});
        call(rdram, ctx, runtime, 0x164248u, {obj, g.ld32(done + i * 4)});
    }
    ret(ctx, 0u);
}
