// 0x2873A8 UserDataArrayStreamWrite(stream, size, object, offset): writes the array at object + offset ({count +0,
// entries +4, 16 bytes each, an entry in use when its +4 is not 0}). Nothing when there is no array, it is empty or
// no entry is in use. Otherwise the number of entries in use goes out with RwStreamWriteInt32 (0x249E08, from the
// stack), and when that works each entry in use is written by 0x2865E0(entry, stream), each call given the stream
// the last one returned. Returns the stream as given.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2873A8, UserDataArrayStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: the count goes out from +0
    const uint32_t stream = arg(ctx, 0);
    const uint32_t array = arg(ctx, 2) + arg(ctx, 3);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x20, 20}, {0x40, 18}, {0x30, 19}, {0x60, 16}, {0x50, 17}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x10, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x10, 31, false);
        return ret(ctx, stream);
    };
    if (array == 0)
        return finish();
    const int32_t count = static_cast<int32_t>(g.ld32(array));
    if (count <= 0)
        return finish();

    uint32_t inUse = 0;
    const uint32_t entries = g.ld32(array + 4u);
    for (int32_t i = 0; i < count; ++i)
        if (g.ld32(entries + 16u * static_cast<uint32_t>(i) + 4u) != 0)
            ++inUse;
    const uint32_t countAt = stackFrame.at(0);
    g.st32(countAt, inUse);
    if (g.ld32(countAt) == 0)
        return finish();
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, countAt, 4u}) == 0)
        return finish();

    uint32_t to = stream;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(array)); ++i)
    {
        const uint32_t entry = 16u * static_cast<uint32_t>(i) + g.ld32(array + 4u);
        if (g.ld32(entry + 4u) != 0)
            to = call(rdram, ctx, runtime, 0x2865E0u, {entry, to});
    }
    return finish();
}
