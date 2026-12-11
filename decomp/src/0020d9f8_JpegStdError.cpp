// 0x20D9F8 JpegStdError(err): libjpeg's jpeg_std_error: fills in the error manager: methods {+0 error_exit
// 0x20DA68, +4 emit_message 0x20DAC0, +8 output_message 0x20DA98, +0xC format_message 0x20DB38, +0x10
// reset_error_mgr 0x20DC50}, +0x78 message table 0x6A4020, +0x7C last message 0x7B, and +0x68, +0x70
// (doubleword), +0x14, +0x80, +0x84, +0x88 = 0. Returns err.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D9F8, JpegStdError, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t src = arg(ctx, 0);
    st32(rdram, src + 0x0u, 0x20DA68u);
    st32(rdram, src + 0x4u, 0x20DAC0u);
    st32(rdram, src + 0x8u, 0x20DA98u);
    st32(rdram, src + 0xCu, 0x20DB38u);
    st32(rdram, src + 0x10u, 0x20DC50u);
    st32(rdram, src + 0x78u, 0x6A4020u);
    st32(rdram, src + 0x7Cu, 0x7Bu);
    st32(rdram, src + 0x68u, 0);
    st<uint64_t>(rdram, src + 0x70u, 0);
    st32(rdram, src + 0x14u, 0);
    st32(rdram, src + 0x80u, 0);
    st32(rdram, src + 0x84u, 0);
    st32(rdram, src + 0x88u, 0);
    setReg(ctx, 3, 0x20DAC0u);
    ret(ctx, src);
}
