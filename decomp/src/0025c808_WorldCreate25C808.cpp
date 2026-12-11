// 0x25C808 WorldCreate25C808(box) (RenderWare RpWorldCreate): makes a world (engine malloc of the size at 0x5C1298,
// hint 0x3000B) {type 7, empty lists, flags 2} and its one empty world sector (size at 0x5C1280): both get the
// bounding box (supremum at box +0, infimum at +0xC, 12 bytes each) where they keep it, the world's origin 0.0.
// Then 0x25C7E0(world, 0), the clump list cleared (+0x6C), 0x25C348(world, world size), the plugin constructors
// for both (0x24E560 with the registries at 0x5C1298 / 0x5C1280) and 0x25C540(world); its failure destroys the
// world (0x25C730) and gives 0. A failed malloc reports error 0x80000013 and gives 0 (the sector's with 4 as the
// size, and frees the world).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x25C808, WorldCreate25C808, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    // the game's s0-s6 are kept in the registers too: the callees save them in the stack below, where 0x25C540
    // reads an unset slot of its own frame; the caller's values come back from the frame on return
    struct Restore
    {
        uint8_t *rdram;
        R5900Context *ctx;
        uint32_t base;
        ~Restore()
        {
            static const uint32_t kAt[7] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20};
            for (int i = 0; i < 7; ++i)
                std::memcpy(&ctx->r[16 + i], ps2x_decomp::mem(rdram, base + kAt[i]), 16);
        }
    } restoreSaved{rdram, ctx, frame.at(0)};
    auto keep = [&](int s, uint32_t v) { setReg(ctx, 16 + s, v); };
    const uint32_t box = arg(ctx, 0), error = frame.at(0);
    constexpr uint32_t kWorldRegistry = 0x5C1298u, kSectorRegistry = 0x5C1280u, kHint = 0x3000Bu;
    keep(3, box);
    keep(4, rw_engine::kGlobals);
    keep(5, 0x5C0000u);

    const uint32_t world = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {g.ld32(kWorldRegistry), kHint});
    keep(1, world);
    if (world == 0)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(kWorldRegistry)}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st8(world + 1u, 0);
    g.st8(world, 7);
    g.st8(world + 2u, 0);
    g.st8(world + 3u, 0);
    g.st32(world + 4u, 0);
    call(rdram, ctx, runtime, 0x258158u, {world + 0x10u});
    keep(0, 2);
    keep(6, kSectorRegistry);
    g.st32(world + 0xCu, 2);
    g.st32(world + 8u, 0);

    const uint32_t sector = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {g.ld32(kSectorRegistry), kHint});
    setReg64(ctx, 7, ~0ull); // a3 = -1 (the game's delay slot; it is also the sector's first word)
    keep(2, sector);
    if (sector == 0)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, 4}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {world});
        return ret(ctx, 0);
    }
    keep(0, kWorldRegistry);
    g.st32(sector + 0x34u, 0);
    g.st32(sector + 0x78u, 0);
    g.st16(sector + 0x82u, 0);
    g.st16(sector + 0x84u, 0);
    g.st32(sector + 8u, 0);
    g.st32(sector + 4u, 0);
    g.st32(sector + 0xCu, 0);
    g.st32(sector, 0xFFFFFFFFu);
    g.st32(sector + 0x44u, sector + 0x40u);
    g.st32(sector + 0x40u, sector + 0x40u);
    g.st32(sector + 0x3Cu, sector + 0x38u);
    g.st32(sector + 0x38u, sector + 0x38u);
    call(rdram, ctx, runtime, 0x3124F4u, {sector + 0x10u, 0, 0x20});
    g.st32(sector + 0x30u, 0);

    // a 12-byte vector copied as an unaligned doubleword (ldl / ldr) and a word; the last values copied are
    // kept as the game's registers keep them (a test allocation may overlap the box, so they are not re-read)
    uint64_t lo = 0;
    uint32_t hi = 0;
    auto copy12 = [&](uint32_t to, uint32_t from)
    {
        lo = g.ldu64(from);
        hi = g.ld32(from + 8u);
        g.stu64(to, lo);
        g.st32(to + 8u, hi);
    };
    copy12(sector + 0x54u, box + 0xCu);
    copy12(sector + 0x48u, box);
    const uint64_t a3 = lo;
    const uint32_t t0 = hi;
    copy12(sector + 0x6Cu, box + 0xCu);
    copy12(sector + 0x60u, box);
    g.st32(sector + 0x7Cu, 0);
    g.stf(world + 0x44u, 0.0f);
    g.stf(world + 0x4Cu, 0.0f);
    g.stf(world + 0x48u, 0.0f);
    g.st32(world + 0x1Cu, sector);
    g.st32(world + 0x20u, 0);
    copy12(world + 0x5Cu, box + 0xCu);
    copy12(world + 0x50u, box);
    g.st32(world + 0x24u, 0);
    g.st32(world + 0x38u, world + 0x34u);
    g.st32(world + 0x40u, world + 0x3Cu);
    g.st32(world + 0x34u, world + 0x34u);
    g.st32(world + 0x3Cu, world + 0x3Cu);
    g.st32(world + 0x28u, world + 0x2Cu);
    g.st32(world + 0x2Cu, world + 0x2Cu);
    g.st32(world + 0x30u, world + 0x2Cu);

    // registers as the copies leave them (the callees see them)
    ctx->f[0] = 0.0f;
    setReg(ctx, 6, world + 0x34u);
    setReg64(ctx, 7, a3);
    setReg(ctx, 8, t0);
    setReg64(ctx, 9, lo);
    setReg(ctx, 10, hi);
    call(rdram, ctx, runtime, 0x25C7E0u, {world, 0});
    g.st32(world + 0x6Cu, 0);
    call(rdram, ctx, runtime, 0x25C348u, {world, g.ld32(kWorldRegistry)});
    call(rdram, ctx, runtime, 0x24E560u, {kWorldRegistry, world});
    call(rdram, ctx, runtime, 0x24E560u, {kSectorRegistry, sector});
    if (call(rdram, ctx, runtime, 0x25C540u, {world}) != 0)
        return ret(ctx, world);
    call(rdram, ctx, runtime, 0x25C730u, {world});
    return ret(ctx, 0);
}
