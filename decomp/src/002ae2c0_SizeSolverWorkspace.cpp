// 0x2AE2C0 SizeSolverWorkspace (solver): works out the solver's work-space sizes and returns the largest one a step needs. Flag bit 1: +0x60 =
// 0x2C4938's size. +0x50 = 0x2C5130, +0x64 = 0x2C0328, +0x5C = the body arrays for +0x3C + 1 bodies (4, 12, 16, 32 and
// 4 bytes each, plus 2 per +8 constraint, each 16-byte aligned); bits 8 / 2 / 4 say which of those are needed together.
// +0x44 = 0x2C0748, +0x48 = 0x2C0368, +0x54 / +0x58 = arrays for +0x20 contacts (20 and 64 bytes each); bits 0x10 / 0x20
// / 0x40 likewise
#include "decomp_d.h"

PS2X_DECOMP(0x2AE2C0, SizeSolverWorkspace, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    uint64_t need = 0;
    const auto atLeast = [&](uint32_t v) { if (need < sx(v)) need = sx(v); };
    if (g.ld32(s) & 1)
    {
        jal(rdram, ctx, runtime, 0x2C4938u);
        g.st32(s + 0x60, static_cast<uint32_t>(reg64(ctx, 2)));
        if (need < reg64(ctx, 2))
            need = reg64(ctx, 2);
    }
    setReg64(ctx, 4, s64);
    g.st32(s + 0x50, jal(rdram, ctx, runtime, 0x2C5130u));
    setReg64(ctx, 4, s64);
    const uint32_t solve = jal(rdram, ctx, runtime, 0x2C0328u);
    const auto align = [](uint32_t v) { return (v + 15) & ~15u; };
    const uint32_t bodies = g.ld32(s + 0x3C) + 1;
    const uint32_t words = align(bodies * 4);
    const uint32_t arrays = words + align(bodies * 12) + align(bodies * 16) + align(bodies * 32) + words + align(g.ld32(s + 8) * 2);
    uint32_t flags = g.ld32(s);
    g.st32(s + 0x64, solve);
    g.st32(s + 0x5C, arrays);
    if (flags & 8)
    {
        uint32_t total = g.ld32(s + 0x50);
        if (flags & 2)
            total += solve;
        if (flags & 4)
            total += arrays;
        atLeast(total);
    }
    else if (flags & 2)
        atLeast(flags & 4 ? arrays + solve : solve);
    else if (flags & 4)
        atLeast(arrays);
    setReg64(ctx, 4, s64);
    g.st32(s + 0x44, jal(rdram, ctx, runtime, 0x2C0748u));
    setReg64(ctx, 4, s64);
    const uint32_t contactSolve = jal(rdram, ctx, runtime, 0x2C0368u);
    const uint32_t contacts = g.ld32(s + 0x20);
    flags = g.ld32(s);
    const uint32_t lists = contacts * 16 + align(contacts * 4), records = align(contacts * 64);
    g.st32(s + 0x48, contactSolve);
    g.st32(s + 0x58, records);
    g.st32(s + 0x54, lists);
    if (flags & 0x10)
    {
        uint32_t total = g.ld32(s + 0x44) + contactSolve;
        if (flags & 0x20)
            total += lists;
        if (flags & 0x40)
            total += records;
        atLeast(total);
    }
    else if (flags & 0x20)
        atLeast(flags & 0x40 ? records + lists : lists);
    else if (flags & 0x40)
        atLeast(records);
    setReg64(ctx, 2, need);
    retVoid(ctx);
}
