// 0x25E140 RegisterWorldPlugins(): registers the world / sector / geometry plugins and their stream handlers, one
// call each (the table below, in the original's order). The results are or-ed together; four of them (the plugin
// offsets) are also kept at gp-0x7A08 / -0x7A04 / -0x7A00 / -0x79FC. Any failure (a negative or-ed result): 0;
// else 0x25EF88() != 0.
// 0x20-byte frame: ra at +0, s0 at +0x10.
#include "ps2x_decomp.h"

namespace
{
struct Registration
{
    uint32_t fn, a0, a1, a2, a3, t0;
    bool setsT0;     // the original leaves t0 alone for the 4-argument ones
    int32_t gpSlot;  // where the result is kept (gp-relative), or 0
};

constexpr Registration kRegistrations[] = {
    {0x225798u, 0xCu, 0x509u, 0x25CE50u, 0x25CF48u, 0u, false, 0},
    {0x2251C0u, 0x1Cu, 0x509u, 0x25D200u, 0x25D2B0u, 0x25D260u, true, -0x7A08},
    {0x255E78u, 0x8u, 0x509u, 0x25D6D0u, 0x25D710u, 0x25D708u, true, -0x7A04},
    {0x255EC0u, 0x8u, 0x509u, 0x25D750u, 0x25D7C0u, 0x25D780u, true, -0x7A00},
    {0x2575C8u, 0x8u, 0x509u, 0x25DA98u, 0x25DB00u, 0x25DAC0u, true, -0x79FC},
    {0x256C90u, 0u, 0x50Eu, 0u, 0u, 0u, true, 0},
    {0x25B7A8u, 0u, 0x50Eu, 0u, 0u, 0u, true, 0},
    {0x256CD8u, 0x50Eu, 0x25DF28u, 0x25DEF8u, 0x25DF70u, 0u, false, 0},
    {0x25B7F0u, 0x50Eu, 0x25E0B8u, 0x25E070u, 0x25E110u, 0u, false, 0},
    {0x256C90u, 0u, 0x510u, 0u, 0u, 0u, true, 0},
    {0x25B7A8u, 0u, 0x510u, 0u, 0u, 0u, true, 0},
    {0x256CD8u, 0x510u, 0x25DFB0u, 0x25DF90u, 0x25DFE0u, 0u, false, 0},
    {0x25B7F0u, 0x510u, 0x25E020u, 0x25E000u, 0x25E050u, 0u, false, 0},
    {0x255E78u, 0u, 0x1Fu, 0u, 0u, 0u, true, 0},
    {0x255F08u, 0x1Fu, 0x254340u, 0x2543B8u, 0x254420u, 0u, false, 0},
    {0x25CC68u, 0u, 0x1Fu, 0u, 0u, 0u, true, 0},
    {0x25CCB0u, 0x1Fu, 0x2532D0u, 0x253348u, 0x2533B0u, 0u, false, 0},
    {0x25B7A8u, 0u, 0x1Fu, 0u, 0u, 0u, true, 0},
    {0x25B7F0u, 0x1Fu, 0x2533D8u, 0x253450u, 0x2534B8u, 0u, false, 0},
    {0x257E00u, 0u, 0x1Fu, 0u, 0u, 0u, true, 0},
    {0x257E48u, 0x1Fu, 0x257A40u, 0x257AB8u, 0x257B20u, 0u, false, 0},
};
}

PS2X_DECOMP(0x25E140, RegisterWorldPlugins, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    uint64_t all = 0;
    for (const Registration &r : kRegistrations)
    {
        if (r.setsT0)
            setReg(ctx, 8, r.t0);
        call(rdram, ctx, runtime, r.fn, {r.a0, r.a1, r.a2, r.a3});
        const uint64_t v0 = reg64(ctx, 2);
        all |= v0;
        setReg64(ctx, 16, all);
        if (r.gpSlot != 0)
            g.st32(reg(ctx, 28) + static_cast<uint32_t>(r.gpSlot), static_cast<uint32_t>(v0));
    }
    uint64_t result = 0;
    if (static_cast<int64_t>(all) >= 0)
    {
        call(rdram, ctx, runtime, 0x25EF88u);
        result = reg64(ctx, 2) != 0 ? 1u : 0u;
    }
    std::memcpy(&ctx->r[16], s0, 16);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
