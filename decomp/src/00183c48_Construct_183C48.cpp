// 0x183C48 Construct_183C48(obj, owner): base constructor Construct_111890 (0x111890)(obj, owner, 0), clears
// +0x9C..+0xB4, vtables 0x697FD0 (+0x3C) / 0x697FF0 (+0x34), sets up the ids 0x6CBCF0 / 0x6CBCF8 / 0x6CBD00 (func_1FE690
// (0x1FE690)(id, name 0x697F88 / 0x697FA8 / 0x697FB0, 0x697F98)), registers +0x38 for 0x6CBCF0 (with 0x697F98) and
// 0x6CBD00 (Call1FECD8IfNot701A70 0x1FF260, flags 0x8000), makes its part (Call1FE338_6A3640 (0x200F70)(owner, obj +
// 0x38)) into +0xA8 and clears +0x8C. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183C48, Construct_183C48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t owner = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    const uint32_t listener = obj + 0x38;
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x111890u);
    for (uint32_t off : {0x9Cu, 0xA0u, 0xA4u, 0xACu, 0xB0u, 0xB4u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x697FD0u);
    g.st32(obj + 0x34, 0x697FF0u);
    setReg(ctx, 3, 0x697FD0u);
    setReg(ctx, 2, 0x697FF0u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF0u, 0x697F88u, 0x697F98u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF8u, 0x697FA8u, 0x697F98u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBD00u, 0x697FB0u, 0x697F98u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6CBCF0u, 0x697F98u, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6CBD00u, 0, 0x8000u});
    setReg64(ctx, 4, owner);
    setReg(ctx, 5, listener);
    g.st32(obj + 0xA8, call(rdram, ctx, runtime, 0x200F70u));
    g.st32(obj + 0x8C, 0);
    ret(ctx, obj);
}
