// 0x1864A8 LoadEntries_1864A8(scene): reads a cutscene player's entries from the tagged text file named at
// 0x338A60 (LoadFileToBuffer, then a NUL at its end and a parser on the stack, Call197808Ex_1977A8). Tag by tag
// (ParseTagStep): the count tag (0x338A64) sizes the entry array (count to +8, CountMatchesInside of the entry tag;
// 0x4C-byte entries after a 16-byte header holding the count, each with an empty ref +4 and four empty lists
// +0xC / +0x1C / +0x2C / +0x3C of types 0x698768 / 0x698750 / 0x698738 / 0x698720; the array to +0xC). An entry
// tag (0x338A68) selects the next entry: its name (+0, DuplicateString of the 0x338A7C text) and its ref (+4,
// AssignRef1FECD8 with the 0x338A80 text when not empty); its end moves to the next entry and drops the selection.
// Inside a selected entry, the tags 0x338A6C .. 0x338A78 append nodes to its four lists: {time, hash of the
// 0x338A84 text}, {time, ref set from the 0x338A88 text}, {time, x, y} and {time, x}, the floats read with
// ReadQuotedFloat_197BA0 (names at 0x338A8C / 0x338A90 / 0x338A94). Frees the file and deletes the parser
// (Delete_1977E0(.., 2)); returns what that leaves (0 when the file isn't there).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1864A8, LoadEntries_1864A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    const Frame frame(ctx, 0xF00);
    const uint32_t text = frame.at(0), parser = frame.at(0x40), sizeAt = frame.at(0xE30);
    const auto tag = [&](uint32_t nameAt) { return g.ld32(nameAt); };
    const auto nameMatches = [&](uint32_t nameAt) { return call(rdram, ctx, runtime, 0x1979A8u, {parser, tag(nameAt)}) != 0; };
    const auto pathMatches = [&](uint32_t nameAt) { return call(rdram, ctx, runtime, 0x197A10u, {parser, tag(nameAt)}) != 0; };
    const auto readText = [&](uint32_t nameAt) { return call(rdram, ctx, runtime, 0x197CB0u, {parser, tag(nameAt), text, 0x40}) != 0; };
    const auto readFloat = [&](uint32_t nameAt, uint32_t to) { call(rdram, ctx, runtime, 0x197BA0u, {parser, tag(nameAt), to}); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };
    // a new node of `size` bytes (cleared) at the tail of the list at `list` {count, head +4, tail +8}
    const auto append = [&](uint32_t list, uint32_t node) {
        g.st32(node, 0);
        g.st32(node + 4, g.ld32(list + 8));
        if (const uint32_t tail = g.ld32(list + 8); tail != 0)
            g.st32(tail, node);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, node);
        g.st32(list + 8, node);
        g.st32(list, g.ld32(list) + 1);
    };
    const auto newNode = [&](uint32_t size) {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {size, 2});
        for (uint32_t k = 0; k < size; k += 4)
            g.st32(node + k, 0);
        return node;
    };

    g.st32(sizeAt, 0);
    const uint32_t file = call(rdram, ctx, runtime, 0x2053E8u, {g.ld32(0x338A60u), sizeAt, 1}); // LoadFileToBuffer
    if (file == 0)
        return ret(ctx, 0);
    g.st8(file + g.ld32(sizeAt), 0);
    call(rdram, ctx, runtime, 0x1977A8u, {parser, file, 1, 1}); // Call197808Ex_1977A8
    uint32_t index = 0, entry = 0;
    do
    {
        if (nameMatches(0x338A64u))
        {
            const uint32_t count = call(rdram, ctx, runtime, 0x197858u, {parser, tag(0x338A68u)}); // CountMatchesInside
            g.st32(scene + 8, count);
            // PS2RECOMP-QUIRK: blez tests the low 32 bits.
            if (int32_t(count) > 0)
            {
                const uint32_t block = call(rdram, ctx, runtime, 0x202490u, {mult(count, 0x4C) + 0x10, 2});
                const uint32_t entries = block + 0x10;
                g.st32(block, count);
                for (uint32_t k = 0, e = entries; k < count; ++k, e += 0x4C)
                {
                    call(rdram, ctx, runtime, 0x1FEF98u, {e + 4}); // ClearRef
                    g.st32(e + 0xC, 0);
                    g.st32(e + 0x18, 0x698768u);
                    g.st32(e + 0x10, 0);
                    g.st32(e + 0x14, 0);
                    g.st32(e + 0x1C, 0);
                    g.st32(e + 0x28, 0x698750u);
                    g.st32(e + 0x20, 0);
                    g.st32(e + 0x24, 0);
                    g.st32(e + 0x38, 0x698738u);
                    g.st32(e + 0x2C, 0);
                    g.st32(e + 0x30, 0);
                    g.st32(e + 0x34, 0);
                    g.st32(e + 0x48, 0x698720u);
                    g.st32(e + 0x3C, 0);
                    g.st32(e + 0x40, 0);
                    g.st32(e + 0x44, 0);
                    g.st32(e, 0);
                }
                g.st32(scene + 0xC, entries);
            }
        }
        if (nameMatches(0x338A68u))
        {
            entry = g.ld32(scene + 0xC) + mult(index, 0x4C);
            if (readText(0x338A7Cu))
                g.st32(entry, call(rdram, ctx, runtime, 0x206D58u, {text, 0})); // DuplicateString
            if (readText(0x338A80u) && int8_t(g.ld8(text)) != 0)
                call(rdram, ctx, runtime, 0x1FF3D0u, {scene, entry + 4, text, 0}); // AssignRef1FECD8
        }
        if (pathMatches(0x338A68u))
        {
            entry = 0;
            ++index;
        }

        if (nameMatches(0x338A6Cu) && entry != 0)
        {
            const uint32_t node = newNode(0x10);
            append(entry + 0xC, node);
            readFloat(0x338A8Cu, node + 8);
            if (readText(0x338A84u))
                g.st32(node + 0xC, call(rdram, ctx, runtime, 0x1F3648u, {text, 1})); // HashNameNoCase_1F36B8
        }
        pathMatches(0x338A6Cu);
        if (nameMatches(0x338A70u) && entry != 0)
        {
            const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x14, 2});
            g.st32(node, 0);
            g.st32(node + 4, 0);
            call(rdram, ctx, runtime, 0x1FEF98u, {node + 0xC}); // ClearRef
            g.st32(node + 8, 0);
            append(entry + 0x1C, node);
            readFloat(0x338A8Cu, node + 8);
            if (readText(0x338A88u))
                call(rdram, ctx, runtime, 0x1FF380u, {node + 0xC, text, 0}); // Call1FEB08Then1FE690
        }
        pathMatches(0x338A70u);
        if (nameMatches(0x338A74u) && entry != 0)
        {
            const uint32_t node = newNode(0x14);
            append(entry + 0x2C, node);
            readFloat(0x338A8Cu, node + 8);
            readFloat(0x338A90u, node + 0xC);
            readFloat(0x338A94u, node + 0x10);
        }
        pathMatches(0x338A74u);
        if (nameMatches(0x338A78u) && entry != 0)
        {
            const uint32_t node = newNode(0x10);
            append(entry + 0x3C, node);
            readFloat(0x338A8Cu, node + 8);
            readFloat(0x338A90u, node + 0xC);
        }
        pathMatches(0x338A78u);
    } while (call(rdram, ctx, runtime, 0x1972E8u, {parser}) == 0); // ParseTagStep (nonzero at the end)

    if (file != 0)
        call(rdram, ctx, runtime, 0x202350u, {file}); // OperatorDeleteArray
    (static_cast<void>(call(rdram, ctx, runtime, 0x1977E0u, {parser, 2})), retVoid(ctx)); // Delete_1977E0
}
