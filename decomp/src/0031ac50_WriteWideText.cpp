// 0x31AC50 WriteWideText (fd, text, n): for fd 1 or 2 writes the n 16-bit characters as bytes (their low byte), up to 32 at a time
// through a stack buffer, with 0x31AB48(fd, buf, count, 0), stopping early when a write gives 0 or less; returns the sum
// of the results; any other fd gets the raw 2n bytes and the result over n, times 2
#include "decomp_d.h"

PS2X_DECOMP(0x31AC50, WriteWideText, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = reg(ctx, 29), text = arg(ctx, 1);
    const uint64_t fd = reg64(ctx, 4), n = reg64(ctx, 2 + 4);
    if (static_cast<uint32_t>(fd) - 1 >= 2)
    {
        setReg64(ctx, 4, fd); // (the whole register, as the game passes it)
        setReg(ctx, 5, text);
        setReg(ctx, 6, static_cast<uint32_t>(n) << 1);
        setReg(ctx, 7, 0);
        jal(rdram, ctx, runtime, 0x31AB48u);
        if (n == 0)
            divZeroBreak(rdram, ctx, runtime); // (divu by the low word; the break tests the whole register)
        ret(ctx, divuLo(ctx, reg(ctx, 2), static_cast<uint32_t>(n)) << 1);
        return;
    }
    uint32_t total = 0;
    int64_t from = 0, to = n > 31 ? 32 : static_cast<int64_t>(n);
    for (;;)
    {
        uint32_t count = 0;
        for (int64_t i = from; i < to; i++)
            g.st8(sp + count++, g.ld8(text + static_cast<uint32_t>(i) * 2));
        from = to;
        setReg64(ctx, 4, fd);
        setReg(ctx, 5, sp);
        setReg(ctx, 6, count);
        setReg(ctx, 7, 0);
        jal(rdram, ctx, runtime, 0x31AB48u);
        const uint32_t done = reg(ctx, 2);
        total += done;
        if (static_cast<uint64_t>(to) == n || static_cast<int32_t>(done) <= 0)
            break;
        to = static_cast<int64_t>(sext(static_cast<uint32_t>(to) + 32));
        if (n < static_cast<uint64_t>(to))
            to = static_cast<int64_t>(n);
    }
    ret(ctx, total);
}
