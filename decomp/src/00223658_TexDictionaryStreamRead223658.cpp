// 0x223658 TexDictionaryStreamRead223658(stream) (RenderWare's RwTexDictionaryStreamRead): finds the struct chunk
// (0x249C28 type 1; a version outside 0x35000..0x37002 reports error 0x80000004 through 0x24A120 / 0x24A068 and
// returns NULL) and reads it (0x24D518: the texture count at sp + 0, the device id at sp + 2; a short read returns
// NULL). A device id that is set must match the device's (0x225678 request 0x16 on 0x730FD8) when that is set too.
// Then a dictionary is created (0x22AAC8) and for each texture a texture-native chunk (type 0x15, same version
// check) is read by the driver's reader (0x730FC8 +0xB0), its plugin data read (0x24DC20 with 0x5C0448) and the
// texture added (0x22AF48). Last the dictionary's own plugin data (0x24DC20 with 0x5C0460); any failure on the way
// destroys the dictionary's textures (0x22AC58 with 0x223630) and the dictionary (0x22ABB0) and returns NULL.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x223658, TexDictionaryStreamRead223658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xE0);
    static const uint32_t kAt[8] = {0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    std::memcpy(&rdram[frame.at(0x50)], &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        std::memcpy(&ctx->r[30], &rdram[frame.at(0x50)], 16);
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t header = sp + 0u, length = sp + 0x30u, version = sp + 0x34u, texture = sp + 0x38u;
    auto findChunk = [&](uint32_t type) // 0x249C28(stream, type, &length, &version)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, type);
        setReg(ctx, 6, length);
        setReg(ctx, 7, version);
        return call(rdram, ctx, runtime, 0x249C28u);
    };
    auto versionOk = [&]() { return g.ld32(version) - 0x35000u < 0x2003u; };
    auto reportBadVersion = [&]()
    {
        g.st32(sp + 0x20u, 1);
        g.st32(sp + 0x24u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {sp + 0x20u});
        finish(0);
    };

    if (findChunk(1) == 0)
        return finish(0);
    if (!versionOk())
    {
        setReg(ctx, 6, g.ld32(length));
        return reportBadVersion();
    }
    g.st32(header, 0);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, header);
    setReg(ctx, 6, g.ld32(length));
    if (call(rdram, ctx, runtime, 0x24D518u) != g.ld32(length))
        return finish(0);

    g.st16(sp + 0x10u, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 0x16u, sp + 0x10u, 0u, 0u});
    const uint32_t deviceId = g.ld8(sp + 0x10u);
    g.st16(sp + 0x10u, static_cast<uint16_t>(deviceId));
    if (deviceId != 0 && g.ld16(header + 2u) != 0 && deviceId != g.ld16(header + 2u))
        return finish(0);

    const uint32_t dictionary = call(rdram, ctx, runtime, 0x22AAC8u);
    if (dictionary == 0)
        return finish(0);
    auto destroy = [&]()
    {
        call(rdram, ctx, runtime, 0x22AC58u, {dictionary, 0x223630u, 0u});
        call(rdram, ctx, runtime, 0x22ABB0u, {dictionary});
        finish(0);
    };

    for (;;) // the texture count counts down through 0xFFFF
    {
        const uint16_t left = static_cast<uint16_t>(g.ld16(header) - 1u);
        g.st16(header, left);
        if (left == 0xFFFFu)
            break;
        if (findChunk(0x15) == 0)
            return destroy();
        if (!versionOk())
        {
            call(rdram, ctx, runtime, 0x22AC58u, {dictionary, 0x223630u, 0u});
            call(rdram, ctx, runtime, 0x22ABB0u, {dictionary});
            return reportBadVersion();
        }
        const uint32_t reader = g.ld32(0x730FC8u + 0xB0u);
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, texture);
        setReg(ctx, 6, g.ld32(length));
        if (call(rdram, ctx, runtime, reader) == 0)
        {
            setReg(ctx, 6, g.ld32(texture));
            return destroy();
        }
        const uint32_t tex = g.ld32(texture);
        if (tex == 0)
        {
            setReg(ctx, 6, tex);
            return destroy();
        }
        setReg(ctx, 4, 0x5C0448u);
        setReg64(ctx, 5, stream);
        setReg(ctx, 6, tex);
        if (call(rdram, ctx, runtime, 0x24DC20u) == 0)
            return destroy();
        call(rdram, ctx, runtime, 0x22AF48u, {dictionary, g.ld32(texture)});
    }
    setReg(ctx, 4, 0x5C0460u);
    setReg64(ctx, 5, stream);
    setReg(ctx, 6, dictionary);
    if (call(rdram, ctx, runtime, 0x24DC20u) != 0)
        return finish(dictionary);
    destroy();
}
