// 0x29D008 FilebufDoallocate(fb) (C++ library, filebuf::doallocate()): buf = malloc(0x400) (0x3151C8); if that
// failed returns -1 (EOF), else gives fb the buffer [buf, buf+0x400) it owns (0x29CB80 setb(fb, buf, end, 1)) and
// returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D008, FilebufDoallocate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t fb = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x3151C8u, {0x400});
    const uint64_t buf = reg64(ctx, 2);
    setReg64(ctx, 5, buf);
    if (buf == 0)
        return ret(ctx, 0xFFFFFFFFu);
    setReg64(ctx, 4, fb);
    setReg(ctx, 6, static_cast<uint32_t>(buf) + 0x400u);
    setReg(ctx, 7, 1);
    call(rdram, ctx, runtime, 0x29CB80u);
    ret(ctx, 1);
}
