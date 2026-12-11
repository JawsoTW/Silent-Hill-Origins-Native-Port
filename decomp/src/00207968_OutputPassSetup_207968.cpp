// 0x207968 OutputPassSetup(cinfo): libjpeg's output_pass_setup. Out of state 0xCC the master (+0x1A4) prepares the
// pass (its first callback), the state becomes 0xCC and the output row (+0x8C) 0. Then while the master is in a
// dummy pass (+8): rows are crunched (progress monitor +8 told of row / height, the main controller +0x1A8's +4
// callback(cinfo, 0, &row, 0)) until all of them (+0x74) are done, returning 0 when a call makes no progress; then
// the master ends the pass (+4) and prepares the next (first callback), the row back to 0. Then the state is 0xCD,
// or 0xCE in buffered-image mode (+0x44). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x207968, OutputPassSetup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const auto masterCall = [&](uint32_t off) {
        const uint32_t master = g.ld32(cinfo + 0x1A4u);
        const uint32_t fn = g.ld32(master + off);
        setReg(ctx, 3, master);
        call(rdram, ctx, runtime, fn, {cinfo});
    };

    if (g.ld32(cinfo + 0x14u) != 0xCCu)
    {
        const uint32_t master = g.ld32(cinfo + 0x1A4u);
        setReg(ctx, 3, master);
        call(rdram, ctx, runtime, g.ld32(master), {cinfo});
        g.st32(cinfo + 0x14u, 0xCCu);
        g.st32(cinfo + 0x8Cu, 0);
    }
    while (g.ld32(g.ld32(cinfo + 0x1A4u) + 8u) != 0)
    {
        while (g.ld32(cinfo + 0x8Cu) < g.ld32(cinfo + 0x74u))
        {
            const uint32_t progress = g.ld32(cinfo + 8u);
            if (progress != 0)
            {
                g.st64(progress + 8u, g.ld32(cinfo + 0x8Cu));
                g.st64(g.ld32(cinfo + 8u) + 0x10u, g.ld32(cinfo + 0x74u));
                const uint32_t p = g.ld32(cinfo + 8u);
                setReg(ctx, 3, p);
                setReg(ctx, 5, g.ld32(cinfo + 8u));
                call(rdram, ctx, runtime, g.ld32(p), {cinfo});
            }
            const uint32_t main = g.ld32(cinfo + 0x1A8u);
            const uint32_t before = g.ld32(cinfo + 0x8Cu);
            const uint32_t fn = g.ld32(main + 4u);
            setReg(ctx, 3, fn);
            call(rdram, ctx, runtime, fn, {cinfo, 0u, cinfo + 0x8Cu, 0u});
            if (g.ld32(cinfo + 0x8Cu) == before)
                return ret(ctx, 0);
        }
        masterCall(4u);
        masterCall(0u);
        g.st32(cinfo + 0x8Cu, 0);
    }
    g.st32(cinfo + 0x14u, g.ld32(cinfo + 0x44u) != 0 ? 0xCEu : 0xCDu);
    ret(ctx, 1);
}
