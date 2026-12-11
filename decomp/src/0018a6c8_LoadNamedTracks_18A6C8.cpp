// 0x18A6C8 LoadNamedTracks(owner, name): reads the tracks of name from the data tree. The root (FindOrCreate_6B4144)
// is searched for the section named [0x338AD0] (FindOrAddByName 0x1F4F58, creating it) and in it for name (not
// creating). The section's count of 0x698E40 (Call1F5340Kind2 0x1F4D48) gives the tracks; each one (node 0x10000 +
// i, FindInTreeOrCreate 0x1F4FD0) names its target (0x698E48, Call1F5340Kind7b 0x1F4DF8, found or added with
// FindOrAddNamed_18AA80 (owner, it, 1)) and has a count of 0x698E50 keys. Each key is read into a cleared 0x20-byte
// record with a type word 0x26 after it (Call1F53D0Kind8 0x1F4E70) and added to the target (FindOrAddNamed_18AC48
// (owner, target, key, 1)), which then gets the four words after the record at its +0x24..+0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18A6C8, LoadNamedTracks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t name = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t key = frame.at(0), trackCount = frame.at(0x30), targetName = frame.at(0x34);
    const uint32_t keyCount = frame.at(0x38), keyExtra = frame.at(0x3C);
    const auto saveArea = [&](int r) { return frame.at(r == 31 ? 0x40u : 0xD0u - static_cast<uint32_t>(r - 16) * 0x10u); };
    for (int r = 16; r <= 23; ++r)
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[30], 16);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);
    const auto finish = [&]() {
        for (int r = 16; r <= 23; ++r)
            std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
        std::memcpy(&ctx->r[30], mem(rdram, frame.at(0x50)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
        retVoid(ctx);
    };
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1, uint64_t a2) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    constexpr uint32_t kFindByName = 0x1F4F58u, kCount = 0x1F4D48u;

    if (name == 0)
        return finish();
    setReg64(ctx, 2, sext(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(name))))));
    if (g.ld8(name) == 0)
        return finish();
    call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144
    const uint64_t section = callWith(kFindByName, reg64(ctx, 2), sext(g.ld32(0x338AD0u)), 1u);
    if (static_cast<uint32_t>(section) == 0)
        return finish();
    const uint64_t tracks = callWith(kFindByName, section, sext(static_cast<uint32_t>(owner) + 8u), 0u);
    if (static_cast<uint32_t>(tracks) == 0)
        return finish();
    g.st32(trackCount, 0u);
    callWith(kCount, tracks, 0x698E40u, trackCount); // Call1F5340Kind2
    if (g.ld32(trackCount) == 0)
        return finish();

    for (uint32_t i = 0; i < g.ld32(trackCount); ++i)
    {
        const uint64_t track = callWith(0x1F4FD0u, tracks, sext(i + 0x10000u), 0u); // FindInTreeOrCreate
        if (static_cast<uint32_t>(track) == 0)
            continue;
        g.st32(targetName, 0u);
        callWith(0x1F4DF8u, track, 0x698E48u, targetName); // Call1F5340Kind7b
        const uint64_t target = callWith(0x18AA80u, owner, sext(g.ld32(targetName)), 1u); // FindOrAddNamed_18AA80
        g.st32(keyExtra, 0u);
        g.st32(keyCount, 0u);
        callWith(kCount, track, 0x698E50u, keyCount);
        if (g.ld32(keyCount) == 0)
            continue;
        for (uint32_t k = 0; k < g.ld32(keyCount);)
        {
            g.st32(key + 0x20u, 0u);
            g.st32(key + 0x24u, 0u);
            g.st32(key + 0x28u, 0u);
            g.st32(key + 0x2Cu, 0x26u);
            callWith(0x3124F4u, key, 0u, 0x20u); // memset
            setReg(ctx, 7, keyExtra);
            callWith(0x1F4E70u, track, k, key); // Call1F53D0Kind8
            ++k;
            setReg(ctx, 7, 1u);
            const uint32_t added = static_cast<uint32_t>(callWith(0x18AC48u, owner, target, key)); // FindOrAddNamed_18AC48
            g.st32(added + 0x24u, g.ld32(key + 0x20u));
            g.st32(added + 0x28u, g.ld32(key + 0x24u));
            ctx->f[0] = g.ldf(key + 0x28u);
            g.stf(added + 0x2Cu, ctx->f[0]);
            g.st32(added + 0x30u, g.ld32(key + 0x2Cu));
        }
    }
    setReg(ctx, 2, 0u); // the loop's last sltu
    finish();
}
