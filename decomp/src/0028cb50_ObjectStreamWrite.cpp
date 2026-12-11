// 0x28CB50 ObjectStreamWrite(object, stream, dictionary): writes the object's base part (0x2896E8(object, stream,
// dictionary)), then either, with a dictionary, the index of its shared data in it (0x28B648(dictionary, shared,
// &index), 4 bytes with 0x249E08), or the shared data's array in full (+0xB0; as 0x28D930: the header {1, count},
// then per 12-byte entry a flag word and, when it has a first part, its +0, the first part (0x2883E8) and the
// second (0x28EBF0)). Returns the object, or 0 when anything fails.
// (The game unrolls the loop by two and reads the entry's +4 again after each call; so does this.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28CB50, ObjectStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the header at +0, the index at +0x10, the flag at +0x14, the object kept at +0x18
    const uint32_t stream = arg(ctx, 1), dictionary = arg(ctx, 2);
    const uint32_t header = stackFrame.at(0), indexAt = stackFrame.at(0x10), flag = stackFrame.at(0x14);
    const uint32_t objectAt = stackFrame.at(0x18);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xB0, 16}, {0x90, 18}, {0xA0, 17}, {0x80, 19}, {0x70, 20},
                                                             {0x60, 21}, {0x50, 22}, {0x40, 23}, {0x30, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x20, 31, false);
    g.st32(objectAt, arg(ctx, 0));
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x20, 31, false);
        return ret(ctx, value);
    };

    if (call(rdram, ctx, runtime, 0x2896E8u) == 0) // a0-a2 are still object, stream, dictionary
        return finish(0);
    if (dictionary != 0)
    {
        if (call(rdram, ctx, runtime, 0x28B648u, {dictionary, g.ld32(g.ld32(objectAt) + 0xB0u), indexAt}) == 0)
            return finish(0);
        if (call(rdram, ctx, runtime, 0x249E08u, {stream, indexAt, 4}) == 0)
            return finish(0);
        const uint32_t object = g.ld32(objectAt);
        return finish(object);
    }

    const uint32_t shared = g.ld32(g.ld32(objectAt) + 0xB0u);
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(shared)}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(shared)});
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
    const uint32_t object = shared != 0 ? g.ld32(objectAt) : 0u;
    return finish(object);
}
