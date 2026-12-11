// 0x164728 UpdateNode_164728(owner, node, target; f12 = time): the time is scaled by the node's speed (+0x48 getter
// on +0x5C, default 1). A node with an object (+4) gets its matrix (GetNodeMatrix_1643D8; RwFrameTransform 0x2267A0
// on the object's frame), its scale step (Call255168WithClampedScale 0x1DBC78) and its animation advanced
// (Advance_1ED828 on +0x20). One without, on a kind 3 step, builds the points of its shape (+0x38): unless the
// shape is fixed (+0x34), the base matrix (+0x40 getter; used when the +0x58 test clears the flag) times each point's
// matrix (+0x44 getter by the id bytes at shape+2, stride 2; RwMatrixTransform 0x24BE90) gives a position row on the
// stack, and func_15AE10 (0x15AE10)(shape, positions, base matrix or 0) updates it (+0x2C set when shape+0x38 is).
// Then, with +0x10 and the animation player +8 (ReturnTrue 0x203480), the player advances (func_275930,
// func_250BC8, func_1DEDE0 on the object's frame with `target`) and, past its end (+0x20->+4 dropping below what
// it was) unless +0x34 flag 1 is set, it loops (flag 0x10: +0x30 = 1, func_1DBB20 and StepTowards to the old time,
// again) or stops at 0 (+0x2C = 1); the +0xC callback (func_107F58) is told. Returns the last value left in v0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x164728, UpdateNode_164728, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), node = arg(ctx, 1), target = arg(ctx, 2);
    float time = ctx->f[12];
    const Frame frame(ctx, 0x220);
    const uint32_t matrix = frame.at(0), positions = frame.at(0x40), base = frame.at(0xA0), part = frame.at(0xE0);
    const uint32_t combined = frame.at(0x120), speed = frame.at(0x160), useBase = frame.at(0x164);
    const float one = fbits(0x3F800000u);
    const auto copy64 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 0x40; k += 8)
            g.stu64(to + k, g.ldu64(from + k));
    };

    g.stf(speed, one);
    if (const uint32_t getSpeed = g.ld32(node + 0x48); getSpeed != 0)
        call(rdram, ctx, runtime, getSpeed, {speed, g.ld32(node + 0x5C)});
    const uint32_t kind = g.ld8(g.ld32(node + 0x24) + 4 * g.ld8(node + 0x28) + 4);
    const uint32_t object = g.ld32(node + 4);
    // PS2RECOMP-QUIRK: mul.s / c.lt.s go through the recompiler's FPU helpers.
    ctx->f[0] = g.ldf(speed);
    time = mul_s(time, ctx->f[0]);

    if (object != 0)
    {
        if (call(rdram, ctx, runtime, 0x1643D8u, {owner, node, matrix}) != 0) // GetNodeMatrix_1643D8
            call(rdram, ctx, runtime, 0x2267A0u, {g.ld32(object + 4), matrix, 0}); // RwFrameTransform
        ctx->f[12] = time;
        call(rdram, ctx, runtime, 0x1DBC78u, {object}); // Call255168WithClampedScale
        if (const uint32_t animation = g.ld32(node + 0x20); animation != 0)
        {
            ctx->f[12] = time;
            call(rdram, ctx, runtime, 0x1ED828u, {animation}); // Advance_1ED828
        }
    }
    else if (kind == 3)
    {
        // the shape's points
        const uint32_t shape = g.ld32(node + 0x38);
        g.st32(useBase, 1);
        g.stf(matrix + 0x28, one);
        g.stf(matrix, one);
        g.st32(matrix + 0x30, 0);
        g.st32(matrix + 0xC, g.ld32(matrix + 0xC) | 0x20003);
        g.stf(matrix + 0x14, one);
        for (uint32_t off : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.st32(matrix + off, 0);
        uint32_t points = 0;
        if (g.ld32(shape + 0x34) == 0)
        {
            call(rdram, ctx, runtime, g.ld32(node + 0x40), {base, g.ld32(node + 0x5C)});
            if (const uint32_t test = g.ld32(node + 0x58); test != 0)
                call(rdram, ctx, runtime, test, {useBase, g.ld32(node + 0x5C)});
            if (g.ld32(useBase) == 0)
                copy64(matrix, base);
            for (uint32_t i = 0, row = positions; i < g.ld8(shape); ++i, row += 0xC)
            {
                call(rdram, ctx, runtime, g.ld32(node + 0x44), {g.ld8(shape + 2 + 2 * i), part, g.ld32(node + 0x5C)});
                copy64(combined, part);
                setReg64(ctx, 7, g.ldu64(part + 0x20)); // the copy's last words, left in a3 / t0
                setReg64(ctx, 8, g.ldu64(part + 0x28));
                call(rdram, ctx, runtime, 0x24BE90u, {combined, base, 2}); // RwMatrixTransform
                g.stu64(row, g.ldu64(combined + 0x30));
                g.st32(row + 8, g.ld32(combined + 0x38));
            }
            points = positions;
        }
        ctx->f[12] = time;
        call(rdram, ctx, runtime, 0x15AE10u, {shape, points, g.ld32(useBase) != 1 ? matrix : 0});
        if (g.ld32(shape + 0x38) != 0)
            g.st32(node + 0x2C, 1);
    }

    // the animation player
    if (g.ld32(node + 0x10) == 0 || g.ld32(node + 8) == 0)
        return ret(ctx, 0);
    const uint32_t ready = call(rdram, ctx, runtime, 0x203480u, {}); // ReturnTrue
    ctx->f[12] = time;
    if (ready == 0)
        return ret(ctx, 0);
    const float before = g.ldf(g.ld32(g.ld32(node + 8) + 0x20) + 4);
    call(rdram, ctx, runtime, 0x275930u, {g.ld32(g.ld32(node + 8) + 0x20)});
    uint32_t answer = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(node + 8)});
    if (target != 0)
        answer = call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(node + 4) + 4), target});
    const uint32_t flags = g.ld16(node + 0x34);
    const uint32_t clip = g.ld32(g.ld32(node + 8) + 0x20);
    answer = g.ld32(node + 8);
    setReg(ctx, 4, clip);
    setReg(ctx, 5, flags);
    const float now = g.ldf(clip + 4);
    ctx->f[0] = now;
    if ((flags & 1) == 0)
    {
        answer = flags & 0x10;
        if (lt_s(now, before))
        {
            if ((flags & 0x10) != 0)
            {
                g.st32(node + 0x30, 1);
                ctx->f[12] = before;
                call(rdram, ctx, runtime, 0x1DBB20u, {object}); // Call255168Float_1DBAE8
                ctx->f[12] = before;
                call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(node + 8) + 0x20)}); // StepTowards
                answer = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(node + 8)});
                if (target != 0)
                    answer = call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(node + 4) + 4), target});
            }
            else
            {
                ctx->f[12] = 0.0f;
                answer = call(rdram, ctx, runtime, 0x276498u, {}); // StepTowards(clip, 0)
                g.st32(node + 0x2C, 1);
            }
        }
    }
    if (const uint32_t callback = g.ld32(node + 0xC); callback != 0)
        answer = call(rdram, ctx, runtime, 0x107F58u, {callback});
    ret(ctx, answer);
}
