// 0x16E820 Construct_16E820(obj): base constructor func_13C168 (0x13C168)(obj), +0x44 = 0, vtables +0x3C =
// 0x694EB0 and +0x34 = 0x694ED0, the refs at +0x48 +0x50 +0xBC +0xC4 cleared (ClearRef (0x1FEF98)), +0x58 ... +0x68
// = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16E820, Construct_16E820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x694EB0u);
    g.st32(obj + 0x34, 0x694ED0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    for (uint32_t field = 0x58; field <= 0x68; field += 4)
        g.st32(obj + field, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xBC});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC4});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
