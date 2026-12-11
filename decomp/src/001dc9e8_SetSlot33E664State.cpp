// 0x1DC9E8 SetSlot33E664State(obj, state): stores state in obj's slot (obj + word at 0x33E664, the offset re-read each
// time). Nothing else when obj is 0 or the state is the same. Leaving state 0xFF: slot+0x2C = obj+0x48, obj+0x48 =
// 0x1DCC80, slot+4 = slot+0x10, slot+0x10 = 6. Going into 0xFF: obj+0x48 = slot+0x2C (0x2544B8 when that is 0),
// slot+0x10 = slot+4, slot+4 = 0. v0 is left as the code leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DC9E8, SetSlot33E664State, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), state = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg64(ctx, 6, obj64);
    setReg(ctx, 7, 0x340000u);
    if (obj64 == 0)
        return retVoid(ctx);
    const auto slot = [&] { return obj + g.ld32(0x33E664u); };
    uint32_t p = slot();
    const uint32_t old = g.ld32(p);
    setReg(ctx, 3, old);
    g.st32(p, static_cast<uint32_t>(state));
    setReg(ctx, 2, p);
    if (sext(old) == state)
        return retVoid(ctx);
    if (old == 0xFFu)
    {
        setReg(ctx, 2, g.ld32(0x33E664u));
        if (state == 0xFFu)
            return retVoid(ctx);
        const uint32_t saved = g.ld32(obj + 0x48u);
        setReg(ctx, 4, saved);
        g.st32(slot() + 0x2Cu, saved);
        g.st32(obj + 0x48u, 0x1DCC80u);
        p = slot();
        const uint32_t prev = g.ld32(p + 0x10u);
        setReg(ctx, 4, prev);
        g.st32(p + 4u, prev);
        p = slot();
        setReg(ctx, 5, 6);
        setReg(ctx, 3, 0x1DCC80u);
        g.st32(p + 0x10u, 6);
        setReg(ctx, 2, p);
        return retVoid(ctx);
    }
    setReg(ctx, 2, 0xFFu);
    if (state != 0xFFu)
    {
        setReg(ctx, 2, g.ld32(0x33E664u));
        return retVoid(ctx);
    }
    uint32_t back = g.ld32(slot() + 0x2Cu);
    g.st32(obj + 0x48u, back);
    if (back == 0)
    {
        back = 0x2544B8u;
        g.st32(obj + 0x48u, back);
    }
    p = slot();
    const uint32_t cur = g.ld32(p + 4u);
    setReg(ctx, 4, cur);
    g.st32(p + 0x10u, cur);
    p = slot();
    g.st32(p + 4u, 0);
    setReg(ctx, 2, p);
    retVoid(ctx);
}
