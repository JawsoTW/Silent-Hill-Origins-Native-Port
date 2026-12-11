// 0x29EFB0 FilebufConstruct(fb) (C++ library): filebuf::filebuf(): the streambuf base (0x29B7C0(fb, 0)), the filebuf
// vtable 0x6AD920 at +0x50, then the file state is reset (0x2A2B30); returns fb. (The exception clean-up code after it
// is never reached through a plain return.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29EFB0, FilebufConstruct, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x29B7C0u, {fb, 0});
    g.st32(fb + 0x50u, 0x6AD920u);
    setReg(ctx, 3, 0x6AD920u);
    call(rdram, ctx, runtime, 0x2A2B30u, {fb});
    return ret(ctx, fb);
}
