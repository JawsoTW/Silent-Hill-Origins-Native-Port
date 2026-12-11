// 0x185090 DrainRingRecords(q): asks the ring at 0x6CBC40 for its free space (GetRingSpace (0x181618), up to
// two parts: pointer / length at sp+0 / +4 and sp+8 / +0xC), then walks the records at q->+8 (q->+0xC bytes: a
// 16-bit id, a 16-bit size, the data) and copies (0x1D7F70) each one whose id is q->+0x60 into that space while it
// fits, splitting it over the two parts when needed; a copied record gets the id 0xFFFF and q->+0x38 grows by its
// size + 4; finally 0x1816C8(ring, bytes copied) and returns what that returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x185090, DrainRingRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0);
    const uint32_t ring = 0x6CBC40u;
    const Frame frame(ctx, 0xB0);
    const uint32_t ptrA = frame.at(0), lenA = frame.at(4), ptrB = frame.at(8), lenB = frame.at(0xC);
    g.st32(lenA, 0);
    g.st32(lenB, 0);
    g.st32(ptrA, 0);
    g.st32(ptrB, 0);
    setReg(ctx, 8, lenB);
    call(rdram, ctx, runtime, 0x181618u, {ring, ptrA, lenA, ptrB});
    int32_t left = static_cast<int32_t>(g.ld32(q + 0xC));
    uint32_t rec = g.ld32(q + 8);
    uint32_t copied = 0;
    while (left >= 5)
    {
        const uint32_t size = g.ld16(rec + 2);
        const int32_t step = static_cast<int32_t>(size + 4);
        if (left < step)
            break;
        if (static_cast<uint64_t>(g.ld16(rec)) != static_cast<uint64_t>(sext(g.ld32(q + 0x60))))
        {
            left -= step;
            rec += static_cast<uint32_t>(step);
            continue;
        }
        if (!(static_cast<int32_t>(g.ld32(lenA) + g.ld32(lenB)) < static_cast<int32_t>(size)))
        {
            g.st16(rec, 0xFFFF);
            g.st32(q + 0x38, g.ld32(q + 0x38) + static_cast<uint32_t>(step));
            const uint32_t data = rec + 4;
            const uint32_t room = g.ld32(lenA);
            const uint32_t size2 = g.ld16(rec + 2);
            const int32_t over = static_cast<int32_t>(size2 - room);
            if (over > 0)
            {
                const uint32_t first = size2 - static_cast<uint32_t>(over);
                call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(ptrA), data, first});
                call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(ptrB), data + first, static_cast<uint32_t>(over)});
                g.st32(ptrA, g.ld32(ptrA) + first);
                g.st32(ptrB, g.ld32(ptrB) + static_cast<uint32_t>(over));
                g.st32(lenA, g.ld32(lenA) - first);
                g.st32(lenB, g.ld32(lenB) - static_cast<uint32_t>(over));
            }
            else
            {
                call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(ptrA), data, size2});
                g.st32(ptrA, g.ld32(ptrA) + g.ld16(rec + 2));
                g.st32(lenA, g.ld32(lenA) - g.ld16(rec + 2));
            }
            copied += g.ld16(rec + 2);
            left -= step;
            rec += static_cast<uint32_t>(step);
            continue;
        }
        break;
    }
    call(rdram, ctx, runtime, 0x1816C8u, {ring, copied});
    retVoid(ctx);
}
