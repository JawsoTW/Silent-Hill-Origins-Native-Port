// 0x204FC8 FindNamedEntry(set, path, outDir): the file name part of path (after its last '\' or '/') is looked for
// in each directory of set's list (+4: links {+0 directory, +4 next}). A directory {+4 count, +0x14 0x10-byte
// entries, +0x18 name pool} names each entry at pool + entry +0; names are compared through the compare function
// at 0x7310B8 (answering 0 on a match). The first match gives its directory (at outDir, if given) and returns the
// entry; no match returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204FC8, FindNamedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0), path = arg(ctx, 1), outDir = arg(ctx, 2);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{20, 0x50}, {23, 0x20}, {16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {22, 0x30}, {30, 0x10}, {21, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    uint32_t result = 0;
    for (uint32_t link = g.ld32(set + 4u); link != 0;)
    {
        const uint32_t dir = g.ld32(link);
        uint32_t name = path + call(rdram, ctx, runtime, 0x312AE0u, {path}); // strlen
        while (name != path)
        {
            const int8_t c = static_cast<int8_t>(g.ld8(name - 1u));
            if (c == '\\' || c == '/')
                break;
            --name;
        }
        result = 0;
        for (uint32_t i = 0; i < g.ld32(dir + 4u); ++i)
        {
            const uint32_t entry = i * 0x10u + g.ld32(dir + 0x14u);
            const uint32_t pool = g.ld32(dir + 0x18u);
            const uint32_t compare = g.ld32(0x7310B8u);
            setReg(ctx, 3, entry);
            if (call(rdram, ctx, runtime, compare, {name, pool + g.ld32(entry), pool}) == 0)
            {
                if (outDir != 0)
                    g.st32(outDir, dir);
                result = g.ld32(dir + 0x14u) + i * 0x10u;
                break;
            }
        }
        link = g.ld32(link + 4u);
        if (result != 0)
            break;
    }
    ret(ctx, result);
}
