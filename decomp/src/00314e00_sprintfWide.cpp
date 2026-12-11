// 0x314E00 sprintfWide (buf, fmt, ...): newlib a sprintf that ends with two 0 bytes: a string FILE in a 0xE0-byte stack frame (_p = _bf._base = buf, _w = _bf._size
// = 0x7FFFFFFF, flags 0x208, _data = _impure_ptr); the other arguments saved after it (a2-t3 as doublewords, f12-f18);
// r = 0x31AA80(&file, fmt, &args), then _p[0] = _p[1] = 0; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x314E00, sprintfWide, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t buf = arg(ctx, 0), fmt = arg(ctx, 1);
    const uint32_t file = frame.at(0), args = frame.at(0xB0);
    const uint32_t reent = g.ld32(0x686CCCu);
    for (int i = 2; i < 8; ++i)
        g.st64(args + 8 * (i - 2), reg64(ctx, 4 + i));
    g.st32(file + 0x14, 0x7FFFFFFFu);
    g.st32(file + 8, 0x7FFFFFFFu);
    for (int i = 0; i < 4; ++i)
        g.stf(frame.at(0xA0 + 4 * i), ctx->f[12 + 2 * i]);
    g.st16(file + 0xC, 0x208);
    g.st32(file + 0x10, buf);
    g.st32(file + 0x54, reent);
    g.st32(file, buf);
    const uint32_t r = jal(rdram, ctx, runtime, 0x31AA80u, {file, fmt, args});
    g.st8(g.ld32(file), 0);
    g.st8(g.ld32(file) + 1, 0);
    ret(ctx, r);
}
