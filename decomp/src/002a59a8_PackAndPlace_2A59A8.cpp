// 0x2A59A8 PackCollisionItemsAndPlace(obj, ends, setup): copies the 0x10C-byte setup block to the stack (P). With no
// items (P +0xB0) it only clears obj +0x18. Otherwise: copies of ends +0 / +0xC, obj +0xC and P +0x88 / +0x94 (12
// bytes each); the table GetTable680388 (0x297330) gets QueryFlagOrCall (0x297708) twice around bit 0x40 set and
// StreamAttachFile (0x297618) with 0x335D80; each item's 16 bytes go from P +0xAC to obj +0xC and obj +0 is
// cleared the same length; then CompareVectorArrays (0x2A4398), BestPickSearch (0x2A4648; its f0 to gp-0x7050),
// PackItemsIntoPages (0x2A4AF0: a local block, 0x70000000, P) and the placing at 0x2A53C0 with all of it.
#include "ps2x_decomp.h"
#include "ps2x_work_12409.h" // port 12409

PS2X_DECOMP(0x2A59A8, PackCollisionItemsAndPlace, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ends = arg(ctx, 1), setup = arg(ctx, 2), gp = reg(ctx, 28);
    const Frame frame(ctx, 0x2A0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // the setup block, P (0x10C bytes: the game copies 32 at a time, with ld when setup is 8-aligned, ldl / ldr if not)
    const uint32_t P = at(0x50);
    for (uint32_t o = 0; o < 0x108; o += 8)
        g.st64(P + o, g.ldu64(setup + o));
    g.st32(P + 0x108, g.ld32(setup + 0x108));
    auto copy12 = [&](uint32_t to, uint32_t from) {
        g.st64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    const uint32_t items = g.ld32(P + 0xB0);
    if (items == 0)
    {
        g.st32(obj + 0x18, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t endA = at(0x190), endB = at(0x1A0), place = at(0x160), lowA = at(0x170), lowB = at(0x180);
    const uint32_t pick = at(0x1D0), packed = at(0x1B0);
    copy12(lowA, P + 0x88);
    copy12(lowB, P + 0x94);
    g.st32(at(0x1E8), obj + 0x18);
    copy12(place, obj + 0xC);
    g.st32(at(0x1E4), P + 0xA0);
    copy12(endA, ends);
    g.st32(at(0x1E0), P + 0x10);
    copy12(endB, ends + 0xC);
    g.st32(at(0x1D8), P + 0x40);
    uint32_t table = call(rdram, ctx, runtime, 0x297330u, {0});
    g.st32(at(0x1EC), P + 0x64);
    g.st32(at(0x1F0), P + 0x70);
    setReg(ctx, 9, P + 0x64); // t1: the game builds the +0x1EC word there
    call(rdram, ctx, runtime, 0x297708u, {table, 0, 0});
    table = call(rdram, ctx, runtime, 0x297330u, {0});
    const uint32_t flags = g.ld32(table) | 0x40;
    g.st32(table, flags);
    table = call(rdram, ctx, runtime, 0x297330u, {0});
    call(rdram, ctx, runtime, 0x297618u, {table, 0x335D80u});
    table = call(rdram, ctx, runtime, 0x297330u, {0});
    call(rdram, ctx, runtime, 0x297708u, {table, 0, 0});
    g.st32(at(0x1DC), pick + 4);

    // each item: 16 bytes from P +0xAC to obj +0xC (the copy at the stack's +0x160), and obj +0 cleared to match
    const uint32_t to = g.ld32(place), cleared = g.ld32(obj), from = g.ld32(P + 0xAC);
    uint32_t done = 0;
    do
    {
        const uint32_t o = 0x10 * done;
        for (uint32_t k = 0; k < 0x10; k += 4)
            g.st32(to + o + k, g.ld32(from + o + k));
        for (uint32_t k = 0; k < 0x10; k += 4)
            g.st32(cleared + o + k, 0);
        ++done;
    } while (done != items);

    // t1-t3 as the game's copy loop leaves them (four at a time, so with fewer than 4 items they are what they were)
    if (items >= 4)
    {
        setReg(ctx, 9, from + 0x10 * items);
        setReg(ctx, 10, from + 0x10 * items);
        setReg(ctx, 11, to + 0x10 * items);
    }
    else
        setReg(ctx, 9, cleared);
    call(rdram, ctx, runtime, 0x2A4398u, {endA, endB, obj, lowA, lowB});
    ctx->f[12] = g.ldf(P + 0xFC);
    call(rdram, ctx, runtime, 0x2A4648u, {pick, g.ld32(at(0x1DC)), endA, endB, place});
    g.stf(gp - 0x7050, ctx->f[0]);
    const uint32_t pages12409 = ps2x_work_12409::setUpCollisionWorkBlock(rdram, ctx, runtime); // port 12409 (was the scratchpad 0x70000000)
    call(rdram, ctx, runtime, 0x2A4AF0u, {packed, pages12409, P});
    g.st32(at(0x00), g.ld32(at(0x1E0)));
    g.st32(at(0x08), g.ld32(at(0x1D8)));
    g.st32(at(0x18), g.ld32(at(0x1EC)));
    g.st32(at(0x10), packed);
    g.st32(at(0x20), g.ld32(at(0x1F0)));
    g.st32(at(0x28), g.ld32(at(0x1D0)));
    g.st32(at(0x30), g.ld32(at(0x1D4)));
    g.st32(at(0x38), g.ld32(P + 0x104));
    g.st32(at(0x40), g.ld32(P + 0x108));
    ctx->f[15] = g.ldf(P + 0xF8);
    ctx->f[12] = g.ldf(P + 0xFC);
    ctx->f[13] = g.ldf(P + 0x100);
    ctx->f[14] = g.ldf(P + 0xF4);
    call(rdram, ctx, runtime, 0x2A53C0u, {obj, place, endA, endB, g.ld32(at(0x1E8)), lowA, lowB, g.ld32(at(0x1E4))});
    retVoid(ctx);
}
