// 0x163B38 BuildSceneNodes(scene, desc, owner, params, flags, count, parent, record): makes the scene nodes for one
// description. desc {key*, then per part 4 bytes from +4 (kind, -, -, shown), parts +0x24 (a byte), child +0x28}.
// Nothing without parts or a key (four words, not all 0). The key's resource (FindByKey16 0x2018F0, its +0x18) gives
// four named sub-resources (CallWithZero_196B88 with 0x693D60 / 0x693D68 / 0x693D70 / 0x693CB0). Nodes come from the
// 96-entry pool at scene+0x3C0C (0x6C bytes, free when +0 is 0), searched from 0, or from 16 while the hint
// scene+0x6B20 is 0 (else it counts down). Kind 3 makes one node for the whole description: a clump from the
// resource (FormatNth_196C70, ForEachWith_165E48 with params +0x14 / +0x1C), an object for it (0xB8 bytes,
// Construct_15A9E8 with the part list copied to the stack), the clump destroyed. Otherwise each part (when flags bit
// 2 is clear or the part is shown) gets a node with its own clump, the four sub-resources' +0x18 applied (skin,
// hierarchy, effect set, animation), registered with the owner list, a record when asked and, for kind 2, a 0x40-
// byte object made by params +0 with params +0x1C; a child description is built under it (recursively, with its own
// params on the stack). Every node takes params +0..+0x10, +0x18, +0x1C, flags, owner, the parent's link (+0x60)
// and goes in the table at scene+0x6AFC (count scene+0x6B1C, total scene+0x6490). Returns scene+0x6AFC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x163B38, BuildSceneNodes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0), desc = arg(ctx, 1), params = arg(ctx, 3);
    const Frame frame(ctx, 0x120);
    const uint32_t sp = frame.at(0), ownerAt = frame.at(0x48), flagsAt = frame.at(0x4C), parentAt = frame.at(0x50),
                   recordAt = frame.at(0x54), resAt = frame.at(0x58), subAt = frame.at(0x5C), tableAt = frame.at(0x78);
    const int saves[10][2] = {{19, 0xE0}, {20, 0xD0}, {21, 0xC0}, {16, 0x110}, {17, 0x100},
                              {18, 0xF0}, {22, 0xB0}, {23, 0xA0}, {30, 0x90}, {31, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, scene + 0x6AFCu);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto S = [](uint32_t v) { return sext(v); };
    constexpr uint32_t kPool = 0x3C0Cu, kNodeSize = 0x6Cu, kAlloc = 0x2023C0u, kFormatNth = 0x196C70u;
    constexpr uint32_t kForEachWith = 0x165E48u;
    reload();

    t0 &= 0xFFFFu;
    g.st32(ownerAt, static_cast<uint32_t>(a2));
    g.st32(parentAt, static_cast<uint32_t>(t2));
    g.st32(recordAt, static_cast<uint32_t>(t3));
    g.st32(flagsAt, static_cast<uint32_t>(t0));
    g.st32(scene + 0x6B1Cu, static_cast<uint32_t>(t1));
    if (desc == 0 || g.ld8(desc + 0x24u) == 0)
        return finish();
    const uint32_t key = g.ld32(desc);
    if (key == 0 || (g.ld32(key) == 0 && g.ld32(key + 4u) == 0 && g.ld32(key + 8u) == 0 && g.ld32(key + 0xCu) == 0))
        return finish();
    a0 = S(g.ld32(desc));
    a1 = S(sp + 0x40u);
    a2 = 0;
    a3 = S(sp + 0x44u);
    const uint32_t found = callAt(0x2018F0u); // FindByKey16
    if (found == 0)
        return finish();
    const uint32_t res = g.ld32(found + 0x18u);
    g.st32(resAt, res);
    static const uint32_t kNames[4] = {0x693D60u, 0x693D68u, 0x693D70u, 0x693CB0u};
    for (uint32_t k = 0; k < 4; ++k) // the four sub-resources
    {
        a0 = S(g.ld32(resAt));
        a1 = kNames[k];
        g.st32(subAt + k * 4u, callAt(0x196B88u)); // CallWithZero_196B88
    }

    // the first free node from the hint's start; a0 / a1 / a2 left as the game's search leaves them
    const auto freeNode = [&](bool single) {
        uint32_t start = 0x10u;
        if (g.ld32(scene + 0x6B20u) != 0)
        {
            g.st32(scene + 0x6B20u, g.ld32(scene + 0x6B20u) - 1u);
            start = 0;
        }
        a0 = start;
        if (!(start < 0x60u))
            return 0u;
        uint32_t off = mult(start, kNodeSize);
        if (single)
        {
            a1 = S(off);
            for (uint32_t i = start;;)
            {
                const uint32_t at = scene + kPool + off;
                a0 = i + 1u;
                if (g.ld32(at) == 0)
                    return at;
                ++i;
                off += kNodeSize;
                a1 = S(off);
                if (!(i < 0x60u))
                    return 0u;
            }
        }
        a2 = S(off);
        for (uint32_t i = start;;)
        {
            const uint32_t at = scene + kPool + off;
            a1 = S(off);
            if (g.ld32(at) == 0)
                return at;
            a0 = ++i;
            off += kNodeSize;
            a2 = S(off);
            if (!(i < 0x60u))
                return 0u;
        }
    };
    // the fields every node starts with
    const auto initNode = [&](uint32_t node) {
        for (uint32_t off : {0x40u, 0x44u, 0x48u, 0x50u, 0x2Cu, 0x30u, 4u, 8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x14u, 0x38u,
                             0x5Cu, 0x58u, 0x60u, 0x3Cu, 0x64u, 0x20u})
            g.st32(node + off, 0u);
    };
    const auto takeParams = [&](uint32_t node) {
        for (uint32_t off = 0; off <= 0x10u; off += 4u)
            g.st32(node + 0x40u + off, g.ld32(params + off));
        g.st32(node + 0x58u, g.ld32(params + 0x18u));
    };
    // the node joins its parent and the scene's table
    const auto enlist = [&](uint32_t node) {
        g.st32(scene + 0x6490u, g.ld32(scene + 0x6490u) + 1u);
        g.st32(g.ld32(tableAt) + g.ld32(scene + 0x6B1Cu) * 4u, node);
        g.st32(scene + 0x6B1Cu, g.ld32(scene + 0x6B1Cu) + 1u);
    };

    if (g.ld8(desc + 4u) == 3u) // one node for the whole description
    {
        g.st32(tableAt, scene + 0x6AFCu);
        const uint32_t node = freeNode(true);
        if (node == 0)
            return finish();
        if (g.ld32(desc + 0x28u) != 0)
            g.st32(desc + 0x28u, 0u);
        const uint32_t parts = g.ld8(desc + 0x24u);
        a2 = S(sp);
        a1 = 0;
        g.st8(sp, static_cast<uint8_t>(parts));
        if (parts != 0)
        {
            uint32_t to = sp + 2u, from = desc + 5u;
            do
            {
                const uint32_t v = g.ld8(from);
                a1 = a1 + 1u;
                from += 4u;
                g.st16(to, static_cast<uint16_t>(v));
                to += 2u;
            } while (static_cast<uint32_t>(a1) < g.ld8(sp));
            a0 = S(to);
        }
        g.st32(sp + 0x18u, 0u);
        a1 = S(scene);
        a0 = S(g.ld32(resAt));
        g.st32(sp + 0x14u, static_cast<uint32_t>(a0));
        a2 = 0;
        const uint32_t clump = callAt(kFormatNth);
        a2 = S(g.ld32(params + 0x14u));
        g.st32(sp + 0x18u, clump);
        if (a2 != 0)
        {
            a3 = S(g.ld32(params + 0x1Cu));
            a1 = S(clump);
            a0 = S(scene);
            callAt(kForEachWith);
        }
        a0 = 0xB8u;
        a1 = 2u;
        const uint32_t block = callAt(kAlloc);
        a2 = S(g.ld32(ownerAt));
        a0 = S(block);
        a1 = S(sp);
        a3 = 1;
        const uint32_t object = callAt(0x15A9E8u); // Construct_15A9E8
        a0 = S(g.ld32(sp + 0x18u));
        callAt(0x2557E0u); // DestroyPluginObject2557E0
        g.st32(node + 0x24u, desc);
        a0 = 1;
        initNode(node);
        g.st16(node + 0x34u, static_cast<uint16_t>(g.ld32(flagsAt)));
        g.st8(node + 0x28u, 0u);
        takeParams(node);
        g.st32(node + 0x38u, object);
        g.st32(node, 1u);
        g.st32(node + 0x5Cu, g.ld32(params + 0x1Cu));
        g.st32(node + 0x64u, g.ld32(ownerAt));
        if (g.ld32(parentAt) != 0)
            g.st32(g.ld32(parentAt) + 0x60u, node);
        enlist(node);
        return finish();
    }

    // a node per part
    g.st32(tableAt, scene + 0x6AFCu);
    if (g.ld8(desc + 0x24u) == 0)
        return finish();
    g.st32(sp + 0x6Cu, g.ld32(flagsAt) & 4u);
    for (uint32_t part = 0;;)
    {
        const uint32_t node = freeNode(false);
        if (node == 0)
            return finish();
        g.st32(sp + 0x7Cu, part * 4u);
        const bool onlyShown = g.ld32(sp + 0x6Cu) != 0;
        if (!onlyShown || g.ld8(desc + part * 4u + 7u) != 0)
        {
            uint32_t made = 0, anim = 0, hierarchy = 0; // s0, s7, fp
            initNode(node);
            g.st32(sp + 0x70u, 0u);
            g.st32(sp + 0x74u, 0u);
            g.st32(node + 0x24u, desc);
            g.st8(node + 0x28u, static_cast<uint8_t>(part));
            g.st16(node + 0x34u, static_cast<uint16_t>(g.ld32(flagsAt)));
            takeParams(node);
            g.st32(node + 0x20u, 0u);
            g.st32(node + 0x5Cu, g.ld32(params + 0x1Cu));
            if (g.ld32(subAt) != 0)
                g.st32(sp + 0x70u, g.ld32(g.ld32(subAt) + 0x18u));
            if (g.ld32(subAt + 4u) != 0)
                hierarchy = g.ld32(g.ld32(subAt + 4u) + 0x18u);
            if (g.ld32(subAt + 8u) != 0)
                g.st32(sp + 0x74u, g.ld32(g.ld32(subAt + 8u) + 0x18u));
            if (g.ld32(subAt + 0xCu) != 0)
                anim = g.ld32(g.ld32(subAt + 0xCu) + 0x18u);
            a0 = S(g.ld32(resAt));
            a1 = S(scene);
            a2 = 0;
            const uint32_t clump = callAt(kFormatNth); // s2
            if (clump != 0)
            {
                a2 = S(g.ld32(params + 0x14u));
                a3 = S(g.ld32(sp + 0x70u));
                if (a2 != 0)
                {
                    a3 = S(g.ld32(params + 0x1Cu));
                    a0 = S(scene);
                    a1 = S(clump);
                    callAt(kForEachWith);
                    a3 = S(g.ld32(sp + 0x70u));
                }
                a0 = S(clump);
                a1 = 0;
                a2 = S(hierarchy);
                callAt(0x1DB878u); // Call255168With1DBF78
                a1 = S(g.ld32(sp + 0x74u));
                a0 = S(clump);
                const uint32_t effects = callAt(0x1ECE68u); // LoadEffectSet_1ECE68
                g.st32(node + 0x20u, effects);
                if (effects != 0)
                {
                    a0 = S(effects);
                    callAt(0x1ED558u); // MarkAllTrees
                }
                a2 = S(g.ld32(ownerAt));
                a0 = S(g.ld32(0x33870Cu));
                a1 = S(clump);
                callAt(0x17BA40u); // CallOnOwnerList_17BA40
                a0 = S(clump);
                made = callAt(0x206F90u); // Query2266F0
                a0 = S(clump);
                a1 = S(made);
                callAt(0x206FE8u); // Call255168_206FC0
                a0 = S(made);
                g.st32(made, g.ld32(made) | 0x1000u);
                callAt(0x250638u); // RpHAnimHierarchyAttach
                if (anim != 0 && made != 0)
                {
                    a0 = S(g.ld32(made + 0x20u));
                    a1 = S(anim);
                    callAt(0x275570u); // AnimInterpolatorSetCurrentAnim
                }
            }
            g.st32(node + 8u, made);
            g.st32(node + 0x10u, anim);
            g.st32(node + 0xCu, 0u);
            g.st32(node + 4u, clump);
            if (g.ld32(recordAt) != 0)
            {
                a0 = S(clump);
                g.st32(node + 0xCu, callAt(0x108298u)); // NewRecord_108298
            }
            if (hierarchy != 0)
                g.st32(node + 0x18u, hierarchy);
            if (g.ld32(sp + 0x70u) != 0)
                g.st32(node + 0x14u, g.ld32(sp + 0x70u));
            if (g.ld32(sp + 0x74u) != 0)
                g.st32(node + 0x1Cu, g.ld32(sp + 0x74u));
            a0 = 2;
            if (g.ld8(g.ld32(node + 0x24u) + g.ld32(sp + 0x7Cu) + 4u) == 2u) // kind 2: an object from params +0
            {
                a0 = 0x40u;
                a1 = 2u;
                const uint32_t object = callAt(kAlloc);
                a1 = S(g.ld32(node + 0x5Cu));
                a0 = S(object);
                callAt(g.ld32(node + 0x40u));
                g.st32(node + 0x38u, object);
            }
            if (g.ld32(parentAt) != 0)
                g.st32(g.ld32(parentAt) + 0x60u, node);
            g.st32(node, 1u);
            g.st32(node + 0x64u, g.ld32(ownerAt));
            enlist(node);
            a0 = S(sp + 0x20u);
            if (g.ld32(desc + 0x28u) != 0) // the child description, under this node
            {
                a1 = 0;
                a2 = 0x20u;
                callAt(0x3124F4u); // memset
                a1 = S(g.ld32(desc + 0x28u));
                t1 = S(g.ld32(scene + 0x6B1Cu));
                g.st32(sp + 0x24u, 0x165928u);
                t2 = S(node);
                a2 = S(g.ld32(ownerAt));
                t0 = S(g.ld32(flagsAt));
                t3 = S(g.ld32(recordAt));
                a0 = S(scene);
                g.st32(sp + 0x3Cu, clump);
                a3 = S(sp + 0x20u);
                g.st32(sp + 0x20u, 0x165898u);
                g.st32(sp + 0x28u, 0u);
                g.st32(sp + 0x30u, 0u);
                callAt(0x163B38u); // BuildSceneNodes
            }
        }
        part = (part + 1u) & 0xFFu;
        if (!(part < g.ld8(desc + 0x24u)))
            return finish();
    }
}
