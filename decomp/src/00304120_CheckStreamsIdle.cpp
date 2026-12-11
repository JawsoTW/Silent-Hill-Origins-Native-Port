// 0x304120 CheckStreamsIdle (set): 0x303C60(set); every stream of the set (set->+4 of them, 0x28 bytes each at set->+8, each with a queue at +0x1C)
// must be idle: the current one (+0x28) has nothing queued (else error 0x24), every other one has something queued (else
// 0x22); then 0x303D30(&msg, current) and every queue's head and tail (+0, +4) must be equal (else 0x1C); an error is
// reported (0x24A120(code), then 0x24A068 with {1, that result} on the stack) and 0 returned; else current = 0 and set
#include "decomp_d.h"

PS2X_DECOMP(0x304120, CheckStreamsIdle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t set = arg(ctx, 0), msg = frame.at(0), report = frame.at(0x10);
    g.st32(frame.at(4), 0);
    g.st32(msg, set);
    jal(rdram, ctx, runtime, 0x303C60u);
    auto queueOf = [&](uint32_t k) { return g.ld32(g.ld32(set + 8) + k * 0x28 + 0x1C); };
    uint32_t code = 0;
    if (g.ld32(queueOf(g.ld32(set + 0x28))) != 0)
        code = 0x24;
    else
    {
        const uint32_t n = g.ld32(set + 4);
        for (uint32_t k = 0; k < n && code == 0; ++k)
            if (k != g.ld32(set + 0x28) && g.ld32(queueOf(k)) == 0)
                code = 0x22;
        if (code == 0)
        {
            jal(rdram, ctx, runtime, 0x303D30u, {msg, g.ld32(set + 0x28)});
            for (uint32_t k = 0; k < g.ld32(set + 4); ++k)
            {
                const uint32_t q = queueOf(k);
                if (g.ld32(q) != g.ld32(q + 4))
                {
                    code = 0x1C;
                    break;
                }
            }
        }
    }
    if (code != 0)
    {
        g.st32(report, 1);
        const uint32_t r = jal(rdram, ctx, runtime, 0x24A120u, {code});
        g.st32(report + 4, r);
        jal(rdram, ctx, runtime, 0x24A068u, {report});
        ret(ctx, 0);
        return;
    }
    g.st32(set + 0x28, 0);
    ret(ctx, set);
}
