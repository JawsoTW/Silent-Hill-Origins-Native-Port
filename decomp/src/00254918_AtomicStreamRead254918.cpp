// 0x254918 AtomicStreamRead254918(stream, frames, geometries) (RenderWare atomic stream read): a struct chunk
// (0x249C28 type 1, version 0x35000..0x37002) of four words {frame index, geometry index, flags, unused} read into a
// zeroed quadword; a new atomic (0x2552E0) gets the flags byte at +2, its frame from the frame list {array +0,
// count +4} when that has any (0x255FC0), and its geometry from the geometry list the same way (0x255408(atomic,
// geometry, 0)) or else from a geometry chunk (type 0xF, 0x256D38) that it then holds alone (0x256C20 drops the
// read's reference). Extension data comes last (0x24DC20 with the atomic registry at 0x5C11E0, the words at
// 0x6B3FB0 / 0x6B3FB4 cleared first), then the rights callback (0x24DDB0) when gp-0x70C0 is set. Returns the atomic;
// failures report error 0x8000001A (or 0x80000004 for a bad version, {2, code}) and give 0, destroying the atomic
// (0x2554D0) only in the geometry chunk steps.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x254918, AtomicStreamRead254918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    // the game's locals live in s0-s5 while its callees run (they save them on the stack); the caller's come back
    struct Restore
    {
        uint8_t *rdram;
        R5900Context *ctx;
        uint32_t base;
        ~Restore()
        {
            static const uint32_t kAt[6] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40};
            for (int i = 0; i < 6; ++i)
                std::memcpy(&ctx->r[16 + i], ps2x_decomp::mem(rdram, base + kAt[i]), 16);
        }
    } restoreSaved{rdram, ctx, frame.at(0)};
    auto keep = [&](int s, uint32_t v) { setReg(ctx, 16 + s, v); };
    const uint32_t stream = arg(ctx, 0), frames = arg(ctx, 1), geometries = arg(ctx, 2);
    const uint32_t error = frame.at(0), data = frame.at(0x10), length = frame.at(0x20), version = frame.at(0x24);
    constexpr uint32_t kRegistry = 0x5C11E0u;
    keep(2, stream);
    keep(3, frames);
    keep(4, version);
    keep(5, geometries);

    auto fail = [&](uint32_t code)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    auto goodVersion = [&] { return g.ld32(version) - 0x35000u < 0x2003u; };

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, length, version}) == 0)
        return fail(0x8000001Au);
    keep(0, 0xFFFCB000u);
    if (!goodVersion())
        return fail(0x80000004u);
    g.st64(data, 0);
    g.st64(data + 8u, 0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, data, g.ld32(length)}) != g.ld32(length))
        return fail(0x8000001Au);

    const uint32_t atomic = call(rdram, ctx, runtime, 0x2552E0u, {});
    keep(1, atomic);
    if (atomic == 0)
        return ret(ctx, 0);
    g.st8(atomic + 2u, g.ld8(data + 8u));
    if (g.ld32(frames + 4u) != 0)
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, g.ld32(g.ld32(frames) + 4u * g.ld32(data))});
    if (g.ld32(geometries + 4u) != 0)
        call(rdram, ctx, runtime, 0x255408u, {atomic, g.ld32(g.ld32(geometries) + 4u * g.ld32(data + 4u)), 0});
    else
    {
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0xF, 0, version}) == 0)
        {
            call(rdram, ctx, runtime, 0x2554D0u, {atomic});
            return fail(0x8000001Au);
        }
        if (!goodVersion())
        {
            call(rdram, ctx, runtime, 0x2554D0u, {atomic});
            return fail(0x80000004u);
        }
        const uint32_t geometry = call(rdram, ctx, runtime, 0x256D38u, {stream});
        keep(0, geometry);
        if (geometry == 0)
        {
            call(rdram, ctx, runtime, 0x2554D0u, {atomic});
            return fail(0x8000001Au);
        }
        call(rdram, ctx, runtime, 0x255408u, {atomic, geometry, 0});
        call(rdram, ctx, runtime, 0x256C20u, {geometry});
    }

    keep(0, kRegistry);
    g.st32(0x6B3FB0u, 0);
    g.st32(0x6B3FB4u, 0);
    if (call(rdram, ctx, runtime, 0x24DC20u, {kRegistry, stream, atomic}) == 0)
        return fail(0x8000001Au);
    const uint32_t rights = g.ld32(reg(ctx, 28) - 0x70C0u), rightsData = g.ld32(reg(ctx, 28) - 0x70BCu);
    setReg(ctx, 7, rightsData);
    if (rights != 0)
        call(rdram, ctx, runtime, 0x24DDB0u, {kRegistry, rights, atomic, rightsData});
    return ret(ctx, atomic);
}
