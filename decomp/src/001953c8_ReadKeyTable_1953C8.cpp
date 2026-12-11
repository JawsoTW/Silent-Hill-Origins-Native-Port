// 0x1953C8 ReadKeyTable_1953C8(stream): reads a key table (RwStreamRead 0x24D518 for every field): two header words,
// a version at +4 (0 or more: it is the count, and the 3 keyed words are 1 byte each; else the count follows and
// they are 4 bytes), the table {count, entries} (func_2023C0(8, 2), cleared), below -1 a name (length, then the
// text with a 0 added, func_202490(n + 1, 2)), and count entries of 0x38 bytes (func_202490(count * 0x38 + 0x10, 2)
// with the count before them, each through ClearFields_10AFE0, then cleared): a name, below -2 a word at +4, words
// +8..+0x1C, the three keyed words +0x20..+0x28, words +0x2C and the count +0x30 of names listed at +0x34. A
// non-empty table name is registered (func_203F88(stream, 0), AddNamedEntry_702D18 with 0x1D9DB0) and freed.
// Returns the table.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1953C8, ReadKeyTable_1953C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const Frame frame(ctx, 0xC0);
    const uint32_t header = frame.at(0), version = frame.at(4), countAt = frame.at(8), nameLength = frame.at(0xC);
    const uint32_t textLength = frame.at(0x10), extra = frame.at(0x14), listLength = frame.at(0x18);
    const uint32_t alloc = 0x202490u, memset = 0x3124F4u;
    // RwStreamRead(stream, to, size), with the whole stream register
    const auto read = [&](uint32_t to, uint32_t size) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x24D518u);
    };
    // a string: its length at `length`, then the text, ended with a 0
    const auto readString = [&](uint32_t length) {
        read(length, 4);
        const uint32_t text = call(rdram, ctx, runtime, alloc, {g.ld32(length) + 1, 2});
        return text;
    };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };

    read(header, 4);
    read(header, 4);
    read(version, 4);
    uint32_t keyedSize = 4;
    // PS2RECOMP-QUIRK: bltz / blez test the low 32 bits.
    if (int32_t(g.ld32(version)) >= 0)
    {
        g.st32(countAt, g.ld32(version));
        keyedSize = 1;
    }
    else
        read(countAt, 4);
    const uint32_t table = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    call(rdram, ctx, runtime, memset, {table, 0, 8});

    uint32_t name = 0;
    if (int32_t(g.ld32(version)) < -1)
    {
        read(nameLength, 4);
        if (int32_t(g.ld32(nameLength)) > 0)
        {
            name = call(rdram, ctx, runtime, alloc, {g.ld32(nameLength) + 1, 2});
            read(name, g.ld32(nameLength));
            g.st8(name + g.ld32(nameLength), 0);
        }
    }

    // the entries
    const uint32_t count = g.ld32(countAt);
    g.st32(table, count);
    const uint32_t block = call(rdram, ctx, runtime, alloc, {mult(count, 0x38) + 0x10, 2});
    const uint32_t entries = block + 0x10;
    g.st32(block, count);
    if (count != 0)
        for (uint32_t k = 0, at = entries; k != count; ++k, at += 0x38)
            call(rdram, ctx, runtime, 0x10AFE0u, {at}); // ClearFields_10AFE0
    g.st32(table + 4, entries);
    call(rdram, ctx, runtime, memset, {entries, 0, mult(g.ld32(countAt), 0x38)});
    for (int32_t k = 0; k < int32_t(g.ld32(countAt)); ++k)
    {
        const uint32_t entry = g.ld32(table + 4) + mult(uint32_t(k), 0x38);
        const uint32_t text = readString(textLength);
        g.st32(entry, text);
        read(text, g.ld32(textLength));
        g.st8(g.ld32(entry) + g.ld32(textLength), 0);
        if (int32_t(g.ld32(version)) < -2)
        {
            read(extra, 4);
            g.st32(entry + 4, g.ld32(extra));
        }
        for (uint32_t off = 8; off <= 0x1C; off += 4)
            read(entry + off, 4);
        for (uint32_t off = 0x20; off <= 0x28; off += 4)
            read(entry + off, keyedSize);
        read(entry + 0x2C, 4);
        read(entry + 0x30, 4);
        g.st32(entry + 0x34, call(rdram, ctx, runtime, alloc, {g.ld32(entry + 0x30) << 2, 2}));
        for (int32_t i = 0; i < int32_t(g.ld32(entry + 0x30)); ++i)
        {
            read(listLength, 4);
            const uint32_t slot = g.ld32(entry + 0x34) + 4 * uint32_t(i);
            g.st32(slot, call(rdram, ctx, runtime, alloc, {g.ld32(listLength) + 1, 2}));
            read(g.ld32(g.ld32(entry + 0x34) + 4 * uint32_t(i)), g.ld32(listLength));
            g.st8(g.ld32(g.ld32(entry + 0x34) + 4 * uint32_t(i)) + g.ld32(listLength), 0);
        }
    }

    if (name != 0)
    {
        if (int8_t(g.ld8(name)) != 0)
        {
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, 0);
            const uint32_t key = call(rdram, ctx, runtime, 0x203F88u);
            call(rdram, ctx, runtime, 0x206178u, {name, key, 0x1D9DB0u}); // AddNamedEntry_702D18
        }
        call(rdram, ctx, runtime, 0x2022E0u, {name}); // OperatorDelete
    }
    ret(ctx, table);
}
