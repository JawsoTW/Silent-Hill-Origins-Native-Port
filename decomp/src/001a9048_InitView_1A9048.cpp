// 0x1A9048 InitView_1A9048(view, owner): +0x14 = owner, +0x10 = 0, +0 = -1; +0x18 = 0x1A9910(0x2023C0(0x20C, 2))
// with its method +0x10/+0x14(0x96); +0x1C = a new 0x194-byte block set up by 0x1A9458; the list at +0x2C (count
// +0x4C) is emptied and gets the owner's method +0x40/+0x44 result when that is not 0. Returns the slot it went to.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9048, InitView_1A9048, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), owner = arg(ctx, 1);
    g.st32(view + 0x14u, owner);
    g.st32(view + 0x10u, 0);
    g.st32(view, 0xFFFFFFFFu);
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x20Cu, 2});
    const uint32_t cam = call(rdram, ctx, runtime, 0x1A9910u, {mem});
    g.st32(view + 0x18u, cam);
    {
        const uint32_t vt = g.ld32(cam);
        const uint32_t fn = g.ld32(vt + 0x14u);
        call(rdram, ctx, runtime, fn, {cam + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))), 0x96u, fn});
    }
    const uint32_t block = call(rdram, ctx, runtime, 0x2023C0u, {0x194u, 2});
    call(rdram, ctx, runtime, 0x1A9458u, {block});
    g.st32(view + 0x1Cu, block);
    g.st32(view + 0x4Cu, 0);
    const uint32_t vt = g.ld32(owner);
    const uint32_t first = call(rdram, ctx, runtime, g.ld32(vt + 0x44u), {owner + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x40u)))});
    if (first == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t n = g.ld32(view + 0x4Cu);
    const uint32_t slot = view + 0x2Cu + n * 4u;
    g.st32(slot, first);
    g.st32(view + 0x4Cu, n + 1u);
    setReg(ctx, 3, n + 1u);
    ret(ctx, slot);
}
