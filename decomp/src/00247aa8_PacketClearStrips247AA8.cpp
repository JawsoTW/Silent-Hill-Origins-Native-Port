// 0x247AA8 PacketClearStrips247AA8(skip): unless skip, adds a GS packet that fills the current camera raster
// (engine +0x60: width +0xC, height +0x10) in 16-pixel-wide strips: a flush (0x2479C8), a primitive block of
// width/16 * 4 + 0xC registers (0x247930), XYOFFSET 0, SCISSOR to the raster, FRAME / TEST / PRIM / RGBAQ settings
// built from the saved FRAME (0x6B34C8: base +0..8, width +16..21) and 0x6B34C0, then per strip two XYZ2 pairs
// (0x80 / 0x88 apart, 0x100 a strip), then the saved XYOFFSET / 0x42 / FRAME / SCISSOR values back (0x6B34D8,
// 0x6B3500, 0x6B34C8, 0x6B34E0), the block end (0x247990) and another flush. Always clears the word at 0x6B4138.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x247AA8, PacketClearStrips247AA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[23], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t skip = arg(ctx, 0);

    const uint64_t savedFrame = g.ld64(0x6B34C8u);
    const uint64_t frameWidth = (static_cast<int64_t>(savedFrame) >> 16) & 0x3Fu;
    const uint64_t frameBase = savedFrame & 0x1FFu;
    const uint32_t engine = g.ld32(rw_engine::kGlobals);
    const uint32_t raster = g.ld32(engine + 0x60u);
    const int32_t height = static_cast<int32_t>(g.ld32(raster + 0x10u));
    const int32_t width = static_cast<int32_t>(g.ld32(raster + 0xCu));
    if (skip != 0)
    {
        setReg64(ctx, 3, frameWidth);
        setReg(ctx, 5, raster);
        setReg(ctx, 6, engine);
        g.st32(0x6B4138u, 0);
        return ret(ctx, static_cast<uint32_t>(frameBase));
    }

    auto add = [&](uint64_t reg, uint64_t value) // PacketAddQword(reg, value), both 64-bit
    {
        setReg64(ctx, 4, reg);
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x247998u, {});
    };
    auto sext = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const int32_t strips = width / 16;
    setReg(ctx, 5, raster);
    setReg(ctx, 6, engine);
    call(rdram, ctx, runtime, 0x2479C8u, {});
    call(rdram, ctx, runtime, 0x247930u, {static_cast<uint32_t>(strips) * 4u + 0xCu});
    add(0x18, 0);
    add(0x40, (sext(static_cast<uint32_t>(width)) << 16) | (sext(static_cast<uint32_t>(height) << 1) << 48));
    add(0x4E, g.ld64(0x6B34C0u) | 0x100000000ull);
    add(0x47, 0x30002u);
    add(0, 0x116u);
    add(1, 0x80808080u);
    add(0x4C, frameBase | (frameWidth << 16) | 0x3FFF0A000000ull);
    add(6, (frameWidth << 14) | (frameBase << 5) | 0xEA8A00000ull);
    add(0x14, 0x201u);
    if (strips > 0)
    {
        const uint64_t top = sext(static_cast<uint32_t>(height) << 5) << 16;
        const uint64_t bottom = sext((static_cast<uint32_t>(height) << 5) + 8u) << 16;
        uint64_t x0 = 8, x1 = 0x80, x2 = 0x88, x3 = 0x100;
        for (int32_t i = strips; i != 0; --i, x0 += 0x100, x1 += 0x100, x2 += 0x100, x3 += 0x100)
        {
            add(3, x0 | 0x80000u);
            add(5, x1);
            add(3, x2 | bottom);
            add(5, x3 | top);
        }
    }
    add(0x18, g.ld64(0x6B34D8u));
    add(0x42, g.ld64(0x6B3500u));
    add(0x4C, g.ld64(0x6B34C8u));
    add(0x40, g.ld64(0x6B34E0u));
    call(rdram, ctx, runtime, 0x247990u, {});
    call(rdram, ctx, runtime, 0x2479C8u, {});
    g.st32(0x6B4138u, 0);
    return retVoid(ctx);
}
