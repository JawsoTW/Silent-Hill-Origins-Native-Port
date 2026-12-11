// 0x17EA18 ResetOptions_17EA18(): puts the option globals 0x338974-0x3389A4 back to their defaults through their
// setters: 0x338974 = 1, 0x338980 = 0 and SetGlobal338980Call178A00 (0x17F758)(0); 0x338984 = 1 (first 1 or 0 by
// GetWord_33EAC4 (0x1F3580)(), then 1 anyway), 0x33898C = 1, 0x338990 = 0x338994 = 0, 0x338988 = 1 and
// SetGlobal338994Call158808 (0x17F7D0)(0); 0x338998 = 1 and CallSetGlobal33E700Ex_17F820 (0x17F820)(1); 0x33899C = 0
// and 0x17F840 (0); 0x3389A0 = 0 and Call1E48E0Ex_17F728 (0x17F728)(0); 0x3389A4 = 0 and SelectEntry3389A4
// (0x17F878)(0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17EA18, ResetOptions_17EA18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    g.st32(0x338974u, 1);
    g.st32(0x338980u, 0);
    call(rdram, ctx, runtime, 0x17F758u, {0});
    call(rdram, ctx, runtime, 0x1F3580u);
    g.st32(0x338984u, reg64(ctx, 2) != 0 ? 1u : 0u);
    g.st32(0x338984u, 1);
    g.st32(0x33898Cu, 1);
    g.st32(0x338990u, 0);
    g.st32(0x338994u, 0);
    g.st32(0x338988u, 1);
    call(rdram, ctx, runtime, 0x17F7D0u, {0});
    g.st32(0x338998u, 1);
    call(rdram, ctx, runtime, 0x17F820u, {1});
    g.st32(0x33899Cu, 0);
    call(rdram, ctx, runtime, 0x17F840u, {0});
    g.st32(0x3389A0u, 0);
    call(rdram, ctx, runtime, 0x17F728u, {0});
    g.st32(0x3389A4u, 0);
    call(rdram, ctx, runtime, 0x17F878u, {0});
    retVoid(ctx);
}
