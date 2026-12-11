// 0x2E43F8 ReleaseSoundTypeVoices (s): with flag 4 of +0xC: 0x2DF5D8 on each of the voices of b = s->+0x4C (b->+0xC of 0x18 bytes at +0x10,
// then b->+0xE at +0x14, last first); the +0x10 block is freed with 0x2DC200 unless flag 1; both pointers are cleared;
// returns s
#include "decomp_d.h"

PS2X_DECOMP(0x2E43F8, ReleaseSoundTypeVoices, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    if ((g.ld32(s + 0xC) & 4) == 0)
    {
        setReg64(ctx, 2, s64);
        retVoid(ctx);
        return;
    }
    for (uint32_t list = 0; list < 2; ++list)
    {
        const uint32_t b = g.ld32(s + 0x4C);
        uint32_t n = g.ld16(b + 0xC + list * 2);
        const uint32_t voices = g.ld32(b + 0x10 + list * 4);
        while (n != 0)
        {
            n = (n - 1) & 0xFFFF;
            jal(rdram, ctx, runtime, 0x2DF5D8u, {n * 0x18 + voices});
        }
    }
    if ((g.ld32(s + 0xC) & 1) == 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(g.ld32(s + 0x4C) + 0x10)});
    g.st32(g.ld32(s + 0x4C) + 0x10, 0);
    g.st32(g.ld32(s + 0x4C) + 0x14, 0);
    setReg64(ctx, 2, s64);
    retVoid(ctx);
}
