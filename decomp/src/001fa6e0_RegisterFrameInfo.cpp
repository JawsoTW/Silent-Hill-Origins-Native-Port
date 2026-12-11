// 0x1FA6E0 RegisterFrameInfo(begin, object): __register_frame_info: object {+0 pc_begin 0, +4 pc_end 0, +8
// fde_begin = begin, +0xC = begin, +0x10 count 0, +0x14 next = the list at 0x701A50}, and object becomes the
// list head. Returns the old head.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FA6E0, RegisterFrameInfo, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t begin = arg(ctx, 0), object = arg(ctx, 1);
    const uint32_t head = ld32(rdram, 0x701A50u);
    st32(rdram, object + 0xCu, begin);
    st32(rdram, object + 0x14u, head);
    st32(rdram, 0x701A50u, object);
    st32(rdram, object + 8u, begin);
    st32(rdram, object + 4u, 0);
    st32(rdram, object + 0u, 0);
    st32(rdram, object + 0x10u, 0);
    setReg(ctx, 3, 0x700000u);
    ret(ctx, head);
}
