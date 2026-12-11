// 0x2B7160 InsertGridObject (grid, id, box): stores object id's box grown by the grid's margin (+0xC014) as its 32-byte record (+0 high
// corner, +0x10 low corner, at grid + id * 32), registers it (0x2B6A08 (grid, record, id)) and, when it lies inside the grid's
// bounds (+0x7FE0 high, +0x7FF0 low), walks down the cell tree from node 0 (0x2B65A0 (child box, record, cell box) picks the
// child that holds it; 20-byte nodes at +0x9820 hold a halfword per child, 0x8000 marking a leaf) and files it with
// 0x2B7A70 (grid, id, node, child, cell box); 0xFFFF as the child when it does not fit. Returns grid
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B7160, InsertGridObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    const uint64_t grid64 = reg64(ctx, 4);
    const uint32_t grid = static_cast<uint32_t>(grid64), id = arg(ctx, 1) & 0xFFFF, box = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const auto copy16 = [&](uint32_t to, uint32_t from) { // lq / sq: 16-byte aligned
        from &= ~15u;
        to &= ~15u;
        for (uint32_t i = 0; i < 16; i += 4)
            g.st32(to + i, g.ld32(from + i));
    };
    const uint32_t rec = grid + id * 32, margin = grid + 0xC014;
    for (uint32_t i = 0; i < 12; i += 4)
        st(rec + 0x10 + i, sub_s(ld(box + 0x10 + i), ld(margin)));
    for (uint32_t i = 0; i < 12; i += 4)
        st(rec + i, add_s(ld(box + i), ld(margin)));
    setReg(ctx, 5, rec);
    setReg(ctx, 6, id);
    jal(rdram, ctx, runtime, 0x2B6A08u);
    copy16(sp + 0x10, grid + 0x7FF0); // the grid's bounds: low corner
    copy16(sp, grid + 0x7FE0);        // and high corner
    uint64_t child = 0xFFFF;
    uint32_t node = 0;
    const bool inside = le_s(ld(sp + 0x10), ld(rec + 0x10)) && le_s(ld(rec), ld(sp)) && le_s(ld(sp + 0x14), ld(rec + 0x14)) &&
                        le_s(ld(rec + 4), ld(sp + 4)) && le_s(ld(sp + 0x18), ld(rec + 0x18)) && le_s(ld(rec + 8), ld(sp + 8));
    if (inside)
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x2B65A0u, {sp + 0x20, rec, sp});
            child = reg64(ctx, 2);
            if (child == 0xFFFF)
                break;
            copy16(sp, sp + 0x20); // the child's box becomes the cell box
            copy16(sp + 0x10, sp + 0x30);
            const uint32_t slot = grid + 0x9820 + static_cast<uint32_t>(child) * 2 + node * 0x14;
            if (g.ld16(slot) & 0x8000)
                break;
            node = g.ld16(slot);
        }
    setReg64(ctx, 4, grid64);
    setReg(ctx, 5, id);
    setReg(ctx, 6, node);
    setReg64(ctx, 7, child);
    setReg(ctx, 8, sp);
    jal(rdram, ctx, runtime, 0x2B7A70u);
    setReg64(ctx, 2, grid64);
    retVoid(ctx);
}
