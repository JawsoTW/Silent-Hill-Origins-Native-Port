// 0x1D8340 ResetPad_1D8340(): the setter *0x730FE8 gets (10, 5) and (11, 6); 0x2312A8(2, *0x6F89BC) and 0x2312A8(3,
// *0x6F89C0); then the setter gets (7, 2), (9, 2), (14, 0), (6, 1), (8, 1), (1, 0), (2, 1), (12, 1), (20, 2), (21,
// 1) and (14, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8340, ResetPad_1D8340, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static const uint32_t kFirst[2][2] = {{10, 5}, {11, 6}};
    static const uint32_t kThen[11][2] = {{7, 2}, {9, 2}, {14, 0}, {6, 1}, {8, 1}, {1, 0}, {2, 1}, {12, 1}, {20, 2}, {21, 1}, {14, 0}};
    auto set = [&](const uint32_t (&p)[2])
    {
        const uint32_t fn = g.ld32(0x730FE8u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {p[0], p[1]});
    };
    for (const auto &p : kFirst)
        set(p);
    setReg(ctx, 3, 0x700000u);
    call(rdram, ctx, runtime, 0x2312A8u, {2, g.ld32(0x6F89BCu)});
    setReg(ctx, 3, 0x700000u);
    call(rdram, ctx, runtime, 0x2312A8u, {3, g.ld32(0x6F89C0u)});
    for (const auto &p : kThen)
        set(p);
    retVoid(ctx);
}
