// 0x25F280 PointersToOffsets25F280(obj): walks the command stream at obj+8 (words, kind in bits 28-30, count in the low 16 bits). Kind 1
// skips count + 1 16-byte units; kind 3 turns the word after it into (pointer - base) >> 4 (arithmetic), the index of the 16-byte unit it points at, base = obj+8's
// value, and steps 16 bytes; kinds 0, 6 and 7 end the walk; kinds 2, 4 and 5 don't advance (the game then loops
// for ever on the same word, as here). Returns 0 when a kind 3 entry was converted, else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25F280, PointersToOffsets25F280, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t at = g.ld32(obj + 8u);
    uint32_t result = 1;
    for (bool done = false; !done;)
    {
        const uint32_t command = g.ld32(at);
        switch ((command >> 28) & 7u)
        {
        case 1:
            at += ((command & 0xFFFFu) + 1u) << 4;
            break;
        case 3:
        {
            const uint32_t word = at + 4u, base = g.ld32(obj + 8u);
            g.st32(word, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(word) - base) >> 4));
            result = 0;
            at = word + 0xCu;
            break;
        }
        case 0: case 6: case 7:
            done = true;
            break;
        default:
            break;
        }
    }
    return ret(ctx, result);
}
