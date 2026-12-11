// 0x2D9AD0 ReleaseSoundRef (ref, out): clears a 16-byte local result (used when out is 0); a ref with uses left (+0x14) only counts down;
// otherwise notes ref->+4 in out+0xC when 0x2DB0E0(+4) gives 1, drops the owner's (ref->+0) use count (in the owner's
// +0x20 table at the index in the low 28 bits of its type's +0x40, or at +0x28) and on 0 detaches it with
// 0x2DA708(owner, out+0, out+4) unless flag 2; unlinks ref (+8 next, +0xC prev), hands it to 0x2E07A8(0x707BF8, ref)
// without flag 1, and sets out+8 = ref
#include "decomp_d.h"

PS2X_DECOMP(0x2D9AD0, ReleaseSoundRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t ref64 = reg64(ctx, 4);
    const uint32_t ref = static_cast<uint32_t>(ref64);
    uint32_t out = arg(ctx, 1);
    setReg(ctx, 4, frame.at(0));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x10);
    jal(rdram, ctx, runtime, 0x3124F4u);
    if (out == 0)
        out = frame.at(0);
    const uint32_t uses = g.ld32(ref + 0x14);
    if (uses != 0)
    {
        g.st32(ref + 0x14, uses - 1);
        ret(ctx, uses - 1);
        return;
    }
    const uint32_t sub = g.ld32(ref + 4);
    if (sub != 0)
    {
        setReg(ctx, 4, sub);
        jal(rdram, ctx, runtime, 0x2DB0E0u);
        if (reg64(ctx, 2) == 1)
            g.st32(out + 0xC, g.ld32(ref + 4));
    }
    const uint32_t owner = g.ld32(ref);
    const uint32_t table = g.ld32(owner + 0x20);
    setReg(ctx, 6, owner);
    setReg(ctx, 5, table);
    uint32_t counter;
    if (table != 0)
    {
        setReg(ctx, 4, g.ld32(owner));
        counter = table + (g.ld32(g.ld32(owner) + 0x40) & 0x0FFFFFFFu);
    }
    else
        counter = owner + 0x28;
    const uint32_t left = g.ld32(counter) - 1;
    g.st32(counter, left);
    if (left == 0 && (g.ld32(ref + 0x10) & 2) == 0)
    {
        setReg(ctx, 4, owner);
        setReg(ctx, 5, g.ld32(out));
        setReg(ctx, 6, g.ld32(out + 4));
        jal(rdram, ctx, runtime, 0x2DA708u);
    }
    g.st32(g.ld32(ref + 0xC), g.ld32(ref + 8));
    g.st32(g.ld32(ref + 8) + 4, g.ld32(ref + 0xC));
    if ((g.ld32(ref + 0x10) & 1) != 0)
        setReg(ctx, 2, 1);
    else
    {
        setReg(ctx, 4, 0x707BF8u);
        setReg64(ctx, 5, ref64);
        jal(rdram, ctx, runtime, 0x2E07A8u);
    }
    g.st32(out + 8, ref);
    retVoid(ctx);
}
