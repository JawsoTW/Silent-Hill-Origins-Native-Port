// 0x1619A8 Construct_1619A8(obj): a fresh object {1, vtable 0x693640, 0, 0, twelve zero bytes +0x10..+0x1B} that
// joins the lists 0x6F8880 and 0x6F8898 (priority 0x8000) and 0x6F8918 (priority 5) through Call1FECD8IfNot701A70
// (0x1FF260)(obj, list, 0, priority) and takes the current video mode's info at +0x1C (RwEngineGetVideoModeInfo
// (0x225908)(obj + 0x1C, RwEngineGetCurrentVideoMode (0x225950)())). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1619A8, Construct_1619A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    for (uint32_t off = 0x10; off < 0x1C; ++off)
        g.st8(obj + off, 0);
    g.st32(obj, 1);
    g.st32(obj + 4, 0x693640u);
    const struct { uint32_t list, priority; } joins[] = {{0x6F8880u, 0x8000}, {0x6F8898u, 0x8000}, {0x6F8918u, 5}};
    for (const auto &join : joins)
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, join.list);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, join.priority);
        call(rdram, ctx, runtime, 0x1FF260u);
    }
    call(rdram, ctx, runtime, 0x225950u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg(ctx, 4, obj + 0x1C);
    call(rdram, ctx, runtime, 0x225908u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
