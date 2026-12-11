// 0x17D138 Construct_17D138(obj, x): base constructor func_13C168 (0x13C168)(obj), the member +0x44
// (InitObject689BB0 (0x107A68)) set up with func_107070 (0x107070)(obj + 0x44, x, 0x6973D8), +0x80 = GetField20
// (0x107B60)(member), Reset_107C40 (0x107C40)(member), vtables +0x3C = 0x6973B8, +0x34 = 0x6973D8, +0x7C = 0x697378;
// joins the per-frame list (func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000)); the word 0x338854 =
// obj->+0x80; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D138, Construct_17D138, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), member = obj + 0x44;
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x107A68u, {member});
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0x3C, 0x6973B8u);
    g.st32(obj + 0x34, 0x6973D8u);
    g.st32(obj + 0x7C, 0x697378u);
    setReg(ctx, 4, member);
    setReg64(ctx, 5, x);
    setReg(ctx, 6, 0x6973D8u);
    call(rdram, ctx, runtime, 0x107070u);
    call(rdram, ctx, runtime, 0x107B60u, {member});
    g.st32(obj + 0x80, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x107C40u, {member});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(0x338854u, g.ld32(obj + 0x80));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
