// 0x253DD8 StreamReadWorld(stream): reads a world. Its struct chunk (1, version 0x35000..0x37002) is the 0x40-byte
// header {root is a sector +0, inverse origin +4..+0xC, triangles +0x10, vertices +0x14, plane sectors +0x18,
// world sectors +0x1C, collision size +0x20 (must be 0), format +0x24, bounding box +0x28 (0x18 bytes)}. The block
// is sized from it: the world struct (0x5C1298) + 0x18 per plane sector + the sector size (0x5C1280) per world
// sector, and unless the format has 0x1000000 (native data) 0xC per vertex (+4 with normals 0x10, +4 with prelight
// 8, +8 per texture coordinate set) and 8 per triangle; the sets are format bits 16..23, else 2 (0x80) or bit 2.
// It comes from the engine's allocator (0x7310D0, flags 0x3000B), is cleared, and set up as object type 7 with
// flags 1, format +8, 2 +0xC, the origin negated +0x44, the set count +0x20, three empty lists +0x2C / +0x34 /
// +0x3C (the first also +0x28) and the box +0x50. Then the materials (chunk 8, 0x2583C0 into +0x10), the root
// (chunk 9 a sector 0x253500, or chunk 0xA a split 0x253A30, from the cursor after the world struct, into +0x1C),
// 0x25C1F8, 0x25C7E0(world, 0), 0x257DA8 for each material with a texture, the plugins (0x24E560 / 0x24DC20 on
// 0x5C1298; the words at 0x6B3F98 / 0x6B3F9C cleared between) and, when the word at gp-0x70D8 is set,
// 0x24DDB0(0x5C1298, it, world, the word at gp-0x70D4); last 0x25C540. Returns the world, or 0: a bad version
// reports 0x80000004, a failed allocation 0x80000013, as does a collision size; once the block exists failures
// destroy it with 0x25C730.
// 0x100-byte frame: header +0, error records +0x40 / +0x50, struct size +0x60, version +0x64 / +0x68, the cursor
// +0x6C, ra +0x70, s7..s0 +0x80..+0xF0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x253DD8, StreamReadWorld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    uint64_t s[16]; // s0-s7
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xF0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xF8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x70u), ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto report = [&](uint32_t record, uint32_t code) {
        g.st32(record, 2);
        setReg(ctx, 4, code);
        fn(0x24A120u);
        g.st32(record + 4u, reg(ctx, 2));
        setReg(ctx, 4, record);
        fn(0x24A068u);
    };
    const auto findChunk = [&](uint32_t type, uint32_t sizeOut, uint32_t versionOut) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, type);
        setReg(ctx, 6, sizeOut);
        setReg(ctx, 7, versionOut);
        return fn(0x249C28u);
    };
    const auto versionOk = [](uint32_t v) { return v - 0x35000u < 0x2003u; };
    // the struct
    if (findChunk(1, sp + 0x60u, sp + 0x64u) == 0)
    {
        setReg(ctx, 3, g.ld32(sp + 0x64u));
        return finish(0);
    }
    if (!versionOk(g.ld32(sp + 0x64u)))
    {
        report(sp + 0x40u, 0x80000004u);
        return finish(0);
    }
    setReg(ctx, 4, sp);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x40);
    fn(0x3124F4u); // memset
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    setReg(ctx, 6, g.ld32(sp + 0x60u));
    if (fn(0x24D518u) != static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(sp + 0x60u)))))
        return finish(0);
    if (static_cast<int32_t>(g.ld32(sp + 0x20u)) > 0) // a collision size: not supported
    {
        report(sp + 0x40u, 0x80000004u);
        return finish(0);
    }
    // the block's size
    const uint32_t format = g.ld32(sp + 0x24u); // s3
    uint32_t size = g.ld32(0x5C1298u) + g.ld32(sp + 0x18u) * 0x18u + g.ld32(sp + 0x1Cu) * g.ld32(0x5C1280u); // s1
    uint32_t sets; // s2
    if (format & 0xFF0000u)
        sets = static_cast<uint32_t>(static_cast<int32_t>(format & 0xFF0000u) >> 16);
    else if (format & 0x80u)
        sets = 2;
    else
        sets = static_cast<uint32_t>(static_cast<int32_t>(format) >> 2) & 1u;
    if ((format & 0x1000000u) == 0)
    {
        const uint32_t vertices = g.ld32(sp + 0x14u);
        size += vertices * 0xCu;
        if (format & 0x10u)
            size += vertices << 2;
        if (format & 8u)
            size += vertices << 2;
        if (sets != 0)
            size += sets * vertices << 3;
        size += g.ld32(sp + 0x10u) << 3;
    }
    // lo / hi keep the last product, a2 / a3 the plane sectors' bytes and the sector size
    const int64_t product = (format & 0x1000000u) ? static_cast<int64_t>(static_cast<int32_t>(g.ld32(sp + 0x1Cu))) * static_cast<int32_t>(g.ld32(0x5C1280u))
                                                  : static_cast<int64_t>(static_cast<int32_t>(sets)) * static_cast<int32_t>(g.ld32(sp + 0x14u));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(product))));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32))));
    setReg(ctx, 6, g.ld32(sp + 0x18u) * 0x18u);
    setReg(ctx, 7, g.ld32(0x5C1280u));
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 4, size);
    setReg(ctx, 5, 0x3000Bu);
    const uint64_t world64 = fn(g.ld32(0x7310D0u));
    const uint32_t world = static_cast<uint32_t>(world64); // s0
    if (world64 == 0)
    {
        setReg(ctx, 5, size);
        report(sp + 0x40u, 0x80000013u);
        return finish(0);
    }
    setReg64(ctx, 4, world64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, size);
    fn(0x3124F4u);
    g.st32(sp + 0x6Cu, world + g.ld32(0x5C1298u)); // the cursor past the world struct
    g.st8(world, 7);
    g.st8(world + 1u, 0);
    g.st8(world + 2u, 0);
    g.st32(world + 4u, 0);
    g.st8(world + 3u, 1);
    setReg64(ctx, 4, world64);
    setReg(ctx, 5, size);
    fn(0x25C348u);
    g.st32(world + 8u, format);
    g.st32(world + 0xCu, 2);
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(world + 0x44u + k * 4u, neg_s(g.ldf(sp + 4u + k * 4u)));
    g.st32(world + 0x20u, sets);
    const uint32_t list0 = world + 0x2Cu, list1 = world + 0x34u, list2 = world + 0x3Cu; // s6, t0, v1
    g.st32(world + 0x1Cu, 0);
    g.st32(world + 0x6Cu, 0);
    g.st32(list0, list0);
    g.st32(list0 + 4u, list0);
    g.st32(list1 + 4u, list1);
    g.st32(list2 + 4u, list2);
    g.st32(list1, list1);
    g.st32(list2, list2);
    setReg(ctx, 8, list1);
    const uint32_t version = sp + 0x68u; // s2
    const auto destroy = [&]() {
        setReg64(ctx, 4, world64);
        fn(0x25C730u);
        finish(0);
    };
    // the materials
    if (findChunk(8, 0, version) == 0)
        return destroy();
    if (!versionOk(g.ld32(version)))
    {
        report(sp + 0x40u, 0x80000004u);
        return destroy();
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, world + 0x10u);
    if (fn(0x2583C0u) == 0)
        return destroy();
    // the root: a sector or a split
    const bool rootIsSector = g.ld32(sp) != 0;
    if (findChunk(rootIsSector ? 9u : 0xAu, 0, version) == 0)
        return destroy();
    if (!versionOk(g.ld32(version)))
    {
        setReg(ctx, 7, format);
        report(sp + 0x50u, 0x80000004u);
        return destroy();
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp + 0x6Cu);
    setReg64(ctx, 6, world64);
    setReg(ctx, 7, format);
    const uint32_t root = static_cast<uint32_t>(fn(rootIsSector ? 0x253500u : 0x253A30u));
    g.st32(world + 0x1Cu, root);
    if (reg64(ctx, 2) == 0)
        return destroy();
    g.st32(world + 0x28u, list0);
    g.st32(world + 0x24u, 0);
    const uint64_t box0 = g.ld64(sp + 0x28u), box1 = g.ld64(sp + 0x30u), box2 = g.ld64(sp + 0x38u);
    g.st64(world + 0x50u, box0);
    g.st64(world + 0x58u, box1);
    g.st64(world + 0x60u, box2);
    setReg64(ctx, 6, box0);
    setReg64(ctx, 4, world64);
    fn(0x25C1F8u);
    setReg64(ctx, 4, world64);
    setReg(ctx, 5, 0);
    fn(0x25C7E0u);
    // the materials' textures
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(world + 0x14u)); ++i)
    {
        const uint32_t material = g.ld32(g.ld32(world + 0x10u) + static_cast<uint32_t>(i) * 4u);
        const uint32_t texture = g.ld32(material);
        if (texture == 0)
            continue;
        setReg(ctx, 4, material);
        setReg(ctx, 5, texture);
        fn(0x257DA8u);
    }
    // the plugins
    setReg(ctx, 4, 0x5C1298u);
    setReg64(ctx, 5, world64);
    fn(0x24E560u);
    setReg(ctx, 1, 0x6B0000u);
    g.st32(0x6B3F98u, 0);
    g.st32(0x6B3F9Cu, 0);
    setReg(ctx, 4, 0x5C1298u);
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, world64);
    if (fn(0x24DC20u) == 0)
    {
        setReg(ctx, 5, g.ld32(reg(ctx, 28) - 0x70D8u));
        return destroy();
    }
    const uint32_t hook = g.ld32(reg(ctx, 28) - 0x70D8u);
    setReg(ctx, 5, hook);
    setReg(ctx, 7, g.ld32(reg(ctx, 28) - 0x70D4u));
    if (hook != 0)
    {
        setReg(ctx, 4, 0x5C1298u);
        setReg64(ctx, 6, world64);
        fn(0x24DDB0u);
    }
    setReg64(ctx, 4, world64);
    if (fn(0x25C540u) == 0)
        return destroy();
    finish(world64);
}
