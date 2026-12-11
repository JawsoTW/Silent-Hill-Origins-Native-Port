// 0x221F10 StoreIndexedByte144(obj, info, index, outPtr, add): *(*outPtr + add) = the byte at obj's table (+0x144)
// + 0x80 + ((*index (short) * the word at info->+0x50->+0 + 4) >> 3 & 0x3FF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x221F10, StoreIndexedByte144, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1), indexAt = arg(ctx, 2), outAt = arg(ctx, 3);
    const uint32_t sub = g.ld32(info + 0x50u);
    const int32_t index = static_cast<int16_t>(g.ld16(indexAt));
    const int32_t scale = static_cast<int32_t>(g.ld32(sub));
    const uint32_t table = g.ld32(obj + 0x144u);
    const int64_t product = static_cast<int64_t>(index) * scale; // mult: LO / HI too
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t out = g.ld32(outAt) + reg(ctx, 8);
    const uint64_t biased = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))) + 4u;
    const uint32_t slot = static_cast<uint32_t>(static_cast<int64_t>(biased << 29) >> 32) & 0x3FFu;
    const uint32_t byteAt = table + slot;
    const uint8_t value = g.ld8(byteAt + 0x80u);
    g.st8(out, value);
    setReg(ctx, 9, static_cast<uint32_t>(index));
    setReg(ctx, 3, slot);
    setReg(ctx, 5, byteAt);
    setReg(ctx, 4, out);
    return ret(ctx, value);
}
