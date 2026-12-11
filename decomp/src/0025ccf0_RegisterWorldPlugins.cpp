// 0x25CCF0 RegisterWorldPlugins(): registers eight plugins with 0x225798(size, id, constructor, destructor):
// 0x501 (4 bytes), 0x502 (0x50), 0x503 (4), 0x504 (8), 0x505 (4), 0x50A (0), 0x507 (0xC) and 0x50B (0). When none
// of the results is negative (their or), 0x25E140, 0x255028 and 0x263590 run in turn while each returns non-zero.
// Returns 1 when all three did, otherwise 0. 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its
// funcs2 entry 0x25CCE8 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25CCF0, RegisterWorldPlugins, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    struct Plugin
    {
        uint32_t size, id, constructor, destructor;
    };
    static const Plugin plugins[8] = {
        {4u, 0x501u, 0x257B58u, 0x257BE8u},   {0x50u, 0x502u, 0x258758u, 0x258710u},
        {4u, 0x503u, 0x256090u, 0x2560B8u},   {8u, 0x504u, 0x254F40u, 0x254E60u},
        {4u, 0x505u, 0x2579B0u, 0x257918u},   {0u, 0x50Au, 0x25B738u, 0x25B758u},
        {0xCu, 0x507u, 0x25BFD8u, 0x25BF58u}, {0u, 0x50Bu, 0x2542E0u, 0x2542C0u},
    };
    uint64_t results = 0;
    for (const Plugin &p : plugins)
    {
        setReg(ctx, 4, p.size);
        setReg(ctx, 5, p.id);
        setReg(ctx, 6, p.constructor);
        setReg(ctx, 7, p.destructor);
        call(rdram, ctx, runtime, 0x225798u);
        results = &p == plugins ? reg64(ctx, 2) : results | reg64(ctx, 2);
        setReg64(ctx, 16, results);
    }
    uint64_t result = 0;
    if (static_cast<int64_t>(results) >= 0)
    {
        call(rdram, ctx, runtime, 0x25E140u);
        if (reg64(ctx, 2) != 0)
        {
            call(rdram, ctx, runtime, 0x255028u);
            if (reg64(ctx, 2) != 0)
            {
                call(rdram, ctx, runtime, 0x263590u);
                result = reg64(ctx, 2) != 0;
            }
        }
    }
    setReg64(ctx, 2, result);
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
