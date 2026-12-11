// 0x3120E8 CreateStreamThread (s, arg, priority, stackSize): the stack is s->+0x10 when set (+0xC = 1, not owned), else a new one from 0x2DC258(stackSize,
// 0x30800) (+0xC = 0); 0 without one; then CreateThread (0x321120) with a ThreadParam in a 0x80-byte stack frame (entry
// 0x312208, stack, size, gp 0x6BB070, priority): s->+4 = arg, s->+0 = the id; returns s when the id is above 0, else
// frees an owned stack (0x2DC200) and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3120E8, CreateStreamThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = arg(ctx, 0), argument = arg(ctx, 1), priority = arg(ctx, 2), stackSize = arg(ctx, 3);
    const uint32_t param = frame.at(0);
    const uint32_t old = g.ld32(s + 0x10);
    if (old == 0)
    {
        const uint32_t stack = jal(rdram, ctx, runtime, 0x2DC258u, {stackSize, 0x30800u});
        g.st32(s + 0xC, 0);
        g.st32(s + 0x10, stack);
        g.st32(param + 8, stack);
    }
    else
    {
        g.st32(param + 8, old);
        g.st32(s + 0xC, 1);
    }
    const uint32_t stack = g.ld32(param + 8);
    g.st32(param + 0x10, 0x6BB070u);
    g.st32(param + 4, 0x312208u);
    g.st32(param + 0x14, priority);
    g.st32(param + 0xC, stackSize);
    if (stack == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t id = jal(rdram, ctx, runtime, 0x321120u, {param});
    g.st32(s + 4, argument);
    g.st32(s, id);
    if (static_cast<int64_t>(reg64(ctx, 2)) > 0)
    {
        setReg64(ctx, 2, s64);
        retVoid(ctx);
        return;
    }
    if (g.ld32(s + 0xC) == 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(s + 0x10)});
    ret(ctx, 0);
}
