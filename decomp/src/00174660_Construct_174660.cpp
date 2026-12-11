// 0x174660 Construct_174660(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x695E70 and
// +0x34 = 0x695E90, the refs at +0x44 +0x4C +0x54 +0x5C cleared (ClearRef (0x1FEF98)), +0x64 ... +0x70 = 0, then
// SetChildOn_15C (0x1B28A0)(the word 0x339168, 0x10); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174660, Construct_174660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x695E70u);
    g.st32(obj + 0x34, 0x695E90u);
    for (uint32_t ref = 0x44; ref <= 0x5C; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + ref});
    for (uint32_t field = 0x64; field <= 0x70; field += 4)
        g.st32(obj + field, 0);
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x10});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
