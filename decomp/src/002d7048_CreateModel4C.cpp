// 0x2D7048 CreateModel4C (obj): obj->+0x50 = 1, obj->+0x4C = 0x2B4AD0(0x60, 0x10, 0x30900), then 0x2B2CA0(obj, it) and
// 0x2D6B18(obj->+0x4C); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D7048, CreateModel4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, 1);
    const uint32_t model = jal(rdram, ctx, runtime, 0x2B4AD0u, {0x60u, 0x10u, 0x30900u});
    g.st32(obj + 0x4C, model);
    jal(rdram, ctx, runtime, 0x2B2CA0u, {obj, model});
    jal(rdram, ctx, runtime, 0x2D6B18u, {g.ld32(obj + 0x4C)});
    ret(ctx, obj);
}
