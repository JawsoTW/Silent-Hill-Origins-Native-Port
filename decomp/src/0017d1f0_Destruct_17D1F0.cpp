// 0x17D1F0 Destruct_17D1F0(obj, flags): vtables +0x7C = 0x697378, +0x3C = 0x6973B8, +0x34 = 0x6973D8; clears the word
// 0x338854 when it holds obj->+0x80; destroys +0x80 (func_2557E0 (0x2557E0)) when set and clears it; leaves the
// per-frame list (func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880)), destroys the member +0x44 (Destroy_107AB8
// (0x107AB8)(obj + 0x44, 0)); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D1F0, Destruct_17D1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x7C, 0x697378u);
    g.st32(obj + 0x3C, 0x6973B8u);
    g.st32(obj + 0x34, 0x6973D8u);
    if (g.ld32(obj + 0x80) == g.ld32(0x338854u))
        g.st32(0x338854u, 0);
    if (const uint32_t thing = g.ld32(obj + 0x80); thing != 0)
    {
        call(rdram, ctx, runtime, 0x2557E0u, {thing});
        g.st32(obj + 0x80, 0);
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x107AB8u, {obj + 0x44, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
