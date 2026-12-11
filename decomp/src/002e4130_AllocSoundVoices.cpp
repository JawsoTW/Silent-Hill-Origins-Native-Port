// 0x2E4130 AllocSoundVoices (s, owner, fixed): unless s already has its voices (+0x48; then 0): with fewer than 2 (+0x46) it just marks
// +0x48 = 1; else +0x48 = a pool of +0x46 voices of 1 << (s->+0x40 >> 28) bytes, from 0x2E09C0(owner, n, size, 1, t0 = 0,
// t1 = 0x30809) (flag 0x40) when fixed, else 0x2E1160(owner, n, size, 1, t0 = 0, t1 = 0x30000) (flag 0x80); returns s
// when +0x48 is set, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E4130, AllocSoundVoices, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4), owner = reg64(ctx, 5);
    const uint32_t s = static_cast<uint32_t>(s64);
    if (g.ld32(s + 0x48) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld16(s + 0x46) < 2)
        g.st32(s + 0x48, 1);
    else
    {
        const bool fixed = reg64(ctx, 6) != 0;
        setReg64(ctx, 4, owner);
        setReg(ctx, 5, g.ld16(s + 0x46));
        setReg(ctx, 6, 1u << (g.ld32(s + 0x40) >> 28));
        setReg(ctx, 7, 1);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, fixed ? 0x30809u : 0x30000u);
        const uint32_t pool = jal(rdram, ctx, runtime, fixed ? 0x2E09C0u : 0x2E1160u);
        const uint32_t flags = g.ld32(s + 0xC);
        g.st32(s + 0x48, pool);
        g.st32(s + 0xC, flags | (fixed ? 0x40u : 0x80u));
    }
    setReg64(ctx, 2, g.ld32(s + 0x48) != 0 ? s64 : 0);
    retVoid(ctx);
}
