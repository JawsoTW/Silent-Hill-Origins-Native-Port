// 0x20DC50 JpegResetErrorMgr(cinfo): libjpeg's reset_error_mgr: with err = cinfo->err (+0): num_warnings
// (doubleword err+0x70) = 0, then (err read again) msg_code (err+0x14) = 0. Returns the first err.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20DC50, JpegResetErrorMgr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t holder = arg(ctx, 0);
    const uint32_t p = ld32(rdram, holder);
    st<uint64_t>(rdram, p + 0x70u, 0);
    const uint32_t again = ld32(rdram, holder); // the store above may have changed it
    st32(rdram, again + 0x14u, 0);
    setReg(ctx, 3, again);
    ret(ctx, p);
}
