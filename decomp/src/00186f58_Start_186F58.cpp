// 0x186F58 Start_186F58(obj, index): Reset_187038 (0x187038)(obj, index); when the entry index (0x4C bytes each) of
// the table obj->+0xC has a positive +0xC or +0x1C, it becomes the current one: +0x10 = entry, +0x24/+0x28/+0x2C/+0x30
// = its +0x10/+0x20/+0x30/+0x40, +0x14 = +0x1C = 0, and obj joins the lists 0x6F8880, 0x6F8898 (priority 0x8000) and
// 0x6F8918 (0) through Call1FECD8IfNot701A70 (0x1FF260). Either way +0x20 = GetCurrent702D34 (0x216EA0)(0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x186F58, Start_186F58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), index = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x187038u);
    const uint32_t entry = g.ld32(obj + 0xC) + index * 0x4C;
    setReg(ctx, 8, entry); // the game works it out in t0, which the next call still sees
    if (static_cast<int32_t>(g.ld32(entry + 0xC)) > 0 || static_cast<int32_t>(g.ld32(entry + 0x1C)) > 0)
    {
        g.st32(obj + 0x10, entry);
        g.st32(obj + 0x24, g.ld32(entry + 0x10));
        g.st32(obj + 0x28, g.ld32(entry + 0x20));
        g.st32(obj + 0x2C, g.ld32(entry + 0x30));
        const uint32_t last = g.ld32(entry + 0x40);
        g.st32(obj + 0x14, 0);
        g.st32(obj + 0x1C, 0);
        g.st32(obj + 0x30, last);
        const struct { uint32_t list, priority; } joins[] = {{0x6F8880u, 0x8000}, {0x6F8898u, 0x8000}, {0x6F8918u, 0}};
        for (const auto &join : joins)
        {
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, join.list);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, join.priority);
            call(rdram, ctx, runtime, 0x1FF260u);
        }
    }
    g.st32(obj + 0x20, call(rdram, ctx, runtime, 0x216EA0u, {0}));
    retVoid(ctx);
}
