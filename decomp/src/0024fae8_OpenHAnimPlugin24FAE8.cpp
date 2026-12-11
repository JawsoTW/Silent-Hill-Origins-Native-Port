// 0x24FAE8 OpenHAnimPlugin24FAE8(instance, offset): the HAnim plugin's open callback. Creates the hierarchy free
// list (0x24C338 RwFreeListCreateAndPreallocateSpace: 0x24-byte entries, the count per block at gp - 0x7A78,
// alignment 4, gp - 0x7A74 blocks preallocated in the space at 0x704270, flags 0x4011E) at 0x6B41A4 and registers
// the standard keyframe type (0x275CF8 with {id 1, key size 0x24 twice, the eight callbacks 0x251120 0x251868
// 0x251230 0x2521A8 0x252038 0x251E88 0x251F68 0x252028, 0, 0}). Returns instance, or 0 without a list.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24FAE8, OpenHAnimPlugin24FAE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    std::memcpy(&rdram[frame.at(0x50)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    uint64_t instance = reg64(ctx, 4);
    setReg64(ctx, 16, instance); // s0 (callees save it)
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x24u, g.ld32(gp - 0x7A78u), 4u, g.ld32(gp - 0x7A74u), 0x704270u, 0x4011Eu});
    if (list == 0)
        instance = 0;
    setReg64(ctx, 16, instance);
    static const uint32_t kCallbacks[8] = {0x251120u, 0x251868u, 0x251230u, 0x2521A8u,
                                           0x252038u, 0x251E88u, 0x251F68u, 0x252028u};
    const uint32_t info = frame.at(0);
    g.st32(info, 1);           // type id
    g.st32(info + 8u, 0x24);   // key frame size
    for (uint32_t i = 0; i < 8; ++i)
        g.st32(info + 0xCu + 4u * i, kCallbacks[i]);
    g.st32(info + 4u, 0x24);
    g.st32(info + 0x2Cu, 0);
    g.st32(info + 0x30u, 0);
    g.st32(0x6B41A4u, list);
    setReg64(ctx, 5, kCallbacks[0]);
    setReg64(ctx, 6, kCallbacks[1]);
    setReg64(ctx, 7, kCallbacks[2]);
    call(rdram, ctx, runtime, 0x275CF8u, {info});
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x50)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x40)));
    setReg64(ctx, 2, instance);
    ctx->pc = reg(ctx, 31);
}
