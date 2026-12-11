// 0x28B838 CopyObject110(dst, src): copies the first 0x110 bytes of src into dst (quad loads / stores), then, for the
// count from 0x28B6A0(src), makes two new arrays in dst (0x24A160: +0xB0 of 0x110-byte entries, +0xB8 of 8-byte ones,
// flags 0x30190), sizes both to the count (0x24A378) and copies src's +0xB8 data into the second (0x1D7F70, count * 8
// bytes); then copies each entry of +0xB0 (0x289298(dst entry, src entry), entries from 0x24A5B8). Returns dst, or 0
// when an entry copy fails. (The count is compared unsigned, as in the game; the game unrolls the loop by four.)
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x28B838, CopyObject110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFlags = 0x30190u;
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x30, 19}, {0x20, 20}, {0x60, 16}, {0x50, 17},
                                                             {0x40, 18}, {0x10, 21}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x0, 31, false);
        return ret(ctx, value);
    };

    // lq / sq ignore the low four address bits; the last two quads loaded stay in a1 / a2
    uint64_t quad[2] = {}, previous[2] = {};
    for (uint32_t offset = 0; offset < 0x110u; offset += 0x10u)
    {
        std::memcpy(previous, quad, sizeof quad);
        const uint32_t from = (src + offset) & ~0xFu, to = (dst + offset) & ~0xFu;
        quad[0] = g.ld64(from);
        quad[1] = g.ld64(from + 8u);
        g.st64(to, quad[0]);
        g.st64(to + 8u, quad[1]);
    }
    std::memcpy(&ctx->r[5], quad, 16);
    std::memcpy(&ctx->r[6], previous, 16);

    const uint32_t count = call(rdram, ctx, runtime, 0x28B6A0u, {src});
    g.st32(dst + 0xB0u, call(rdram, ctx, runtime, 0x24A160u, {0x110u, kFlags}));
    g.st32(dst + 0xB8u, call(rdram, ctx, runtime, 0x24A160u, {8u, kFlags}));
    if (count == 0)
        return finish(dst);
    call(rdram, ctx, runtime, 0x24A378u, {g.ld32(dst + 0xB0u), count, kFlags});
    const uint32_t pairs = call(rdram, ctx, runtime, 0x24A378u, {g.ld32(dst + 0xB8u), count, kFlags});
    const uint32_t from = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(src + 0xB8u)});
    call(rdram, ctx, runtime, 0x1D7F70u, {pairs, from, count << 3});
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t to = call(rdram, ctx, runtime, 0x24A5B8u, {g.ld32(dst + 0xB0u), i});
        const uint32_t entry = call(rdram, ctx, runtime, 0x24A5B8u, {g.ld32(src + 0xB0u), i});
        if (call(rdram, ctx, runtime, 0x289298u, {to, entry}) == 0)
            return finish(0);
    }
    return finish(dst);
}
