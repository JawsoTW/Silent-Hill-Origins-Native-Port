// 0x2F0D28 OpenStreamChecked (desc): 0x81018001 when not initialised (the word at 0x686338 is 0); 0x81010016 unless desc->+4 is 2 or 3 and desc->+8
// is 0; h = 0x2F7E58(desc), 0x81010017 when it is negative; else 0x2F2240(h) and returns 0x2F7FC0(h)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2F0D28, OpenStreamChecked, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    if (g.ld32(desc + 4) - 2 >= 2 || g.ld32(desc + 8) != 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7E58u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bgez on h tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81010017u);
        return;
    }
    const uint64_t h64 = reg64(ctx, 2);
    setReg64(ctx, 4, h64);
    jal(rdram, ctx, runtime, 0x2F2240u);
    setReg64(ctx, 4, h64);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F7FC0u)), retVoid(ctx));
}
