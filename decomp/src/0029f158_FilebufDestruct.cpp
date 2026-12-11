// 0x29F158 FilebufDestruct(fb, flags) (C++ library): filebuf::~filebuf(): the filebuf vtable 0x6AD920 again at +0x50;
// when a file is open (+0x38 >= 0) the pending output (pbase +0x10 .. pptr +0x14) is written (0x2A2E98) and, unless
// _flags has 0x40 (don't close), the file is closed through the vtable's +0x84 slot; then the streambuf base
// destructor (0x29B7F8(fb, flags)), whose result is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F158, FilebufDestruct, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(fb + 0x50u, 0x6AD920u);
    if (static_cast<int32_t>(g.ld32(fb + 0x38u)) >= 0)
    {
        const uint32_t pbase = g.ld32(fb + 0x10u);
        call(rdram, ctx, runtime, 0x2A2E98u, {fb, pbase, g.ld32(fb + 0x14u) - pbase});
        if ((g.ld32(fb) & 0x40u) == 0)
            call(rdram, ctx, runtime, g.ld32(g.ld32(fb + 0x50u) + 0x84u), {fb});
    }
    call(rdram, ctx, runtime, 0x29B7F8u, {fb, flags});
    ctx->pc = reg(ctx, 31);
}
