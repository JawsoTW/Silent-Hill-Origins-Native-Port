// 0x1DDC30 InitBufferPlugin_1DDC30(obj): takes a buffer from the pool at 0x33E690 (AllocBuffer10), stores it in the
// slot at 0x730FC8 + [0x33E688], makes room for 100 entries in the pool's array (ArrayAddSpace24A378(pool+0x10,
// 100, pool+4, slot)) and clears word +4 of that array. Returns obj.
// (Its funcs2 start 0x1DDC28 is the previous function's last stack fixup.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DDC30, InitBufferPlugin_1DDC30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t pool = 0x33E690u;
    setReg(ctx, 16, pool);
    setReg64(ctx, 17, obj);
    setReg(ctx, 4, pool);
    call(rdram, ctx, runtime, 0x2EE808u, {}); // AllocBuffer10(pool)
    const uint32_t buffer = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t slot = g.ld32(0x33E688u) + 0x730FC8u;
    setReg(ctx, 7, slot);
    setReg(ctx, 3, 0x730FC8u);
    setReg(ctx, 4, g.ld32(pool + 0x10u));
    setReg(ctx, 5, 100u);
    setReg(ctx, 6, g.ld32(pool + 4u));
    g.st32(slot, buffer);
    call(rdram, ctx, runtime, 0x24A378u, {}); // ArrayAddSpace24A378(array, 100, count, slot)
    const uint32_t array = g.ld32(pool + 0x10u);
    setReg(ctx, 3, array);
    setReg64(ctx, 2, obj);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    g.st32(array + 4u, 0u);
    retVoid(ctx);
}
