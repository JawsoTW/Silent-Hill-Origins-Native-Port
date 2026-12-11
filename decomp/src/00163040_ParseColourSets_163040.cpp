// 0x163040 ParseColourSets_163040(bank, text, slot): reads colour sets from text like "name@colours@n;name@...".
// Each ';'-separated item (the last one runs to the end of the text) has a name before its first '@'. The name is
// found among bank's names (+0x6494, 0x44 bytes each, count +0x6AF4) or added. A set is built on the stack: the slot,
// a count byte (+0x24) and up to 8 four-byte pieces (+4: kind, value, shade, flag). The text after the first '@' (up
// to a second '@' or the item's end) is either '~'-separated values (kind 3, flag byte 1; the count stops at 8
// before the final piece, which goes in anyway) or one value: 9997 = kind 2, 9998 = kind 0, a negative one = kind 1
// with its bits flipped, 9999 = 0xFF; the piece also gets the digit after a second '@' and whether the name is
// "Constant". The count byte is read back from the stack for every store, as the game does, so a ninth '~' piece
// lands on the count itself. An equal set already kept (FindSameEntry2C) is reused, else a new 0x2C-byte one
// (AllocSlot2C) is filled; the name keeps it at +0x40. Returns 1 after the last item (0 for empty text).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x163040, ParseColourSets_163040, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0), text = arg(ctx, 1), slot = arg(ctx, 2);
    const Frame frame(ctx, 0x130);
    const uint32_t word = frame.at(0), set = frame.at(0x20), digit = frame.at(0x50);
    const uint32_t names = bank + 0x6494, nameCount = bank + 0x6AF4;
    const auto ch = [&](uint32_t i) { return int8_t(g.ld8(text + i)); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };
    const auto parse = [&](uint32_t at) { return call(rdram, ctx, runtime, 0x314F78u, {at}); }; // ParseDecimal
    const auto strchrTilde = [&](uint32_t at) { return call(rdram, ctx, runtime, 0x3126DCu, {at, '~'}); };
    // stores one byte of the current piece, reading the count back each time
    const auto piece = [&](uint32_t offset, uint32_t value) { g.st8(set + offset + 4 * g.ld8(set + 0x24), uint8_t(value)); };
    const auto nextPiece = [&]() { g.st8(set + 0x24, uint8_t(g.ld8(set + 0x24) + 1)); };

    if (ch(0) == 0)
        return ret(ctx, 0);
    uint32_t start = 0, pos = 0;
    for (;;)
    {
        const bool last = ch(pos + 1) == 0;
        if (ch(pos) == ';' || last)
        {
            pos += last ? 1 : 0;

            // the name, up to the first '@'
            uint32_t at = start;
            while (ch(at) != '@')
                ++at;
            call(rdram, ctx, runtime, 0x312FA8u, {word, text + start, at - start}); // strncpy
            g.st8(word + (at - start), 0);
            const uint32_t constant = call(rdram, ctx, runtime, 0x31287Cu, {word, 0x693E50u}) == 0 ? 1 : 0; // "Constant"
            uint32_t entry = 0;
            for (uint32_t i = 0; i < g.ld32(nameCount); ++i)
            {
                const uint32_t name = names + mult(i, 0x44);
                if (call(rdram, ctx, runtime, 0x31287Cu, {name, word}) == 0) // strcmp
                {
                    entry = name;
                    break;
                }
            }
            if (entry == 0)
            {
                entry = names + mult(g.ld32(nameCount), 0x44);
                call(rdram, ctx, runtime, 0x3129C8u, {entry, word}); // strcpy
                g.st32(nameCount, g.ld32(nameCount) + 1);
            }

            // the colours, up to a second '@' or the item's end
            g.st8(set + 0x24, 0);
            g.st32(set, slot);
            g.st32(set + 0x28, 0);
            uint32_t end = at + 1;
            bool second = false;
            for (; int32_t(end) < int32_t(pos); ++end)
                if (ch(end) == '@')
                {
                    second = true;
                    break;
                }
            const uint32_t length = (second ? end : pos) - at - 1;
            call(rdram, ctx, runtime, 0x312FA8u, {word, text + at + 1, length}); // strncpy
            g.st8(word + length, 0);
            uint32_t shade = 0;
            if (second)
            {
                g.st8(digit + 1, 0);
                g.st8(digit, g.ld8(text + end + 1));
                shade = parse(digit);
            }

            if (uint32_t tilde = strchrTilde(word); tilde != 0)
            {
                g.st8(set + 0x24, 0);
                uint32_t from = word;
                for (;;)
                {
                    const uint32_t value = parse(from);
                    from = tilde + 1;
                    tilde = strchrTilde(from);
                    piece(5, value);
                    piece(4, 3);
                    piece(6, 1);
                    piece(7, 0);
                    nextPiece();
                    if (tilde == 0 || !(g.ld8(set + 0x24) < 8))
                        break;
                }
                piece(5, parse(from));
                piece(4, 3);
                piece(6, 1);
                piece(7, 0);
                nextPiece();
            }
            else
            {
                int32_t value = int32_t(parse(word));
                uint32_t kind = 0;
                if (value == 9997)
                {
                    kind = 2;
                    value = 0;
                }
                else if (value == 9998)
                    value = 0;
                else if (value < 0)
                {
                    kind = 1;
                    value = ~value;
                }
                piece(4, kind);
                piece(5, value == 9999 ? 0xFF : uint32_t(value));
                piece(6, shade);
                piece(7, constant);
                nextPiece();
            }

            if (const uint32_t same = call(rdram, ctx, runtime, 0x162E78u, {bank, set}); same != 0) // FindSameEntry2C
                g.st32(entry + 0x40, same);
            else
            {
                const uint32_t kept = call(rdram, ctx, runtime, 0x165478u, {bank}); // AllocSlot2C
                g.st32(entry + 0x40, kept);
                g.st32(kept + 0x28, g.ld32(set + 0x28));
                g.st8(kept + 0x24, g.ld8(set + 0x24));
                g.st32(kept, g.ld32(set));
                for (uint32_t j = 0; j < g.ld8(set + 0x24); ++j)
                {
                    g.st8(kept + 4 + 4 * j, g.ld8(set + 4 + 4 * j));
                    g.st8(kept + 7 + 4 * j, g.ld8(set + 7 + 4 * j));
                    g.st8(kept + 6 + 4 * j, g.ld8(set + 6 + 4 * j));
                    g.st8(kept + 5 + 4 * j, g.ld8(set + 5 + 4 * j));
                }
            }
            if (last)
                return ret(ctx, 1);
            start = pos + 1;
        }
        ++pos;
        if (ch(pos) == 0)
            return ret(ctx, text + pos);
    }
}
