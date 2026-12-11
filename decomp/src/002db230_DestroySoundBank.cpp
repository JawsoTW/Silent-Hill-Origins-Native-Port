// 0x2DB230 DestroySoundBank (bank): its +0x1C hook (when set), 0x2DF5D8 on the bank and on each 0x14-byte entry of the +0x10 list (count
// +0x14) and the +0xC list (count +0x16), frees +0x10 with 0x2DC200 unless flag 1 of +0x18; unlinks it (+0x20 next, +0x24
// prev) and without flag 2 hands it to 0x2E07A8(0x707C70, bank); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2DB230, DestroySoundBank, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t bank64 = reg64(ctx, 4);
    const uint32_t bank = static_cast<uint32_t>(bank64);
    const uint32_t hook = g.ld32(bank + 0x1C);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook);
    setReg64(ctx, 4, bank64);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    const uint32_t n1 = g.ld16(bank + 0x14);
    for (uint32_t i = 0; i < n1; i++)
    {
        setReg(ctx, 4, g.ld32(bank + 0x10) + i * 0x14);
        jal(rdram, ctx, runtime, 0x2DF5D8u);
    }
    const uint32_t n2 = g.ld16(bank + 0x16);
    for (uint32_t i = 0; i < n2; i++)
    {
        setReg(ctx, 4, g.ld32(bank + 0xC) + i * 0x14);
        jal(rdram, ctx, runtime, 0x2DF5D8u);
    }
    if ((g.ld32(bank + 0x18) & 1) == 0)
    {
        setReg(ctx, 4, g.ld32(bank + 0x10));
        jal(rdram, ctx, runtime, 0x2DC200u);
    }
    g.st32(g.ld32(bank + 0x24), g.ld32(bank + 0x20));
    g.st32(g.ld32(bank + 0x20) + 4, g.ld32(bank + 0x24));
    if ((g.ld32(bank + 0x18) & 2) == 0)
    {
        setReg(ctx, 4, 0x707C70u);
        setReg64(ctx, 5, bank64);
        jal(rdram, ctx, runtime, 0x2E07A8u);
    }
    ret(ctx, 1);
}
