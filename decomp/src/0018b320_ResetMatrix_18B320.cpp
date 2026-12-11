// 0x18B320 ResetMatrix_18B320(obj): func_18A8A8 (0x18A8A8)(obj); clears 0x20 bytes at +8 (memset (0x3124F4)); sets
// the RwMatrix at +0x50 to the identity (right +0x50, up +0x60, at +0x70, pos +0x80) and its flags +0x5C |= 0x20003
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18B320, ResetMatrix_18B320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x18A8A8u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x20});
    const uint32_t matrix = obj + 0x50;
    const uint32_t one = 0x3F800000u; // 1.0f
    g.st32(matrix + 0x28, one);       // at.z
    g.st32(matrix + 0x14, one);       // up.y
    g.st32(matrix + 0x00, one);       // right.x
    for (const uint32_t field : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
        g.st32(matrix + field, 0);
    const uint32_t flags = g.ld32(obj + 0x5C) | 0x20003u;
    g.st32(obj + 0x5C, flags);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    setReg(ctx, 3, matrix);
    setReg(ctx, 4, 0x20003u);
    ret(ctx, flags);
}
