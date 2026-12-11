// 0x303A88 SetupBatchRecord (pool, rec, desc): rec (0x28 bytes) is cleared; a count desc +0x2C over 0x20 (error 0x29), a desc +0x20 over 0x20 (0x28)
// or a count not under the current table's limit (0x730FC8 + the offset at 0x6B4190, its +0x38; error 0x2A) are
// reported (0x24A120 / 0x24A068) and give 0; else rec +4 = count, +8 = pool +8 + limit * 0x28 + pool +4 * 0x80 (count
// words set to -1 there), +0 = desc, +0x1C = the three cleared words at pool +8 + limit * 0xA8 + pool +4 * 12, +0x20 =
// +0x24 = 0, pool +4 grows by one and 1 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x303A88, SetupBatchRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t pool = arg(ctx, 0), rec = arg(ctx, 1), desc = arg(ctx, 2);
    const uint32_t table = 0x730FC8u;
    const uint32_t count = g.ld32(desc + 0x2C);
    jal(rdram, ctx, runtime, 0x3124F4u, {rec, 0, 0x28});
    bool ok = true;
    auto report = [&](uint32_t at, uint32_t code) {
        g.st32(at, 1);
        g.st32(at + 4, jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {at});
        ok = false;
    };
    if (!(count < 0x21))
        report(frame.at(0), 0x29);
    if (!(g.ld32(desc + 0x20) < 0x21))
        report(frame.at(0x10), 0x28);
    if (!(count < g.ld32(g.ld32(0x6B4190u) + table + 0x38)))
        report(frame.at(0x20), 0x2A);
    if (!ok)
    {
        ret(ctx, 0);
        return;
    }
    // the game reads the table offset gp-relative here (gp - 0x6EE0 = 0x6B4190)
    const uint32_t limit = g.ld32(g.ld32(reg(ctx, 28) - 0x6EE0u) + table + 0x38);
    const uint32_t base = g.ld32(pool + 8), used = g.ld32(pool + 4);
    g.st32(rec + 4, count);
    uint32_t at = base + limit * 0x28 + (used << 7);
    g.st32(rec + 8, at);
    if (g.ld32(rec + 4) != 0)
    {
        uint64_t k = 0;
        do
        {
            g.st32(at, 0xFFFFFFFFu);
            ++k;
            at += 4;
        } while (k < sext(g.ld32(rec + 4)));
    }
    const uint32_t limit2 = g.ld32(g.ld32(0x6B4190u) + table + 0x38);
    const uint32_t words = g.ld32(pool + 8) + limit2 * 0x28 + (limit2 << 7) + g.ld32(pool + 4) * 12;
    g.st32(words, 0);
    g.st32(words + 4, 0);
    g.st32(words + 8, 0);
    g.st32(rec, desc);
    g.st32(rec + 0x1C, words);
    g.st32(rec + 0x20, 0);
    g.st32(rec + 0x24, 0);
    g.st32(pool + 4, g.ld32(pool + 4) + 1);
    ret(ctx, 1);
}
