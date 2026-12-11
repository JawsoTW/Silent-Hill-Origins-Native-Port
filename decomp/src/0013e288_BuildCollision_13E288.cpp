// 0x13E288 BuildCollision_13E288(obj): makes obj's two collision volumes once (+0x1C4). With the frame at identity
// (the vtable +0x34 slot 0x38 method, GetPart40Matrix10_13C3F8 (0x13C3F8) keeps the matrix) it measures the model's
// box (+0xC4, Call255168With1DE4D8_1DE530 (0x1DE530)): +0x1A0 = its centre, +0x1AC a point above it (y = 2 * centre y
// *
// 0.2) and +0x1B8 the unit direction to it (Vec3Normalize_24EA20 (0x24EA20)); +0xE0 = the half size and +0x140 the
// same
// 4 times as tall. With the matrix back it builds two matrices from the frame (OrthonormalizeMatrixCall_24B6F0
// (0x24B6F0)): +0x100 at the centre and +0x160 raised by the extra height (ClearFlags20003_24B650 (0x24B650)), then
// for
// each a collision shape (CreateObject54_2D6FB0 (0x2D6FB0), ConstructWithVtable6AE300_2A81F8 (0x2A81F8) with the
// size,
// CreateObject34_2D6DC0 (0x2D6DC0), DestroyUnlessField50_2D7000 (0x2D7000); owner obj + 0x44, matrix,
// CallEntryIfBitSet_2ABC18 (0x2ABC18)) joined to the collision world at 0x338BC4 (Add_1995E8 (0x1995E8) with the
// owner's ids, TakeFreeNode_198C60 (0x198C60), SetItemFlag2ACEE0_2ACEE0 (0x2ACEE0) 1 / 4, Register2AD1F8_2D6C00
// (0x2D6C00) when it has +0x24). Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13E288, BuildCollision_13E288, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1C4) != 0)
    {
        ret(ctx, g.ld32(obj + 0x1C4));
        return;
    }
    const Frame frame(ctx, 0x140);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10), kept = frame.at(0x20), identity = frame.at(0x60);
    call(rdram, ctx, runtime, 0x13C3F8u, {obj, kept});
    // an identity matrix at the kept position
    g.st32(identity + 0xC, g.ld32(identity + 0xC) | 0x20003u);
    for (uint32_t o : {0x30u, 0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(identity + o, 0.0f);
    for (uint32_t o : {0x0u, 0x28u, 0x14u})
        g.stf(identity + o, 1.0f);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    copy3(identity + 0x30, kept + 0x30);
    const uint32_t vtablePlace = g.ld32(obj + 0x34);
    const int32_t deltaPlace = static_cast<int16_t>(g.ld16(vtablePlace + 0x38));
    const uint32_t methodPlace = g.ld32(vtablePlace + 0x3C);
    setReg(ctx, 2, vtablePlace);
    setReg(ctx, 3, methodPlace);
    call(rdram, ctx, runtime, methodPlace, {obj + deltaPlace, identity});
    call(rdram, ctx, runtime, 0x1DE530u, {g.ld32(obj + 0xC4), lo, hi});
    const float kHalf = 0.5f;
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(obj + 0x1A0 + o, FPU_MUL_S(FPU_ADD_S(g.ldf(lo + o), g.ldf(hi + o)), kHalf));
    copy3(obj + 0x1AC, obj + 0x1A0);
    setReg64(ctx, 6, g.ld64(obj + 0x1A0)); // a2: left by the copy
    const float cy = g.ldf(obj + 0x1A4);
    const float aboveY = FPU_MUL_S(FPU_ADD_S(g.ldf(obj + 0x1B0), cy), asFloat(0x3E4CCCCDu)); // 0.2
    g.stf(obj + 0x1B0, aboveY);
    g.stf(obj + 0x1BC, FPU_SUB_S(aboveY, cy));
    g.stf(obj + 0x1B8, FPU_SUB_S(g.ldf(obj + 0x1AC), g.ldf(obj + 0x1A0)));
    g.stf(obj + 0x1C0, FPU_SUB_S(g.ldf(obj + 0x1B4), g.ldf(obj + 0x1A8)));
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x1B8, obj + 0x1B8});
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(obj + 0xE0 + o, FPU_MUL_S(FPU_SUB_S(g.ldf(hi + o), g.ldf(lo + o)), kHalf));
    copy3(obj + 0x140, obj + 0xE0);
    setReg64(ctx, 6, g.ld64(obj + 0xE0)); // a2: left by the copy
    g.stf(obj + 0x144, FPU_MUL_S(g.ldf(obj + 0x144), 4.0f));
    const uint32_t vtableBack = g.ld32(obj + 0x34);
    const int32_t deltaBack = static_cast<int16_t>(g.ld16(vtableBack + 0x38));
    const uint32_t methodBack = g.ld32(vtableBack + 0x3C);
    setReg(ctx, 3, vtableBack);
    setReg(ctx, 2, methodBack);
    call(rdram, ctx, runtime, methodBack, {obj + deltaBack, kept});
    const uint32_t centre = obj + 0x100, raised = obj + 0x160;
    call(rdram, ctx, runtime, 0x24B6F0u, {centre, g.ld32(obj + 0x40) + 0x10});
    for (uint32_t o = 0; o < 0x40; o += 4)
        g.st32(raised + o, g.ld32(centre + o));
    copy3(centre + 0x30, obj + 0x1A0);
    setReg64(ctx, 5, g.ld64(obj + 0x1A0)); // a1 / a2: left by the copy
    setReg(ctx, 6, g.ld32(obj + 0x1A8));
    call(rdram, ctx, runtime, 0x24B650u, {centre});
    copy3(raised + 0x30, obj + 0x1A0);
    setReg(ctx, 5, g.ld32(obj + 0x1A8)); // a1: left by the copy
    g.stf(raised + 0x34, FPU_ADD_S(g.ldf(raised + 0x34), FPU_SUB_S(g.ldf(obj + 0x144), g.ldf(obj + 0xE4))));
    call(rdram, ctx, runtime, 0x24B650u, {raised});
    const uint32_t world = g.ld32(0x338BC4u);
    const uint32_t owner = obj + 0x44;
    // a collision shape at obj + at (shape +4: object, +8 part, +0xC entry; +0x10 the size before it)
    auto makeShape = [&](uint32_t at, uint32_t size, uint32_t matrix) {
        const uint32_t made = call(rdram, ctx, runtime, 0x2D6FB0u);
        g.st32(obj + at + 4, made);
        g.st32(obj + at, g.ld32(made));
        call(rdram, ctx, runtime, 0x2A81F8u, {g.ld32(made), size});
        const uint32_t part = call(rdram, ctx, runtime, 0x2D6DC0u, {g.ld32(obj + at + 4)});
        g.st32(obj + at + 8, part);
        call(rdram, ctx, runtime, 0x2D7000u, {g.ld32(obj + at + 4)});
        g.st32(obj + at + 0xC, g.ld32(obj + at + 8));
        g.st32(g.ld32(obj + at + 8) + 0x28, owner);
        g.st32(g.ld32(g.ld32(obj + at + 8) + 0x10) + 8, matrix);
        call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + at + 8), 0});
    };
    makeShape(0xEC, obj + 0xE0, centre);
    makeShape(0x14C, obj + 0x140, raised);
    // joins shape (its entry at +0xC) to the world
    auto join = [&](uint32_t at, uint32_t id, uint32_t flag) {
        const uint32_t entry = g.ld32(obj + at + 0xC);
        call(rdram, ctx, runtime, 0x1995E8u, {world, id, entry, 0xFFFFFFFFu, 1});
        call(rdram, ctx, runtime, 0x198C60u, {world, g.ld32(obj + at + 0xC), owner});
        const uint32_t again = g.ld32(obj + at + 0xC);
        call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(again + 0x24), again, flag});
        if (g.ld32(g.ld32(obj + at + 8) + 0x24) != 0)
            call(rdram, ctx, runtime, 0x2D6C00u, {g.ld32(obj + at + 8)});
    };
    const uint32_t infoA = g.ld32(g.ld32(obj + 0xC) + 0x7C);
    join(0xEC, infoA != 0 ? g.ld32(infoA + 4) : 0u, 1);
    const uint32_t infoB = g.ld32(g.ld32(obj + 0xC) + 0x7C);
    join(0x14C, infoB != 0 ? g.ld32(infoB + 0) : 0u, 4);
    g.st32(obj + 0x1C4, 1);
    ret(ctx, 1);
}
