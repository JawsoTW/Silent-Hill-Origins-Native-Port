// 0x313F98 sscanf (str, fmt, ...) (newlib sscanf.c): saves the variable arguments (a2-t3, f12/f14/f16/f18) in the frame, makes a
// read-only string FILE on the stack (flags 4, _p = _bf._base = str, _r = _bf._size = strlen 0x312AE0, _read = 0x313F90,
// no ungetc or line buffers, _data = the reent at 0x686CCC) and returns __svfscanf (0x3141A0)(&file, fmt, args)
#include "decomp_d.h"

PS2X_DECOMP(0x313F98, sscanf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint64_t str64 = reg64(ctx, 4), fmt64 = reg64(ctx, 5);
    const uint32_t str = static_cast<uint32_t>(str64);
    const uint32_t file = frame.at(0), args = frame.at(0xC0);
    g.st64(args, reg64(ctx, 6));
    g.st16(file + 0xC, 4);
    g.st64(args + 8, reg64(ctx, 7));
    g.st64(args + 0x10, reg64(ctx, 8));
    g.st64(args + 0x18, reg64(ctx, 9));
    g.st64(args + 0x20, reg64(ctx, 10));
    g.st64(args + 0x28, reg64(ctx, 11));
    g.stf(frame.at(0xB0), ctx->f[12]);
    g.stf(frame.at(0xB4), ctx->f[14]);
    g.stf(frame.at(0xB8), ctx->f[16]);
    g.stf(frame.at(0xBC), ctx->f[18]);
    g.st32(file, str);
    g.st32(file + 0x10, str);
    setReg64(ctx, 4, str64);
    jal(rdram, ctx, runtime, 0x312AE0u);
    const uint32_t len = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t reent = g.ld32(0x686CCCu);
    g.st32(file + 0x14, len);
    g.st32(file + 0x54, reent);
    g.st32(file + 0x20, 0x313F90u);
    g.st32(file + 4, len);
    g.st32(file + 0x30, 0);
    g.st32(file + 0x44, 0);
    setReg(ctx, 4, file);
    setReg64(ctx, 5, fmt64);
    setReg(ctx, 6, args);
    jal(rdram, ctx, runtime, 0x3141A0u);
    retVoid(ctx);
}
