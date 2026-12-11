// 0x161FA8 Construct_161FA8(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x693830 and
// +0x34 = 0x693850, the word 0x338658 = obj (the one instance), the 8 words +0x44 .. +0x60 cleared (memset
// (0x3124F4)(p, 0, 4) and then 0 each); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x161FA8, Construct_161FA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x693830u);
    g.st32(obj + 0x34, 0x693850u);
    g.st32(0x338658u, obj);
    for (uint32_t p = obj + 0x44; p != obj + 0x64; p += 4)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {p, 0, 4});
        g.st32(p, 0);
    }
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
