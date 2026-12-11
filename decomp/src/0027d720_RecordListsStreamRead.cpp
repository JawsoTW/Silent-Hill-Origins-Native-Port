// 0x27D720 RecordListsStreamRead(stream): reads a struct chunk (0x249C28(stream, 1, &length, &version)) holding
// four u32 (0x249EF8): a version +0x38, one unused, the list count +0x40 and another unused. A version above 0x100
// reports error 0x122 (0x24A120(0x80000004), 0x24A068) and returns 0. The result {count +0, lists +4} is allocated
// with its lists (RwEngineInstance malloc 0x7310D0, count * 8 + 8, hint 0x3001E; failure reports 0x80000013 and
// returns 0) and the lists {records +0 count, +4 records} cleared. Each list then reads its record count; a list with
// records allocates them (count * 0x14, hint 0x30122, cleared by memset 0x3124F4, each +0x10 = -1) and reads each
// one's 16 bytes (0x249EA8) and its u32 +0x10 (0x249EF8). Any failed read or allocation returns 0 (what was already
// allocated is left). Returns the result.
// (The game unrolls both clearing loops by four; counts are taken as small, unsigned. The loops' a0-a3 are left
// as in the game where a later fake callee sees them.)
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x27D720, RecordListsStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xF0); // errors at +0 / +0x10 / +0x20, length +0x30, version +0x34, header +0x38, count +0x48
    const uint32_t stream = arg(ctx, 0);
    constexpr uint32_t kMalloc = 0x7310D0u;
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xA0, 20}, {0x60, 30}, {0xE0, 16}, {0xD0, 17}, {0xC0, 18},
                                                             {0xB0, 19}, {0x90, 21}, {0x80, 22}, {0x70, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x50, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x50, 31, false);
        return ret(ctx, value);
    };
    auto readU32 = [&](uint32_t to) { return call(rdram, ctx, runtime, 0x249EF8u, {stream, to, 4}) != 0; };
    auto report = [&](uint32_t error, uint32_t code, uint32_t size, bool sizeKnown) {
        g.st32(error, 0x122);
        const uint32_t message = sizeKnown ? call(rdram, ctx, runtime, 0x24A120u, {code, size})
                                           : call(rdram, ctx, runtime, 0x24A120u, {code});
        g.st32(error + 4u, message);
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    setReg(ctx, 20, stream);
    setReg(ctx, 30, 0);

    const uint32_t header = stackFrame.at(0x38), countAt = stackFrame.at(0x48);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, stackFrame.at(0x30), stackFrame.at(0x34)}) == 0)
        return finish(0);
    for (uint32_t i = 0; i < 4u; ++i)
        if (!readU32(header + 4u * i))
            return finish(0);
    const uint32_t lists = g.ld32(header + 8u);
    setReg(ctx, 17, lists);
    if (g.ld32(header) > 0x100u)
    {
        report(stackFrame.at(0), 0x80000004u, 0, false);
        return finish(0);
    }

    const uint32_t size = lists * 8u + 8u;
    setReg(ctx, 18, stackFrame.at(0x10));
    setReg(ctx, 16, size);
    const uint32_t result = call(rdram, ctx, runtime, g.ld32(kMalloc), {size, 0x3001Eu});
    if (result == 0)
    {
        report(stackFrame.at(0x10), 0x80000013u, size, true);
        return finish(0);
    }
    const uint32_t entries = result + 8u;
    g.st32(result, lists);
    g.st32(result + 4u, entries);
    setReg(ctx, 5, 0);
    if (lists != 0)
    {
        for (uint32_t i = 0; i < lists; ++i)
        {
            g.st32(entries + i * 8u, 0);
            g.st32(entries + i * 8u + 4u, 0);
        }
        setReg(ctx, 7, entries); // a3 is left at the first list
    }
    setReg(ctx, 30, result);
    setReg(ctx, 21, 0);
    if (g.ld32(header + 8u) == 0)
        return finish(result);

    setReg(ctx, 23, 0);
    setReg(ctx, 22, 0);
    for (uint32_t i = 0; i < g.ld32(header + 8u); ++i)
    {
        if (!readU32(countAt))
        {
            setReg(ctx, 17, g.ld32(countAt));
            return finish(0);
        }
        const uint32_t count = g.ld32(countAt);
        setReg(ctx, 17, count);
        if (count != 0)
        {
            const uint32_t bytes = count * 0x14u, list = g.ld32(result + 4u) + i * 8u;
            setReg(ctx, 16, bytes);
            setReg(ctx, 19, list);
            setReg(ctx, 18, stackFrame.at(0x20));
            const uint32_t records = call(rdram, ctx, runtime, g.ld32(kMalloc), {bytes, 0x30122u});
            g.st32(list + 4u, records);
            if (records == 0)
            {
                report(stackFrame.at(0x20), 0x80000013u, bytes, true);
                setReg(ctx, 18, 0);
                return finish(0);
            }
            call(rdram, ctx, runtime, 0x3124F4u, {records, 0, bytes}); // memset
            const uint32_t first = g.ld32(list + 4u);
            for (uint32_t r = 0; r < count; ++r)
                g.st32(first + 0x10u + r * 0x14u, 0xFFFFFFFFu);
            setReg(ctx, 7, first); // a3 is left at the records
            g.st32(list, count);
            setReg(ctx, 18, 0);
            uint32_t record = g.ld32(g.ld32(result + 4u) + i * 8u + 4u);
            setReg(ctx, 16, record);
            if (g.ld32(countAt) != 0)
            {
                setReg(ctx, 17, record + 0x10u);
                for (uint32_t r = 0; r < g.ld32(countAt); ++r, record += 0x14u)
                {
                    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, record, 0x10}) == 0)
                        return finish(0);
                    if (!readU32(record + 0x10u))
                        return finish(0);
                    setReg(ctx, 18, r + 1u);
                    setReg(ctx, 17, record + 0x24u);
                    setReg(ctx, 16, record + 0x14u);
                }
            }
        }
        setReg(ctx, 21, i + 1u);
        setReg(ctx, 23, (i + 1u) * 8u);
        setReg(ctx, 22, (i + 1u) * 8u);
    }
    return finish(result);
}
