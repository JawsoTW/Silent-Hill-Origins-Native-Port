// 0x2751E0 RegisteredTypeStreamRead(stream): reads an object of a registered type. Reads the version (u32, must
// be 0x100) and the type id (0x249EF8); the id is looked up in the type table at 0x705668 (gp[-0x784C] entries of
// 0x30 bytes, id at +0): not found reports error 0x1B7 (0x24A120(2), 0x24A068) and returns 0. Then reads the
// element count, a u32 and a real (0x249EA8), looks the type up again, and allocates (RwEngineInstance malloc
// 0x7310D0, hint 0x3001B) count * type[8] + type[0x2C] + 0x18 bytes: {type +0, count +4, the u32 +8, the real
// +0xC, elements +0x10 (= +0x18), extra +0x14 (after the elements when type[0x2C] > 0, else 0)} (the result is
// not checked before these stores). The type's reader type[0x20](stream, object) is then called (first lookup's
// entry) and the object returned; any failed read returns 0.
// (The game unrolls the lookups by four; their a0-a2 / t0-t2 are left as in the game.)
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2751E0, RegisteredTypeStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // errors +0 / +0x10, version +0x20, id +0x24, count +0x28, u32 +0x2C, real +0x30
    const uint32_t stream = arg(ctx, 0);
    constexpr uint32_t kTypes = 0x705668u, kMalloc = 0x7310D0u;
    // the game's prologue saves (sq / sd / swc1 into its frame) and epilogue loads: callees can see them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x70, 18}, {0x90, 16}, {0x80, 17}, {0x60, 19}, {0x50, 20}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x40, 31, false);
    g.st32(stackFrame.at(0xA0), std::bit_cast<uint32_t>(ctx->f[20]));
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x40, 31, false);
        ctx->f[20] = std::bit_cast<float>(g.ld32(stackFrame.at(0xA0)));
        return ret(ctx, value);
    };
    auto readU32 = [&](uint32_t to) { return call(rdram, ctx, runtime, 0x249EF8u, {stream, to, 4}) != 0; };
    // the type with this id, or 0 (after reporting error 0x1B7 through the error at `error`), with the search's
    // registers left as the game's unrolled loop leaves them
    auto findType = [&](uint32_t id, uint32_t error) -> uint32_t {
        const int32_t n = static_cast<int32_t>(g.ld32(reg(ctx, 28) - 0x784Cu));
        setReg(ctx, 6, 0);
        setReg(ctx, 7, id);
        setReg(ctx, 4, static_cast<uint32_t>(n));
        int32_t found = -1;
        if (n > 0)
        {
            const uint32_t r = static_cast<uint32_t>(n) & 3u;
            setReg(ctx, 9, static_cast<uint32_t>(n));
            setReg(ctx, 10, 0x700000u);
            for (int32_t k = 0; k < n; ++k)
                if (g.ld32(kTypes + static_cast<uint32_t>(k) * 0x30u) == id)
                {
                    found = k;
                    break;
                }
            if (found >= 0)
            {
                const uint32_t k = static_cast<uint32_t>(found);
                const uint32_t start = k < r ? k : r + (k - r) / 4u * 4u; // the unrolled block it was found in
                setReg(ctx, 4, kTypes + k * 0x30u);
                setReg(ctx, 5, kTypes + start * 0x30u);
                setReg(ctx, 6, start);
                setReg(ctx, 8, kTypes + (k < r ? k : r) * 0x30u);
                return kTypes + k * 0x30u;
            }
            setReg(ctx, 4, kTypes + static_cast<uint32_t>(n - 1) * 0x30u);
            setReg(ctx, 5, kTypes + static_cast<uint32_t>(n) * 0x30u);
            setReg(ctx, 6, static_cast<uint32_t>(n));
            setReg(ctx, 8, kTypes + r * 0x30u);
        }
        g.st32(error, 0x1B7);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {2}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return 0;
    };
    setReg(ctx, 18, stream);

    const uint32_t versionAt = stackFrame.at(0x20), idAt = stackFrame.at(0x24), countAt = stackFrame.at(0x28);
    const uint32_t wordAt = stackFrame.at(0x2C), realAt = stackFrame.at(0x30);
    if (!readU32(versionAt) || g.ld32(versionAt) != 0x100u || !readU32(idAt))
        return finish(0);
    const uint32_t reader = findType(g.ld32(idAt), stackFrame.at(0));
    setReg(ctx, 19, reader);
    if (reader == 0 || !readU32(countAt) || !readU32(wordAt) ||
        call(rdram, ctx, runtime, 0x249EA8u, {stream, realAt, 4}) == 0)
        return finish(0);

    setReg(ctx, 11, stackFrame.at(0x10));
    const uint32_t count = g.ld32(countAt), word = g.ld32(wordAt);
    setReg(ctx, 17, count);
    setReg(ctx, 20, word);
    const float real = std::bit_cast<float>(g.ld32(realAt));
    ctx->f[20] = real;
    const uint32_t type = findType(g.ld32(idAt), stackFrame.at(0x10));
    setReg(ctx, 16, type);
    if (type == 0)
        return finish(0);

    setReg(ctx, 6, 0x730000u);
    const uint32_t object =
        call(rdram, ctx, runtime, g.ld32(kMalloc), {count * g.ld32(type + 8u) + g.ld32(type + 0x2Cu) + 0x18u, 0x3001Bu});
    g.st32(object + 8u, word);
    g.st32(object + 4u, count);
    g.st32(object + 0xCu, std::bit_cast<uint32_t>(real));
    g.st32(object, type);
    g.st32(object + 0x10u, object + 0x18u);
    if (static_cast<int32_t>(g.ld32(type + 0x2Cu)) > 0)
    {
        const uint32_t elements = count * g.ld32(type + 8u);
        setReg(ctx, 4, elements);
        g.st32(object + 0x14u, elements + object + 0x18u);
    }
    else
        g.st32(object + 0x14u, 0);
    setReg(ctx, 16, object);
    if (object == 0)
        return finish(0);
    call(rdram, ctx, runtime, g.ld32(reader + 0x20u), {stream, object});
    return finish(object);
}
