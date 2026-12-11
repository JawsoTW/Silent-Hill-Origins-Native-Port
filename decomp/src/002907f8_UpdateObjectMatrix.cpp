// 0x2907F8 UpdateObjectMatrix(object): when the object's flags +8 have bit 2 and not bit 24: clears 8 bytes at
// sp + 0x60; with bit 1 set it builds the matrix from +0x10 (0x287570), copies the 64-byte result of 0x287920 to
// +0x50 and clears bit 1, otherwise it loads +0x50 (0x287850). Then for the part at +0xB4 it copies its four 16-byte
// rows (+0x30, +0x48, +0x18, +0) to the stack, calls 0x28E9A8(part, &rows..., the 32 bytes at +0x90 / +0xA0),
// 0x28FDB8(object[0xC0][4], object[0xB0], sp + 0x60, part, f12 = the float at +0xBC) and 0x287818(), and copies
// the rows back. Returns the object.
// PS2RECOMP-QUIRK: the float at +0xBC is passed in f12.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2907F8, UpdateObjectMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // +0 / +0x10 the +0x90 / +0xA0 quads, +0x20-0x5F the rows, +0x60 8 cleared bytes
    const uint32_t object = arg(ctx, 0);
    const uint32_t cleared = stackFrame.at(0x60);
    // lq / sq ignore the low four address bits; ldl / ldr and sdl / sdr move unaligned bytes
    auto copyQuad = [&](uint32_t to, uint32_t from) {
        const uint64_t low = g.ld64(from & ~0xFu), high = g.ld64((from & ~0xFu) + 8u);
        g.st64(to & ~0xFu, low);
        g.st64((to & ~0xFu) + 8u, high);
    };
    auto load64 = [&](uint32_t from) {
        uint64_t value = 0;
        for (uint32_t b = 0; b < 8; ++b)
            value |= static_cast<uint64_t>(g.ld8(from + b)) << (8 * b);
        return value;
    };
    auto copy16 = [&](uint32_t to, uint32_t from) {
        for (uint32_t b = 0; b < 16; ++b)
            g.st8(to + b, g.ld8(from + b));
    };

    if ((g.ld32(object + 8u) & 0x01000004u) != 4)
        return ret(ctx, object);
    call(rdram, ctx, runtime, 0x3124F4u, {cleared, 0, 8});
    if (g.ld32(object + 8u) & 2u)
    {
        call(rdram, ctx, runtime, 0x287570u, {object + 0x10u});
        const uint32_t matrix = call(rdram, ctx, runtime, 0x287920u);
        const uint32_t flags = g.ld32(object + 8u);
        for (uint32_t q = 0; q < 0x40u; q += 0x10u)
            copyQuad(object + 0x50u + q, matrix + q);
        g.st32(object + 8u, flags & ~2u);
    }
    else
        call(rdram, ctx, runtime, 0x287850u, {object + 0x50u});

    copyQuad(stackFrame.at(0), object + 0x90u);
    copyQuad(stackFrame.at(0x10), object + 0xA0u);
    const uint32_t part = g.ld32(object + 0xB4u);
    constexpr uint32_t kRows[4] = {0x30u, 0x48u, 0x18u, 0x0u};
    for (uint32_t i = 0; i < 4; ++i)
        copy16(stackFrame.at(0x20u + i * 0x10u), part + kRows[i]);
    setReg64(ctx, 11, load64(part + 0x50u)); // left in t3 by the row copy
    setReg(ctx, 8, stackFrame.at(0x50));
    setReg(ctx, 9, stackFrame.at(0));
    setReg(ctx, 10, stackFrame.at(0x10));
    call(rdram, ctx, runtime, 0x28E9A8u,
         {part, stackFrame.at(0x20), stackFrame.at(0x30), stackFrame.at(0x40)});
    ctx->f[12] = fbits(g.ld32(object + 0xBCu));
    call(rdram, ctx, runtime, 0x28FDB8u,
         {g.ld32(g.ld32(object + 0xC0u) + 4u), g.ld32(object + 0xB0u), cleared, part});
    call(rdram, ctx, runtime, 0x287818u);
    for (uint32_t i = 0; i < 4; ++i)
        copy16(part + kRows[i], stackFrame.at(0x20u + i * 0x10u));
    return ret(ctx, object);
}
