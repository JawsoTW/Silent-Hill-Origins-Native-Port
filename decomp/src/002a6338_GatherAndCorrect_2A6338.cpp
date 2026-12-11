// 0x2A6338 GatherAndCorrect_2A6338(out, block, a, b, c, d, e; f12 dt): copies the out head (12 bytes: the
// array, 16 bytes a row, and its count) and the 0x88-byte block (B) to the stack, and the five other heads. Clears
// out's rows. For each group i (B +0x7C of them; B +0x40 the rows per group) and each of its rows: the row named
// by the next index (from B +0x28 on) of out gets AddRowsTimesVector6 (0x2A61C0) of the next 0x60-byte entry (from
// B +0) and e's +i * 0x20, then that entry goes through ScaleRotateMatrixBlock (0x2A5EE8) with d's +i * 0x30. Then
// each out word -= (b - a * c / dt) / dt (the same place in a, b and c; 1 / dt taken once).
// \nPS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2A6338, GatherAndCorrect_2A6338, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1D0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    const uint32_t heads = at(0x00), B = at(0x10);
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t x, uint32_t y) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y)));
        return static_cast<uint32_t>(ctx->lo);
    };
    const uint32_t block = arg(ctx, 1);
    setReg(ctx, 12, B); // t4: the game saves the whole register (sq) around the calls below
    uint64_t t4[2];
    std::memcpy(t4, &ctx->r[12], 16);
    g.st32(at(0xF0), heads);
    g.st64(heads, g.ldu64(arg(ctx, 0)));
    g.st32(heads + 8, g.ld32(arg(ctx, 0) + 8));
    // (the game's copy goes 32 bytes at a time, with ld when block is 8-aligned, ldl / ldr if not)
    g.st32(at(0x108), at(0xA0));
    g.st32(at(0x10C), at(0xB0));
    g.st32(at(0xFC), at(0xC0));
    g.st32(at(0x100), at(0xD0));
    g.st32(at(0x104), at(0xE0));
    for (uint32_t o = 0; o < 0x88; o += 8)
        g.st64(B + o, g.ldu64(block + o));
    const int argOf[5] = {2, 3, 4, 5, 6};
    for (uint32_t k = 0; k < 5; ++k)
    {
        const uint32_t from = arg(ctx, argOf[k]);
        g.st64(at(0xA0 + 0x10 * k), g.ldu64(from));
        g.st32(at(0xA8 + 0x10 * k), g.ld32(from + 8));
    }
    ctx->f[0] = 1.0f;
    const float invDt = FPU_DIV_S(1.0f, ctx->f[12]);
    g.st32(at(0xF4), g.ld32(B));
    const uint32_t outCount = g.ld32(g.ld32(at(0xF0)) + 4);
    g.st32(at(0xF8), g.ld32(B + 0x28));
    if (outCount != 0)
    {
        const uint32_t rows = g.ld32(g.ld32(at(0xF0)));
        uint32_t i = 0;
        do
        {
            for (uint32_t k = 0; k < 0x10; k += 4)
                g.st32(rows + 0x10 * i + k, 0);
            ++i;
        } while (i != outCount);
    }

    // the groups: each row of group i adds an entry times e's +i * 0x20 into the row its index names
    const uint32_t groups = g.ld32(B + 0x7C);
    if (groups != 0)
    {
        uint32_t i = 0, entryOffset = 0;
        do
        {
            uint32_t done = 0;
            if (g.ld32(g.ld32(B + 0x40) + 4 * i) != 0)
            {
                const uint32_t dOffset = mult(i, 0x30);
                const uint32_t eRow = g.ld32(g.ld32(at(0x104))) + 32 * i;
                uint32_t index = g.ld32(at(0xF8));
                uint32_t entry = entryOffset + g.ld32(at(0xF4));
                do
                {
                    const uint32_t target = g.ld32(g.ld32(at(0xF0))) + (g.ld32(index) << 4);
                    index += 4;
                    std::memcpy(&ctx->r[12], t4, 16);
                    g.st64(at(0x110), t4[0]);
                    g.st64(at(0x118), t4[1]);
                    call(rdram, ctx, runtime, 0x2A61C0u, {target, entry, eRow});
                    entryOffset += 0x60;
                    ++done;
                    call(rdram, ctx, runtime, 0x2A5EE8u, {entry, g.ld32(g.ld32(at(0x100))) + dOffset});
                    entry += 0x60;
                    uint64_t back[2] = {g.ld64(at(0x110)), g.ld64(at(0x118))};
                    std::memcpy(&ctx->r[12], back, 16);
                } while (done != g.ld32(g.ld32(B + 0x40) + 4 * i));
            }
            g.st32(at(0xF8), g.ld32(at(0xF8)) + (g.ld32(g.ld32(B + 0x40) + 4 * i) << 2));
            ++i;
        } while (i != g.ld32(B + 0x7C));
    }

    // each out word -= (b - a * c / dt) / dt
    const uint32_t heads2 = g.ld32(at(0xF0));
    const uint32_t count = g.ld32(heads2 + 4);
    if (count != 0)
    {
        const uint32_t c = g.ld32(g.ld32(at(0xFC))), a = g.ld32(g.ld32(at(0x108))), b = g.ld32(g.ld32(at(0x10C)));
        const uint32_t out = g.ld32(heads2);
        for (uint32_t k = 0; k != count; ++k)
            for (uint32_t j = 0; j < 0x10; j += 4)
            {
                const uint32_t o = 0x10 * k + j;
                const float ac = FPU_MUL_S(FPU_MUL_S(g.ldf(a + o), g.ldf(c + o)), invDt);
                const float fix = FPU_MUL_S(FPU_SUB_S(g.ldf(b + o), ac), invDt);
                g.stf(out + o, FPU_SUB_S(g.ldf(out + o), fix));
                // f0 as the game leaves it: with one row (done on its own) a * c / dt, else the last fix
                ctx->f[0] = count == 1 ? ac : fix;
            }
    }
    retVoid(ctx);
}
