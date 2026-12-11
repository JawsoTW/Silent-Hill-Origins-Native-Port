// 0x28D930 ArrayStreamWrite(holder, stream): writes the array at *holder ({data, count}, 0x24A530 / 0x24A4A8) of
// 12-byte entries (see 0x28D708): the header {1, count} (8 bytes, 0x24D6A8), then per entry a flag word (4 when it
// has a first part, else 0) and, when it has one, its +0 (0x249E08, 4 bytes), the first part (0x2883E8(part,
// stream)) and the second part if any (0x28EBF0(part, stream)). Returns the holder, or 0 when a write fails.
// (The game unrolls the loop by two and reads the entry's +4 again after each call; so does this.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28D930, ArrayStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the header at +0, the flag at +0x10, the holder kept at +0x14
    const uint32_t stream = arg(ctx, 1);
    const uint32_t holderAt = stackFrame.at(0x14), header = stackFrame.at(0), flag = stackFrame.at(0x10);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xB0, 16}, {0x80, 19}, {0x30, 30}, {0xA0, 17}, {0x90, 18},
                                                             {0x70, 20}, {0x60, 21}, {0x50, 22}, {0x40, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    g.st32(holderAt, arg(ctx, 0));
    saveRegister(0x20, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x20, 31, false);
        return ret(ctx, value);
    };
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(arg(ctx, 0))}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(g.ld32(holderAt))});
    g.st32(header, 1);
    g.st32(header + 4u, static_cast<uint32_t>(count));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 8}) == 0)
        return finish(0);
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = entries + static_cast<uint32_t>(i) * 12u;
        g.st32(flag, 0);
        if (g.ld32(entry + 4u) != 0)
            g.st32(flag, 4);
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, flag, 4}) == 0)
            return finish(0);
        if (g.ld32(entry + 4u) == 0)
            continue;
        call(rdram, ctx, runtime, 0x249E08u, {stream, entry, 4});
        setReg(ctx, 4, g.ld32(entry + 4u));
        setReg(ctx, 5, stream);
        if (call(rdram, ctx, runtime, 0x2883E8u) == 0)
            return finish(0);
        if (const uint32_t second = g.ld32(entry + 8u); second != 0)
        {
            setReg(ctx, 4, second);
            setReg(ctx, 5, stream);
            if (call(rdram, ctx, runtime, 0x28EBF0u) == 0)
                return finish(0);
        }
    }
    const uint32_t holder = g.ld32(holderAt);
    return finish(holder);
}
