// 0x128148 LoadSavedState_128148(enemy): unless it has loaded already (+0x2D10), reads the enemy's saved state:
// the store (FindOrCreate_6B4144_1F48D0 (0x1F48D0)), its node for the class (the name at 0x68CF68,
// FindOrAddByName_1F4F58
// (0x1F4F58)) and the enemy's own node (+0x2C30). The current body position and axes (GetPart40/30/20/10 (0x13C330,
// 0x13C3C0, 0x13C388, 0x13C350)) and three counters (+0x27DC, +0x27F8, +0x2814) are the defaults; the names after it
// at
// 0x68CF6C .. 0x68CF90 read a flag, the position, two axes and +0xD54 (Call1F5340Kind1_1F4D20 (0x1F4D20) /
// Kind5_1F4DA0
// (0x1F4DA0)). The counters are stored back, the third axis is the cross product of the two read, and the rebuilt
// matrix
// (ClearFlags20003_24B650 (0x24B650)) is given to the body (method 0x38 of the vtable +0x74). With the flag set
// +0x2BE0 =
// 0, +0x2BC4 = 1, +0xC1C = 0. Returns 1 once read (else 0, +0x2D10 or the class node, as it stops).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x128148, LoadSavedState_128148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enemy = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    const uint32_t pos = frame.at(0), at = frame.at(0x10), up = frame.at(0x20), right = frame.at(0x30);
    const uint32_t matrix = frame.at(0x40), flag = frame.at(0x80);
    const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
    if (store == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(enemy + 0x2D10) != 0)
    {
        ret(ctx, g.ld32(enemy + 0x2D10));
        return;
    }
    const uint32_t names = 0x68CF68u;
    const uint32_t classNode = call(rdram, ctx, runtime, 0x1F4F58u, {store, g.ld32(names), 1});
    if (classNode == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(enemy + 0x2C30) == 0)
    {
        ret(ctx, classNode);
        return;
    }
    const uint32_t node = call(rdram, ctx, runtime, 0x1F4F58u, {classNode, g.ld32(enemy + 0x2C30), 1});
    if (node == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t body = enemy + 0x40;
    auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(to + i, g.ld32(from + i));
    };
    g.st32(flag, 0);
    copy12(pos, call(rdram, ctx, runtime, 0x13C330u, {body}));
    setReg(ctx, 5, g.ld32(pos + 8)); // a1: left by the copy
    copy12(at, call(rdram, ctx, runtime, 0x13C3C0u, {body}));
    setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(at + 4)) << 32 | g.ld32(at)); // t1 / t2: likewise
    setReg(ctx, 10, g.ld32(at + 8));
    copy12(up, call(rdram, ctx, runtime, 0x13C388u, {body}));
    setReg(ctx, 5, g.ld32(up + 8));
    copy12(right, call(rdram, ctx, runtime, 0x13C350u, {body}));
    const uint32_t counters = frame.at(0x84);
    g.st32(counters + 8, g.ld32(enemy + 0x2814));
    g.st32(counters + 0, g.ld32(enemy + 0x27DC));
    g.st32(counters + 4, g.ld32(enemy + 0x27F8));
    // a3 / t0 / t1 / t2: left by the loads and the copy
    setReg(ctx, 7, g.ld32(enemy + 0x27F8));
    setReg(ctx, 8, g.ld32(enemy + 0x27DC));
    setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(right + 4)) << 32 | g.ld32(right));
    setReg(ctx, 10, g.ld32(right + 8));
    call(rdram, ctx, runtime, 0x1F4D20u, {node, g.ld32(names + 4), flag});
    const uint32_t readTo[7] = {pos, pos + 4, pos + 8, at, at + 4, at + 8, enemy + 0xD54};
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, 0x1F4DA0u, {node, g.ld32(names + 8 + 4 * k), readTo[k]});
    for (uint32_t k = 0; k < 3; ++k)
        call(rdram, ctx, runtime, 0x1F4D20u, {node, g.ld32(names + 0x24 + 4 * k), counters + 4 * k});
    g.st32(enemy + 0x27DC, g.ld32(counters + 0));
    g.st32(enemy + 0x27F8, g.ld32(counters + 4));
    g.st32(enemy + 0x2814, g.ld32(counters + 8));
    // the right axis: at x up
    const float x1 = g.ldf(at + 0), y1 = g.ldf(at + 4), z1 = g.ldf(at + 8);
    const float x2 = g.ldf(up + 0), y2 = g.ldf(up + 4), z2 = g.ldf(up + 8);
    g.stf(right + 0, FPU_SUB_S(FPU_MUL_S(y1, z2), FPU_MUL_S(z1, y2)));
    g.stf(right + 8, FPU_SUB_S(FPU_MUL_S(x1, y2), FPU_MUL_S(y1, x2)));
    g.stf(right + 4, FPU_SUB_S(FPU_MUL_S(z1, x2), FPU_MUL_S(x1, z2)));
    copy12(matrix + 0x10, up);
    copy12(matrix + 0x20, at);
    copy12(matrix + 0x00, right);
    copy12(matrix + 0x30, pos);
    // a1 .. a3 / t3: left by the copies
    setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    setReg(ctx, 6, g.ld32(pos + 8));
    setReg(ctx, 7, g.ld32(at + 8));
    setReg64(ctx, 11, static_cast<uint64_t>(g.ld32(right + 4)) << 32 | g.ld32(right));
    call(rdram, ctx, runtime, 0x24B650u, {matrix});
    const uint32_t vtable = g.ld32(enemy + 0x74);
    const int32_t offset = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 6, method);
    call(rdram, ctx, runtime, method, {body + offset, matrix});
    if (g.ld32(flag) != 0)
    {
        g.st32(enemy + 0x2BE0, 0);
        g.st32(enemy + 0x2BC4, 1);
        g.st32(enemy + 0xC1C, 0);
    }
    ret(ctx, 1); // set in the branch's delay slot either way
}
