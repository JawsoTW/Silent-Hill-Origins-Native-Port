// 0x206608 Call202570Product(unused, count, size): 0x202570(count * size, 0x2F) (EE mult: low 32 bits of the
// signed product, which also lands in LO / HI).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206608, Call202570Product, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 1))) *
                            static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 2)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    ctx->lo = sext(bytes);
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    call(rdram, ctx, runtime, 0x202570u, {bytes, 0x2Fu});
    retVoid(ctx);
}
