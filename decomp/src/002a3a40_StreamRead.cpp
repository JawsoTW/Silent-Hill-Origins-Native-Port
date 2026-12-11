// 0x2A3A40 StreamRead (s, buf, n): n == 1 reads one byte (from the buffer state s->+0x58 when its count +4 has one left, else
// 0x313E20(state) refills; -1 means the end, giving 0, else 1); any other n reads with 0x313510(buf, 1, n, state) and returns
// that as a 32-bit unsigned count
#include "decomp_d.h"

PS2X_DECOMP(0x2A3A40, StreamRead, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint64_t buf64 = reg64(ctx, 5);
    if (reg64(ctx, 6) != 1)
    {
        const uint32_t state = g.ld32(s + 0x58);
        setReg64(ctx, 4, buf64);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, arg(ctx, 2));
        setReg(ctx, 7, state);
        jal(rdram, ctx, runtime, 0x313510u);
        setReg64(ctx, 2, static_cast<uint32_t>(reg64(ctx, 2)));
        retVoid(ctx);
        return;
    }
    const uint32_t state = g.ld32(s + 0x58);
    const uint32_t left = g.ld32(state + 4) - 1;
    g.st32(state + 4, left);
    uint64_t c;
    if (static_cast<int32_t>(left) >= 0)
    {
        const uint32_t p = g.ld32(state);
        c = g.ld8(p);
        g.st32(state, p + 1);
    }
    else
    {
        jal(rdram, ctx, runtime, 0x313E20u, {state});
        c = reg64(ctx, 2);
    }
    if (c == ~0ull)
    {
        ret(ctx, 0);
        return;
    }
    g.st8(static_cast<uint32_t>(buf64), static_cast<uint8_t>(c));
    ret(ctx, 1);
}
