// 0x225DE0 CreateImageFreeList(x, offset): stores offset at 0x6B3E88 and creates a free list with
// 0x24C338(the word at 0x5C0400, gp-0x7C50, 0x10, gp-0x7C4C, 0x702D80, 0x4000E) into the engine-globals word at that
// offset. If it worked: counts it at 0x6B3E8C, makes the list head at engine globals + 0xBC empty (pointing at
// itself) and returns x; else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x225DE0, CreateImageFreeList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    g.st32(0x6B3E88u, arg(ctx, 1));
    setReg(ctx, 2, 0x5C0000);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {g.ld32(0x5C0400u), g.ld32(gp - 0x7C50u), 0x10, g.ld32(gp - 0x7C4Cu), 0x702D80u, 0x4000Eu});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t slot = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
    setReg(ctx, 4, slot);
    setReg(ctx, 5, rw_engine::kGlobals);
    setReg(ctx, 3, 0x730000);
    g.st32(slot, list);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(0x6B3E8Cu) + 1;
    const uint32_t head = rw_engine::kGlobals + 0xBC;
    g.st32(head, head);
    g.st32(head + 4, head);
    g.st32(0x6B3E8Cu, count);
    setReg(ctx, 4, count);
    setReg(ctx, 3, head);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
