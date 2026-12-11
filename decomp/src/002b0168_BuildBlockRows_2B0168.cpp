// 0x2B0168 BuildBlockRows_2B0168(solver, jointRows, contactRows, bodyIds, forces, bodies, inertia, velocities,
// stack: flags, blocks, gravity; f12 jointStep, f13 contactStep): the lists (+0 array, +4 count) bodyIds and
// contactRows start empty; forces .. velocities and flags point at the array pointers (32-byte force and velocity
// entries, 0x30-byte bodies: +0xC inverse mass, +0 a 3x3 inverse inertia, rows 16 bytes apart, +0x2C a scalar one;
// 64-byte world inertia matrices; flag words). For each block (0x28 bytes, blocks +0x10, count +4) without bit 1
// or 2 in +0x18: each part of each of its bodies (+0 / +0xC; parts +0x10, 12 bytes each, count +0xC) takes the
// next body id (part +0x20), its body index (+4) is listed, and its force gets gravity times the inverse mass plus
// the velocity times -(inverse mass * part +0x14); the torque gets -(part +0x18) times the angular velocity
// carried through I inv(body) I (flag bit 2: I the world matrix) or times the scalar. Then a stream entry (+0x14,
// PushStreamEntry_2BDDF8), the rows of the block's joints (+8 / +0x10) and of each body's own (+0x18 / +0x14),
// each listed at +0xC (BuildJointRows_2BA738, rate 0, step jointStep), those of each contact with points (+4 list
// by +0xDC, +0xAC points: solver +0x108 listed in contactRows, +0xB0 in jointRows; BuildContactRows_2B9620 with
// contactStep), and AdvanceStream_2BDE50. v0 = 0x28 (0 without blocks), as the game leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B0168, BuildBlockRows_2B0168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t solver = arg(ctx, 0), jointRows = arg(ctx, 1), contactRows = arg(ctx, 2), bodyIds = arg(ctx, 3);
    const float jointStep = farg(ctx, 0), contactStep = farg(ctx, 1);
    const Frame frame(ctx, 0xF0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    g.st32(at(0x20), contactRows);
    g.st32(bodyIds + 4, 0);
    g.st32(g.ld32(at(0x20)) + 4, 0);
    g.st32(at(0x24), reg(ctx, 8));
    g.st32(at(0x28), reg(ctx, 9));
    g.st32(at(0x2C), reg(ctx, 10));
    g.st32(at(0x30), reg(ctx, 11));
    const uint32_t blocks = g.ld32(at(0xF8)), gravity = g.ld32(at(0x100));
    auto push = [&](uint32_t list, uint32_t v) {
        const uint32_t n = g.ld32(list + 4);
        g.st32(g.ld32(list) + 4 * n, v);
        g.st32(list + 4, n + 1);
        return n + 1;
    };
    auto jointRowsOf = [&](uint32_t joint) {
        const uint32_t n = push(jointRows, joint + 0xC);
        ctx->f[12] = 0.0f;
        ctx->f[13] = jointStep;
        call(rdram, ctx, runtime, 0x2BA738u, {solver, joint, g.ld32(jointRows), n});
    };
    if (g.ld32(blocks + 4) != 0)
    {
        uint32_t b = 0;
        do
        {
            const uint32_t block = g.ld32(blocks + 0x10) + 0x28 * b;
            g.st32(at(0x34), ++b);
            if (g.ld32(block + 0x18) & 3)
                continue;
            for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
            {
                const uint32_t body = g.ld32(g.ld32(block) + 4 * i);
                for (uint32_t k = 0; k < g.ld16(body + 0xC); ++k)
                {
                    const uint32_t part = g.ld32(g.ld32(body + 0x10) + 0xC * k + 4);
                    g.st16(part + 0x20, g.ld16(bodyIds + 4));
                    const uint32_t idx = g.ld32(part + 4);
                    const uint32_t force = g.ld32(g.ld32(at(0x24))) + 32 * idx;
                    push(bodyIds, idx);
                    const uint32_t vel = g.ld32(g.ld32(at(0x30))) + 32 * idx;
                    const uint32_t prm = g.ld32(g.ld32(at(0x28))) + 0x30 * idx;
                    // the force: gravity / inverse mass, then the velocity damped by part +0x14
                    float fx = g.ldf(force), fy = g.ldf(force + 4), fz = g.ldf(force + 8);
                    fx = FPU_ADD_S(fx, FPU_MUL_S(g.ldf(gravity), g.ldf(prm + 0xC)));
                    g.stf(force, fx);
                    fy = FPU_ADD_S(fy, FPU_MUL_S(g.ldf(gravity + 4), g.ldf(prm + 0xC)));
                    g.stf(force + 4, fy);
                    fz = FPU_ADD_S(fz, FPU_MUL_S(g.ldf(gravity + 8), g.ldf(prm + 0xC)));
                    g.stf(force + 8, fz);
                    fx = FPU_ADD_S(fx, FPU_MUL_S(g.ldf(vel), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0xC)), g.ldf(part + 0x14))));
                    g.stf(force, fx);
                    fy = FPU_ADD_S(fy, FPU_MUL_S(g.ldf(vel + 4), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0xC)), g.ldf(part + 0x14))));
                    g.stf(force + 4, fy);
                    fz = FPU_ADD_S(fz, FPU_MUL_S(g.ldf(vel + 8), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0xC)), g.ldf(part + 0x14))));
                    g.stf(force + 8, fz);
                    if (g.ld32(g.ld32(g.ld32(at(0xF0))) + 4 * idx) & 2)
                    {
                        // I inv(body) I w, I the world inertia matrix (rows 16 bytes apart), kept on the stack
                        const uint32_t m = g.ld32(g.ld32(at(0x2C))) + 64 * idx;
                        auto rowTimesW = [&](uint32_t row) {
                            return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(vel + 0x10), g.ldf(row)), FPU_MUL_S(g.ldf(vel + 0x14), g.ldf(row + 4))),
                                             FPU_MUL_S(g.ldf(vel + 0x18), g.ldf(row + 8)));
                        };
                        const float l0 = rowTimesW(m);
                        g.stf(at(0), l0);
                        const float l1 = rowTimesW(m + 0x10);
                        g.stf(at(4), l1);
                        const float l2 = rowTimesW(m + 0x20);
                        g.stf(at(8), l2);
                        float t0 = FPU_MUL_S(g.ldf(prm), l0);
                        g.stf(at(0x10), t0);
                        float t1 = FPU_MUL_S(g.ldf(prm + 4), l0);
                        g.stf(at(0x14), t1);
                        float t2 = FPU_MUL_S(g.ldf(prm + 8), l0);
                        g.stf(at(0x18), t2);
                        const float ls[2] = {l1, l2};
                        for (uint32_t r = 1; r < 3; ++r)
                        {
                            t0 = FPU_ADD_S(t0, FPU_MUL_S(g.ldf(prm + 0x10 * r), ls[r - 1]));
                            g.stf(at(0x10), t0);
                            t1 = FPU_ADD_S(t1, FPU_MUL_S(g.ldf(prm + 0x10 * r + 4), ls[r - 1]));
                            g.stf(at(0x14), t1);
                            t2 = FPU_ADD_S(t2, FPU_MUL_S(g.ldf(prm + 0x10 * r + 8), ls[r - 1]));
                            g.stf(at(0x18), t2);
                        }
                        auto colTimesT = [&](uint32_t col) {
                            return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(t0, g.ldf(m + col)), FPU_MUL_S(t1, g.ldf(m + 0x10 + col))),
                                             FPU_MUL_S(t2, g.ldf(m + 0x20 + col)));
                        };
                        const float u0 = colTimesT(0);
                        g.stf(at(0), u0);
                        g.stf(at(4), colTimesT(4));
                        g.stf(at(8), colTimesT(8));
                        float tx = g.ldf(force + 0x10);
                        const float ty = g.ldf(force + 0x14), tz = g.ldf(force + 0x18);
                        tx = FPU_ADD_S(tx, FPU_MUL_S(u0, FPU_NEG_S(g.ldf(part + 0x18))));
                        g.stf(force + 0x10, tx);
                        g.stf(force + 0x14, FPU_ADD_S(ty, FPU_MUL_S(g.ldf(at(4)), FPU_NEG_S(g.ldf(part + 0x18)))));
                        g.stf(force + 0x18, FPU_ADD_S(tz, FPU_MUL_S(g.ldf(at(8)), FPU_NEG_S(g.ldf(part + 0x18)))));
                    }
                    else
                    {
                        // the scalar inverse inertia
                        const float tx = g.ldf(force + 0x10), ty = g.ldf(force + 0x14), tz = g.ldf(force + 0x18);
                        g.stf(force + 0x10, FPU_ADD_S(tx, FPU_MUL_S(g.ldf(vel + 0x10), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0x2C)), g.ldf(part + 0x18)))));
                        g.stf(force + 0x14, FPU_ADD_S(ty, FPU_MUL_S(g.ldf(vel + 0x14), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0x2C)), g.ldf(part + 0x18)))));
                        g.stf(force + 0x18, FPU_ADD_S(tz, FPU_MUL_S(g.ldf(vel + 0x18), FPU_MUL_S(FPU_NEG_S(g.ldf(prm + 0x2C)), g.ldf(part + 0x18)))));
                    }
                }
            }
            call(rdram, ctx, runtime, 0x2BDDF8u, {solver, g.ld32(block + 0x14)});
            for (uint32_t j = 0; j < g.ld32(block + 0x10); ++j)
                jointRowsOf(g.ld32(g.ld32(block + 8) + 4 * j));
            for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
            {
                const uint32_t body = g.ld32(g.ld32(block) + 4 * i);
                for (uint32_t j = 0; j < g.ld16(body + 0x14); ++j)
                    jointRowsOf(g.ld32(g.ld32(body + 0x18) + 4 * j));
            }
            for (uint32_t c = g.ld32(block + 4); c != 0; c = g.ld32(c + 0xDC))
            {
                if (g.ld32(c + 0xAC) == 0)
                    continue;
                push(g.ld32(at(0x20)), g.ld32(solver + 0x108));
                push(jointRows, g.ld32(c + 0xB0));
                ctx->f[12] = contactStep;
                call(rdram, ctx, runtime, 0x2B9620u, {solver, c, g.ld32(jointRows), g.ld32(c + 0xB0)});
            }
            call(rdram, ctx, runtime, 0x2BDE50u, {solver});
        } while (b != g.ld32(blocks + 4));
        ret(ctx, 0x28); // (the loop's delay slot)
        return;
    }
    ret(ctx, 0);
}
