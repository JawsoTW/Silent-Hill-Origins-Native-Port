// 0x174D40 Construct_174D40(obj, name): base Construct_176030 (0x176030)(obj), the member +0x5C (InitVtable68A2D0
// (0x10F140)), +0x7C = +0x80 = 0, vtables +0x34 = 0x695F88, +0x60 = 0x695F50, +0x3C = 0x695F68, the 0x18 bytes at
// +0x64 cleared (memset (0x3124F4)), SetChildOn_15C (0x1B28A0)(the world at the word 0x339168, 0x13), and the member
// gets SetIfEmpty (0x10F1C8)(obj + 0x5C, func_1FE338 (0x1FE338)(name, 0x695F18)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174D40, Construct_174D40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), name = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x176030u);
    call(rdram, ctx, runtime, 0x10F140u, {obj + 0x5C});
    g.st32(obj + 0x7C, 0);
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0x34, 0x695F88u);
    g.st32(obj + 0x60, 0x695F50u);
    g.st32(obj + 0x3C, 0x695F68u);
    setReg(ctx, 7, 0x695F88u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x64, 0, 0x18});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x13});
    setReg64(ctx, 4, name);
    setReg(ctx, 5, 0x695F18u);
    call(rdram, ctx, runtime, 0x1FE338u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg(ctx, 4, obj + 0x5C);
    call(rdram, ctx, runtime, 0x10F1C8u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
