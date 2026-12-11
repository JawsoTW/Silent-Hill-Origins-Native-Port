// 0x1A5BB8 PlaceOnFloor_1A5BB8(obj, tri, pos): finds the cell under pos with the grid's method +0x18 (grid +0x14:
// self, pos, grid) into +0xC; with none, the state is "lost" (+0x20 = 1, +0x24 = +0x28 = 0). Otherwise keeps pos at
// +0x70 and, with a triangle, its centre (sum of the three corners at +4, +0x10, +0x1C, times 1/3) at +0x60 and
// the floor found by the object's method +0x30 (self, tri, 0) at +8. No floor is "lost" too; a floor gives +0x20 = 0,
// +0x28 = 1, floor +0xC = floor +8 + 0x1A9368(obj+0x2C, *floor, cell), and the floor goes to the tracker's method
// +0x20 (tracker +0x18: self, floor, tracker). Returns 1 on the lost paths.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// Calls method `slot` of a helper whose table pointer is its first word: (self, value, helper).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A5BB8, PlaceOnFloor_1A5BB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tri = arg(ctx, 1), pos = arg(ctx, 2);
    Frame f(ctx, 0x80);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x70u), q[0]);
        g.st64(f.at(0x78u), q[1]);
        g.st64(f.at(0x60u), q[2]);
        g.st64(f.at(0x68u), q[3]);
        g.st64(f.at(0x50u), q[4]);
        g.st64(f.at(0x58u), q[5]);
        g.st64(f.at(0x40u), reg64(ctx, 31));
    }
    auto helperMethod = [&](uint32_t helper, uint32_t slot, uint32_t value)
    {
        const uint32_t table = g.ld32(helper);
        const uint32_t self = helper + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + slot))));
        return call(rdram, ctx, runtime, g.ld32(table + slot + 4u), {self, value, helper});
    };
    auto lost = [&]()
    {
        g.st32(obj + 0x24u, 0);
        g.st32(obj + 0x20u, 1);
        g.st32(obj + 0x28u, 0);
        setReg(ctx, 2, 1);
    };
    auto copy3 = [&](uint32_t to, uint32_t from) { for (uint32_t k = 0; k < 12; k += 4) g.st32(to + k, g.ld32(from + k)); };
    const uint32_t cell = helperMethod(g.ld32(obj + 0x14u), 0x18u, pos);
    g.st32(obj + 0xCu, cell);
    if (cell == 0)
    {
        lost();
        retVoid(ctx);
        return;
    }
    copy3(obj + 0x70u, pos);
    if (tri != 0)
    {
        // The centre goes through stack temporaries as the game does: sp+0x30 sums, then sp+0x20, sp+0x10 and sp+0.
        const uint32_t t30 = f.at(0x30u), t20 = f.at(0x20u), t10 = f.at(0x10u), t0 = f.at(0);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t30 + k, FPU_ADD_S(g.ldf(tri + 4u + k), g.ldf(tri + 0x10u + k)));
        copy3(t20, t30);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t30 + k, FPU_ADD_S(g.ldf(t20 + k), g.ldf(tri + 0x1Cu + k)));
        copy3(t10, t30);
        const float third = asFloat(0x3EAAAA3Bu);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t30 + k, FPU_MUL_S(g.ldf(t10 + k), third));
        copy3(t0, t30);
        copy3(obj + 0x60u, t0);
    }
    g.st32(obj + 8u, 0);
    if (tri != 0)
    {
        const uint32_t table = g.ld32(obj + 0x50u);
        const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x30u))));
        g.st32(obj + 8u, call(rdram, ctx, runtime, g.ld32(table + 0x34u), {self, tri, 0}));
    }
    const uint32_t floor = g.ld32(obj + 8u);
    if (floor == 0)
    {
        g.st32(obj + 0x28u, 0);
        g.st32(obj + 0x20u, 1);
        g.st32(obj + 0x24u, 0);
        setReg(ctx, 2, 1);
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x20u, 0);
    g.st32(obj + 0x28u, 1);
    call(rdram, ctx, runtime, 0x1A9368u, {obj + 0x2Cu, g.ld32(floor), g.ld32(obj + 0xCu)});
    const uint32_t found = g.ld32(obj + 8u);
    g.stf(found + 0xCu, FPU_ADD_S(g.ldf(found + 8u), ctx->f[0]));
    helperMethod(g.ld32(obj + 0x18u), 0x20u, g.ld32(obj + 8u));
    retVoid(ctx);
}
