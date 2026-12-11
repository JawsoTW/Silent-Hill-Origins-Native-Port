// 0x205F68 Call24D518Product(a, b, size, count): 0x24D518(a, b, size * count, count) (EE mult, low 32 bits of the
// signed product); returns size * count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205F68, Call24D518Product, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 2))) *
                            static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 3)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    ctx->lo = sext(bytes);
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    setReg(ctx, 6, bytes);
    call(rdram, ctx, runtime, 0x24D518u);
    ret(ctx, bytes);
}
