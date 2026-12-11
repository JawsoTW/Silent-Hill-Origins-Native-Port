// 0x2233D0 TextureStreamRead2233D0(stream) (RenderWare texture stream read): a struct chunk (0x249C28 type 1,
// version 0x35000..0x37002 else error 0x80000004) holding the filter / addressing word: a V addressing nibble of 0
// takes the U one. While the two names are read (0x24F648, texture then mask) and the texture is found or made
// (0x22B0D8), mipmapping (0x22AA38) is on for the mipmap filter modes 3..6, with automipmapping (0x22AA78) on unless
// flag bit 0 of the word's top half is set; both settings are put back afterwards (0x22AA58 / 0x22AA98). A texture
// nobody else holds (reference count +0x54 == 1) gets the word's low half at +0x50 and reads its extension data
// (0x24DC20 with the registry at 0x5C0448); one already held skips it (0x24DFA0). Returns the texture, or 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2233D0, TextureStreamRead2233D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x180);
    std::memcpy(mem(rdram, frame.at(0x160)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x170)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x150)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x140)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x130)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0x120), reg64(ctx, 31));
    // the game keeps its locals in s0-s4, and the callees save those on the stack where later (faked) reads find
    // them, so they hold the same values here; the caller's are put back on the way out
    struct Restore
    {
        uint8_t *rdram;
        R5900Context *ctx;
        uint32_t base;
        ~Restore()
        {
            static const uint32_t kAt[5] = {0x170, 0x160, 0x150, 0x140, 0x130};
            for (int i = 0; i < 5; ++i)
                std::memcpy(&ctx->r[16 + i], ps2x_decomp::mem(rdram, base + kAt[i]), 16);
        }
    } restoreSaved{rdram, ctx, frame.at(0)};
    auto keep = [&](int s, uint32_t v) { setReg(ctx, 16 + s, v); };
    const uint32_t stream = arg(ctx, 0);
    keep(1, stream);
    const uint32_t name = frame.at(0), mask = frame.at(0x80), error = frame.at(0x100);
    const uint32_t length = frame.at(0x110), version = frame.at(0x114), word = frame.at(0x118);
    constexpr uint32_t kRegistry = 0x5C0448u;

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, length, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        setReg(ctx, 6, g.ld32(length));
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st32(word, 0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, word, g.ld32(length)}) != g.ld32(length))
        return ret(ctx, 0);

    const uint32_t bits = g.ld32(word);
    const uint32_t filter = bits & 0xFFu, addressU = (bits >> 8) & 0xFu;
    if (((bits >> 12) & 0xFu) == 0)
        g.st32(word, bits | (addressU << 12));
    const uint32_t flags = g.ld16(word + 2u);
    keep(4, filter);
    keep(0, flags);
    const uint32_t oldMipmapping = call(rdram, ctx, runtime, 0x22AA58u, {});
    keep(2, oldMipmapping);
    const uint32_t oldAutoMipmapping = call(rdram, ctx, runtime, 0x22AA98u, {});
    keep(3, oldAutoMipmapping);
    if (filter - 3u < 4u)
    {
        call(rdram, ctx, runtime, 0x22AA38u, {1});
        call(rdram, ctx, runtime, 0x22AA78u, {(flags & 1u) ? 0u : 1u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x22AA38u, {0});
        call(rdram, ctx, runtime, 0x22AA78u, {0});
    }
    auto restore = [&]
    {
        call(rdram, ctx, runtime, 0x22AA38u, {oldMipmapping});
        call(rdram, ctx, runtime, 0x22AA78u, {oldAutoMipmapping});
    };

    const bool gotName = call(rdram, ctx, runtime, 0x24F648u, {name, stream}) != 0;
    keep(0, mask);
    if (!gotName || call(rdram, ctx, runtime, 0x24F648u, {mask, stream}) == 0)
    {
        restore();
        return ret(ctx, 0);
    }
    const uint32_t texture = call(rdram, ctx, runtime, 0x22B0D8u, {name, mask});
    keep(0, texture);
    if (texture == 0)
    {
        call(rdram, ctx, runtime, 0x24DFA0u, {kRegistry, stream});
        restore();
        return ret(ctx, 0);
    }
    restore();
    if (g.ld32(texture + 0x54u) == 1)
    {
        g.st32(texture + 0x50u, g.ld16(word));
        return ret(ctx, call(rdram, ctx, runtime, 0x24DC20u, {kRegistry, stream, texture}) != 0 ? texture : 0u);
    }
    return ret(ctx, call(rdram, ctx, runtime, 0x24DFA0u, {kRegistry, stream}) != 0 ? texture : 0u);
}
