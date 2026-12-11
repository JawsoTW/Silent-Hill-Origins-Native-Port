// 0x184870 InitStreamReader(reader, path, entries, size, rate f12): sets up a streamed file reader: state 1, the
// name at 0x6985B0, the path, the rate, a 0x40000-byte buffer (+8), an entry table of (entries + 1) * 16 bytes
// (+0x1C, count +0x24) and a 2 * size table (+0x2C, size +0x34), all from the allocator hook at [0x7310D0] and
// cleared, -1 at +0x50 and the rest 0. When the file opens (OpenFile 0x205110) its handle's position (+0x10, 64
// bits) gives the bytes left (+0x58) and the offset in its 0x800 sector (+0x5C) before it is registered
// (RegisterAndRefresh 0x205F98). The stream path is built in a string (copy of the empty one at 0x338A38, assigned
// 0x698580 then 0x698588 by ReplaceString 0x185788) and opened at that position (OpenStreamFile 0x182BB0; 0x698598
// for an empty string). The reader becomes [0x338A30] and gets the two handlers 0x6F8880 / 0x6F8898
// (Call1FECD8IfNot701A70 0x1FF260). The string is released. Returns the reader.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x184870, InitStreamReader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reader = arg(ctx, 0), path = arg(ctx, 1), entries = arg(ctx, 2);
    const uint32_t tableSize = arg(ctx, 3) << 1;
    const Frame frame(ctx, 0x80);
    const uint32_t name = frame.at(0); // the string's text
    const int saves[7][2] = {{20, 0x30}, {16, 0x70}, {17, 0x60}, {18, 0x50}, {19, 0x40}, {21, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, reader);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    const auto args = [&](std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto put = [&](uint32_t off, uint32_t v) { g.st32(reader + off, v); };
    constexpr uint32_t kAllocHook = 0x730FC8u + 0x108u, kEmpty = 0x338A38u, kFreeLists = 0x338290u;

    g.stf(reader + 0x14u, ctx->f[12]);
    put(0, 1u);
    put(0x10u, path);
    put(4u, 0x6985B0u);
    put(0xCu, 0u);
    const auto alloc = [&](uint32_t bytes) {
        args({bytes, 0u});
        return callAt(g.ld32(kAllocHook));
    };
    put(8u, alloc(0x40000u));
    const uint32_t entryBytes = (entries + 1u) << 4;
    put(0x1Cu, alloc(entryBytes));
    put(0x24u, entries);
    put(0x20u, 0u);
    const uint32_t table = alloc(tableSize);
    put(0x34u, tableSize);
    for (uint32_t off : {0x30u, 0x28u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x54u, 0x18u, 0x4Cu, 0x68u, 0x64u})
        put(off, 0u);
    g.stf(reader + 0x50u, -1.0f);
    ctx->f[0] = -1.0f;
    put(0x2Cu, table);
    args({g.ld32(reader + 0x1Cu), 0u, entryBytes});
    callAt(0x3124F4u); // memset
    args({g.ld32(reader + 0x2Cu), 0u, g.ld32(reader + 0x34u)});
    callAt(0x3124F4u);
    put(0x60u, 0u);
    put(0x58u, 0u);
    put(0x5Cu, 0u);
    args({g.ld32(reader + 0x10u), 0u, 0u});
    const uint32_t file = callAt(0x205110u); // OpenFile_205110
    uint64_t position = 0;
    if (file != 0)
    {
        const uint32_t handle = g.ld32(file + 0xCu);
        if (handle != 0)
        {
            position = g.ldu64(handle + 0x10u);
            const uint64_t end = g.ldu64(handle);
            put(0x58u, static_cast<uint32_t>(end - position));
            put(0x5Cu, static_cast<uint32_t>(position - ((position >> 11) << 11)));
        }
        setReg(ctx, 4, file);
        callAt(0x205F98u); // RegisterAndRefresh
    }

    // the stream path, in a string
    uint32_t text;
    if (g.ld32(kEmpty + 0xCu) != 0)
    {
        setReg(ctx, 4, kEmpty);
        text = callAt(0x185580u); // CloneStringRep
    }
    else
    {
        g.st32(kEmpty + 8u, g.ld32(kEmpty + 8u) + 1u);
        text = kEmpty + 0x10u;
    }
    g.st32(name, text);
    for (uint32_t part : {0x698580u, 0x698588u})
    {
        setReg(ctx, 4, part);
        const uint32_t len = callAt(0x312AE0u); // strlen
        args({name, 0u});
        setReg64(ctx, 6, ~0ull);
        setReg(ctx, 7, part);
        setReg(ctx, 8, len);
        callAt(0x185788u); // ReplaceString
    }
    const uint32_t now = g.ld32(name), length = g.ld32(now - 0x10u);
    if (length != 0)
        g.st8(now + length, 0u);
    setReg(ctx, 4, length != 0 ? g.ld32(name) : 0x698598u);
    setReg64(ctx, 5, position);
    callAt(0x182BB0u); // OpenStreamFile

    g.st32(0x338A30u, reader);
    args({reader, 0x6F8880u, 0u, 0x8000u});
    callAt(0x1FF260u); // Call1FECD8IfNot701A70
    args({reader, 0x6F8898u, 0u, 0x8000u});
    callAt(0x1FF260u);

    // release the string
    const uint32_t held = g.ld32(name), rep = held - 0x10u;
    const uint32_t refs = g.ld32(rep + 8u) - 1u;
    g.st32(rep + 8u, refs);
    if (refs == 0)
    {
        const uint32_t capacity = g.ld32(rep + 4u);
        if (capacity + 0x10u > 0x80u)
        {
            setReg(ctx, 4, rep);
            callAt(0x315218u); // Free
        }
        else
        {
            const uint32_t list = kFreeLists + (((capacity + 0x17u) >> 3) - 1u) * 4u;
            g.st32(held - 0x10u, g.ld32(list));
            g.st32(list, rep);
        }
    }
    finish();
}
