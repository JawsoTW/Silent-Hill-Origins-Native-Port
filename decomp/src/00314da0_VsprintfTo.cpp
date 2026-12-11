// 0x314DA0 VsprintfTo (buf, fmt, ap): newlib vsprintf: a string FILE on the stack (pointer and base = buf, sizes 0x7FFFFFFF,
// flags 0x208, reent = the word at 0x686CCC), 0x317F90(&file, fmt, ap) (a3 = buf, t0 = reent as the game leaves them),
// then puts the ending 0 where the file pointer stopped; returns the count
#include "decomp_d.h"

PS2X_DECOMP(0x314DA0, VsprintfTo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t buf = arg(ctx, 0), file = frame.at(0);
    const uint32_t reent = g.ld32(0x686CCCu);
    g.st32(file + 0x14, 0x7FFFFFFFu);
    g.st32(file + 0x8, 0x7FFFFFFFu);
    g.st16(file + 0xC, 0x208);
    g.st32(file + 0x10, buf);
    g.st32(file + 0x54, reent);
    g.st32(file + 0x0, buf);
    setReg(ctx, 7, buf);
    setReg(ctx, 8, reent);
    jal(rdram, ctx, runtime, 0x317F90u, {file});
    g.st8(g.ld32(file), 0);
    retVoid(ctx);
}
