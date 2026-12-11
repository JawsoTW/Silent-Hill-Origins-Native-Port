// 0x1A9910 InitStack_1A9910(obj): sets the type table +0 = 0x69B4F8 and sets up the part at +4 with 0x1A9B90(obj +4).
// Returns obj. The function list runs this entry on into the next functions (called through tables); only this
// first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9910, InitStack_1A9910, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    g.st32(obj, 0x69B4F8u);
    call(rdram, ctx, runtime, 0x1A9B90u, {obj + 4u});
    ret(ctx, obj);
}
