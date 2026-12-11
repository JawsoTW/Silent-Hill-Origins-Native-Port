// 0x184CA0 StartStream_184CA0(obj): v0 = 0 unless obj+0x3C is above 0x1FFFF or +0x48 is set; v0 = 1 when +0x40
// (started) is already set. Otherwise, unless +0x44 is set, it scans the buffer obj+8 (obj+0xC bytes left) for a
// chunk {tag half, size half, ...} with tag 0xFF10 while at least 5 bytes are left and the chunk (size + 4) fits,
// adding the found chunk's length to obj+0x38. With a chunk found it
// marks it (tag = 0xFFFF), sets +0x44, keeps its word +8 in +0x60, stops the sound (Clear_10E3B0 (0x10E3B0) and
// StopAll_10C278 (0x10C278) on the word 0x3382F0), opens the stream (Run2E8E00Mode44 (0x2EB958)(1), OpenStreamPort
// (0x2EB9F8)(1)), allocates two buffers (WithMallocLock31E2B0 (0x315168)(0x40, 0xC000 / 0x800) -> 0x338A20 /
// 0x338A24) and two more (Query324BB8Small (0x3266B0)(0x6000 / 0x800) -> 0x338A28 / 0x338A2C), starts InitStream_181320
// (0x181320)(0x6CBC40, buf0, 0xC000, buf2, 0x6000, buf1, buf3, 0x800) and sets +0x68. Ends by setting +0x40; v0 = 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x184CA0, StartStream_184CA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    if (static_cast<int32_t>(g.ld32(obj + 0x3C)) <= 0x1FFFF && g.ld32(obj + 0x48) == 0)
        return ret(ctx, 0);
    if (g.ld32(obj + 0x40) != 0)
        return ret(ctx, 1);
    if (g.ld32(obj + 0x44) == 0)
    {
        int32_t left = static_cast<int32_t>(g.ld32(obj + 0xC));
        uint32_t at = g.ld32(obj + 8);
        uint32_t found = 0;
        while (left >= 5)
        {
            const int32_t length = static_cast<int32_t>(g.ld16(at + 2)) + 4;
            if (left < length)
                break;
            const uint16_t tag = g.ld16(at);
            left -= length;
            if (tag == 0xFF10)
            {
                g.st32(obj + 0x38, g.ld32(obj + 0x38) + static_cast<uint32_t>(length));
                found = at;
                break;
            }
            at += static_cast<uint32_t>(length);
        }
        if (found != 0)
        {
            g.st16(found, 0xFFFF);
            g.st32(obj + 0x44, 1);
            g.st32(obj + 0x60, g.ld32(found + 8));
            setReg(ctx, 5, static_cast<uint32_t>(left));
            setReg(ctx, 6, found);
            setReg(ctx, 7, 0xFF10);
            call(rdram, ctx, runtime, 0x10E3B0u, {g.ld32(0x3382F0u)});
            call(rdram, ctx, runtime, 0x10C278u, {g.ld32(0x3382F0u)});
            call(rdram, ctx, runtime, 0x2EB958u, {1});
            call(rdram, ctx, runtime, 0x2EB9F8u, {1});
            g.st32(0x338A20u, call(rdram, ctx, runtime, 0x315168u, {0x40, 0xC000}));
            g.st32(0x338A24u, call(rdram, ctx, runtime, 0x315168u, {0x40, 0x800}));
            g.st32(0x338A28u, call(rdram, ctx, runtime, 0x3266B0u, {0x6000}));
            const uint32_t small = call(rdram, ctx, runtime, 0x3266B0u, {0x800});
            g.st32(0x338A2Cu, small);
            call(rdram, ctx, runtime, 0x181320u,
                 {0x6CBC40u, g.ld32(0x338A20u), 0xC000, g.ld32(0x338A28u), 0x6000, g.ld32(0x338A24u), small, 0x800});
            g.st32(obj + 0x68, 1);
        }
    }
    g.st32(obj + 0x40, 1);
    ret(ctx, 1);
}
