// 0x322228 ResetAndStartThread (thread, arg): with interrupts on (0x321D48 answers 0) and after disabling them (0x326E90 answers the
// old state; none were on: -1), the thread's status (0x321220 into a frame struct) must be dormant (0x10), else the
// interrupts go back on (0x326EE0) and the result is the status call's (below 0) or -1; then the 0x280-byte saved
// context below its stack top (stack + size - 0x2A0) is cleared but for +0x1C0..+0x1FF, whose four words are widened to
// doublewords (each high one cleared), a0 (+0x40) becomes arg, interrupts go back on, and the result is
// 0x321140(thread, arg)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x322228, ResetAndStartThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t thread = arg(ctx, 0), param = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t info = frame.at(0);
    if (jal(rdram, ctx, runtime, 0x321D48u) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x326E90u) == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const int32_t status = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x321220u, {thread, info}));
    if (status < 0)
    {
        jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, static_cast<uint32_t>(status));
        return;
    }
    if (g.ld32(info) != 0x10)
    {
        jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t context = g.ld32(info + 8) + g.ld32(info + 0xC) - 0x2A0;
    const uint32_t q = context & ~15u; // sq
    for (uint32_t off = 0; off < 0x280; off += 8)
        if (off < 0x1C0 || off >= 0x200)
            g.st64(q + off, 0);
    g.st64(context + 0x40, sext(param));
    for (uint32_t off = 0x1C0; off < 0x200; off += 0x10)
    {
        g.st64(context + off, sext(g.ld32(context + off)));
        g.st64(context + off + 8, 0);
    }
    jal(rdram, ctx, runtime, 0x326EE0u);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321140u, {thread, param})), retVoid(ctx));
}
