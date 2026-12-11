// 0x2883E8 PointArrayStreamWrite(array, stream): writes the array read by 0x288648 (and its chain at +0x14) as a
// 0x1A1 chunk: the chunk header (0x249BD0(stream, 0x1A1, size, 0x37002, 0x65), size = 0x1C + count * 0x18 per
// array in the chain; a count of -1 means +0 is an array object, 0x24A530 / 0x24A4A8), then {1, count, flags
// (+8 == 1 -> 1, +0xC == 1 -> 2, a chain -> 4), the float at +0x10} (16 bytes, 0x24D6A8), then the count * 0x18
// bytes of data through a copy (*(0x730FC8 + 0x108), flags 0x301A1, 0x1D7F70; freed with +0x10C after), then the
// next array in the chain (itself). Returns the array, or 0 when anything fails (the copy is not freed when its
// write fails, as in the game).
// PS2RECOMP-QUIRK: the float at +0x10 is moved through f0 (left there as in the game).
// (The game has an empty delay loop over the count before the write; it does nothing and is left out.)
#include "ps2x_decomp.h"
#include <cstring>
#include "upper_fpu.h"

PS2X_DECOMP(0x2883E8, PointArrayStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the header at +0
    constexpr uint32_t kRw = 0x730FC8u;
    const uint32_t array = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x60, 19}, {0x40, 21}, {0x90, 16}, {0x80, 17}, {0x70, 18}, {0x50, 20},
                                                             {0x30, 22}, {0x20, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x10, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x10, 31, false);
        return ret(ctx, value);
    };
    if (array == 0 || stream == 0)
        return finish(0);

    // the count of one array: +4, or the array object's count when that is -1
    auto countOf = [&](uint32_t a) {
        if (g.ld32(a + 4u) != 0xFFFFFFFFu)
            return g.ld32(a + 4u);
        return call(rdram, ctx, runtime, 0x24A530u, {g.ld32(a)});
    };

    uint32_t size = 0;
    for (uint32_t a = array; a != 0; a = g.ld32(a + 0x14u))
        size += 0x10u + countOf(a) * 0x18u + 0xCu;
    setReg(ctx, 8, 0x65u);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 0x1A1u, size, 0x37002u}) == 0)
        return finish(0);

    g.st32(header, 1);
    const uint32_t count = countOf(array);
    g.st32(header + 4u, count);
    g.st32(header + 8u, 0);
    if (g.ld32(array + 8u) == 1)
        g.st32(header + 8u, 1);
    if (g.ld32(array + 0xCu) == 1)
        g.st32(header + 8u, g.ld32(header + 8u) | 2u);
    if (g.ld32(array + 0x14u) != 0)
        g.st32(header + 8u, g.ld32(header + 8u) | 4u);
    ctx->f[0] = fbits(g.ld32(array + 0x10u));
    g.st32(header + 0xCu, g.ld32(array + 0x10u));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 0x10}) == 0)
        return finish(0);

    if (count != 0)
    {
        const uint32_t data = g.ld32(array + 4u) != 0xFFFFFFFFu
                                  ? g.ld32(array)
                                  : call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(array)});
        const uint32_t bytes = count * 0x18u;
        const uint32_t copy = call(rdram, ctx, runtime, g.ld32(kRw + 0x108u), {bytes, 0x301A1u});
        if (copy == 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x1D7F70u, {copy, data, bytes});
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, copy, count * 0x18u}) == 0)
            return finish(0);
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {copy});
    }
    if (const uint32_t next = g.ld32(array + 0x14u); next != 0)
    {
        if (call(rdram, ctx, runtime, 0x2883E8u, {next, stream}) == 0)
            return finish(0);
    }
    return finish(array);
}
