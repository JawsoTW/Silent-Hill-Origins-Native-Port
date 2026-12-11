// 0x2D6C00 Register2AD1F8 (obj): r = 0x2A9CC0(obj->+0x10->+0, obj->+0x10->+8, 1, frame) with a 0x40-byte stack frame, then
// 0x2AD1F8(obj->+0x24, obj, r); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D6C00, Register2AD1F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t info = g.ld32(obj + 0x10);
    const uint32_t r = jal(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(info), g.ld32(info + 8), 1u, frame.at(0)});
    jal(rdram, ctx, runtime, 0x2AD1F8u, {g.ld32(obj + 0x24), obj, r});
    ret(ctx, obj);
}
