// rwa 0x16B0 uint32_t RwsStreamCopy(RwsStream *st): moves read data into the second (play) buffer, one channel
// at a time, while the read block at st[0x15C] holds data (flag 2) and no second-buffer block has filled.
// Blocks are 20 bytes: +0 / +4 copied from the read block, +8 st[0xF0], +0xC how full it is as a 32-bit fraction,
// +0x10 its state. Each channel (40 bytes in the format's table at fmt[0x18]) is rows x rowSize bytes, interleaved
// with the other channels of its group (sub[0xD] channels per row), moved in units of chan[0x1A] bytes.
// When the last channel fills the second-buffer block, it is marked full (state 2) and its data address is
// returned; when it empties the read block, that block goes back to state 1 and the play position moves on.
// Quirk: the unit-size test runs from the wrong end (even sizes copy halfwords, odd ones bytes), so the word,
// double-word and quad-word loops are never reached.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MulTo64 = 0x59F4;

// round up to a multiple of unit (divu by 0 as the R3000 gives it)
static uint32_t RoundUp(uint32_t x, uint32_t unit) { return unit * divu(x + unit - 1, unit); }

IOP_DECOMP(rwa, 0x16B0, RwsStreamCopy)
{
    const uint32_t st = arg(c, 0);
    const uint32_t f = frame(c, 0x90);
    const uint32_t srcOffSlot = f + 0x88, dstOffSlot = f + 0x84, endSlot = f + 0x8C, lowSlot = f + 0x80;
    const uint32_t fmt = ld32(c, st + 0x118);
    uint32_t result = 0;
    const uint32_t blockSize = ld32(c, fmt + 0x20);
    const uint32_t channels = ld32(c, fmt + 0x14);
    while (result == 0 && (ld32(c, ld32(c, st + 0x148) + ld32(c, st + 0x15C) * 20 + 0x10) & 2))
    {
        const uint32_t readPos = ld32(c, st + 0x15C), playPos = ld32(c, st + 0x174);
        const uint32_t srcData = ld32(c, st + 0x144) + readPos * blockSize;
        const uint32_t dstData = ld32(c, st + 0x168) + playPos * blockSize;
        const uint32_t src = ld32(c, st + 0x148) + readPos * 20;
        const uint32_t dst = ld32(c, st + 0x16C) + playPos * 20;
        const uint32_t srcFill = ld32(c, src + 0xC);
        const uint32_t dstFill = ld32(c, dst + 0xC);
        if (dstFill == 0)
        {
            st32(c, dst + 0x0, ld32(c, src + 0x0));
            st32(c, dst + 0x4, ld32(c, src + 0x4));
            st32(c, dst + 0x8, ld32(c, st + 0xF0));
        }
        bool srcDone = false, dstDone = false;
        for (uint32_t ch = 0; ch < channels; ++ch)
        {
            const uint32_t chan = ld32(c, fmt + 0x18) + ch * 40;
            const uint16_t rows = ld16(c, chan + 0x1C);
            const uint16_t rowSize = ld16(c, chan + 0x18);
            const uint32_t group = ld32(c, chan + 0x14);
            const uint16_t unit = ld16(c, chan + 0x1A);
            const uint8_t interleave = ld8(c, group + 0xD);
            int width; // bytes per element: 1, 2 (or 4, 8, 16, never reached)
            uint32_t perUnit;
            if (!(unit & 1))
                width = 2, perUnit = unit >> 1;
            else if (!(unit & 3))
                width = 4, perUnit = unit >> 2;
            else if (!(unit & 7))
                width = 8, perUnit = unit >> 3;
            else if (!(unit & 0xF))
                width = 16, perUnit = unit >> 4;
            else
                width = 1, perUnit = unit;

            const uint32_t size = uint32_t(rows) * rowSize;
            call(c, mod(c, MulTo64), srcFill, size, srcOffSlot, lowSlot);
            call(c, mod(c, MulTo64), dstFill, size, dstOffSlot, lowSlot);
            if (ld32(c, src + 0x10) & 0x10)
            {
                call(c, mod(c, MulTo64), ld32(c, st + 0xEC), size, endSlot, lowSlot);
                st32(c, endSlot, RoundUp(ld32(c, endSlot), unit));
            }
            else
                st32(c, endSlot, size);
            const uint32_t srcOff = RoundUp(ld32(c, srcOffSlot), ld16(c, chan + 0x1A));
            st32(c, srcOffSlot, srcOff);
            const uint32_t end = ld32(c, endSlot);
            const uint32_t dstOff = RoundUp(ld32(c, dstOffSlot), ld16(c, chan + 0x1A));
            st32(c, dstOffSlot, dstOff);
            const uint32_t srcAvail = end - srcOff, dstAvail = size - dstOff;
            const uint32_t count = dstAvail < srcAvail ? dstAvail : srcAvail;
            if (ch == channels - 1)
            {
                srcDone = end == srcOff + count;
                dstDone = size == dstOff + count;
            }

            // where the copy starts: row and column on each side, rows of the group laid side by side
            const uint32_t base = ld32(c, chan + 0x24);
            const uint32_t srcRow = uint16_t(divu(srcOff, rowSize)) * uint32_t(rowSize);
            const uint16_t srcCol = uint16_t(srcOff - srcRow);
            const uint16_t srcLeft0 = uint16_t(rowSize - srcCol);
            const uint32_t dstRow = uint16_t(divu(dstOff, rowSize)) * uint32_t(rowSize);
            const uint32_t dstCol = dstOff - dstRow;
            const uint16_t dstLeft0 = uint16_t(rowSize - dstCol);
            const uint32_t skip = rowSize * (uint32_t(interleave) - 1); // past the group's other rows
            uint32_t srcLine = srcData + base + srcCol + interleave * srcRow;
            uint32_t dstLine = dstData + base + dstCol + interleave * dstRow;
            for (uint8_t i = 0; i < interleave; ++i)
            {
                uint16_t srcLeft = srcLeft0, dstLeft = dstLeft0, left = uint16_t(count);
                uint32_t s = srcLine, d = dstLine;
                while (left != 0)
                {
                    if (srcLeft == 0)
                        srcLeft = rowSize, s += skip;
                    if (dstLeft == 0)
                        dstLeft = rowSize, d += skip;
                    for (uint16_t k = 0; k < perUnit; ++k)
                    {
                        switch (width)
                        {
                        case 1:
                            st8(c, d, ld8(c, s));
                            break;
                        case 2:
                            st16(c, d, ld16(c, s));
                            break;
                        default: // 4, 8, 16: whole words, all read before any is written
                        {
                            uint32_t v[4];
                            for (int w = 0; w < width / 4; ++w)
                                v[w] = ld32(c, s + 4 * w);
                            for (int w = 0; w < width / 4; ++w)
                                st32(c, d + 4 * w, v[w]);
                            break;
                        }
                        }
                        s += width;
                        d += width;
                    }
                    srcLeft -= unit;
                    dstLeft -= unit;
                    left -= unit;
                }
                srcLine += rowSize;
                dstLine += rowSize;
            }

            if (ch != channels - 1)
                continue;
            if (dstDone)
            {
                st32(c, dst + 0xC, 0);
                st32(c, dst + 0x10, 2);
                result = dstData;
                st32(c, st + 0x174, ld32(c, st + 0x174) + 1);
                if (ld32(c, st + 0x174) == ld32(c, st + 0x17C))
                    st32(c, st + 0x174, 0);
            }
            else
            {
                call(c, mod(c, MulTo64), dstOff + count, divu(0xFFFFFFFFu, size), lowSlot, dst + 0xC);
                st32(c, dst + 0xC, ld32(c, dst + 0xC) + 1);
            }
            if (srcDone)
            {
                SemaphoreWait(c, st + 0x18C);
                st32(c, src + 0xC, 0);
                st32(c, src + 0x10, 1);
                const uint32_t pos = ld32(c, st + 0x15C);
                uint32_t next = pos + 1;
                if (next == ld32(c, st + 0x164))
                    next = 0;
                st32(c, st + 0x15C, next);
                if (ld32(c, st + 0x154) == pos)
                {
                    st32(c, st + 0x154, next);
                    st32(c, st + 0x158, next);
                }
                SemaphoreSignal(c, st + 0x18C);
            }
            else
            {
                call(c, mod(c, MulTo64), srcOff + count, divu(0xFFFFFFFFu, size), lowSlot, src + 0xC);
                st32(c, src + 0xC, ld32(c, src + 0xC) + 1);
            }
        }
    }
    ret(c, result);
}
