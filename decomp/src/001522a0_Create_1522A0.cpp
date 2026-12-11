// 0x1522A0 Create_1522A0(): a 0x14-byte object (func_2023C0 (0x2023C0)(0x14, 2)) {1, vtable 0x692470, 0, 0, 0} that
// joins the lists 0x6F8918, 0x6F8880, 0x6F8898 and 0x6BFA68 (func_1FF260 (0x1FF260)(obj, list, 0, 0x8000)) and is
// started with func_151C28 (0x151C28)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1522A0, Create_1522A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x2023C0u, {0x14, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj, 1);
    g.st32(obj + 4, 0x692470u);
    for (const uint32_t list : {0x6F8918u, 0x6F8880u, 0x6F8898u, 0x6BFA68u})
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, list);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, 0x8000);
        call(rdram, ctx, runtime, 0x1FF260u);
    }
    g.st32(obj + 8, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0xC, 0);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x151C28u);
    retVoid(ctx);
}
