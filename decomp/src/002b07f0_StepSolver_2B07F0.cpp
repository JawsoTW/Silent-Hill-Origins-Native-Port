// 0x2B07F0 StepSolver_2B07F0(bodies, joints, solver, rows, mixer, constraints, out, blocks, dt f12; stack:
// params, solve, passes, iterate): one solver step. Counts the rows of the blocks (blocks +0x10, +4 of them, 0x28
// each) not flagged 3 (+0x18), resets the solver (Reset2C0F18_2C0F18) and builds the block rows
// (BuildBlockRows_2B0168), sets the solver's limits from params (+0x144 = 200, +0x158 bit 2 of +0x68, +0x124 dt,
// +0x14C, +0x134 = 0) and updates the bodies (UpdateRigidBodies_2B8978). With rows: InitMixer_2C0EB8, adds params
// +0x64 to each of the solver's +0x68 quads at +0x64, scales the rows (ScaleSolverRows_2C1060, 1 / dt), lays them
// out (LayoutSolverRows_2B5D68), calls solve, fills the +0x2C quads (+0x88 = +0x28 x the mixer's +0x88; +0x70,
// +0x7C cleared), calls iterate twice (gp -0x704C = 0 then 1; params +4 / +0x5C then +8 / +0x60 to +0x138 /
// +0x140) with, between them, the joints' rows copied out of the rows' matrix; applies the impulses
// (ApplySolverImpulses_2B53E8) and the vertex pairs (TransformVertexPairs_2B8220). Then always
// IntegrateBodiesPacked_2BE8C8 (dt 1), AddScaledVelocities_2BEC98, for each contact body (bodies +0x54) moving
// into its normal (dot < -2^-126) pushes its velocity out along NormalizeOrUp_2B4830 of it, and clears the listed
// bodies' two vectors (bodies +0x30). v0, f0 and the FPU condition as the game leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B07F0, StepSolver_2B07F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp0 = reg(ctx, 29);
    const uint64_t bodies64 = reg64(ctx, 4), solver64 = reg64(ctx, 6);
    const uint32_t bodies = arg(ctx, 0), solver = arg(ctx, 2), blocks = arg(ctx, 7), gp = reg(ctx, 28);
    const float dt = ctx->f[12];
    const uint32_t params = g.ld32(sp0), solve = g.ld32(sp0 + 8);
    const uint32_t passes = g.ld32(sp0 + 0xC), iterate = g.ld32(sp0 + 0x10);
    const Frame frame(ctx, 0x190);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto local = [&](uint32_t o) { return g.ld32(at(o)); };
    g.st32(at(0x60), arg(ctx, 1));
    g.st32(at(0x64), arg(ctx, 3));
    g.st32(at(0x68), arg(ctx, 4));
    g.st32(at(0x6C), arg(ctx, 5));
    g.st32(at(0x70), arg(ctx, 6));
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    // the rows of the blocks not flagged 3
    uint32_t rowCount = 0;
    for (uint32_t i = 0; i != g.ld32(blocks + 4); ++i)
    {
        const uint32_t block = g.ld32(blocks + 0x10) + 0x28 * i;
        if (!(g.ld32(block + 0x18) & 3))
            rowCount += g.ld32(block + 0x14);
    }
    call(rdram, ctx, runtime, 0x2C0F18u, {solver, local(0x64)});
    g.st32(at(0x90), local(0x64) + 0x3C);
    g.st32(at(0x0), bodies + 0x18);
    g.st32(at(0x10), params + 0x4C);
    g.st32(at(0x8), blocks);
    ctx->f[12] = g.ldf(params);
    ctx->f[13] = dt;
    call(rdram, ctx, runtime, 0x2B0168u,
         {solver, local(0x64) + 0x3C, local(0x60), bodies + 0x58, bodies + 0x30, bodies + 0x20, bodies, bodies + 8});
    g.st32(at(0x8C), solver + 0x118);
    g.st32(at(0x80), solver + 0x10C);
    g.stf(solver + 0x144, 200.0f);
    g.stf(solver + 0x124, g.ldf(params));
    g.st32(solver + 0x158, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(params + 0x68)) >> 2) & 1);
    g.st32(solver + 0x14C, g.ld32(params + 0x58));
    g.st32(at(0x84), local(0x64) + 0x30);
    g.st32(solver + 0x134, 0);
    // the body set passes its parts by value (64-bit words at +0x00.. +0x57)
    auto part64 = [&](uint32_t o) { return g.ldu64(bodies + o); };
    setReg64(ctx, 4, part64(0x30));
    setReg(ctx, 5, solver + 0x118);
    setReg(ctx, 6, solver + 0x10C);
    setReg64(ctx, 7, part64(0x20));
    setReg64(ctx, 8, part64(0x28));
    setReg64(ctx, 9, part64(0x0));
    setReg64(ctx, 10, part64(0x8));
    setReg64(ctx, 11, part64(0x18));
    ctx->f[12] = g.ldf(params);
    call(rdram, ctx, runtime, 0x2B8978u);
    if (rowCount != 0)
    {
        g.st32(at(0x88), solver + 0x34);
        g.st32(at(0x94), solver + 0x40);
        call(rdram, ctx, runtime, 0x2C0EB8u,
             {local(0x6C), local(0x68), g.ld32(solver + 0x108), g.ld32(solver + 0xF4), solver + 0x34});
        g.st32(at(0xA0), solver + 0x4C);
        g.st32(at(0xA8), solver + 0x58);
        const uint32_t quads = g.ld32(solver + 0x68);
        g.st32(solver + 8, g.ld32(solver + 0xF4));
        g.st32(at(0x98), solver + 0x124);
        g.st32(at(0xBC), local(0x68) + 0x94);
        g.st32(at(0x78), local(0x64) + 0x18);
        g.st32(at(0xB8), local(0x68) + 0x88);
        g.st32(at(0xA4), local(0x64) + 0x54);
        g.st32(at(0xB0), solver + 0x70);
        g.st32(at(0x74), local(0x64) + 0xC);
        g.st32(at(0x7C), local(0x64) + 0x24);
        g.st32(at(0xAC), local(0x64) + 0x60);
        g.st32(at(0xB4), solver + 0x7C);
        g.st32(at(0x9C), local(0x64) + 0x48);
        g.st32(at(0xC0), solver + 0xAC);
        // params +0x64 added to every float of the solver's +0x68 quads
        const uint32_t quadsAt = g.ld32(solver + 0x64);
        for (uint32_t i = 0; i != quads; ++i)
            for (uint32_t e = quadsAt + 0x10 * i; e < quadsAt + 0x10 * i + 0x10; e += 4)
                g.stf(e, FPU_ADD_S(g.ldf(e), g.ldf(params + 0x64)));
        g.st32(solver + 0x128, 0);
        g.st32(at(0x0), local(0x8C));
        ctx->f[12] = FPU_DIV_S(1.0f, g.ldf(solver + 0x124));
        call(rdram, ctx, runtime, 0x2C1060u, {solver, local(0x88), local(0x94), local(0xA0), local(0xA8), solver + 0x64,
                                              solver + 0x1C, solver + 0x28});
        call(rdram, ctx, runtime, 0x2B5D68u, {local(0x68), solver, solver + 0xDC, solver + 0xE8});
        setReg(ctx, 2, solve);
        ctx->f[12] = g.ldf(solver + 0x124);
        call(rdram, ctx, runtime, solve,
             {local(0xBC), local(0x68), solver + 0x10, solver + 0x1C, solver + 0x28, local(0x8C), local(0x80)});
        // +0x88 = +0x28 x the mixer's +0x88, per float; +0x70 and +0x7C cleared
        {
            const uint32_t n = g.ld32(solver + 0x2C), clearB = g.ld32(solver + 0x7C), clearA = g.ld32(solver + 0x70);
            const uint32_t a = g.ld32(solver + 0x28), b = g.ld32(solver + 0x88), to = g.ld32(local(0x68) + 0x88);
            for (uint32_t o = 0; o != 0x10 * n; o += 0x10)
            {
                for (uint32_t k = 0; k < 0x10; k += 4)
                    g.stf(to + o + k, FPU_MUL_S(g.ldf(b + o + k), g.ldf(a + o + k)));
                for (uint32_t k = 0; k < 0x10; k += 4)
                    g.st32(clearA + o + k, 0);
                for (uint32_t k = 0; k < 0x10; k += 4)
                    g.st32(clearB + o + k, 0);
            }
        }
        // the first iterate pass
        // (a0 a1 a2 t2 t3, and the stack's +0 / +8 words)
        auto iteratePass = [&](uint32_t a0, uint32_t a1, uint32_t a2, uint32_t t2, uint32_t t3,
                               uint32_t w0, uint32_t w8) {
            g.st32(at(0x20), passes);
            g.st32(at(0x0), w0);
            g.st32(at(0x8), w8);
            g.st32(at(0x18), local(0x98));
            g.st32(at(0x10), solver);
            setReg(ctx, 2, local(0x98));
            setReg(ctx, 3, iterate);
            call(rdram, ctx, runtime, iterate, {a0, a1, a2, local(0x6C), local(0x68), local(0x8C), t2, t3});
        };
        g.st32(solver + 0x138, g.ld32(params + 4));
        g.stf(solver + 0x140, g.ldf(params + 0x5C));
        g.st32(gp - 0x704C, 0);
        iteratePass(local(0x64), local(0x78), local(0xA4), local(0x88), local(0x94), local(0xB8), local(0xB0));
        // the joints' rows out of the rows' matrix: column (index / 4) of the 3 x 4 blocks, per joint
        {
            const uint32_t from = local(0x60), rowsAt = local(0x64);
            const uint64_t head = g.ldu64(rowsAt + 0x18);
            const uint32_t tail = g.ld32(rowsAt + 0x20);
            g.stu64(at(0x30), head);
            g.st32(at(0x38), tail);
            const uint32_t n = g.ld32(from + 4);
            if (n != 0)
            {
                const uint32_t to = g.ld32(local(0x70)), list = g.ld32(from), matrix = local(0x30);
                for (uint32_t i = 0; i != n; ++i)
                {
                    const uint32_t src = ((g.ld32(list + 4 * i) >> 2) << 4) + matrix;
                    for (uint32_t k = 0; k < 4; ++k)
                        g.st32(to + 0x10 * i + 4 * k, g.ld32(src + 0xC * k));
                }
            }
        }
        g.st32(local(0x70) + 4, g.ld32(local(0x60) + 4));
        g.st32(solver + 0x138, g.ld32(params + 8));
        g.stf(solver + 0x140, g.ldf(params + 0x60));
        g.st32(gp - 0x704C, 1);
        setReg(ctx, 12, 1); // t4
        iteratePass(local(0x74), local(0x7C), local(0xAC), local(0xA0), local(0xA8), local(0xBC), local(0xB4));
        g.st32(at(0x0), local(0x64));
        setReg64(ctx, 4, part64(0x48));
        setReg(ctx, 5, local(0x84));
        setReg(ctx, 6, local(0x90));
        setReg(ctx, 7, local(0x9C));
        setReg64(ctx, 8, part64(0x30));
        setReg64(ctx, 9, solver64);
        setReg(ctx, 10, local(0xC0));
        setReg(ctx, 11, local(0x74));
        call(rdram, ctx, runtime, 0x2B53E8u);
        setReg64(ctx, 4, part64(0x40));
        setReg(ctx, 5, local(0x84));
        setReg64(ctx, 6, part64(0x48));
        setReg(ctx, 7, local(0x8C));
        call(rdram, ctx, runtime, 0x2B8220u);
    }
    setReg64(ctx, 4, part64(0x0));
    setReg64(ctx, 5, part64(0x10));
    setReg(ctx, 6, local(0x84));
    setReg64(ctx, 7, part64(0x50));
    setReg64(ctx, 8, part64(0x18));
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x2BE8C8u);
    setReg64(ctx, 4, part64(0x8));
    setReg64(ctx, 5, part64(0x40));
    ctx->f[12] = g.ldf(params);
    call(rdram, ctx, runtime, 0x2BEC98u);
    // contact bodies moving into their normal get pushed back out along it
    if (g.ld32(g.ld32(bodies + 0x54) + 4) != 0)
    {
        const float below = asFloat(0x80800000u), tiny = asFloat(0x00800000u);
        for (uint32_t i = 0; i < g.ld32(g.ld32(bodies + 0x54) + 4); ++i)
        {
            const uint32_t id = g.ld32(g.ld32(g.ld32(bodies + 0x54)) + 4 * i);
            const uint32_t normal = g.ld32(local(0x64) + 0x30) + 0x20 * i, v = (id << 5) + g.ld32(bodies + 0x30);
            const float xy = FPU_ADD_S(FPU_MUL_S(g.ldf(v), g.ldf(normal)), FPU_MUL_S(g.ldf(v + 4), g.ldf(normal + 4)));
            ctx->f[0] = FPU_MUL_S(g.ldf(v + 8), g.ldf(normal + 8));
            const float dot = FPU_ADD_S(xy, ctx->f[0]);
            if (setCC(ctx, FPU_C_LE_S(below, dot)))
                continue;
            call(rdram, ctx, runtime, 0x2B4830u, {at(0x40), v});
            const uint32_t vel = (id << 5) + g.ld32(bodies + 8);
            const uint32_t rec = mult(id, 0x30) + g.ld32(bodies + 0x20);
            const float ux = g.ldf(at(0x40)), uy = g.ldf(at(0x44)), uz = g.ldf(at(0x48));
            const float uvXY = FPU_ADD_S(FPU_MUL_S(ux, g.ldf(vel)), FPU_MUL_S(uy, g.ldf(vel + 4)));
            const float d = FPU_ADD_S(uvXY, FPU_MUL_S(uz, g.ldf(vel + 8)));
            const float q = FPU_ADD_S(FPU_DIV_S(FPU_ADD_S(dot, dot), g.ldf(rec + 0xC)), FPU_MUL_S(d, d));
            float push;
            if (setCC(ctx, FPU_C_LE_S(q, tiny)))
                push = FPU_SUB_S(0.0f, d);
            else
            {
                push = FPU_SQRT_S(q);
                if (setCC(ctx, FPU_C_LT_S(d, 0.0f)))
                    push = FPU_NEG_S(push);
                push = FPU_SUB_S(push, d);
            }
            const float vx = g.ldf(vel), vy = g.ldf(vel + 4), vz = g.ldf(vel + 8);
            g.stf(vel, FPU_ADD_S(vx, FPU_MUL_S(g.ldf(at(0x40)), push)));
            g.stf(vel + 4, FPU_ADD_S(vy, FPU_MUL_S(g.ldf(at(0x44)), push)));
            ctx->f[0] = FPU_MUL_S(g.ldf(at(0x48)), push);
            g.stf(vel + 8, FPU_ADD_S(vz, ctx->f[0]));
        }
    }
    // clear the listed bodies' two vectors
    g.stu64(at(0x50), part64(0x30));
    const uint32_t list = local(0x54), vectors = local(0x50);
    uint32_t v0 = g.ld32(list + 4);
    if (v0 != 0)
    {
        uint32_t i = 0;
        do
        {
            v0 = (g.ld32(g.ld32(list) + 4 * i) << 5) + vectors;
            for (const uint32_t o : {0x8u, 0x4u, 0x0u, 0x14u, 0x18u, 0x10u})
                g.st32(v0 + o, 0);
        } while (++i != g.ld32(list + 4));
    }
    ret(ctx, v0);
}
