// 0x2583C0 MaterialListStreamRead2583C0(stream, list): reads a material list: a struct chunk (0x249C28 type 1,
// version 0x35000..0x37002 else error 0x80000004) with the material count and one index per material. The list is
// cleared (0x258158) and made room for (0x2581B8); an index >= 0 reuses that earlier material (its reference count
// +0x18 goes up), a negative one reads a new material chunk (type 7, 0x257ED8). Each material is appended (0x258280)
// and its own reference dropped (0x257D20). On any failure the index block is freed, the list deinitialised
// (0x2580C8) and 0 returned; else the list. A count of 0 returns the list before anything is allocated.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x2583C0, MaterialListStreamRead2583C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), list = arg(ctx, 1);
    const uint32_t error = frame.at(0), length = frame.at(0x10), version = frame.at(0x14), count = frame.at(0x18);
    auto goodVersion = [&] { return g.ld32(version) - 0x35000u < 0x2003u; };
    auto reportBadVersion = [&](uint32_t a1)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u, a1}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, length, version}) == 0)
        return ret(ctx, 0);
    if (!goodVersion())
    {
        reportBadVersion(count);
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, count, 4}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x258158u, {list});
    if (g.ld32(count) == 0)
        return ret(ctx, list);
    if (call(rdram, ctx, runtime, 0x2581B8u, {list, g.ld32(count)}) == 0)
    {
        call(rdram, ctx, runtime, 0x2580C8u, {list});
        return ret(ctx, 0);
    }

    const uint32_t indexes = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {g.ld32(count) << 2, 0x10501u});
    auto fail = [&]
    {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {indexes});
        call(rdram, ctx, runtime, 0x2580C8u, {list});
        return ret(ctx, 0);
    };
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, indexes, g.ld32(count) << 2}) == 0)
        return fail();

    uint32_t at = indexes;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(count)); ++i, at += 4u)
    {
        const int32_t index = static_cast<int32_t>(g.ld32(at));
        uint32_t material;
        if (index >= 0)
        {
            material = call(rdram, ctx, runtime, 0x2581A0u, {list, static_cast<uint32_t>(index)});
            g.st16(material + 0x18u, static_cast<uint16_t>(g.ld16(material + 0x18u) + 1u));
        }
        else
        {
            if (call(rdram, ctx, runtime, 0x249C28u, {stream, 7, 0, version}) == 0)
                return fail();
            if (!goodVersion())
            {
                reportBadVersion(arg(ctx, 1)); // a1 as 0x249C28 left it
                return fail();
            }
            material = call(rdram, ctx, runtime, 0x257ED8u, {stream});
            if (material == 0)
                return fail();
        }
        call(rdram, ctx, runtime, 0x258280u, {list, material});
        call(rdram, ctx, runtime, 0x257D20u, {material});
    }
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {indexes});
    return ret(ctx, list);
}
