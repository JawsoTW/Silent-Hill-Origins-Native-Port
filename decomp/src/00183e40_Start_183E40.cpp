// 0x183E40 Start_183E40(obj): sets up the walker obj->+0xA0->+0x20 with the path +0xA4 (func_275570 (0x275570)),
// StepTowards (0x276498)(walker, 0.0), CountStride (0x276338)(path), +0x9C = 1, func_111B18 (0x111B18)(obj, 35.0),
// queues {the word 0x6B46C0, obj + 0x84} (QueueEntry702898 (0x1FF098)(obj + 0x38, &entry, 0)) and joins the
// per-frame list (func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183E40, Start_183E40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xA0) + 0x20), g.ld32(obj + 0xA4)});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xA0) + 0x20)});
    call(rdram, ctx, runtime, 0x276338u, {g.ld32(obj + 0xA4)});
    ctx->f[12] = 35.0f;
    g.st32(obj + 0x9C, 1);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x111B18u);
    g.st32(frame.at(4), obj + 0x84);
    g.st32(frame.at(0), g.ld32(0x6B46C0u));
    call(rdram, ctx, runtime, 0x1FF098u, {obj + 0x38, frame.at(0), 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    retVoid(ctx);
}
