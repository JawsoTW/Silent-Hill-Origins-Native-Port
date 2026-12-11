// 0x19DB38 CheckTexture_19DB38(item): when func_280B80 (0x280B80)(item) is 2 and GetState2SlotWord4 (0x280E98)(item)
// is 0: func_2806F0 (0x2806F0)(item, 0), RpMaterialSetTexture (0x257DA8)(item, 0) and a debug message
// VarArgsStub107A18 (0x107A18)(0x69A4B8, item->+0 ? item->+0 + 0x10 : 0x69A460). Returns item.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19DB38, CheckTexture_19DB38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t itemWhole = reg64(ctx, 4);
    const uint32_t item = static_cast<uint32_t>(itemWhole);
    call(rdram, ctx, runtime, 0x280B80u);
    if (reg64(ctx, 2) == 2)
    {
        setReg64(ctx, 4, itemWhole);
        call(rdram, ctx, runtime, 0x280E98u);
        if (reg64(ctx, 2) == 0)
        {
            const uint32_t first = g.ld32(item);
            const uint32_t name = first != 0 ? first + 0x10 : 0x69A460u;
            setReg(ctx, 3, first);
            setReg(ctx, 2, first + 0x10);
            setReg64(ctx, 4, itemWhole);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x2806F0u);
            setReg64(ctx, 4, itemWhole);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x257DA8u);
            call(rdram, ctx, runtime, 0x107A18u, {0x69A4B8u, name});
        }
    }
    setReg64(ctx, 2, itemWhole);
    retVoid(ctx);
}
